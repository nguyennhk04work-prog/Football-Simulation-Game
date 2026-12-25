"""End-to-end synthetic tests for Discovery Engine + governed fallback."""
from __future__ import annotations

import tempfile
import unittest
from pathlib import Path

from tools.ufdis.circuit_breaker import (
    CircuitBreakerPolicy, CircuitBreakerSearchProvider, SQLiteCircuitBreakerLedger,
)
from tools.ufdis.discovery import (
    DiscoveryQueryPlanner, DiscoveryScope, SearchHit, SourceCandidateIntake,
    SourceDiscoveryEngine,
)
from tools.ufdis.fallback import FallbackSearchProvider, SQLiteFallbackEventLedger
from tools.ufdis.provider_quota import (
    ProviderQuotaPolicy, QuotaGovernedSearchProvider, SQLiteProviderQuotaLedger,
)
from tools.ufdis.search_providers import (
    RetryPolicySearchProvider, SearchProviderRequestError,
)


class SyntheticProvider:
    def __init__(self, provider_id, outcome):
        self.provider_id = provider_id
        self.outcome = outcome
        self.calls = 0

    async def search(self, query, *, limit=10):
        self.calls += 1
        if isinstance(self.outcome, Exception):
            raise self.outcome
        return self.outcome[:limit]


class DiscoveryFallbackIntegrationTests(unittest.IsolatedAsyncioTestCase):
    async def asyncSetUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        root = Path(self.tmp.name)
        self.intake = SourceCandidateIntake(str(root / "intake.sqlite3"))
        self.quota = SQLiteProviderQuotaLedger(root / "quota.sqlite3")
        self.circuits = SQLiteCircuitBreakerLedger(root / "circuits.sqlite3")
        self.events = SQLiteFallbackEventLedger(root / "fallback.sqlite3")
        self.query = DiscoveryQueryPlanner().plan(DiscoveryScope(
            countries=("ENG",), competitions=("Premier League",), seasons=("SS26",),
            entity_types=("player",), claim_types=("squad_list_membership",),
        ))[0]

    async def asyncTearDown(self):
        self.tmp.cleanup()

    def guarded(self, provider):
        quota = QuotaGovernedSearchProvider(provider, self.quota, ProviderQuotaPolicy())
        breaker = CircuitBreakerSearchProvider(
            quota, self.circuits,
            CircuitBreakerPolicy(failure_threshold=2, recovery_timeout_seconds=30),
        )
        return RetryPolicySearchProvider(breaker, max_retries=0)

    async def test_engine_routes_fallback_and_preserves_actual_provider_provenance(self):
        primary = SyntheticProvider(
            "provider.primary",
            SearchProviderRequestError("synthetic timeout", retryable=True),
        )
        secondary = SyntheticProvider("provider.secondary", [
            SearchHit("Official league squad", "https://league.example/squad", "synthetic", "League")
        ])
        router = FallbackSearchProvider(
            [self.guarded(primary), self.guarded(secondary)], self.events,
        )
        counts = await SourceDiscoveryEngine([router], self.intake).discover([self.query])

        self.assertEqual(primary.calls, 1)
        self.assertEqual(secondary.calls, 1)
        self.assertEqual(counts["provider_query_attempts"], 2)
        self.assertEqual(counts["provider_successes"], 1)
        self.assertEqual(counts["provider_failures"], 0)
        self.assertEqual(counts["observations"], 1)
        self.assertEqual(counts["provider_observations_by_id"]["provider.secondary"], 1)

        with self.intake._connect() as db:
            row = db.execute(
                "SELECT provider_id FROM ufdis_discovery_observations"
            ).fetchone()
        self.assertEqual(row["provider_id"], "provider.secondary")

        event_types = [
            event["event_type"]
            for event in self.events.list_events("ufdis.fallback", self.query.query_id)
        ]
        self.assertEqual(event_types, [
            "attempt_started", "attempt_failed", "fallback_selected",
            "attempt_started", "succeeded",
        ])

    async def test_engine_isolates_failed_fallback_chain_and_records_each_provider(self):
        first = SyntheticProvider(
            "provider.one", SearchProviderRequestError("timeout one", retryable=True)
        )
        second = SyntheticProvider(
            "provider.two", SearchProviderRequestError("timeout two", retryable=True)
        )
        router = FallbackSearchProvider(
            [self.guarded(first), self.guarded(second)], self.events,
        )
        counts = await SourceDiscoveryEngine([router], self.intake).discover([self.query])
        self.assertEqual(counts["provider_failures"], 1)
        self.assertEqual(counts["provider_failures_by_id"], {
            "provider.one": 1, "provider.two": 1,
        })
        self.assertEqual(counts["provider_query_attempts"], 0)
        self.assertEqual(counts["observations"], 0)


if __name__ == "__main__":
    unittest.main()
