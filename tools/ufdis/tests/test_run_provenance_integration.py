"""Cross-engine run provenance integration tests; all providers are synthetic."""
import tempfile
import unittest
from pathlib import Path

from tools.ufdis.discovery import (
    DiscoveryQueryPlanner, DiscoveryScope, SearchHit, SourceCandidateIntake,
    SourceDiscoveryEngine,
)
from tools.ufdis.models import AcquisitionRequest, FetchStatus, PageResult
from tools.ufdis.provenance import SQLiteRunProvenance
from tools.ufdis.runner import AcquisitionRunner
from tools.ufdis.snapshot_store import ImmutableSnapshotStore
from tools.ufdis.sqlite_store import SQLiteDatabase, SQLiteRunLedger


class ConfigBinding:
    def __init__(self):
        self.bindings = {}
    def bind_run(self, run_id, snapshot_id=None):
        selected = snapshot_id or "config-snapshot-test"
        existing = self.bindings.get(run_id)
        if existing and existing != selected:
            raise ValueError("run_configuration_already_bound")
        self.bindings[run_id] = selected
        return {"runId": run_id, "snapshotId": selected}
    def run_binding(self, run_id):
        value = self.bindings.get(run_id)
        return None if value is None else {"run_id": run_id, "snapshot_id": value}


class SyntheticAdapter:
    adapter_id = "fixture.adapter"
    def __init__(self):
        self.calls = 0
    adapter_version = "1.0"
    source_id = "source-fixture"
    publisher_id = "publisher-fixture"
    async def preflight(self, request):
        return None
    async def fetch_page(self, request, checkpoint):
        self.calls += 1
        if self.calls == 1:
            return PageResult(FetchStatus.RETRYABLE_FAILURE, error_code="synthetic_503",
                              retry_after_seconds=0)
        return PageResult(FetchStatus.SUCCEEDED, b"verified synthetic bytes",
                          "text/plain", "fixture://page/1")


class SyntheticProvider:
    provider_id = "fixture.search"
    async def search(self, query, *, limit=10):
        return [SearchHit("Synthetic league source",
                          "https://league.example/official-squad",
                          "synthetic evidence lead", "League")][:limit]


class RunProvenanceIntegrationTests(unittest.IsolatedAsyncioTestCase):
    async def test_discovery_and_acquisition_are_queryable_under_one_run_after_restart(self):
        with tempfile.TemporaryDirectory() as directory:
            db = str(Path(directory) / "provenance.sqlite")
            config = ConfigBinding()
            provenance = SQLiteRunProvenance(db, configuration_store=config)
            run_ledger = SQLiteRunLedger(SQLiteDatabase(Path(directory) / "runs.sqlite"))
            run_id = "RUN-E2E-001"
            await run_ledger.create_run({"runId": run_id, "status": "running"})

            query = DiscoveryQueryPlanner().plan(DiscoveryScope(
                countries=("ENG",), competitions=("Example League",),
                seasons=("SS26",), entity_types=("player",),
                claim_types=("squad_list_membership",)))[0]
            intake = SourceCandidateIntake(str(Path(directory) / "discovery.sqlite"))
            engine = SourceDiscoveryEngine(
                [SyntheticProvider()], intake, provenance_store=provenance,
                run_ledger=run_ledger)
            counts = await engine.discover([query], run_id=run_id)
            self.assertEqual(counts["observations"], 1)

            runner = AcquisitionRunner(
                ImmutableSnapshotStore(Path(directory) / "snapshots"),
                provenance_store=provenance, run_ledger=run_ledger,
                max_retries=1, backoff_base_seconds=0)
            request = AcquisitionRequest(
                run_id, "TASK-E2E-001", "source-fixture", "publisher-fixture",
                {"claimTypes": ["squad_list_membership"]}, "idem-e2e-001")
            result = await runner.run(SyntheticAdapter(), request)
            self.assertEqual(result.status, FetchStatus.SUCCEEDED)
            self.assertEqual(len(result.snapshots), 1)

            # Reconstruct all storage facades to prove the persisted index survives restart.
            restarted = SQLiteRunProvenance(db, configuration_store=config)
            record = await restarted.get_run_provenance(
                run_id, run_ledger=run_ledger, discovery_intake=intake)
            self.assertEqual(record["configurationBinding"]["snapshot_id"],
                             "config-snapshot-test")
            self.assertEqual(len(record["providerAttempts"]), 3)
            self.assertEqual(record["providerAttempts"][0]["provider_id"],
                             "fixture.search")
            self.assertEqual(record["providerAttempts"][1]["provider_id"],
                             "fixture.adapter")
            self.assertEqual(record["providerAttempts"][1]["outcome"],
                             "retryable_failure")
            self.assertEqual(record["providerAttempts"][2]["outcome"],
                             "succeeded")
            self.assertEqual(len(record["candidateIds"]), 1)
            self.assertEqual(len(record["candidates"]), 1)
            self.assertEqual(len(record["sourceSnapshots"]), 1)
            self.assertTrue(record["sourceSnapshots"][0]["snapshot_id"].startswith("sha256:"))
            self.assertEqual(record["acquisitionRun"]["manifest"]["configurationSnapshotId"],
                             "config-snapshot-test")
            self.assertTrue(record["acquisitionRun"]["manifest"]["provenanceEnabled"])


if __name__ == "__main__":
    unittest.main()
