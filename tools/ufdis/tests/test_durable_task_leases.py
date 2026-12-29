"""Concurrency and expiry tests for durable SQLite task leases."""
from __future__ import annotations

import asyncio
import tempfile
import unittest
from pathlib import Path

from tools.ufdis.sqlite_store import SQLiteDatabase, SQLiteRunLedger


class DurableTaskLeaseTests(unittest.IsolatedAsyncioTestCase):
    async def test_atomic_claim_allows_only_one_concurrent_owner(self):
        with tempfile.TemporaryDirectory() as directory:
            path = Path(directory) / "leases.sqlite"
            db1, db2 = SQLiteDatabase(path), SQLiteDatabase(path)
            ledger1, ledger2 = SQLiteRunLedger(db1), SQLiteRunLedger(db2)
            await ledger1.create_run({"runId": "RUN-LEASE", "status": "running"})
            claims = await asyncio.gather(
                ledger1.claim_task_lease("RUN-LEASE", "TASK-1", "SRC-1", "worker-A", 30),
                ledger2.claim_task_lease("RUN-LEASE", "TASK-1", "SRC-1", "worker-B", 30),
            )
            self.assertEqual(sum(claim is not None for claim in claims), 1)
            winner = "worker-A" if claims[0] else "worker-B"
            loser = "worker-B" if winner == "worker-A" else "worker-A"
            lease = claims[0] or claims[1]
            self.assertTrue(await (ledger1 if winner == "worker-A" else ledger2).heartbeat_task_lease(
                "RUN-LEASE", "TASK-1", winner, lease["generation"], 30))
            self.assertFalse(await (ledger1 if loser == "worker-A" else ledger2).heartbeat_task_lease(
                "RUN-LEASE", "TASK-1", loser, lease["generation"], 30))

    async def test_expired_lease_can_be_reclaimed_and_fences_stale_owner(self):
        with tempfile.TemporaryDirectory() as directory:
            db = SQLiteDatabase(Path(directory) / "leases.sqlite")
            ledger = SQLiteRunLedger(db)
            await ledger.create_run({"runId": "RUN-EXPIRY", "status": "running"})
            first = await ledger.claim_task_lease("RUN-EXPIRY", "TASK-1", "SRC-1", "worker-old", 0.02)
            self.assertIsNotNone(first)
            await asyncio.sleep(0.04)
            second = await ledger.claim_task_lease("RUN-EXPIRY", "TASK-1", "SRC-1", "worker-new", 30)
            self.assertIsNotNone(second)
            self.assertGreater(second["generation"], first["generation"])
            self.assertFalse(await ledger.owns_task_lease(
                "RUN-EXPIRY", "TASK-1", "worker-old", first["generation"]))
            self.assertFalse(await ledger.heartbeat_task_lease(
                "RUN-EXPIRY", "TASK-1", "worker-old", first["generation"], 30))
            self.assertTrue(await ledger.owns_task_lease(
                "RUN-EXPIRY", "TASK-1", "worker-new", second["generation"]))

    async def test_release_is_owner_and_generation_scoped(self):
        with tempfile.TemporaryDirectory() as directory:
            db = SQLiteDatabase(Path(directory) / "leases.sqlite")
            ledger = SQLiteRunLedger(db)
            await ledger.create_run({"runId": "RUN-RELEASE", "status": "running"})
            lease = await ledger.claim_task_lease("RUN-RELEASE", "TASK-1", "SRC-1", "worker", 30)
            self.assertFalse(await ledger.release_task_lease(
                "RUN-RELEASE", "TASK-1", "intruder", lease["generation"]))
            self.assertTrue(await ledger.release_task_lease(
                "RUN-RELEASE", "TASK-1", "worker", lease["generation"]))
            self.assertIsNotNone(await ledger.claim_task_lease(
                "RUN-RELEASE", "TASK-1", "SRC-1", "next-worker", 30))


if __name__ == "__main__":
    unittest.main()
