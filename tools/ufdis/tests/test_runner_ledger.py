"""Integration tests for acquisition runner and persistent run ledger."""
from __future__ import annotations

import tempfile
import unittest
from pathlib import Path

from tools.ufdis.models import AcquisitionRequest, FetchStatus, PageResult
from tools.ufdis.runner import AcquisitionRunner
from tools.ufdis.snapshot_store import ImmutableSnapshotStore
from tools.ufdis.sqlite_store import SQLiteDatabase, SQLiteRunLedger


class Adapter:
    adapter_id = "fixture.adapter"
    adapter_version = "1.0.0"
    source_id = "SRC-LEDGER"
    publisher_id = "PUB-LEDGER"

    def __init__(self):
        self.calls = 0

    async def preflight(self, request):
        return None

    async def fetch_page(self, request, checkpoint):
        self.calls += 1
        if self.calls == 1:
            return PageResult(FetchStatus.RETRYABLE_FAILURE, retry_after_seconds=0, error_code="429")
        return PageResult(FetchStatus.SUCCEEDED, b"last-page", "text/plain", "page=2")


class RunnerLedgerTests(unittest.IsolatedAsyncioTestCase):
    async def test_runner_records_each_attempt_and_terminal_task_state(self):
        with tempfile.TemporaryDirectory() as directory:
            database = SQLiteDatabase(Path(directory) / "ufdis.sqlite3")
            ledger = SQLiteRunLedger(database)
            await ledger.create_run({"runId": "RUN-LEDGER-1", "status": "running"})
            runner = AcquisitionRunner(
                ImmutableSnapshotStore(Path(directory) / "snapshots"),
                max_retries=1, backoff_base_seconds=0, run_ledger=ledger,
            )
            request = AcquisitionRequest(
                "RUN-LEDGER-1", "TASK-LEDGER-1", "SRC-LEDGER", "PUB-LEDGER",
                {"claimTypes": ["squad_list_membership"]}, "idem-ledger-1",
            )
            result = await runner.run(Adapter(), request)
            attempts = await ledger.list_attempts("RUN-LEDGER-1", "TASK-LEDGER-1")
            with database.connect() as db:
                task = db.execute("SELECT status, attempt_count, result_json FROM ufdis_tasks WHERE run_id = ? AND task_id = ?",
                                  ("RUN-LEDGER-1", "TASK-LEDGER-1")).fetchone()
            self.assertEqual(result.status, FetchStatus.SUCCEEDED)
            self.assertEqual([row["status"] for row in attempts], ["retryable_failure", "succeeded"])
            self.assertEqual(task["status"], "succeeded")
            self.assertEqual(task["attempt_count"], 2)
            self.assertIn("snapshotIds", task["result_json"])


    async def test_finish_run_retry_preserves_first_completion_timestamp(self):
        with tempfile.TemporaryDirectory() as directory:
            database = SQLiteDatabase(Path(directory) / "ufdis.sqlite3")
            ledger = SQLiteRunLedger(database)
            await ledger.create_run({"runId": "RUN-FINAL-1", "status": "running"})

            await ledger.finish_run(
                "RUN-FINAL-1", "completed",
                manifest_updates={"lifecycleState": "finalized", "runOutcome": "completed"},
            )
            first = await ledger.get_run("RUN-FINAL-1")
            await ledger.finish_run(
                "RUN-FINAL-1", "completed",
                manifest_updates={"lifecycleState": "finalized", "runOutcome": "completed"},
            )
            second = await ledger.get_run("RUN-FINAL-1")

            self.assertEqual(second["finished_at"], first["finished_at"])
            self.assertEqual(second["manifest"]["finishedAt"], first["finished_at"])
            self.assertEqual(second["manifest"], first["manifest"])

    async def test_finish_run_repairs_only_missing_projection_fields(self):
        with tempfile.TemporaryDirectory() as directory:
            database = SQLiteDatabase(Path(directory) / "ufdis.sqlite3")
            ledger = SQLiteRunLedger(database)
            await ledger.create_run({"runId": "RUN-FINAL-2", "status": "running"})
            await ledger.finish_run(
                "RUN-FINAL-2", "completed",
                manifest_updates={"lifecycleState": "finalized", "runOutcome": "completed"},
            )
            first = await ledger.get_run("RUN-FINAL-2")
            with database.connect() as db:
                db.execute(
                    "UPDATE ufdis_runs SET manifest_json = ? WHERE run_id = ?",
                    ('{"status":"completed"}', "RUN-FINAL-2"),
                )

            await ledger.finish_run(
                "RUN-FINAL-2", "completed",
                manifest_updates={"lifecycleState": "finalized", "runOutcome": "completed"},
            )
            repaired = await ledger.get_run("RUN-FINAL-2")
            self.assertEqual(repaired["finished_at"], first["finished_at"])
            self.assertEqual(repaired["manifest"]["finishedAt"], first["finished_at"])
            self.assertEqual(repaired["manifest"]["lifecycleState"], "finalized")
            self.assertEqual(repaired["manifest"]["runOutcome"], "completed")

    async def test_finish_run_rejects_conflicting_finalized_projection(self):
        with tempfile.TemporaryDirectory() as directory:
            database = SQLiteDatabase(Path(directory) / "ufdis.sqlite3")
            ledger = SQLiteRunLedger(database)
            await ledger.create_run({"runId": "RUN-FINAL-3", "status": "running"})
            await ledger.finish_run("RUN-FINAL-3", "completed")
            with database.connect() as db:
                db.execute(
                    "UPDATE ufdis_runs SET manifest_json = ? WHERE run_id = ?",
                    ('{"status":"failed","finishedAt":"wrong"}', "RUN-FINAL-3"),
                )

            with self.assertRaisesRegex(ValueError, "run_finalization_projection_conflict"):
                await ledger.finish_run("RUN-FINAL-3", "completed")

if __name__ == "__main__":
    unittest.main()
