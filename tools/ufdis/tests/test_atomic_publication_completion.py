"""Durable snapshot publication intents and atomic task completion tests."""
from __future__ import annotations

import asyncio
import tempfile
import unittest
from pathlib import Path

from tools.ufdis.sqlite_store import SQLiteDatabase, SQLiteRunLedger


class PublicationLifecycleTests(unittest.IsolatedAsyncioTestCase):
    async def asyncSetUp(self):
        self.temp = tempfile.TemporaryDirectory()
        self.db = SQLiteDatabase(Path(self.temp.name) / "ufdis.sqlite")
        self.ledger = SQLiteRunLedger(self.db)
        await self.ledger.create_run({"runId": "RUN-PUB", "status": "running"})
        self.lease = await self.ledger.claim_task_lease(
            "RUN-PUB", "TASK-PUB", "SRC-PUB", "worker", 30)

    async def asyncTearDown(self):
        self.temp.cleanup()

    async def test_publication_intent_is_durable_and_pending_after_crash(self):
        ok = await self.ledger.begin_snapshot_publication(
            "RUN-PUB", "TASK-PUB", "SRC-PUB", "worker",
            self.lease["generation"], "sha256:abc", "/snapshots/abc")
        self.assertTrue(ok)
        pending = await self.ledger.list_pending_snapshot_publications("RUN-PUB")
        self.assertEqual(len(pending), 1)
        self.assertEqual(pending[0]["state"], "pending")
        self.assertEqual(pending[0]["storage_path"], "/snapshots/abc")

    async def test_publication_intent_transitions_to_published(self):
        await self.ledger.begin_snapshot_publication(
            "RUN-PUB", "TASK-PUB", "SRC-PUB", "worker",
            self.lease["generation"], "sha256:def", "/snapshots/def")
        self.assertTrue(await self.ledger.mark_snapshot_published(
            "RUN-PUB", "TASK-PUB", "worker", self.lease["generation"], "sha256:def"))
        self.assertEqual(await self.ledger.list_pending_snapshot_publications("RUN-PUB"), [])

    async def test_stale_worker_cannot_mark_publication_published(self):
        await self.ledger.begin_snapshot_publication(
            "RUN-PUB", "TASK-PUB", "SRC-PUB", "worker",
            self.lease["generation"], "sha256:ghi", "/snapshots/ghi")
        await self.ledger.release_task_lease(
            "RUN-PUB", "TASK-PUB", "worker", self.lease["generation"])
        replacement = await self.ledger.claim_task_lease(
            "RUN-PUB", "TASK-PUB", "SRC-PUB", "replacement", 30)
        self.assertFalse(await self.ledger.mark_snapshot_published(
            "RUN-PUB", "TASK-PUB", "worker", self.lease["generation"], "sha256:ghi"))
        self.assertGreater(replacement["generation"], self.lease["generation"])

    async def test_task_completion_and_lease_release_are_one_transaction(self):
        self.assertTrue(await self.ledger.finish_task_and_release_lease(
            "RUN-PUB", "TASK-PUB", "succeeded", owner_id="worker",
            generation=self.lease["generation"], result={"pagesFetched": 1}))
        self.assertEqual(await self.ledger.get_task_status("RUN-PUB", "TASK-PUB"), "succeeded")
        self.assertFalse(await self.ledger.owns_task_lease(
            "RUN-PUB", "TASK-PUB", "worker", self.lease["generation"]))

    async def test_stale_worker_cannot_complete_task_or_release_new_lease(self):
        await self.ledger.release_task_lease(
            "RUN-PUB", "TASK-PUB", "worker", self.lease["generation"])
        replacement = await self.ledger.claim_task_lease(
            "RUN-PUB", "TASK-PUB", "SRC-PUB", "replacement", 30)
        self.assertFalse(await self.ledger.finish_task_and_release_lease(
            "RUN-PUB", "TASK-PUB", "succeeded", owner_id="worker",
            generation=self.lease["generation"], result={}))
        self.assertEqual(await self.ledger.get_task_status("RUN-PUB", "TASK-PUB"), "claimed")
        self.assertTrue(await self.ledger.owns_task_lease(
            "RUN-PUB", "TASK-PUB", "replacement", replacement["generation"]))


if __name__ == "__main__":
    unittest.main()
