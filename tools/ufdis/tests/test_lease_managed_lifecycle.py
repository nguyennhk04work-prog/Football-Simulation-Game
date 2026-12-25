from __future__ import annotations

import tempfile
import time
import unittest
from pathlib import Path
from types import SimpleNamespace

from tools.ufdis.lifecycle_processing import SQLiteProcessingLifecycleStore
from tools.ufdis.lease_managed_lifecycle import LeaseManagedRunLifecycleProcessingManager
from tools.ufdis.processing_lease import SQLiteProcessingLeaseStore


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
    async def _manager(self, root, processing):
        path = Path(root) / "shared.sqlite"
        lifecycle = BaseLifecycle(path)
        processing_store = SQLiteProcessingLifecycleStore(path)
        leases = SQLiteProcessingLeaseStore(path)
        manager = LeaseManagedRunLifecycleProcessingManager(
            lifecycle,
            processing,
            ArtifactStore(path),
            processing_store,
            leases,
            worker_id="worker-test",
            ttl_seconds=0.3,
            heartbeat_interval_seconds=0.05,
        )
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
            with self.assertRaisesRegex(Exception, "already_held"):
                await leases.acquire("RUN-1", "worker-second", ttl_seconds=1)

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


if __name__ == "__main__":
    unittest.main()
