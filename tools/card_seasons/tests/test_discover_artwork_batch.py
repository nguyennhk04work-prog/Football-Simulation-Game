import importlib.util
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
                                     Path(tmp), providers=())
            self.assertEqual(result["targetCount"], 2)
            self.assertEqual(result["failedCount"], 1)
            self.assertEqual(result["completedCount"], 1)
            self.assertIn("moment", result["results"][0]["error"])

    def test_non_array_input_rejected(self):
        with self.assertRaisesRegex(ValueError, "JSON array"):
            BATCH.run_batch({}, Path("unused"), providers=())

    def test_non_object_target_is_reported_and_batch_continues(self):
        with tempfile.TemporaryDirectory() as tmp:
            result = BATCH.run_batch([None, "not-an-object", 7,
                                      {"subjectName": "B", "subjectId": "b", "moment": "final"}],
                                     Path(tmp), providers=())
            self.assertEqual(result["targetCount"], 4)
            self.assertEqual(result["failedCount"], 3)
            self.assertEqual(result["completedCount"], 1)
            self.assertEqual(result["results"][0]["error"], "target must be a JSON object")
            self.assertEqual(result["results"][1]["error"], "target must be a JSON object")
            self.assertEqual(result["results"][2]["error"], "target must be a JSON object")


    def test_invalid_subject_type_is_reported_and_batch_continues(self):
        with tempfile.TemporaryDirectory() as tmp:
            result = BATCH.run_batch([
                {"subjectName": "A", "subjectId": "a", "moment": "final", "subjectType": ["player"]},
                {"subjectName": "B", "subjectId": "b", "moment": "final"}
            ], Path(tmp), providers=())
            self.assertEqual(result["failedCount"], 1)
            self.assertEqual(result["completedCount"], 1)
            self.assertIn("subjectType", result["results"][0]["error"])

    def test_target_exception_does_not_abort_later_targets(self):
        from unittest.mock import patch
        with tempfile.TemporaryDirectory() as tmp:
            good_result = {"staged": [], "found": 0}
            with patch.object(BATCH, "discover", side_effect=[RuntimeError("provider failed"), good_result]):
                result = BATCH.run_batch([
                    {"subjectName": "A", "subjectId": "a", "moment": "final"},
                    {"subjectName": "B", "subjectId": "b", "moment": "final"}
                ], Path(tmp), providers=("commons",))
            self.assertEqual(result["targetCount"], 2)
            self.assertEqual(result["failedCount"], 1)
            self.assertEqual(result["completedCount"], 1)
            self.assertIn("provider failed", result["results"][0]["error"])
            self.assertEqual(result["results"][1]["subjectType"], "player")

    def test_optional_mapping_fields_must_be_strings(self):
        with tempfile.TemporaryDirectory() as tmp:
            result = BATCH.run_batch([
                {"subjectName": "A", "subjectId": "a", "moment": "final", "seasonProfileId": ["bad"]},
                {"subjectName": "B", "subjectId": "b", "moment": "final"}
            ], Path(tmp), providers=())
            self.assertEqual(result["failedCount"], 1)
            self.assertEqual(result["completedCount"], 1)
            self.assertIn("seasonProfileId", result["results"][0]["error"])

    def test_subject_metadata_rewrite_is_atomic_and_preserves_manager_type(self):
        import json
        from unittest.mock import patch
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            metadata_path = root / "candidate" / "metadata.json"
            metadata_path.parent.mkdir()
            metadata_path.write_text(json.dumps({
                "assetKind": "player_photo",
                "subject": {"subjectType": "player"}
            }))
            mocked_result = {"staged": [{"metadata": str(metadata_path)}], "found": 1}
            target = {"subjectName": "Manager", "subjectId": "manager-1",
                      "moment": "touchline", "subjectType": "manager"}
            with patch.object(BATCH, "discover", return_value=mocked_result):
                result = BATCH.run_batch([target], root, providers=("commons",))
            updated = json.loads(metadata_path.read_text())
            self.assertEqual(updated["assetKind"], "manager_photo")
            self.assertEqual(updated["subject"]["subjectType"], "manager")
            self.assertEqual(result["completedCount"], 1)
            self.assertEqual(list(metadata_path.parent.glob(".metadata.json.*.tmp")), [])

    def test_each_batch_report_is_written_to_a_unique_file(self):
        with tempfile.TemporaryDirectory() as tmp:
            first = BATCH.write_batch_report(Path(tmp), {"run": 1})
            second = BATCH.write_batch_report(Path(tmp), {"run": 2})
            self.assertNotEqual(first, second)
            self.assertTrue(first.is_file())
            self.assertTrue(second.is_file())
            import json
            self.assertEqual(json.loads(first.read_text())["run"], 1)
            self.assertEqual(json.loads(second.read_text())["run"], 2)
            self.assertEqual(list(first.parent.glob(".*.tmp")), [])

    def test_batch_report_publication_failure_leaves_no_partial_report(self):
        from unittest.mock import patch
        with tempfile.TemporaryDirectory() as tmp:
            with patch.object(BATCH.os, "link", side_effect=OSError("simulated publish failure")):
                with self.assertRaisesRegex(OSError, "simulated publish failure"):
                    BATCH.write_batch_report(Path(tmp), {"run": "incomplete"})
            report_dir = Path(tmp) / "reports"
            self.assertEqual(list(report_dir.glob("batch_discovery_report_*.json")), [])
            self.assertEqual(list(report_dir.glob(".*.tmp")), [])


if __name__ == "__main__":
    unittest.main()
