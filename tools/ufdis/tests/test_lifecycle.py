"""Synthetic tests for durable UFDIS run lifecycle coordination."""
import tempfile
import unittest
from pathlib import Path

from tools.ufdis.lifecycle import RunLifecycleManager, SQLiteRunLifecycleStore
from tools.ufdis.sqlite_store import SQLiteDatabase, SQLiteRunLedger


class Config:
    def __init__(self): self.bound = {}
    def bind_run(self, run_id):
        self.bound[run_id] = "cfg-sha256-test"
        return {"runId": run_id, "snapshotId": "cfg-sha256-test"}


class Provenance:
    def __init__(self): self.configuration_store = Config()
    def bind_run(self, run_id): return self.configuration_store.bind_run(run_id)


class LifecycleTests(unittest.IsolatedAsyncioTestCase):
    async def test_full_lifecycle_and_restart_recovery(self):
        with tempfile.TemporaryDirectory() as directory:
            ledger = SQLiteRunLedger(SQLiteDatabase(Path(directory) / "runs.sqlite"))
            store = SQLiteRunLifecycleStore(Path(directory) / "lifecycle.sqlite")
            manager = RunLifecycleManager(store, ledger, Provenance())
            run_id = "RUN-LIFECYCLE-001"
            state = await manager.create_run(run_id, {"runId": run_id}, actor="operator",
                                             reason="approved run")
            self.assertEqual(state["state"], "configuration_bound")
            await manager.transition(run_id, "discovery_running",
                expected_state="configuration_bound", actor="runner", reason="begin discovery")
            # Simulate process death while discovery is running.
            restarted = RunLifecycleManager(
                SQLiteRunLifecycleStore(Path(directory) / "lifecycle.sqlite"), ledger, Provenance())
            recovered = await restarted.recover_interrupted_runs(
                actor="recovery-worker", reason="process restart detected")
            self.assertEqual(recovered[0]["state"], "interrupted")
            self.assertEqual(recovered[0]["resume_state"], "discovery_running")
            await restarted.transition(run_id, "discovery_running",
                expected_state="interrupted", actor="operator", reason="resume discovery")
            await restarted.transition(run_id, "discovery_completed",
                expected_state="discovery_running", actor="runner", reason="discovery complete")
            await restarted.transition(run_id, "acquisition_running",
                expected_state="discovery_completed", actor="runner", reason="begin acquisition")
            await restarted.transition(run_id, "acquisition_completed",
                expected_state="acquisition_running", actor="runner", reason="acquisition complete")
            final = await restarted.transition(run_id, "finalized",
                expected_state="acquisition_completed", actor="runner", reason="run finalized")
            self.assertEqual(final["state"], "finalized")
            run = await ledger.get_run(run_id)
            self.assertEqual(run["status"], "completed")
            self.assertEqual(run["manifest"]["configurationSnapshotId"], "cfg-sha256-test")

    async def test_compare_and_swap_rejects_stale_transition(self):
        with tempfile.TemporaryDirectory() as directory:
            store = SQLiteRunLifecycleStore(Path(directory) / "lifecycle.sqlite")
            await store.create("RUN-CAS-001")
            await store.transition("RUN-CAS-001", "configuration_bound",
                expected_state="planned", actor="test", reason="bind")
            with self.assertRaisesRegex(ValueError, "state_conflict"):
                await store.transition("RUN-CAS-001", "discovery_running",
                    expected_state="planned", actor="test", reason="stale")

    async def test_forbidden_transition_is_rejected(self):
        with tempfile.TemporaryDirectory() as directory:
            store = SQLiteRunLifecycleStore(Path(directory) / "lifecycle.sqlite")
            await store.create("RUN-INVALID-001")
            with self.assertRaisesRegex(ValueError, "not_allowed"):
                await store.transition("RUN-INVALID-001", "acquisition_running",
                    expected_state="planned", actor="test", reason="skip stages")


if ( __name__ == "__main__" ):
    unittest.main()
