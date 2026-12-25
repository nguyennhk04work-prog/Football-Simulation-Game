"""Synthetic tests for provider capability registry and routing policy."""
import tempfile
import unittest
from pathlib import Path
from tools.ufdis.discovery import DiscoveryQuery, SearchHit, SourceCandidateIntake, SourceDiscoveryEngine
from tools.ufdis.provider_registry import ProviderCapabilities, ProviderPolicy, ProviderRegistry

class FakeProvider:
    def __init__(self, provider_id):
        self.provider_id = provider_id
        self.calls = 0
    async def search(self, query, *, limit=10):
        self.calls += 1
        return [SearchHit(self.provider_id, "https://example.org/" + self.provider_id)]

class ProviderRegistryTests(unittest.TestCase):
    def setUp(self):
        self.query = DiscoveryQuery("q1", "Premier League player squad", "ENG",
            "Premier League", "2026/27", "player", "squad_list_membership", "en")

    def test_priority_and_capability_filtering(self):
        registry = ProviderRegistry([
            ProviderPolicy("provider.b", priority=20, capabilities=ProviderCapabilities(
                countries=frozenset({"ENG"}), claim_types=frozenset({"squad_list_membership"}))),
            ProviderPolicy("provider.a", priority=10),
            ProviderPolicy("provider.disabled", enabled=False, priority=0),
            ProviderPolicy("provider.wrong", priority=1,
                capabilities=ProviderCapabilities(countries=frozenset({"ESP"}))),
        ])
        self.assertEqual(registry.eligible_provider_ids(self.query), ("provider.a", "provider.b"))

    def test_empty_capability_dimension_is_unrestricted(self):
        self.assertTrue(ProviderPolicy("provider.any").capabilities.supports(self.query))

    def test_duplicate_ids_rejected(self):
        with self.assertRaisesRegex(ValueError, "unique"):
            ProviderRegistry([ProviderPolicy("x"), ProviderPolicy("x")])

    def test_invalid_limits_and_blank_references_rejected(self):
        with self.assertRaisesRegex(ValueError, "positive"):
            ProviderPolicy("x", max_concurrency=0)
        with self.assertRaisesRegex(ValueError, "blank"):
            ProviderPolicy("x", quota_profile_id=" ")

    def test_runtime_provider_without_policy_rejected(self):
        registry = ProviderRegistry([ProviderPolicy("provider.a")])
        with self.assertRaisesRegex(ValueError, "missing_policy"):
            registry.validate_runtime_providers(["provider.a", "provider.unknown"])

    def test_export_is_stable(self):
        exported = ProviderRegistry([ProviderPolicy("provider.a", priority=5)]).export()
        self.assertEqual(exported["schemaVersion"], "1.0.0")
        self.assertEqual(exported["providers"][0]["providerId"], "provider.a")

class ProviderRegistryEngineTests(unittest.IsolatedAsyncioTestCase):
    async def test_registry_filters_disabled_runtime_providers(self):
        with tempfile.TemporaryDirectory() as directory:
            first = FakeProvider("provider.allowed")
            disabled = FakeProvider("provider.disabled")
            registry = ProviderRegistry([
                ProviderPolicy("provider.allowed", priority=1),
                ProviderPolicy("provider.disabled", enabled=False, priority=0),
            ])
            query = DiscoveryQuery("q-engine", "query", "ENG", "Premier League",
                "2026/27", "player", "squad_list_membership", "en")
            summary = await SourceDiscoveryEngine(
                [first, disabled], SourceCandidateIntake(str(Path(directory) / "intake.sqlite")),
                provider_registry=registry,
            ).discover([query])
            self.assertEqual(first.calls, 1)
            self.assertEqual(disabled.calls, 0)
            self.assertEqual(summary["provider_successes"], 1)
            self.assertEqual(summary["provider_skips"], 1)

if __name__ == "__main__":
    unittest.main()
