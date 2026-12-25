"""Deterministic tests for the UFDIS acquisition vertical slice."""
from __future__ import annotations

import asyncio
import tempfile
import unittest
from pathlib import Path

from tools.ufdis.models import AcquisitionRequest, FetchStatus, PageResult
from tools.ufdis.runner import AcquisitionRunner, InMemoryCheckpointStore
from tools.ufdis.snapshot_store import ImmutableSnapshotStore


class FakeAdapter:
    adapter_id = "fixture.adapter"
    adapter_version = "1.0.0"
    source_id = "SRC-FIXTURE"
    publisher_id = "PUB-FIXTURE"

    def __init__(self, pages):
        self.pages = list(pages)
        self.calls = []

    async def preflight(self, request):
        if request.source_id != self.source_id:
            raise ValueError("wrong_source")

    async def fetch_page(self, request, checkpoint):
        self.calls.append(checkpoint)
        if not self.pages:
            return PageResult(FetchStatus.SUCCEEDED)
        return self.pages.pop(0)


def make_request(task_id="TASK-001"):
    return AcquisitionRequest(
        run_id="RUN-001", task_id=task_id, source_id="SRC-FIXTURE",
        publisher_id="PUB-FIXTURE", scope={"season": "SYNTHETIC"},
        idempotency_key=f"SRC-FIXTURE:{task_id}:fixture-v1",
    )


class SnapshotStoreTests(unittest.TestCase):
    def test_content_addressed_snapshot_is_deduplicated(self):
        with tempfile.TemporaryDirectory() as directory:
            store = ImmutableSnapshotStore(directory)
            first = store.put(source_id="SRC-A", run_id="RUN-1", content=b"fixture", content_type="text/plain")
            second = store.put(source_id="SRC-A", run_id="RUN-2", content=b"fixture", content_type="text/plain")
            self.assertEqual(first.content_sha256, second.content_sha256)
            self.assertEqual(first.snapshot_id, second.snapshot_id)
            self.assertEqual(Path(first.storage_path).read_bytes(), b"fixture")

    def test_different_content_has_different_snapshot_id(self):
        with tempfile.TemporaryDirectory() as directory:
            store = ImmutableSnapshotStore(directory)
            first = store.put(source_id="SRC-A", run_id="RUN-1", content=b"one", content_type="text/plain")
            second = store.put(source_id="SRC-A", run_id="RUN-1", content=b"two", content_type="text/plain")
            self.assertNotEqual(first.snapshot_id, second.snapshot_id)


class AcquisitionRunnerTests(unittest.IsolatedAsyncioTestCase):
    async def test_paginates_and_persists_snapshot_before_checkpoint(self):
        with tempfile.TemporaryDirectory() as directory:
            checkpoints = InMemoryCheckpointStore()
            adapter = FakeAdapter([
                PageResult(FetchStatus.SUCCEEDED, b"page-1", "text/plain", "page=1", "cursor-2"),
                PageResult(FetchStatus.SUCCEEDED, b"page-2", "text/plain", "page=2", None),
            ])
            runner = AcquisitionRunner(ImmutableSnapshotStore(directory), checkpoints)
            result = await runner.run(adapter, make_request())
            self.assertEqual(result.status, FetchStatus.SUCCEEDED)
            self.assertEqual(result.pages_fetched, 2)
            self.assertEqual(len(result.snapshots), 2)
            self.assertEqual(adapter.calls, [None, "cursor-2"])
            self.assertIsNone(await checkpoints.get("SRC-FIXTURE:TASK-001"))

    async def test_retryable_failure_retries_then_succeeds(self):
        with tempfile.TemporaryDirectory() as directory:
            adapter = FakeAdapter([
                PageResult(FetchStatus.RETRYABLE_FAILURE, retry_after_seconds=0, error_code="429"),
                PageResult(FetchStatus.SUCCEEDED, b"ok", "text/plain", "page=1"),
            ])
            runner = AcquisitionRunner(ImmutableSnapshotStore(directory), max_retries=1, backoff_base_seconds=0)
            result = await runner.run(adapter, make_request())
            self.assertEqual(result.status, FetchStatus.SUCCEEDED)
            self.assertEqual(result.attempts, 2)
            self.assertEqual(len(result.snapshots), 1)

    async def test_access_blocked_is_not_retried(self):
        with tempfile.TemporaryDirectory() as directory:
            adapter = FakeAdapter([PageResult(FetchStatus.ACCESS_BLOCKED, error_code="403")])
            runner = AcquisitionRunner(ImmutableSnapshotStore(directory), max_retries=5, backoff_base_seconds=0)
            result = await runner.run(adapter, make_request())
            self.assertEqual(result.status, FetchStatus.ACCESS_BLOCKED)
            self.assertEqual(result.attempts, 1)

    async def test_checkpoint_must_advance(self):
        with tempfile.TemporaryDirectory() as directory:
            adapter = FakeAdapter([
                PageResult(FetchStatus.SUCCEEDED, b"page", "text/plain", "page=1", "same"),
                PageResult(FetchStatus.SUCCEEDED, b"page2", "text/plain", "page=2", "same"),
            ])
            runner = AcquisitionRunner(ImmutableSnapshotStore(directory))
            result = await runner.run(adapter, make_request())
            self.assertEqual(result.status, FetchStatus.PERMANENT_FAILURE)
            self.assertEqual(result.error_code, "checkpoint_did_not_advance")

    async def test_run_many_isolates_failed_job(self):
        class BrokenAdapter(FakeAdapter):
            async def preflight(self, request):
                raise RuntimeError("fixture_failure")

        with tempfile.TemporaryDirectory() as directory:
            good = FakeAdapter([PageResult(FetchStatus.SUCCEEDED, b"ok", "text/plain")])
            bad = BrokenAdapter([])
            runner = AcquisitionRunner(ImmutableSnapshotStore(directory))
            results = await runner.run_many([(good, make_request("GOOD")), (bad, make_request("BAD"))])
            self.assertEqual(results[0].status, FetchStatus.SUCCEEDED)
            self.assertIsInstance(results[1], RuntimeError)

    async def test_request_cannot_be_routed_to_wrong_adapter(self):
        with tempfile.TemporaryDirectory() as directory:
            adapter = FakeAdapter([])
            request = AcquisitionRequest("RUN", "TASK", "OTHER", "PUB-FIXTURE", {}, "key")
            runner = AcquisitionRunner(ImmutableSnapshotStore(directory))
            with self.assertRaises(ValueError):
                await runner.run(adapter, request)


if __name__ == "__main__":
    unittest.main()
