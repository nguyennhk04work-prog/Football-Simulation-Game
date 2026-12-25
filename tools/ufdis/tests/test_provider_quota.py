"""Tests for persistent provider quota and rate-limit governance."""
from __future__ import annotations

import asyncio
import tempfile
import unittest
from pathlib import Path

from tools.ufdis.discovery import DiscoveryQueryPlanner, DiscoveryScope
from tools.ufdis.provider_quota import (
    ProviderQuotaPolicy, QuotaGovernedSearchProvider, QuotaLimitExceeded,
    SQLiteProviderQuotaLedger,
)
from tools.ufdis.search_providers import SearchProviderRequestError


class FakeClock:
    def __init__(self, value=1_800_000_000.0):
        self.value = value

    def __call__(self):
        return self.value


class FakeProvider:
    provider_id = "synthetic.quota"

    def __init__(self, error=None):
        self.calls = 0
        self.error = error

    async def search(self, query, *, limit=10):
        self.calls += 1
        if self.error:
            raise self.error
        return []


class ProviderQuotaTests(unittest.IsolatedAsyncioTestCase):
    async def asyncSetUp(self):
        self.temp = tempfile.TemporaryDirectory()
        self.clock = FakeClock()
        self.ledger = SQLiteProviderQuotaLedger(
            Path(self.temp.name) / "quota.sqlite3", clock=self.clock
        )
        self.query = DiscoveryQueryPlanner().plan(DiscoveryScope())[0]

    async def asyncTearDown(self):
        self.temp.cleanup()

    async def test_per_minute_budget_counts_attempts_and_blocks_excess(self):
        provider = FakeProvider()
        governed = QuotaGovernedSearchProvider(
            provider, self.ledger, ProviderQuotaPolicy(requests_per_minute=2)
        )
        await governed.search(self.query)
        await governed.search(self.query)
        with self.assertRaisesRegex(QuotaLimitExceeded, "minute_budget_exhausted"):
            await governed.search(self.query)
        self.assertEqual(provider.calls, 2)
        self.assertEqual(len(self.ledger.list_attempts(provider.provider_id)), 2)

    async def test_provider_budgets_are_isolated(self):
        one, two = FakeProvider(), FakeProvider()
        one.provider_id = 'synthetic.quota.one'
        two.provider_id = 'synthetic.quota.two'
        governed_one = QuotaGovernedSearchProvider(
            one, self.ledger, ProviderQuotaPolicy(requests_per_day=1)
        )
        governed_two = QuotaGovernedSearchProvider(
            two, self.ledger, ProviderQuotaPolicy(requests_per_day=1)
        )
        await governed_one.search(self.query)
        await governed_two.search(self.query)
        self.assertEqual(one.calls, 1)
        self.assertEqual(two.calls, 1)

    async def test_concurrent_reservations_cannot_exceed_budget(self):
        provider = FakeProvider()
        governed = QuotaGovernedSearchProvider(
            provider, self.ledger, ProviderQuotaPolicy(requests_per_minute=3)
        )
        results = await asyncio.gather(
            *(governed.search(self.query) for _ in range(12)), return_exceptions=True
        )
        self.assertEqual(provider.calls, 3)
        self.assertEqual(sum(isinstance(item, QuotaLimitExceeded) for item in results), 9)

    async def test_429_persists_cooldown_across_ledger_reopen(self):
        provider = FakeProvider(SearchProviderRequestError(
            "rate_limited", retryable=True, status_code=429, retry_after_seconds=45
        ))
        governed = QuotaGovernedSearchProvider(
            provider, self.ledger, ProviderQuotaPolicy()
        )
        with self.assertRaises(SearchProviderRequestError):
            await governed.search(self.query)
        reopened = SQLiteProviderQuotaLedger(
            Path(self.temp.name) / "quota.sqlite3", clock=self.clock
        )
        with self.assertRaisesRegex(QuotaLimitExceeded, "cooldown"):
            reopened.reserve(provider.provider_id, ProviderQuotaPolicy())
        self.assertEqual(reopened.get_cooldown(provider.provider_id), self.clock() + 45)

    async def test_minute_window_resets_and_month_budget_is_enforced(self):
        provider = FakeProvider()
        governed = QuotaGovernedSearchProvider(
            provider, self.ledger,
            ProviderQuotaPolicy(requests_per_minute=1, requests_per_month=2),
        )
        await governed.search(self.query)
        self.clock.value += 61
        await governed.search(self.query)
        self.clock.value += 61
        with self.assertRaisesRegex(QuotaLimitExceeded, "month_budget_exhausted"):
            await governed.search(self.query)
        self.assertEqual(provider.calls, 2)

    async def test_retry_after_cooldown_is_shared_between_wrappers(self):
        failing = FakeProvider(SearchProviderRequestError(
            "slow_down", retryable=True, status_code=503, retry_after_seconds=30
        ))
        succeeding = FakeProvider()
        first = QuotaGovernedSearchProvider(failing, self.ledger, ProviderQuotaPolicy())
        second = QuotaGovernedSearchProvider(succeeding, self.ledger, ProviderQuotaPolicy())
        with self.assertRaises(SearchProviderRequestError):
            await first.search(self.query)
        with self.assertRaises(QuotaLimitExceeded):
            await second.search(self.query)
        self.assertEqual(succeeding.calls, 0)


if __name__ == "__main__":
    unittest.main()
