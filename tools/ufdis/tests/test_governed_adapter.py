"""Runtime gate tests for source-registry guarded adapters."""
from __future__ import annotations

import tempfile
import unittest
from pathlib import Path

from tools.ufdis.adapter import RegistryGuardedAdapter
from tools.ufdis.models import AcquisitionRequest, FetchStatus, PageResult
from tools.ufdis.source_registry import SourceRegistry
from tools.ufdis.sqlite_store import SQLiteDatabase

ROOT = Path(__file__).resolve().parents[3]
SCHEMA = ROOT / "schemas" / "ufdis" / "source_manifest.schema.json"


def manifest():
    return {
        "schemaVersion": "1.0.0", "sourceId": "SRC-GUARD-001",
        "publisher": {"publisherId": "PUB-GUARD", "displayName": "Synthetic Publisher"},
        "sourceKind": "official_api", "authorityClass": "league",
        "baseUri": "https://example.invalid/api", "supportedClaimTypes": ["squad_list_membership"],
        "accessPolicy": {"reviewStatus": "pending_review", "collectionMethod": "documented_api",
            "termsReviewed": False, "robotsReviewed": False, "rateLimitPolicy": "fixture"},
        "adapter": {"adapterId": "fixture.adapter", "version": "1.0.0", "capabilities": ["pagination"]},
        "status": "discovered"
    }


class InnerAdapter:
    adapter_id = "fixture.adapter"
    adapter_version = "1.0.0"
    source_id = "SRC-GUARD-001"
    publisher_id = "PUB-GUARD"

    def __init__(self):
        self.fetches = 0

    async def preflight(self, request):
        return None

    async def fetch_page(self, request, checkpoint):
        self.fetches += 1
        return PageResult(FetchStatus.SUCCEEDED, b"fixture", "text/plain")


class GovernedAdapterTests(unittest.IsolatedAsyncioTestCase):
    async def asyncSetUp(self):
        self.temp = tempfile.TemporaryDirectory()
        self.registry = SourceRegistry(SQLiteDatabase(Path(self.temp.name) / "registry.db"), SCHEMA)
        await self.registry.register_candidate(manifest(), actor="test")
        await self.registry.transition("SRC-GUARD-001", "access_review", actor="test", reason="review")
        self.inner = InnerAdapter()
        self.adapter = RegistryGuardedAdapter(self.inner, self.registry)

    async def asyncTearDown(self):
        self.temp.cleanup()

    def request(self, claims=None):
        return AcquisitionRequest("RUN-1", "TASK-1", "SRC-GUARD-001", "PUB-GUARD",
                                  {"claimTypes": claims or ["squad_list_membership"]}, "idem-1")

    async def approve(self):
        await self.registry.transition(
            "SRC-GUARD-001", "approved_for_collection", actor="reviewer", reason="review complete",
            access_policy_update={"reviewStatus": "approved", "termsReviewed": True,
                "robotsReviewed": True, "reviewedAt": "2026-12-25T00:00:00Z",
                "reviewedBy": "reviewer", "policyReference": "https://example.invalid/policy"}
        )

    async def test_unapproved_source_is_blocked_before_fetch(self):
        with self.assertRaisesRegex(PermissionError, "source_not_approved_for_collection"):
            await self.adapter.preflight(self.request())
        self.assertEqual(self.inner.fetches, 0)

    async def test_approved_source_allows_only_registered_claim_types(self):
        await self.approve()
        await self.adapter.preflight(self.request())
        with self.assertRaisesRegex(PermissionError, "requested_claim_type_not_supported"):
            await self.adapter.preflight(self.request(["legal_registration"]))

    async def test_registered_adapter_version_must_match(self):
        await self.approve()
        self.inner.adapter_version = "2.0.0"
        self.adapter.adapter_version = "2.0.0"
        with self.assertRaisesRegex(PermissionError, "adapter_version_not_registered"):
            await self.adapter.preflight(self.request())


if __name__ == "__main__":
    unittest.main()
