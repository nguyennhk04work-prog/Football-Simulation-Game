"""Heartbeat supervision and atomic checkpoint fencing tests."""
from __future__ import annotations

import asyncio
import tempfile
import unittest
from pathlib import Path

from tools.ufdis.models import AcquisitionRequest, FetchStatus, PageResult
from tools.ufdis.runner import AcquisitionRunner
from tools.ufdis.snapshot_store import ImmutableSnapshotStore
from tools.ufdis.sqlite_store import SQLiteCheckpointStore, SQLiteDatabase, SQLiteRunLedger


class SlowAdapter:
    adapter_id = "fixture.slow"
    adapter_version = "1.0"
    source_id = "SRC-SLOW"
    publisher_id = "PUB-SLOW"

    def __init__(self):
        self.cancelled = False

    async def preflight(self, request):
        return None

    async def fetch_page(self, request, checkpoint):
        try:
            await asyncio.sleep(0.16)
        except asyncio.CancelledError:
            self.cancelled = True
            raise
        return PageResult(FetchStatus.SUCCEEDED, b"slow-page", "text/plain", "fixture://slow")


class LostHeartbeatLedger(SQLiteRunLedger):
    def __init__(self, database):
        super().__init__(database)
        self.heartbeat_calls = 0

    async def heartbeat_task_lease(self, *args, **kwargs):
        self.heartbeat_calls += 1
        if self.heartbeat_calls >= 2:
            return False
        return await super().heartbeat_task_lease(*args, **kwargs)


class LeaseHeartbeatSupervisionTests(unittest.IsolatedAsyncioTestCase):
    async def test_background_heartbeat_keeps_lease_alive_during_slow_fetch(self):
        with tempfile.TemporaryDirectory() as directory:
            db = SQLiteDatabase(Path(directory) / "lease.sqlite")
            ledger = SQLiteRunLedger(db)
            await ledger.create_run({"runId": "RUN-SLOW", "status": "running"})
            adapter = SlowAdapter()
            runner = AcquisitionRunner(
                ImmutableSnapshotStore(Path(directory) / "snapshots"),
                SQLiteCheckpointStore(db), max_retries=0, run_ledger=ledger,
                task_lease_seconds=0.06)
            request = AcquisitionRequest(
                "RUN-SLOW", "TASK-SLOW", adapter.source_id, adapter.publisher_id, {}, "idem-slow")
            result = await runner.run(adapter, request)
            self.assertEqual(result.status, FetchStatus.SUCCEEDED)
            self.assertGreaterEqual(
                (await ledger.list_attempts("RUN-SLOW", "TASK-SLOW")).__len__(), 1)

    async def test_lost_heartbeat_cancels_fetch_and_does_not_publish_snapshot(self):
        with tempfile.TemporaryDirectory() as directory:
            db = SQLiteDatabase(Path(directory) / "lease.sqlite")
            ledger = LostHeartbeatLedger(db)
            await ledger.create_run({"runId": "RUN-LOST", "status": "running"})
            adapter = SlowAdapter()
            runner = AcquisitionRunner(
                ImmutableSnapshotStore(Path(directory) / "snapshots"),
                SQLiteCheckpointStore(db), max_retries=0, run_ledger=ledger,
                task_lease_seconds=0.06)
            request = AcquisitionRequest(
                "RUN-LOST", "TASK-LOST", adapter.source_id, adapter.publisher_id, {}, "idem-lost")
            with self.assertRaisesRegex(RuntimeError, "task_lease_lost"):
                await runner.run(adapter, request)
            self.assertTrue(adapter.cancelled)
            files = [p for p in (Path(directory) / "snapshots").rglob("*") if p.is_file()]
            self.assertEqual(files, [])

    async def test_checkpoint_commit_is_atomically_fenced_by_generation(self):
        with tempfile.TemporaryDirectory() as directory:
            db = SQLiteDatabase(Path(directory) / "lease.sqlite")
            ledger = SQLiteRunLedger(db)
            checkpoints = SQLiteCheckpointStore(db)
            await ledger.create_run({"runId": "RUN-FENCE", "status": "running"})
            first = await ledger.claim_task_lease("RUN-FENCE", "TASK-FENCE", "SRC-FENCE", "old", 0.02)
            await asyncio.sleep(0.04)
            second = await ledger.claim_task_lease("RUN-FENCE", "TASK-FENCE", "SRC-FENCE", "new", 30)
            self.assertFalse(await checkpoints.set_if_lease_owned(
                "SRC-FENCE:TASK-FENCE", "stale-page", run_id="RUN-FENCE",
                task_id="TASK-FENCE", owner_id="old", generation=first["generation"]))
            self.assertTrue(await checkpoints.set_if_lease_owned(
                "SRC-FENCE:TASK-FENCE", "current-page", run_id="RUN-FENCE",
                task_id="TASK-FENCE", owner_id="new", generation=second["generation"]))
            self.assertEqual(await checkpoints.get("SRC-FENCE:TASK-FENCE"), "current-page")


if __name__ == "__main__":
    unittest.main()
