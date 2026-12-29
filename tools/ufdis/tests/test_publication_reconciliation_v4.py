"""Crash recovery and atomic snapshot/checkpoint reconciliation tests."""
from __future__ import annotations

import asyncio
import hashlib
import tempfile
import unittest
from pathlib import Path

from tools.ufdis.snapshot_store import ImmutableSnapshotStore
from tools.ufdis.sqlite_store import SQLiteDatabase, SQLiteRunLedger, SQLiteCheckpointStore


class SnapshotReconciliationV4Tests(unittest.IsolatedAsyncioTestCase):
    async def asyncSetUp(self):
        self.temp = tempfile.TemporaryDirectory()
        self.root = Path(self.temp.name)
        self.db = SQLiteDatabase(self.root / "ufdis.sqlite")
        self.ledger = SQLiteRunLedger(self.db)
        self.store = ImmutableSnapshotStore(self.root / "snapshots")
        await self.ledger.create_run({"runId": "RUN-V4", "status": "running"})
        self.lease = await self.ledger.claim_task_lease(
            "RUN-V4", "TASK-V4", "SRC-V4", "worker", 30)

    async def asyncTearDown(self):
        self.temp.cleanup()

    async def _intent(self, content: bytes):
        digest = hashlib.sha256(content).hexdigest()
        path = self.store.root / digest[:2] / digest[2:]
        ok = await self.ledger.begin_snapshot_publication(
            "RUN-V4", "TASK-V4", "SRC-V4", "worker",
            self.lease["generation"], f"sha256:{digest}", str(path))
        self.assertTrue(ok)
        return digest, path

    async def test_reconciler_recovers_valid_orphan_object(self):
        content = b"valid immutable snapshot"
        digest, path = await self._intent(content)
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_bytes(content)
        await self.ledger.release_task_lease(
            "RUN-V4", "TASK-V4", "worker", self.lease["generation"])
        result = await self.store.reconcile_pending_publications(self.ledger, "RUN-V4")
        self.assertEqual(result["recovered"], 1)
        self.assertEqual(await self.ledger.list_pending_snapshot_publications("RUN-V4"), [])

    async def test_reconciler_marks_missing_object_retry_required(self):
        await self._intent(b"missing object")
        await self.ledger.release_task_lease(
            "RUN-V4", "TASK-V4", "worker", self.lease["generation"])
        result = await self.store.reconcile_pending_publications(self.ledger, "RUN-V4")
        self.assertEqual(result["retry_required"], 1)

    async def test_reconciler_marks_corrupt_object_without_deleting_it(self):
        content = b"expected content"
        digest, path = await self._intent(content)
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_bytes(b"corrupted content")
        await self.ledger.release_task_lease(
            "RUN-V4", "TASK-V4", "worker", self.lease["generation"])
        result = await self.store.reconcile_pending_publications(self.ledger, "RUN-V4")
        self.assertEqual(result["corrupt"], 1)
        self.assertTrue(path.exists())

    async def test_reconciler_defers_while_lease_is_active(self):
        content = b"still active"
        digest, path = await self._intent(content)
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_bytes(content)
        result = await self.store.reconcile_pending_publications(self.ledger, "RUN-V4")
        self.assertEqual(result["deferred_active_lease"], 1)

    async def test_snapshot_and_checkpoint_commit_atomically(self):
        content = b"snapshot plus checkpoint"
        digest, path = await self._intent(content)
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_bytes(content)
        checkpoints = SQLiteCheckpointStore(self.db)
        ok = await self.ledger.commit_snapshot_checkpoint(
            "RUN-V4", "TASK-V4", "worker", self.lease["generation"],
            f"sha256:{digest}", "SRC-V4:TASK-V4", "page-2")
        self.assertTrue(ok)
        self.assertEqual(await checkpoints.get("SRC-V4:TASK-V4"), "page-2")
        self.assertEqual(await self.ledger.list_pending_snapshot_publications("RUN-V4"), [])

    async def test_same_content_can_be_referenced_by_later_checkpoint(self):
        content = b"repeated page payload"
        digest, path = await self._intent(content)
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_bytes(content)
        checkpoints = SQLiteCheckpointStore(self.db)
        first = await self.ledger.commit_snapshot_checkpoint(
            "RUN-V4", "TASK-V4", "worker", self.lease["generation"],
            f"sha256:{digest}", "SRC-V4:TASK-V4", "page-2")
        second = await self.ledger.commit_snapshot_checkpoint(
            "RUN-V4", "TASK-V4", "worker", self.lease["generation"],
            f"sha256:{digest}", "SRC-V4:TASK-V4", "page-3")
        self.assertTrue(first)
        self.assertTrue(second)
        self.assertEqual(await checkpoints.get("SRC-V4:TASK-V4"), "page-3")

    async def test_stale_generation_cannot_commit_snapshot_checkpoint(self):
        content = b"fenced snapshot"
        digest, path = await self._intent(content)
        await self.ledger.release_task_lease(
            "RUN-V4", "TASK-V4", "worker", self.lease["generation"])
        replacement = await self.ledger.claim_task_lease(
            "RUN-V4", "TASK-V4", "SRC-V4", "replacement", 30)
        checkpoints = SQLiteCheckpointStore(self.db)
        ok = await self.ledger.commit_snapshot_checkpoint(
            "RUN-V4", "TASK-V4", "worker", self.lease["generation"],
            f"sha256:{digest}", "SRC-V4:TASK-V4", "stale")
        self.assertFalse(ok)
        self.assertIsNone(await checkpoints.get("SRC-V4:TASK-V4"))
        self.assertTrue(await self.ledger.owns_task_lease(
            "RUN-V4", "TASK-V4", "replacement", replacement["generation"]))


if __name__ == "__main__":
    unittest.main()
