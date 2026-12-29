from __future__ import annotations

import asyncio
import sqlite3
import tempfile
import threading
import time
import unittest
from pathlib import Path
from types import SimpleNamespace

from tools.ufdis.lifecycle_processing import SQLiteProcessingLifecycleStore
from tools.ufdis.lease_managed_lifecycle import LeaseManagedRunLifecycleProcessingManager
from tools.ufdis.processing_lease import ProcessingLeaseError, SQLiteProcessingLeaseStore


class BaseLifecycle:
    def __init__(self, database_path):
        self.store = SimpleNamespace(database_path=str(database_path), get=self.get)
        self.state = "acquisition_completed"

    async def get(self, run_id):
        return {"run_id": run_id, "state": self.state}

    async def finalize_run(self, run_id, **kwargs):
        self.state = "finalized"
        return {"state": self.state}


class ArtifactStore:
    def __init__(self, path):
        self.database = SimpleNamespace(path=str(path))


class SlowProcessing:
    def __init__(self, delay=0.16, fail=False):
        self.delay = delay
        self.fail = fail
        self.received_lease = None

    def process_persisted_run(self, *, run_id, lease=None):
        self.received_lease = lease
        time.sleep(self.delay)
        if self.fail:
            raise RuntimeError("synthetic_parse_failure")
        return [{"artifactId": "ARTIFACT-1"}]


class LeaseManagedLifecycleTests(unittest.IsolatedAsyncioTestCase):
    async def _manager(self, root, processing, *, clock=time.time, worker_id="worker-test"):
        path = Path(root) / "shared.sqlite"
        lifecycle = BaseLifecycle(path)
        processing_store = SQLiteProcessingLifecycleStore(path)
        leases = SQLiteProcessingLeaseStore(path, clock=clock)
        manager = LeaseManagedRunLifecycleProcessingManager(
            lifecycle, processing, ArtifactStore(path), processing_store, leases,
            worker_id=worker_id, ttl_seconds=0.3,
            heartbeat_interval_seconds=0.05)
        return manager, processing_store, leases

    async def test_heartbeat_keeps_lease_alive_during_snapshot_processing(self):
        with tempfile.TemporaryDirectory() as root:
            processing = SlowProcessing(delay=0.2)
            manager, store, leases = await self._manager(root, processing)
            result = await manager.process_acquired_run("RUN-1", actor="operator")
            self.assertEqual(result["state"], "review_pending")
            self.assertEqual(result["artifact_ids"], ["ARTIFACT-1"])
            self.assertIsNotNone(processing.received_lease)
            self.assertEqual(processing.received_lease.run_id, "RUN-1")
            replacement = await leases.acquire("RUN-1", "worker-second", ttl_seconds=1)
            self.assertEqual(replacement.generation, 2)

    async def test_parse_failure_is_recorded_only_while_lease_is_healthy(self):
        with tempfile.TemporaryDirectory() as root:
            processing = SlowProcessing(delay=0.01, fail=True)
            manager, store, leases = await self._manager(root, processing)
            with self.assertRaisesRegex(RuntimeError, "synthetic_parse_failure"):
                await manager.process_acquired_run("RUN-FAIL", actor="operator")
            result = await store.get("RUN-FAIL")
            self.assertEqual(result["state"], "failed")
            replacement = await leases.acquire("RUN-FAIL", "worker-second", ttl_seconds=1)
            self.assertEqual(replacement.generation, 2)

    async def test_cancel_waits_for_worker_thread_before_releasing_lease(self):
        with tempfile.TemporaryDirectory() as root:
            started = threading.Event()
            finish = threading.Event()

            class BlockingProcessing:
                def process_persisted_run(self, *, run_id, lease=None):
                    started.set()
                    finish.wait(timeout=3)
                    return []

            manager, store, leases = await self._manager(root, BlockingProcessing())
            task = asyncio.create_task(
                manager.process_acquired_run("RUN-CANCEL", actor="operator"))
            self.assertTrue(await asyncio.to_thread(started.wait, 1))
            task.cancel()
            await asyncio.sleep(0.05)
            with self.assertRaises(ProcessingLeaseError):
                await leases.acquire("RUN-CANCEL", "replacement", ttl_seconds=1)
            finish.set()
            with self.assertRaises(asyncio.CancelledError):
                await task
            replacement = await leases.acquire("RUN-CANCEL", "replacement", ttl_seconds=1)
            self.assertEqual(replacement.generation, 2)

    async def test_new_lease_generation_takes_over_interrupted_parsing_run(self):
        with tempfile.TemporaryDirectory() as root:
            class MutableClock:
                now = 1000.0
                def __call__(self):
                    return self.now

            clock = MutableClock()
            started = threading.Event()
            finish = threading.Event()

            class BlockingProcessing:
                def process_persisted_run(self, *, run_id, lease=None):
                    started.set()
                    finish.wait(timeout=3)
                    return []

            first, store, leases = await self._manager(
                root, BlockingProcessing(), clock=clock, worker_id="worker-A")
            first_task = asyncio.create_task(
                first.process_acquired_run("RUN-TAKEOVER", actor="worker-A"))
            self.assertTrue(await asyncio.to_thread(started.wait, 1))

            # Simulate a process pause long enough for its durable lease to expire.
            clock.now += 1.0
            second, _, _ = await self._manager(
                root, SlowProcessing(delay=0.01), clock=clock, worker_id="worker-B")
            result = await second.process_acquired_run(
                "RUN-TAKEOVER", actor="worker-B")
            self.assertEqual(result["state"], "review_pending")

            finish.set()
            with self.assertRaises(ProcessingLeaseError):
                await first_task
            final = await store.get("RUN-TAKEOVER")
            self.assertEqual(final["state"], "review_pending")

    def _seed_review_tables(self, path, *, artifact_state="published"):
        with sqlite3.connect(path) as db:
            db.executescript("""
                CREATE TABLE ufdis_parse_artifacts (
                    artifact_id TEXT PRIMARY KEY,
                    state TEXT NOT NULL
                );
                CREATE TABLE ufdis_review_queue (
                    queue_item_id TEXT PRIMARY KEY,
                    artifact_id TEXT NOT NULL
                );
                CREATE TABLE ufdis_review_events (
                    event_id INTEGER PRIMARY KEY AUTOINCREMENT,
                    queue_item_id TEXT NOT NULL,
                    reviewer_id TEXT NOT NULL,
                    disposition TEXT NOT NULL,
                    note TEXT NOT NULL,
                    recorded_at TEXT NOT NULL
                );
            """)
            db.execute("INSERT INTO ufdis_parse_artifacts VALUES(?,?)",
                       ("ARTIFACT-1", artifact_state))
            db.executemany("INSERT INTO ufdis_review_queue VALUES(?,?)", [
                ("QUEUE-1", "ARTIFACT-1"), ("QUEUE-2", "ARTIFACT-1")])

    async def test_human_review_writes_and_completion_are_lease_fenced(self):
        with tempfile.TemporaryDirectory() as root:
            path = Path(root) / "shared.sqlite"
            processing = SlowProcessing(delay=0.01)
            manager, store, leases = await self._manager(root, processing)
            await manager.process_acquired_run("RUN-REVIEW", actor="operator")
            self._seed_review_tables(path)

            with self.assertRaisesRegex(RuntimeError, "review_queue_items_remain_unreviewed"):
                await manager.complete_human_review(
                    "RUN-REVIEW", reviewer_id="reviewer-A", reason="premature completion")

            await manager.record_human_review_event(
                "RUN-REVIEW", queue_item_id="QUEUE-1", reviewer_id="reviewer-A",
                disposition="needs_more_evidence", note="source evidence missing")
            with self.assertRaisesRegex(RuntimeError, "review_queue_items_remain_unreviewed"):
                await manager.complete_human_review(
                    "RUN-REVIEW", reviewer_id="reviewer-A", reason="one item remains")

            await manager.record_human_review_event(
                "RUN-REVIEW", queue_item_id="QUEUE-2", reviewer_id="reviewer-B",
                disposition="conflict_escalated", note="identity conflict")
            completed = await manager.complete_human_review(
                "RUN-REVIEW", reviewer_id="reviewer-A", reason="all items dispositioned")
            self.assertEqual(completed["state"], "review_completed")

            with self.assertRaisesRegex(RuntimeError, "run_not_waiting_for_review"):
                await manager.record_human_review_event(
                    "RUN-REVIEW", queue_item_id="QUEUE-1", reviewer_id="reviewer-A",
                    disposition="not_actionable")
            with sqlite3.connect(path) as db:
                count = db.execute("SELECT COUNT(*) FROM ufdis_review_events").fetchone()[0]
            self.assertEqual(count, 2)

    async def test_human_review_rejects_queue_items_outside_run_and_unpublished_artifacts(self):
        with tempfile.TemporaryDirectory() as root:
            path = Path(root) / "shared.sqlite"
            manager, store, leases = await self._manager(
                root, SlowProcessing(delay=0.01))
            await manager.process_acquired_run("RUN-REVIEW-INVALID", actor="operator")
            self._seed_review_tables(path, artifact_state="prepared")
            with self.assertRaisesRegex(RuntimeError, "review_queue_item_not_in_run_or_unpublished"):
                await manager.record_human_review_event(
                    "RUN-REVIEW-INVALID", queue_item_id="QUEUE-1",
                    reviewer_id="reviewer-A", disposition="needs_more_evidence")
            with self.assertRaisesRegex(RuntimeError, "parse_artifacts_not_published"):
                await manager.complete_human_review(
                    "RUN-REVIEW-INVALID", reviewer_id="reviewer-A", reason="check publication")


if __name__ == "__main__":
    unittest.main()
