"""Runtime policy enforcement tests use synthetic providers and local SQLite."""
import asyncio
import tempfile
import unittest
from pathlib import Path

from tools.ufdis.circuit_breaker import CircuitBreakerPolicy, SQLiteCircuitBreakerLedger
from tools.ufdis.discovery import DiscoveryQuery, SearchHit
from tools.ufdis.fallback import SQLiteFallbackEventLedger
from tools.ufdis.provider_quota import ProviderQuotaPolicy, SQLiteProviderQuotaLedger
from tools.ufdis.provider_registry import ProviderPolicy, ProviderRegistry
from tools.ufdis.runtime import ProviderRuntimeFactory
from tools.ufdis.config_audit import SQLiteProviderConfigurationStore

class FakeProvider:
    def __init__(self, provider_id, *, delay=0.01, count=20):
        self.provider_id, self.delay, self.count = provider_id, delay, count
        self.active = 0
        self.max_active = 0
        self.received_limits = []
    async def search(self, query, *, limit=10):
        self.received_limits.append(limit)
        self.active += 1
        self.max_active = max(self.max_active, self.active)
        try:
            await asyncio.sleep(self.delay)
            return [SearchHit(f"hit-{i}", f"https://example.org/{self.provider_id}/{i}")
                    for i in range(self.count)]
        finally:
            self.active -= 1

class ProviderRuntimeTests(unittest.IsolatedAsyncioTestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        root = Path(self.tmp.name)
        self.quota = SQLiteProviderQuotaLedger(root / "quota.sqlite")
        self.circuit = SQLiteCircuitBreakerLedger(root / "circuit.sqlite")
        self.fallback = SQLiteFallbackEventLedger(root / "fallback.sqlite")
        self.registry = ProviderRegistry([ProviderPolicy(
            "synthetic.search", priority=1, max_concurrency=2, result_limit=3,
            quota_profile_id="q1", circuit_policy_id="c1")])
        self.factory = ProviderRuntimeFactory(
            self.registry, quota_ledger=self.quota, circuit_ledger=self.circuit,
            fallback_ledger=self.fallback,
            quota_profiles={"q1": ProviderQuotaPolicy(requests_per_minute=100)},
            circuit_profiles={"c1": CircuitBreakerPolicy(failure_threshold=2, recovery_timeout_seconds=1)})
        self.query = DiscoveryQuery("q", "test", "ENG", "Premier League", "2026/27",
                                    "player", "squad_list_membership", "en")
    def tearDown(self):
        self.tmp.cleanup()

    async def test_result_limit_is_enforced_before_and_after_provider_call(self):
        raw = FakeProvider("synthetic.search", count=20)
        provider = self.factory.build_provider(raw)
        hits = await provider.search(self.query, limit=15)
        self.assertEqual(raw.received_limits, [3])
        self.assertEqual(len(hits), 3)

    async def test_provider_concurrency_limit_is_enforced(self):
        raw = FakeProvider("synthetic.search", delay=0.03, count=1)
        provider = self.factory.build_provider(raw)
        await asyncio.gather(*(provider.search(self.query) for _ in range(8)))
        self.assertLessEqual(raw.max_active, 2)

    async def test_quota_profile_is_enforced_by_runtime_stack(self):
        raw = FakeProvider("synthetic.search", count=1)
        factory = ProviderRuntimeFactory(
            self.registry, quota_ledger=self.quota, circuit_ledger=self.circuit,
            fallback_ledger=self.fallback,
            quota_profiles={"q1": ProviderQuotaPolicy(requests_per_minute=1)},
            circuit_profiles={"c1": CircuitBreakerPolicy()})
        provider = factory.build_provider(raw)
        await provider.search(self.query)
        with self.assertRaises(Exception):
            await provider.search(self.query)
        self.assertEqual(len(self.quota.list_attempts("synthetic.search")), 1)

    async def test_missing_profile_binding_fails_closed(self):
        with self.assertRaisesRegex(ValueError, "quota_profile_unresolved"):
            ProviderRuntimeFactory(
                self.registry, quota_ledger=self.quota, circuit_ledger=self.circuit,
                fallback_ledger=self.fallback, quota_profiles={},
                circuit_profiles={"c1": CircuitBreakerPolicy()})

    async def test_build_requires_exact_enabled_runtime_provider_set(self):
        with self.assertRaisesRegex(ValueError, "runtime_provider_set_mismatch"):
            self.factory.build([])

    async def test_runtime_build_publishes_and_binds_configuration_snapshot(self):
        store = SQLiteProviderConfigurationStore(Path(self.tmp.name) / "config.sqlite")
        factory = ProviderRuntimeFactory(
            self.registry, quota_ledger=self.quota, circuit_ledger=self.circuit,
            fallback_ledger=self.fallback,
            quota_profiles={"q1": ProviderQuotaPolicy(requests_per_minute=100)},
            circuit_profiles={"c1": CircuitBreakerPolicy()}, configuration_store=store)
        router = factory.build([FakeProvider("synthetic.search")],
                               run_id="run-runtime-1", actor="test-operator",
                               reason="synthetic runtime test")
        self.assertEqual(router.provider_id, "ufdis.fallback")
        binding = store.run_binding("run-runtime-1")
        self.assertIsNotNone(binding)
        self.assertEqual(binding["snapshot_id"], store.current()["snapshotId"])

    async def test_build_returns_governed_fallback_router(self):
        raw = FakeProvider("synthetic.search", count=1)
        router = self.factory.build([raw])
        self.assertEqual(router.provider_id, "ufdis.fallback")
        self.assertEqual(len(await router.search(self.query)), 1)

if __name__ == "__main__":
    unittest.main()
