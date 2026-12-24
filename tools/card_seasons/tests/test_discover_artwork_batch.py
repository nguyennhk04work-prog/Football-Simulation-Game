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


if __name__ == "__main__":
    unittest.main()
