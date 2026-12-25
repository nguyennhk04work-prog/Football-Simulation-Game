"""Synthetic tests for persistent UFDIS provider circuit breakers."""
from __future__ import annotations

import asyncio
import tempfile
import unittest
from pathlib import Path

from tools.ufdis.circuit_breaker import (
    CircuitBreakerPolicy, CircuitBreakerSearchProvider, CircuitOpenError,
    SQLiteCircuitBreakerLedger,
)
from tools.ufdis.discovery import DiscoveryQueryPlanner, DiscoveryScope
from tools.ufdis.provider_quota import QuotaLimitExceeded
from tools.ufdis.search_providers import SearchProviderConfigurationError, SearchProviderRequestError


class Clock:
    def __init__(self): self.now = 1_800_000_000.0
    def __call__(self): return self.now


class Provider:
    provider_id = "synthetic.breaker"
    def __init__(self, outcomes=()):
        self.outcomes = list(outcomes)
        self.calls = 0
    async def search(self, query, *, limit=10):
        self.calls += 1
        if self.outcomes:
            outcome = self.outcomes.pop(0)
            if isinstance(outcome, Exception): raise outcome
            return outcome
        return []


class CircuitBreakerTests(unittest.IsolatedAsyncioTestCase):
    async def asyncSetUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.clock = Clock()
        self.path = Path(self.tmp.name) / "circuits.sqlite3"
        self.ledger = SQLiteCircuitBreakerLedger(self.path, clock=self.clock)
        self.query = DiscoveryQueryPlanner().plan(DiscoveryScope())[0]
        self.policy = CircuitBreakerPolicy(failure_threshold=2, recovery_timeout_seconds=30)

    async def asyncTearDown(self): self.tmp.cleanup()

    async def test_opens_after_threshold_and_blocks_calls(self):
        provider = Provider([
            SearchProviderRequestError("temporary", retryable=True),
            SearchProviderRequestError("temporary", retryable=True),
        ])
        wrapped = CircuitBreakerSearchProvider(provider, self.ledger, self.policy)
        for _ in range(2):
            with self.assertRaises(SearchProviderRequestError):
                await wrapped.search(self.query)
        with self.assertRaisesRegex(CircuitOpenError, "OPEN"):
            await wrapped.search(self.query)
        self.assertEqual(provider.calls, 2)
        self.assertEqual(self.ledger.get_state(provider.provider_id)["state"], "OPEN")

    async def test_half_open_allows_only_one_concurrent_probe(self):
        provider = Provider([SearchProviderRequestError("failure", retryable=True),
                             SearchProviderRequestError("failure", retryable=True)])
        wrapped = CircuitBreakerSearchProvider(provider, self.ledger, self.policy)
        with self.assertRaises(SearchProviderRequestError):
            await wrapped.search(self.query)
        with self.assertRaises(SearchProviderRequestError):
            await wrapped.search(self.query)
        self.clock.now += 31
        gate = asyncio.Event()
        entered = asyncio.Event()
        async def slow_search(query, *, limit=10):
            provider.calls += 1
            entered.set()
            await gate.wait()
            return []
        provider.search = slow_search
        first = asyncio.create_task(wrapped.search(self.query))
        await entered.wait()
        with self.assertRaises(CircuitOpenError):
            await wrapped.search(self.query)
        gate.set()
        await first
        self.assertEqual(self.ledger.get_state(provider.provider_id)["state"], "CLOSED")

    async def test_failed_half_open_probe_reopens_circuit(self):
        provider = Provider([SearchProviderRequestError("failure", retryable=True)] * 3)
        wrapped = CircuitBreakerSearchProvider(provider, self.ledger, self.policy)
        for _ in range(2):
            with self.assertRaises(SearchProviderRequestError):
                await wrapped.search(self.query)
        self.clock.now += 31
        with self.assertRaises(SearchProviderRequestError):
            await wrapped.search(self.query)
        self.assertEqual(self.ledger.get_state(provider.provider_id)["state"], "OPEN")

    async def test_success_resets_failure_count(self):
        provider = Provider([
            SearchProviderRequestError("temporary", retryable=True), [],
            SearchProviderRequestError("temporary", retryable=True),
        ])
        wrapped = CircuitBreakerSearchProvider(provider, self.ledger, self.policy)
        with self.assertRaises(SearchProviderRequestError): await wrapped.search(self.query)
        await wrapped.search(self.query)
        with self.assertRaises(SearchProviderRequestError): await wrapped.search(self.query)
        state = self.ledger.get_state(provider.provider_id)
        self.assertEqual(state["state"], "CLOSED")
        self.assertEqual(state["failure_count"], 1)

    async def test_quota_and_configuration_errors_do_not_trip_circuit(self):
        provider = Provider([QuotaLimitExceeded("synthetic.breaker", "daily"),
                             SearchProviderConfigurationError("missing")])
        wrapped = CircuitBreakerSearchProvider(provider, self.ledger, self.policy)
        with self.assertRaises(QuotaLimitExceeded): await wrapped.search(self.query)
        with self.assertRaises(SearchProviderConfigurationError): await wrapped.search(self.query)
        self.assertEqual(self.ledger.get_state(provider.provider_id)["failure_count"], 0)

    async def test_cancelled_half_open_probe_releases_probe_slot(self):
        provider = Provider([SearchProviderRequestError("failure", retryable=True)] * 2)
        wrapped = CircuitBreakerSearchProvider(provider, self.ledger, self.policy)
        for _ in range(2):
            with self.assertRaises(SearchProviderRequestError):
                await wrapped.search(self.query)
        self.clock.now += 31
        entered = asyncio.Event()
        async def blocked(query, *, limit=10):
            entered.set()
            await asyncio.Event().wait()
        provider.search = blocked
        task = asyncio.create_task(wrapped.search(self.query))
        await entered.wait()
        task.cancel()
        with self.assertRaises(asyncio.CancelledError):
            await task
        state = self.ledger.get_state(provider.provider_id)
        self.assertEqual(state["state"], "HALF_OPEN")
        self.assertEqual(state["probe_in_flight"], 0)

    async def test_state_and_event_history_survive_reopen(self):
        provider = Provider([SearchProviderRequestError("failure", retryable=True)] * 2)
        wrapped = CircuitBreakerSearchProvider(provider, self.ledger, self.policy)
        for _ in range(2):
            with self.assertRaises(SearchProviderRequestError): await wrapped.search(self.query)
        reopened = SQLiteCircuitBreakerLedger(self.path, clock=self.clock)
        self.assertEqual(reopened.get_state(provider.provider_id)["state"], "OPEN")
        self.assertGreaterEqual(len(reopened.list_events(provider.provider_id)), 2)


if __name__ == "__main__":
    unittest.main()
