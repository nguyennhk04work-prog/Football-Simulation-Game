"""Failure-injection tests for checkpoint durability and content-addressed resume."""
from __future__ import annotations

import tempfile
import unittest
from pathlib import Path

from tools.ufdis.models import AcquisitionRequest, FetchStatus, PageResult
from tools.ufdis.runner import AcquisitionRunner
from tools.ufdis.snapshot_store import ImmutableSnapshotStore
from tools.ufdis.sqlite_store import SQLiteCheckpointStore, SQLiteDatabase, SQLiteRunLedger


class FlakyCheckpointStore:
    def __init__(self, delegate):
        self.delegate = delegate
        self.fail_once = True

    async def get(self, key):
        return await self.delegate.get(key)

    async def set(self, key, value):
        if self.fail_once:
            self.fail_once = False
            raise OSError("simulated_crash_before_checkpoint_commit")
        await self.delegate.set(key, value)


class TwoPageAdapter:
    adapter_id = "failure-matrix.adapter"
    adapter_version = "1.0"
    source_id = "SRC-FAILURE-MATRIX"
    publisher_id = "PUB-FAILURE-MATRIX"

    def __init__(self):
        self.calls = []

    async def preflight(self, request):
        return None

    async def fetch_page(self, request, checkpoint):
        self.calls.append(checkpoint)
        if checkpoint is None:
            return PageResult(FetchStatus.SUCCEEDED, b"page-one", "text/plain",
                              "fixture://page/one", next_checkpoint="page-2")
        return PageResult(FetchStatus.SUCCEEDED, b"page-two", "text/plain",
                          "fixture://page/two")


class PermanentFailureAdapter(TwoPageAdapter):
    async def fetch_page(self, request, checkpoint):
        self.calls.append(checkpoint)
        return PageResult(FetchStatus.PERMANENT_FAILURE,
                          error_code="fixture_permanent_failure")


class AcquisitionFailureMatrixTests(unittest.IsolatedAsyncioTestCase):
    async def test_snapshot_before_checkpoint_crash_resumes_without_duplicate_object(self):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            db = SQLiteDatabase(root / "runs.sqlite")
            ledger = SQLiteRunLedger(db)
            await ledger.create_run({"runId": "RUN-CRASH-RESUME", "status": "running"})
            checkpoints = FlakyCheckpointStore(SQLiteCheckpointStore(db))
            snapshots = ImmutableSnapshotStore(root / "snapshots")
            adapter = TwoPageAdapter()
            request = AcquisitionRequest(
                "RUN-CRASH-RESUME", "TASK-CRASH-RESUME",
                adapter.source_id, adapter.publisher_id, {}, "idem-crash-resume")

            first_runner = AcquisitionRunner(
                snapshots, checkpoints, max_retries=0, run_ledger=ledger)
            with self.assertRaisesRegex(OSError, "simulated_crash"):
                await first_runner.run(adapter, request)

            # Reconstruct runner facade as after a process restart, retaining only
            # the durable checkpoint database and content-addressed snapshot store.
            second_runner = AcquisitionRunner(
                snapshots, checkpoints, max_retries=0, run_ledger=ledger)
            result = await second_runner.run(adapter, request)

            self.assertEqual(result.status, FetchStatus.SUCCEEDED)
            self.assertEqual(adapter.calls, [None, None, "page-2"])
            self.assertEqual(len(result.snapshots), 2)
            self.assertEqual(result.snapshots[0].snapshot_id,
                             result.snapshots[1].snapshot_id
                             if len(result.snapshots) == 1 else
                             "sha256:" + __import__("hashlib").sha256(b"page-one").hexdigest())
            objects = [path for path in (root / "snapshots").rglob("*") if path.is_file()]
            self.assertEqual(len(objects), 2)
            attempts = await ledger.list_attempts("RUN-CRASH-RESUME", "TASK-CRASH-RESUME")
            self.assertEqual(len(attempts), 2)
            self.assertEqual((await checkpoints.get(
                f"{adapter.source_id}:TASK-CRASH-RESUME")), None)

    async def test_permanent_failure_is_terminal_and_has_no_snapshot(self):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            db = SQLiteDatabase(root / "runs.sqlite")
            ledger = SQLiteRunLedger(db)
            await ledger.create_run({"runId": "RUN-PERMANENT", "status": "running"})
            adapter = PermanentFailureAdapter()
            runner = AcquisitionRunner(
                ImmutableSnapshotStore(root / "snapshots"),
                max_retries=0, run_ledger=ledger)
            request = AcquisitionRequest(
                "RUN-PERMANENT", "TASK-PERMANENT",
                adapter.source_id, adapter.publisher_id, {}, "idem-permanent")
            result = await runner.run(adapter, request)
            self.assertEqual(result.status, FetchStatus.PERMANENT_FAILURE)
            self.assertEqual(result.error_code, "fixture_permanent_failure")
            self.assertEqual(result.snapshots, ())
            self.assertEqual(await ledger.get_task_status(
                "RUN-PERMANENT", "TASK-PERMANENT"), "permanent_failure")
            self.assertEqual(len(await ledger.list_attempts(
                "RUN-PERMANENT", "TASK-PERMANENT")), 1)


if __name__ == "__main__":
    unittest.main()
