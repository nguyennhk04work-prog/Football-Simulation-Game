from __future__ import annotations

import asyncio
import hashlib
import json
import multiprocessing
import os
import sqlite3
import tempfile
import time
import unittest
from pathlib import Path
from types import SimpleNamespace

from tools.ufdis.fenced_processing_repository import FencedProcessingRepository
from tools.ufdis.lease_fenced_artifacts import LeaseFencedParseArtifactStore
from tools.ufdis.lease_managed_lifecycle import LeaseManagedRunLifecycleProcessingManager
from tools.ufdis.lifecycle import SQLiteRunLifecycleStore
from tools.ufdis.lifecycle_processing import SQLiteProcessingLifecycleStore
from tools.ufdis.models import SnapshotDescriptor
from tools.ufdis.processing_lease import ProcessingLeaseError, SQLiteProcessingLeaseStore
from tools.ufdis.snapshot_catalog import SQLiteSnapshotDescriptorCatalog
from tools.ufdis.snapshot_mapping import ClaimFieldMapping, SnapshotParserConfig
from tools.ufdis.snapshot_processing import SnapshotProcessingRunner, SourceParserBinding
from tools.ufdis.snapshot_store import ImmutableSnapshotStore
from tools.ufdis.sqlite_store import SQLiteDatabase


RUN_ID = "RUN-E2E-RECOVERY"
SOURCE_ID = "SRC-SYNTHETIC"


class DurableTestLedger:
    """Small persistent projection used to observe post-commit reconciliation."""

    def __init__(self, path: str) -> None:
        self.path = path
        with sqlite3.connect(path) as db:
            db.execute("""CREATE TABLE IF NOT EXISTS test_run_ledger (
                run_id TEXT PRIMARY KEY, status TEXT NOT NULL,
                finish_calls INTEGER NOT NULL DEFAULT 0)""")

    async def finish_run(self, run_id, status, *, manifest_updates=None):
        with sqlite3.connect(self.path) as db:
            db.execute("""INSERT INTO test_run_ledger(run_id,status,finish_calls)
                VALUES(?,?,1) ON CONFLICT(run_id) DO UPDATE SET
                status=excluded.status,finish_calls=finish_calls+1""",
                (run_id, status))


def _build_components(root: str, *, worker_id: str):
    root_path = Path(root)
    db_path = str(root_path / "ufdis.sqlite3")
    database = SQLiteDatabase(db_path)
    catalog = SQLiteSnapshotDescriptorCatalog(db_path)
    snapshot_store = ImmutableSnapshotStore(root_path / "snapshots", catalog)
    leases = SQLiteProcessingLeaseStore(db_path)
    processing_store = SQLiteProcessingLifecycleStore(db_path)
    artifacts = LeaseFencedParseArtifactStore(database, root_path / "artifacts", leases)

    raw = json.dumps({
        "records": [{
            "id": "provider-player-001",
            "name": "Synthetic Player",
            "locator": "players/001",
            "registered": True
        }]
    }, sort_keys=True, separators=(",", ":")).encode("utf-8")
    descriptor = snapshot_store.put(
        source_id=SOURCE_ID, run_id=RUN_ID, content=raw,
        content_type="application/json",
        locator="synthetic://fixture/player-registration")

    config = SnapshotParserConfig(
        parser_id="synthetic-player-parser", parser_version="1.0.0",
        adapter_id="synthetic.adapter", adapter_version="1.0.0",
        retrieved_at="2026-12-25T00:00:00Z",
        records_path="records", source_record_id_path="id",
        display_name_path="name", locator_path="locator",
        entity_type="player",
        claims=(ClaimFieldMapping(
            "squad_list_membership", "registered",
            {"seasonRef": "season:2026-27"}),),
    )
    runner = SnapshotProcessingRunner(
        artifacts,
        {SOURCE_ID: SourceParserBinding(SOURCE_ID, config)},
        snapshot_catalog=catalog,
    )

    lifecycle_store = SQLiteRunLifecycleStore(db_path)
    ledger = DurableTestLedger(db_path)
    lifecycle = SimpleNamespace(store=lifecycle_store, run_ledger=ledger)
    manager = LeaseManagedRunLifecycleProcessingManager(
        lifecycle, runner, artifacts, processing_store, leases,
        worker_id=worker_id, ttl_seconds=0.3, heartbeat_interval_seconds=0.05,
    )
    return manager, lifecycle_store, processing_store, leases, artifacts, descriptor


def _seed_acquisition_completed(root: str) -> None:
    path = str(Path(root) / "ufdis.sqlite3")
    store = SQLiteRunLifecycleStore(path)

    async def seed():
        await store.create(RUN_ID, {"partialResults": False})
        await store.transition(RUN_ID, "configuration_bound",
            expected_state="planned", actor="test", reason="seed")
        await store.transition(RUN_ID, "discovery_running",
            expected_state="configuration_bound", actor="test", reason="seed")
        await store.transition(RUN_ID, "discovery_completed",
            expected_state="discovery_running", actor="test", reason="seed")
        await store.transition(RUN_ID, "acquisition_running",
            expected_state="discovery_completed", actor="test", reason="seed")
        await store.transition(RUN_ID, "acquisition_completed",
            expected_state="acquisition_running", actor="test", reason="synthetic_snapshot_captured")

    asyncio.run(seed())


def _crash_worker(root: str, stage: str) -> None:
    """Child process exits without cleanup immediately after a durable commit."""
    manager, _, _, _, _, _ = _build_components(root, worker_id=f"crash-{stage}")

    if stage == "after_artifact_publication":
        original = manager.processing_runner.process_persisted_run

        def publish_then_die(*, run_id, lease=None, source_id=None):
            result = original(run_id=run_id, lease=lease, source_id=source_id)
            os._exit(71)

        manager.processing_runner.process_persisted_run = publish_then_die
        asyncio.run(manager.process_acquired_run(RUN_ID, actor="crash-worker"))
        raise AssertionError("crash injection did not terminate the process")

    if stage == "after_review_completion_commit":
        original = manager.fenced_repository.complete_human_review

        def complete_review_then_die(*args, **kwargs):
            result = original(*args, **kwargs)
            os._exit(73)

        manager.fenced_repository.complete_human_review = complete_review_then_die
        asyncio.run(manager.complete_human_review(
            RUN_ID, reviewer_id="reviewer-synthetic",
            reason="synthetic crash after review completion"))
        raise AssertionError("crash injection did not terminate the process")

    if stage == "after_finalization_commit":
        original = manager.fenced_repository.finalize_base_run

        def finalize_then_die(*args, **kwargs):
            result = original(*args, **kwargs)
            os._exit(72)

        manager.fenced_repository.finalize_base_run = finalize_then_die
        asyncio.run(manager.finalize_run(
            RUN_ID, actor="crash-worker", reason="synthetic crash after commit"))
        raise AssertionError("crash injection did not terminate the process")

    raise ValueError(f"unknown_crash_stage:{stage}")


class EndToEndRecoveryValidationTests(unittest.TestCase):
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory()
        self.addCleanup(self.temp.cleanup)
        self.root = self.temp.name
        _seed_acquisition_completed(self.root)

    def _kill_at(self, stage: str, expected_exit: int):
        context = multiprocessing.get_context("spawn")
        process = context.Process(target=_crash_worker, args=(self.root, stage))
        process.start()
        process.join(timeout=15)
        if process.is_alive():
            process.kill()
            process.join()
            self.fail(f"crash_worker_timeout:{stage}")
        self.assertEqual(process.exitcode, expected_exit, stage)
        # The killed process cannot release its lease; allow its durable TTL to expire.
        time.sleep(0.4)

    def test_end_to_end_restart_recovers_artifacts_review_and_finalization(self):
        # Kill a real child process after artifact bytes, published state and
        # review queue rows have committed, but before lifecycle advances.
        self._kill_at("after_artifact_publication", 71)

        manager, lifecycle_store, processing_store, leases, artifacts, _ = (
            _build_components(self.root, worker_id="recovery-worker"))
        processing_before = asyncio.run(processing_store.get(RUN_ID))
        self.assertEqual(processing_before["state"], "parsing_running")
        self.assertEqual(len(artifacts.list_review_queue()), 2)

        # A fresh manager replays the immutable snapshot. Artifact identity and
        # queue uniqueness make the replay idempotent.
        recovered = asyncio.run(manager.process_acquired_run(
            RUN_ID, actor="recovery-worker"))
        self.assertEqual(recovered["state"], "review_pending")
        self.assertEqual(len(artifacts.list_review_queue()), 2)
        artifact_ids = recovered["artifact_ids"]
        self.assertEqual(len(artifact_ids), 1)

        queue = artifacts.list_review_queue()
        for item in queue:
            asyncio.run(manager.record_human_review_event(
                RUN_ID, queue_item_id=item["queue_item_id"],
                reviewer_id="reviewer-synthetic",
                disposition="needs_more_evidence",
                idempotency_key=f"e2e:{item['queue_item_id']}",
                note="synthetic end-to-end recovery validation"))

        # Terminate a separate process after the review-completion transaction
        # commits but before the caller can observe success or release its lease.
        self._kill_at("after_review_completion_commit", 73)

        # A new manager sees review_completed and must not replay parsing or
        # append a second review-completion lifecycle event.
        recovered_review = asyncio.run(manager.process_acquired_run(
            RUN_ID, actor="recovery-worker"))
        self.assertEqual(recovered_review["state"], "review_completed")
        processing = asyncio.run(processing_store.get(RUN_ID))
        review_completed_events = [
            event for event in processing["events"]
            if event["to_state"] == "review_completed"]
        self.assertEqual(len(review_completed_events), 1)

        # Simulate OS process death after lifecycle state+event commit and before
        # the separate run-ledger projection is synchronized.
        self._kill_at("after_finalization_commit", 72)

        final = asyncio.run(manager.finalize_run(
            RUN_ID, actor="recovery-worker",
            reason="reconcile after process restart"))
        self.assertEqual(final["state"], "finalized")
        self.assertTrue(final["already_finalized"])

        base = asyncio.run(lifecycle_store.get(RUN_ID))
        self.assertEqual(base["state"], "finalized")
        finalized_events = [e for e in base["events"] if e["to_state"] == "finalized"]
        self.assertEqual(len(finalized_events), 1)

        with sqlite3.connect(Path(self.root) / "ufdis.sqlite3") as db:
            artifact_count = db.execute(
                "SELECT COUNT(*) FROM ufdis_parse_artifacts WHERE state='published'").fetchone()[0]
            queue_count = db.execute("SELECT COUNT(*) FROM ufdis_review_queue").fetchone()[0]
            review_count = db.execute("SELECT COUNT(*) FROM ufdis_review_events").fetchone()[0]
            projection = db.execute(
                "SELECT status,finish_calls FROM test_run_ledger WHERE run_id=?",
                (RUN_ID,)).fetchone()
        self.assertEqual(artifact_count, 1)
        self.assertEqual(queue_count, 2)
        self.assertEqual(review_count, 2)
        self.assertEqual(tuple(projection), ("completed", 1))

    def test_expired_worker_generation_cannot_finalize_after_takeover(self):
        manager, _, _, leases, _, _ = _build_components(
            self.root, worker_id="lease-owner-A")
        old = leases._acquire(RUN_ID, "worker-A", 0.01)
        # Expire and replace the old owner with a newer generation.
        time.sleep(0.02)
        replacement = leases._acquire(RUN_ID, "worker-B", 5)
        self.assertGreater(replacement.generation, old.generation)
        repository = FencedProcessingRepository(
            leases, str(Path(self.root) / "ufdis.sqlite3"),
            str(Path(self.root) / "ufdis.sqlite3"))
        with self.assertRaises(ProcessingLeaseError):
            repository.finalize_base_run(
                old, actor="stale-worker", reason="stale finalization attempt",
                run_outcome=None, now="2026-12-25T00:00:00Z")


if __name__ == "__main__":
    unittest.main()
