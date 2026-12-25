"""Tests for quota- and circuit-governed multi-provider fallback."""
from __future__ import annotations

import tempfile
import unittest
from pathlib import Path

from tools.ufdis.circuit_breaker import (
    CircuitBreakerPolicy, CircuitBreakerSearchProvider, SQLiteCircuitBreakerLedger,
)
from tools.ufdis.discovery import DiscoveryQueryPlanner, DiscoveryScope
from tools.ufdis.fallback import (
    AllProvidersFailed, FallbackSearchProvider, SQLiteFallbackEventLedger,
)
from tools.ufdis.provider_quota import (
    ProviderQuotaPolicy, QuotaGovernedSearchProvider, SQLiteProviderQuotaLedger,
)
from tools.ufdis.search_providers import (
    RetryPolicySearchProvider, SearchProviderRequestError,
)


class Provider:
    def __init__(self, provider_id, outcomes):
        self.provider_id = provider_id
        self.outcomes = list(outcomes)
        self.calls = 0
    async def search(self, query, *, limit=10):
        self.calls += 1
        value = self.outcomes.pop(0)
        if isinstance(value, Exception):
            raise value
        return value


class FallbackTests(unittest.IsolatedAsyncioTestCase):
    async def asyncSetUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        root = Path(self.tmp.name)
        self.quota = SQLiteProviderQuotaLedger(root / "quota.db")
        self.circuits = SQLiteCircuitBreakerLedger(root / "circuit.db")
        self.events = SQLiteFallbackEventLedger(root / "fallback.db")
        self.query = DiscoveryQueryPlanner().plan(DiscoveryScope())[0]

    async def asyncTearDown(self):
        self.tmp.cleanup()

    def governed(self, raw, quota_policy=None):
        quota = QuotaGovernedSearchProvider(raw, self.quota, quota_policy or ProviderQuotaPolicy())
        breaker = CircuitBreakerSearchProvider(
            quota, self.circuits, CircuitBreakerPolicy(failure_threshold=1, recovery_timeout_seconds=30)
        )
        return RetryPolicySearchProvider(breaker, max_retries=0)

    def router(self, *providers):
        return FallbackSearchProvider(providers, self.events)

    async def test_falls_back_after_retryable_primary_failure(self):
        primary = Provider("primary", [SearchProviderRequestError("timeout", retryable=True)])
        secondary = Provider("secondary", [[ ]])
        result = await self.router(self.governed(primary), self.governed(secondary)).search(self.query)
        self.assertEqual(result, [])
        self.assertEqual(primary.calls, 1)
        self.assertEqual(secondary.calls, 1)
        types = [e["event_type"] for e in self.events.list_events("ufdis.fallback", self.query.query_id)]
        self.assertIn("fallback_selected", types)
        self.assertIn("succeeded", types)

    async def test_falls_back_when_primary_circuit_is_open(self):
        primary = Provider("primary", [SearchProviderRequestError("bad", retryable=True)])
        primary_guarded = self.governed(primary)
        with self.assertRaises(SearchProviderRequestError):
            await primary_guarded.search(self.query)
        secondary = Provider("secondary", [[]])
        result = await self.router(primary_guarded, self.governed(secondary)).search(self.query)
        self.assertEqual(result, [])
        self.assertEqual(primary.calls, 1)
        self.assertEqual(secondary.calls, 1)

    async def test_quota_block_falls_back_without_counting_as_provider_failure(self):
        primary = Provider("primary", [[]])
        primary_guarded = self.governed(primary, ProviderQuotaPolicy(requests_per_day=1))
        self.quota.reserve("primary", ProviderQuotaPolicy(requests_per_day=1))
        secondary = Provider("secondary", [["secondary-result"]])
        result = await self.router(primary_guarded, self.governed(secondary)).search(self.query)
        self.assertEqual(result, ["secondary-result"])
        self.assertEqual(primary.calls, 0)
        self.assertEqual(secondary.calls, 1)
        self.assertEqual(self.circuits.get_state("primary")["state"], "CLOSED")
        self.assertEqual(self.circuits.get_state("primary")["failure_count"], 0)

    async def test_does_not_fallback_on_permanent_provider_error(self):
        primary = Provider("primary", [SearchProviderRequestError("bad_request", retryable=False)])
        secondary = Provider("secondary", [[]])
        with self.assertRaises(SearchProviderRequestError):
            await self.router(self.governed(primary), self.governed(secondary)).search(self.query)
        self.assertEqual(secondary.calls, 0)

    async def test_all_providers_failed_returns_aggregate(self):
        first = Provider("first", [SearchProviderRequestError("timeout", retryable=True)])
        second = Provider("second", [SearchProviderRequestError("unavailable", retryable=True)])
        with self.assertRaises(AllProvidersFailed) as raised:
            await self.router(self.governed(first), self.governed(second)).search(self.query)
        self.assertEqual(raised.exception.failures, (
            ("first", "SearchProviderRequestError"),
            ("second", "SearchProviderRequestError"),
        ))

    async def test_rejects_provider_chain_without_quota_and_breaker(self):
        raw = Provider("unguarded", [[]])
        with self.assertRaisesRegex(ValueError, "missing_quota_guard"):
            self.router(raw)


if __name__ == "__main__":
    unittest.main()
