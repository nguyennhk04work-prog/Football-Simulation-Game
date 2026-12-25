"""Synthetic tests for the parsing/review lifecycle gate."""
import tempfile
import unittest
from pathlib import Path
from types import SimpleNamespace

from tools.ufdis.lifecycle_processing import (
    ProcessingLifecycleError, RunLifecycleProcessingManager,
    SQLiteProcessingLifecycleStore,
)


class BaseLifecycle:
    def __init__(self, state="acquisition_completed"):
        self.store = SimpleNamespace(get=self.get)
        self.state = state
        self.finalized = False

    async def get(self, run_id):
        return {"run_id": run_id, "state": self.state}

    async def finalize_run(self, run_id, **kwargs):
        self.finalized = True
        self.state = "finalized"
        return {"state": "finalized"}


class FakeProcessing:
    def process_persisted_run(self, *, run_id):
        return [{"artifactId": "PARSE-1"}, {"artifactId": "PARSE-2"}]


class FakeCursor:
    def __init__(self, rows):
        self.rows = rows

    def fetchall(self):
        return self.rows


class FakeDB:
    def __init__(self, rows):
        self.rows = rows

    def connect(self):
        return self

    def __enter__(self):
        return self

    def __exit__(self, *args):
        pass

    def execute(self, query, args):
        return FakeCursor(self.rows)


class LifecycleProcessingTests(unittest.IsolatedAsyncioTestCase):
    async def test_finalize_is_blocked_until_parse_and_review_complete(self):
        with tempfile.TemporaryDirectory() as root:
            store = SQLiteProcessingLifecycleStore(Path(root) / "processing.sqlite")
            base = BaseLifecycle()
            unreviewed_rows = [
                {"queue_item_id": "Q1", "reviewed": 0},
                {"queue_item_id": "Q2", "reviewed": 0},
            ]
            manager = RunLifecycleProcessingManager(
                base, FakeProcessing(), SimpleNamespace(database=FakeDB(unreviewed_rows)), store)
            with self.assertRaisesRegex(ProcessingLifecycleError, "review_required"):
                await manager.finalize_run("RUN-1", actor="operator", reason="close")
            stage = await manager.process_acquired_run("RUN-1", actor="operator")
            self.assertEqual(stage["state"], "review_pending")
            with self.assertRaisesRegex(ProcessingLifecycleError, "review_queue_items"):
                await manager.complete_human_review("RUN-1", reviewer_id="reviewer",
                                                    reason="review pass")
            manager.artifact_store.database.rows = [
                {"queue_item_id": "Q1", "reviewed": 1},
                {"queue_item_id": "Q2", "reviewed": 1},
            ]
            done = await manager.complete_human_review(
                "RUN-1", reviewer_id="reviewer", reason="all inbox items inspected")
            self.assertEqual(done["state"], "review_completed")
            final = await manager.finalize_run("RUN-1", actor="operator", reason="close")
            self.assertEqual(final["state"], "finalized")
            self.assertTrue(base.finalized)

    async def test_wrong_base_stage_is_rejected(self):
        with tempfile.TemporaryDirectory() as root:
            store = SQLiteProcessingLifecycleStore(Path(root) / "processing.sqlite")
            manager = RunLifecycleProcessingManager(
                BaseLifecycle("acquisition_running"), FakeProcessing(),
                SimpleNamespace(database=FakeDB([])), store)
            with self.assertRaisesRegex(ProcessingLifecycleError, "acquisition_completed"):
                await manager.process_acquired_run("RUN-2", actor="operator")


if __name__ == "__main__":
    unittest.main()
