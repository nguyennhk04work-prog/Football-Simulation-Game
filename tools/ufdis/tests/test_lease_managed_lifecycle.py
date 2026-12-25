from __future__ import annotations

import asyncio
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


if __name__ == "__main__":
    unittest.main()
