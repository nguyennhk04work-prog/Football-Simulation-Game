from __future__ import annotations

import multiprocessing
import os
import sqlite3
import tempfile
import time
import unittest
from pathlib import Path

from tools.ufdis.fenced_processing_repository import FencedProcessingRepository
from tools.ufdis.processing_lease import (
    ProcessingLeaseError,
    SQLiteProcessingLeaseStore,
)


class FakeClock:
    def __init__(self):
        self.value = 1000.0

    def __call__(self):
        return self.value

    def advance(self, seconds):
        self.value += seconds


def _commit_review_then_crash(path):
    leases = SQLiteProcessingLeaseStore(path)
    lease = leases._acquire("RUN-CRASH-REVIEW", "reviewer:crash-worker", 0.05)
    repo = FencedProcessingRepository(leases, path, path)
    original = leases.run_fenced_transaction

    def commit_then_exit(current_lease, operation):
        result = original(current_lease, operation)
        os._exit(77)

    leases.run_fenced_transaction = commit_then_exit
    repo.record_human_review_event(
        lease, queue_item_id="Q-CRASH", reviewer_id="reviewer-crash",
        disposition="needs_more_evidence", note="committed before crash",
        idempotency_key="stable-review-operation-77", now="t-crash")
    raise AssertionError("crash injection did not terminate process")


class FencedProcessingRepositoryTests(unittest.TestCase):
    def _schema(self, path):
        db = sqlite3.connect(path)
        db.executescript("""
            CREATE TABLE ufdis_processing_lifecycle (
                run_id TEXT PRIMARY KEY, state TEXT NOT NULL,
                artifact_ids_json TEXT NOT NULL, metadata_json TEXT NOT NULL,
                created_at TEXT NOT NULL, updated_at TEXT NOT NULL
            );
            CREATE TABLE ufdis_processing_lifecycle_events (
                event_id INTEGER PRIMARY KEY AUTOINCREMENT, run_id TEXT NOT NULL,
                from_state TEXT, to_state TEXT NOT NULL, actor TEXT NOT NULL,
                reason TEXT NOT NULL, metadata_json TEXT NOT NULL, occurred_at TEXT NOT NULL
            );
            CREATE TABLE ufdis_parse_artifacts (
                artifact_id TEXT PRIMARY KEY, content_sha256 TEXT NOT NULL,
                storage_path TEXT NOT NULL, state TEXT NOT NULL, updated_at TEXT NOT NULL
            );
            CREATE TABLE ufdis_review_queue (
                queue_item_id TEXT PRIMARY KEY, artifact_id TEXT NOT NULL
            );
            CREATE TABLE ufdis_review_events (
                event_id INTEGER PRIMARY KEY AUTOINCREMENT,
                queue_item_id TEXT NOT NULL, reviewer_id TEXT NOT NULL,
                disposition TEXT NOT NULL, note TEXT NOT NULL, recorded_at TEXT NOT NULL
            );
        """)
        db.commit()
        db.close()

    def test_lifecycle_transition_is_fenced_and_atomic(self):
        with tempfile.TemporaryDirectory() as root:
            path = str(Path(root) / "shared.sqlite")
            self._schema(path)
            clock = FakeClock()
            leases = SQLiteProcessingLeaseStore(path, clock=clock)
            repo = FencedProcessingRepository(leases, path, path)
            stale = leases._acquire("RUN-1", "worker-A", 5)
            repo.begin_lifecycle(stale, actor="worker-A", reason="start", now="t1")
            clock.advance(6)
            current = leases._acquire("RUN-1", "worker-B", 30)

            with self.assertRaises(ProcessingLeaseError):
                repo.transition_lifecycle(
                    stale, expected_state="parsing_running",
                    target_state="review_pending", actor="worker-A",
                    reason="stale completion", metadata={"artifactIds": ["A1"]},
                    now="t2")

            result = repo.transition_lifecycle(
                current, expected_state="parsing_running",
                target_state="review_pending", actor="worker-B",
                reason="parse completed", metadata={"artifactIds": ["A1"]},
                now="t3")
            self.assertEqual(result["state"], "review_pending")
            self.assertEqual(result["artifact_ids"], ["A1"])

    def test_human_review_idempotency_replays_exact_event_and_rejects_conflict(self):
        with tempfile.TemporaryDirectory() as root:
            path = str(Path(root) / "shared.sqlite")
            self._schema(path)
            clock = FakeClock()
            leases = SQLiteProcessingLeaseStore(path, clock=clock)
            repo = FencedProcessingRepository(leases, path, path)
            with sqlite3.connect(path) as db:
                db.execute("""INSERT INTO ufdis_processing_lifecycle
                    VALUES('RUN-REVIEW','review_pending','["A1"]','{}','t0','t0')""")
                db.execute("""INSERT INTO ufdis_parse_artifacts
                    VALUES('A1','digest','/tmp/a1','published','t0')""")
                db.execute("INSERT INTO ufdis_review_queue VALUES('Q1','A1')")
            lease = leases._acquire("RUN-REVIEW", "reviewer:alice", 30)
            kwargs = dict(queue_item_id="Q1", reviewer_id="alice",
                          disposition="needs_more_evidence", note="check source",
                          idempotency_key="review-op-001", now="t1")
            first = repo.record_human_review_event(lease, **kwargs)
            replay = repo.record_human_review_event(lease, **kwargs)
            self.assertEqual(first, replay)
            with self.assertRaisesRegex(RuntimeError, "idempotency_key_payload_conflict"):
                repo.record_human_review_event(
                    lease, **{**kwargs, "note": "different payload"})
            with sqlite3.connect(path) as db:
                count = db.execute("SELECT COUNT(*) FROM ufdis_review_events").fetchone()[0]
            self.assertEqual(count, 1)

    def test_exact_review_retry_remains_replayable_after_stage_completion(self):
        with tempfile.TemporaryDirectory() as root:
            path = str(Path(root) / "shared.sqlite")
            self._schema(path)
            clock = FakeClock()
            leases = SQLiteProcessingLeaseStore(path, clock=clock)
            repo = FencedProcessingRepository(leases, path, path)
            with sqlite3.connect(path) as db:
                db.execute("""INSERT INTO ufdis_processing_lifecycle
                    VALUES('RUN-REVIEW-DONE','review_completed','["A1"]','{}','t0','t1')""")
                db.execute("""INSERT INTO ufdis_parse_artifacts
                    VALUES('A1','digest','/tmp/a1','published','t0')""")
                db.execute("INSERT INTO ufdis_review_queue VALUES('Q-DONE','A1')")
                # Simulate the durable event whose acknowledgement was lost.
                db.execute("""ALTER TABLE ufdis_review_events
                    ADD COLUMN idempotency_key TEXT""")
                db.execute("""INSERT INTO ufdis_review_events
                    (queue_item_id,reviewer_id,disposition,note,recorded_at,idempotency_key)
                    VALUES('Q-DONE','alice','needs_more_evidence','check source','t1','review-op-done')""")
            lease = leases._acquire("RUN-REVIEW-DONE", "reviewer:alice", 30)
            replay = repo.record_human_review_event(
                lease, queue_item_id="Q-DONE", reviewer_id="alice",
                disposition="needs_more_evidence", note="check source",
                idempotency_key="review-op-done", now="t2")
            self.assertEqual(replay, 1)
            with self.assertRaisesRegex(RuntimeError, "run_not_waiting_for_review"):
                repo.record_human_review_event(
                    lease, queue_item_id="Q-DONE", reviewer_id="alice",
                    disposition="not_actionable", note="new decision",
                    idempotency_key="new-review-op", now="t3")
            with sqlite3.connect(path) as db:
                count = db.execute("SELECT COUNT(*) FROM ufdis_review_events").fetchone()[0]
            self.assertEqual(count, 1)

    def test_process_crash_after_review_commit_retries_without_duplicate(self):
        with tempfile.TemporaryDirectory() as root:
            path = str(Path(root) / "shared.sqlite")
            self._schema(path)
            with sqlite3.connect(path) as db:
                db.execute("""INSERT INTO ufdis_processing_lifecycle
                    VALUES('RUN-CRASH-REVIEW','review_pending','["A1"]','{}','t0','t0')""")
                db.execute("""INSERT INTO ufdis_parse_artifacts
                    VALUES('A1','digest','/tmp/a1','published','t0')""")
                db.execute("INSERT INTO ufdis_review_queue VALUES('Q-CRASH','A1')")
            context = multiprocessing.get_context("spawn")
            process = context.Process(target=_commit_review_then_crash, args=(path,))
            process.start()
            process.join(timeout=10)
            if process.is_alive():
                process.kill()
                process.join()
                self.fail("review crash worker timed out")
            self.assertEqual(process.exitcode, 77)
            time.sleep(0.08)

            leases = SQLiteProcessingLeaseStore(path)
            replacement = leases._acquire("RUN-CRASH-REVIEW", "reviewer:recovery", 5)
            repo = FencedProcessingRepository(leases, path, path)
            event_id = repo.record_human_review_event(
                replacement, queue_item_id="Q-CRASH", reviewer_id="reviewer-crash",
                disposition="needs_more_evidence", note="committed before crash",
                idempotency_key="stable-review-operation-77", now="t-retry")
            with sqlite3.connect(path) as db:
                rows = db.execute("""SELECT event_id,disposition,note
                    FROM ufdis_review_events WHERE queue_item_id='Q-CRASH'""").fetchall()
            self.assertEqual(len(rows), 1)
            self.assertEqual(rows[0][0], event_id)
            self.assertEqual(rows[0][1:], ("needs_more_evidence", "committed before crash"))

    def test_database_paths_must_share_lease_database(self):
        with tempfile.TemporaryDirectory() as root:
            lease_path = str(Path(root) / "lease.sqlite")
            other_path = str(Path(root) / "other.sqlite")
            leases = SQLiteProcessingLeaseStore(lease_path)
            with self.assertRaisesRegex(ValueError, "must_match"):
                FencedProcessingRepository(leases, other_path, lease_path)


if __name__ == "__main__":
    unittest.main()
