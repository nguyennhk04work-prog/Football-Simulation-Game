"""End-to-end lifecycle stage integration with synthetic discovery/acquisition adapters."""
import tempfile
import unittest
from pathlib import Path

from tools.ufdis.discovery import (
    DiscoveryQueryPlanner, DiscoveryScope, SearchHit, SourceCandidateIntake,
    SourceDiscoveryEngine,
)
from tools.ufdis.lifecycle import RunLifecycleManager, SQLiteRunLifecycleStore
from tools.ufdis.models import AcquisitionRequest, FetchStatus, PageResult
from tools.ufdis.provenance import SQLiteRunProvenance
from tools.ufdis.runner import AcquisitionRunner
from tools.ufdis.snapshot_store import ImmutableSnapshotStore
from tools.ufdis.sqlite_store import SQLiteDatabase, SQLiteRunLedger


class Config:
    def __init__(self): self.bindings = {}
    def bind_run(self, run_id, snapshot_id=None):
        selected = snapshot_id or "config-stage-test"
        if run_id in self.bindings and self.bindings[run_id] != selected:
            raise ValueError("configuration_binding_conflict")
        self.bindings[run_id] = selected
        return {"runId": run_id, "snapshotId": selected}
    def run_binding(self, run_id):
        value = self.bindings.get(run_id)
        return None if value is None else {"run_id": run_id, "snapshot_id": value}


class Provider:
    provider_id = "stage.search"
    async def search(self, query, *, limit=10):
        return [SearchHit("Synthetic official source",
                          "https://league.example/squad",
                          "synthetic source lead", "League")][:limit]


class Adapter:
    adapter_id = "stage.adapter"
    adapter_version = "1.0"
    source_id = "stage-source"
    publisher_id = "stage-publisher"
    async def preflight(self, request): return None
    async def fetch_page(self, request, checkpoint):
        return PageResult(FetchStatus.SUCCEEDED, b"synthetic acquisition payload",
                          "text/plain", "fixture://stage/page")


class LifecycleStageIntegrationTests(unittest.IsolatedAsyncioTestCase):
    async def test_discovery_acquisition_finalize_share_one_bound_run(self):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            config = Config()
            provenance = SQLiteRunProvenance(root / "provenance.sqlite",
                                               configuration_store=config)
            ledger = SQLiteRunLedger(SQLiteDatabase(root / "runs.sqlite"))
            manager = RunLifecycleManager(
                SQLiteRunLifecycleStore(root / "lifecycle.sqlite"), ledger, provenance)
            run_id = "RUN-STAGE-E2E-001"
            await manager.create_run(run_id, {"runId": run_id, "purpose": "stage integration"},
                                     actor="test", reason="create integration run")
            bound_run = await ledger.get_run(run_id)
            self.assertEqual(bound_run["status"], "configuration_bound")
            self.assertIsNone(bound_run["finished_at"])

            query = DiscoveryQueryPlanner().plan(DiscoveryScope(
                countries=("ENG",), competitions=("Example League",),
                seasons=("SS26",), entity_types=("player",),
                claim_types=("squad_list_membership",)))[0]
            intake = SourceCandidateIntake(str(root / "intake.sqlite"))
            discovery = SourceDiscoveryEngine([Provider()], intake,
                                               provenance_store=provenance,
                                               run_ledger=ledger)
            summary = await manager.execute_discovery(run_id, discovery, [query])
            self.assertEqual(summary["observations"], 1)
            self.assertEqual((await manager.store.get(run_id))["state"],
                             "discovery_completed")

            runner = AcquisitionRunner(
                ImmutableSnapshotStore(root / "snapshots"),
                run_ledger=ledger, provenance_store=provenance,
                max_retries=0)
            request = AcquisitionRequest(
                run_id, "TASK-STAGE-001", "stage-source", "stage-publisher",
                {"claimTypes": ["squad_list_membership"]}, "stage-idempotency-key")
            results = await manager.execute_acquisition(
                run_id, runner, [(Adapter(), request)])
            self.assertEqual(results[0].status, FetchStatus.SUCCEEDED)
            self.assertEqual((await manager.store.get(run_id))["state"],
                             "acquisition_completed")

            final = await manager.finalize_run(
                run_id, actor="test", reason="all stages completed")
            self.assertEqual(final["state"], "finalized")
            run = await ledger.get_run(run_id)
            self.assertEqual(run["status"], "completed")
            self.assertEqual(run["manifest"]["configurationSnapshotId"],
                             "config-stage-test")
            self.assertEqual(run["manifest"]["lifecycleState"], "finalized")
            index = await provenance.get_run_provenance(run_id)
            self.assertEqual(len(index["candidateIds"]), 1)
            self.assertEqual(len(index["sourceSnapshots"]), 1)

    async def test_discovery_exception_is_not_marked_successful(self):
        class BrokenDiscovery:
            async def discover(self, queries, *, run_id=None):
                raise RuntimeError("synthetic discovery failure")

        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            config = Config()
            provenance = SQLiteRunProvenance(root / "provenance.sqlite",
                                               configuration_store=config)
            ledger = SQLiteRunLedger(SQLiteDatabase(root / "runs.sqlite"))
            manager = RunLifecycleManager(
                SQLiteRunLifecycleStore(root / "lifecycle.sqlite"), ledger, provenance)
            run_id = "RUN-STAGE-FAIL-001"
            await manager.create_run(run_id, {"runId": run_id}, actor="test",
                                     reason="create failure test")
            with self.assertRaisesRegex(RuntimeError, "synthetic discovery failure"):
                await manager.execute_discovery(run_id, BrokenDiscovery(), [])
            state = await manager.store.get(run_id)
            run = await ledger.get_run(run_id)
            self.assertEqual(state["state"], "discovery_failed")
            self.assertEqual(run["status"], "discovery_failed")
            self.assertIsNone(run["finished_at"])
            finalized = await manager.finalize_run(
                run_id, actor="test", reason="close failed run")
            self.assertEqual(finalized["state"], "finalized")
            final_run = await ledger.get_run(run_id)
            self.assertEqual(final_run["status"], "failed")


if __name__ == "__main__":
    unittest.main()
