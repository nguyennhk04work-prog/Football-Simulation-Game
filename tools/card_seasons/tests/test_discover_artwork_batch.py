import importlib.util
import json
import tempfile
import unittest
from pathlib import Path

MODULE = Path(__file__).parents[1] / "discover_artwork_batch.py"
SPEC = importlib.util.spec_from_file_location("art_batch", MODULE)
BATCH = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(BATCH)


class ArtworkBatchTests(unittest.TestCase):
    def test_invalid_target_is_reported_without_stopping_batch(self):
        with tempfile.TemporaryDirectory() as tmp:
            result = BATCH.run_batch([{"subjectName": "A", "subjectId": "a"},
                                     {"subjectName": "B", "subjectId": "b", "moment": "final"}],
                                    Path(tmp), providers=(), delay_seconds=0)
            self.assertEqual(result["targetCount"], 2)
            self.assertEqual(result["failedCount"], 1)
            self.assertEqual(result["completedCount"], 1)
            self.assertIn("moment", result["results"][0]["error"])

    def test_non_array_input_rejected(self):
        with self.assertRaisesRegex(ValueError, "JSON array"):
            BATCH.run_batch({}, Path("unused"), providers=())

    def test_resume_skips_successfully_completed_target(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            calls = []
            def fake_discover(name, sid, moment, season, asset_root, limit, providers, profile, variant):
                calls.append(sid)
                return {"subject": name, "moment": moment, "found": 0, "staged": []}
            targets = [{"subjectName": "Player A", "subjectId": "p-a", "moment": "Final"}]
            BATCH.run_batch(targets, root, providers=("commons",), delay_seconds=0,
                            discover_fn=fake_discover)
            result = BATCH.run_batch(targets, root, providers=("commons",), delay_seconds=0,
                                     resume=True, discover_fn=fake_discover)
            self.assertEqual(calls, ["p-a"])
            self.assertTrue(result["results"][0]["resumed"])

    def test_incremental_report_survives_later_failure(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            def fake_discover(name, sid, moment, season, asset_root, limit, providers, profile, variant):
                if sid == "p-b":
                    raise RuntimeError("provider temporarily unavailable")
                return {"subject": name, "moment": moment, "found": 0, "staged": []}
            targets = [
                {"subjectName": "A", "subjectId": "p-a", "moment": "Final"},
                {"subjectName": "B", "subjectId": "p-b", "moment": "Final"}
            ]
            result = BATCH.run_batch(targets, root, providers=("commons",), delay_seconds=0,
                                     discover_fn=fake_discover)
            saved = json.loads((root / "batch_discovery_report.json").read_text())
            self.assertEqual(result["failedCount"], 1)
            self.assertEqual(saved["failedCount"], 1)
            self.assertEqual(saved["completedCount"], 1)


    def test_resume_retries_when_target_moment_changes(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            calls = []
            def fake_discover(name, sid, moment, season, asset_root, limit, providers, profile, variant):
                calls.append(moment)
                return {"subject": name, "moment": moment, "found": 0, "staged": []}
            first = [{"subjectName": "Player A", "subjectId": "p-a", "moment": "Final 2011"}]
            changed = [{"subjectName": "Player A", "subjectId": "p-a", "moment": "Final 2015"}]
            BATCH.run_batch(first, root, providers=("commons",), delay_seconds=0, discover_fn=fake_discover)
            BATCH.run_batch(changed, root, providers=("commons",), delay_seconds=0,
                            resume=True, discover_fn=fake_discover)
            self.assertEqual(calls, ["Final 2011", "Final 2015"])

    def test_duplicate_canonical_subject_identity_is_rejected(self):
        with tempfile.TemporaryDirectory() as tmp:
            calls = []
            def fake_discover(name, sid, moment, season, asset_root, limit, providers, profile, variant):
                calls.append(sid)
                return {"found": 0, "staged": []}
            targets = [
                {"subjectName": "Player A", "subjectId": "p-a", "moment": "Final 2011"},
                {"subjectName": "Player A", "subjectId": "p-a", "moment": "Final 2015"}
            ]
            result = BATCH.run_batch(targets, Path(tmp), providers=("commons",), delay_seconds=0,
                                     discover_fn=fake_discover)
            self.assertEqual(calls, ["p-a"])
            self.assertIn("duplicate canonical subject identity", result["results"][1]["error"])
    def test_rejects_negative_or_excessive_delay(self):
        with tempfile.TemporaryDirectory() as tmp:
            with self.assertRaisesRegex(ValueError, "delay_seconds"):
                BATCH.run_batch([], Path(tmp), delay_seconds=-1)


if __name__ == "__main__":
    unittest.main()
