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


class FailOnceProcessing:
    def __init__(self):
        self.calls = 0

    def process_persisted_run(self, *, run_id):
        self.calls += 1
        if self.calls == 1:
            raise RuntimeError("synthetic_parser_failure")
        return [{"artifactId": "PARSE-RETRY"}]


class FakeCursor:
    def __init__(self, rows):
        self.rows = rows

    def fetchall(self):
        return self.rows


class FakeDB:
    def __init__(self, rows, artifact_rows=None):
        self.rows = rows
        self.artifact_rows = artifact_rows or []

    def connect(self):
        return self

    def __enter__(self):
        return self

    def __exit__(self, *args):
        pass

    def execute(self, query, args):
        if "FROM ufdis_parse_artifacts" in query:
            return FakeCursor(self.artifact_rows)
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
                base, FakeProcessing(), SimpleNamespace(database=FakeDB(
                    unreviewed_rows,
                    [{"artifact_id": "PARSE-1", "state": "published"},
                     {"artifact_id": "PARSE-2", "state": "published"}])), store)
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

    async def test_failed_parse_can_be_explicitly_retried_from_persisted_snapshots(self):
        with tempfile.TemporaryDirectory() as root:
            store = SQLiteProcessingLifecycleStore(Path(root) / "processing.sqlite")
            processing = FailOnceProcessing()
            manager = RunLifecycleProcessingManager(
                BaseLifecycle(), processing, SimpleNamespace(database=FakeDB([], [
                    {"artifact_id": "PARSE-RETRY", "state": "published"}])), store)
            with self.assertRaisesRegex(RuntimeError, "synthetic_parser_failure"):
                await manager.process_acquired_run("RUN-RETRY", actor="operator")
            failed = await store.get("RUN-RETRY")
            self.assertEqual(failed["state"], "failed")
            self.assertEqual(failed["events"][-1]["to_state"], "failed")
            retried = await manager.process_acquired_run(
                "RUN-RETRY", actor="operator", reason="explicit_operator_retry")
            self.assertEqual(retried["state"], "review_pending")
            self.assertEqual(retried["artifact_ids"], ["PARSE-RETRY"])
            self.assertEqual(processing.calls, 2)
            self.assertEqual(
                [event["to_state"] for event in retried["events"]],
                ["parsing_running", "failed", "parsing_running", "review_pending"],
            )


    async def test_review_completion_rejects_missing_or_unpublished_artifacts(self):
        with tempfile.TemporaryDirectory() as root:
            store = SQLiteProcessingLifecycleStore(Path(root) / "processing.sqlite")
            artifact_db = FakeDB([], [{"artifact_id": "PARSE-1", "state": "published"}])
            manager = RunLifecycleProcessingManager(
                BaseLifecycle(), FakeProcessing(),
                SimpleNamespace(database=artifact_db), store)
            await manager.process_acquired_run("RUN-MISSING", actor="operator")
            with self.assertRaisesRegex(ProcessingLifecycleError, "parse_artifacts_not_published"):
                await manager.complete_human_review(
                    "RUN-MISSING", reviewer_id="reviewer", reason="check artifact integrity")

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
