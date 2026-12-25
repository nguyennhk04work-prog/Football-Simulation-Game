"""Real independent-process tests for SQLite task lease fencing."""
from __future__ import annotations

import asyncio
import multiprocessing
import tempfile
import unittest
from pathlib import Path

from tools.ufdis.sqlite_store import SQLiteDatabase, SQLiteRunLedger


def _claim_worker(db_path: str, owner: str, start_event, result_queue) -> None:
    start_event.wait(10)
    async def claim():
        ledger = SQLiteRunLedger(SQLiteDatabase(db_path))
        return await ledger.claim_task_lease(
            "RUN-PROCESS", "TASK-1", "SRC-1", owner, 30)
    try:
        result_queue.put((owner, asyncio.run(claim()), None))
    except Exception as exc:
        result_queue.put((owner, None, repr(exc)))


def _release_worker(db_path: str, owner: str, generation: int, result_queue) -> None:
    async def release():
        ledger = SQLiteRunLedger(SQLiteDatabase(db_path))
        return await ledger.release_task_lease(
            "RUN-RESTART", "TASK-1", owner, generation)
    try:
        result_queue.put(asyncio.run(release()))
    except Exception as exc:
        result_queue.put(repr(exc))


def _reclaim_worker(db_path: str, owner: str, result_queue) -> None:
    async def claim():
        ledger = SQLiteRunLedger(SQLiteDatabase(db_path))
        return await ledger.claim_task_lease(
            "RUN-RESTART", "TASK-1", "SRC-1", owner, 30)
    try:
        result_queue.put(asyncio.run(claim()))
    except Exception as exc:
        result_queue.put(repr(exc))


class SQLiteIndependentProcessLeaseTests(unittest.TestCase):
    def test_two_os_processes_cannot_claim_same_task(self):
        with tempfile.TemporaryDirectory() as directory:
            path = Path(directory) / "shared.sqlite"
            asyncio.run(SQLiteRunLedger(SQLiteDatabase(path)).create_run(
                {"runId": "RUN-PROCESS", "status": "running"}))
            ctx = multiprocessing.get_context("spawn")
            start_event, results = ctx.Event(), ctx.Queue()
            workers = [
                ctx.Process(target=_claim_worker, args=(str(path), owner, start_event, results))
                for owner in ("process-A", "process-B")
            ]
            for worker in workers:
                worker.start()
            start_event.set()
            outcomes = [results.get(timeout=20) for _ in workers]
            for worker in workers:
                worker.join(timeout=20)
                self.assertEqual(worker.exitcode, 0)
            self.assertEqual(sum(value is not None for _, value, error in outcomes if error is None), 1)
            self.assertTrue(all(error is None for _, _, error in outcomes))

    def test_generation_remains_monotonic_across_process_restart(self):
        with tempfile.TemporaryDirectory() as directory:
            path = Path(directory) / "shared.sqlite"
            asyncio.run(SQLiteRunLedger(SQLiteDatabase(path)).create_run(
                {"runId": "RUN-RESTART", "status": "running"}))
            first = asyncio.run(SQLiteRunLedger(SQLiteDatabase(path)).claim_task_lease(
                "RUN-RESTART", "TASK-1", "SRC-1", "process-before-restart", 30))
            self.assertIsNotNone(first)

            ctx = multiprocessing.get_context("spawn")
            release_results = ctx.Queue()
            release = ctx.Process(target=_release_worker, args=(
                str(path), "process-before-restart", first["generation"], release_results))
            release.start()
            released = release_results.get(timeout=20)
            release.join(timeout=20)
            self.assertEqual(release.exitcode, 0)
            self.assertTrue(released)

            claim_results = ctx.Queue()
            reclaim = ctx.Process(target=_reclaim_worker, args=(
                str(path), "process-after-restart", claim_results))
            reclaim.start()
            second = claim_results.get(timeout=20)
            reclaim.join(timeout=20)
            self.assertEqual(reclaim.exitcode, 0)
            self.assertIsInstance(second, dict)
            self.assertGreater(second["generation"], first["generation"])

            stale_heartbeat = asyncio.run(SQLiteRunLedger(SQLiteDatabase(path)).heartbeat_task_lease(
                "RUN-RESTART", "TASK-1", "process-before-restart",
                first["generation"], 30))
            self.assertFalse(stale_heartbeat)


if __name__ == "__main__":
    unittest.main()
