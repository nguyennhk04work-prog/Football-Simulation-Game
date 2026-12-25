from __future__ import annotations

import sqlite3
import tempfile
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

    def test_database_paths_must_share_lease_database(self):
        with tempfile.TemporaryDirectory() as root:
            lease_path = str(Path(root) / "lease.sqlite")
            other_path = str(Path(root) / "other.sqlite")
            leases = SQLiteProcessingLeaseStore(lease_path)
            with self.assertRaisesRegex(ValueError, "must_match"):
                FencedProcessingRepository(leases, other_path, lease_path)


if __name__ == "__main__":
    unittest.main()
