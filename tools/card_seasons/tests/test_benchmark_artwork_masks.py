import importlib.util
import json
import unittest
from pathlib import Path
from tempfile import TemporaryDirectory
from PIL import Image, ImageDraw

MODULE = Path(__file__).resolve().parents[1] / "benchmark_artwork_masks.py"
SPEC = importlib.util.spec_from_file_location("mask_benchmark", MODULE)
BENCH = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(BENCH)

class MaskBenchmarkTests(unittest.TestCase):
    def _mask(self, path, box):
        image = Image.new("L", (64, 64), 0)
        ImageDraw.Draw(image).rectangle(box, fill=255)
        image.save(path)

    def test_identical_masks_score_one(self):
        with TemporaryDirectory() as temp:
            p, r = Path(temp)/"p.png", Path(temp)/"r.png"
            self._mask(p, (10, 10, 40, 50)); self._mask(r, (10, 10, 40, 50))
            result = BENCH.evaluate_pair(p, r)
            self.assertEqual(result["intersectionOverUnion"], 1.0)
            self.assertEqual(result["pixelF1"], 1.0)
            self.assertEqual(result["boundaryF1"], 1.0)

    def test_shifted_mask_scores_below_one(self):
        with TemporaryDirectory() as temp:
            p, r = Path(temp)/"p.png", Path(temp)/"r.png"
            self._mask(p, (16, 10, 46, 50)); self._mask(r, (10, 10, 40, 50))
            result = BENCH.evaluate_pair(p, r)
            self.assertLess(result["intersectionOverUnion"], 1.0)
            self.assertLess(result["boundaryF1"], 1.0)

    def test_dimension_mismatch_rejected(self):
        with TemporaryDirectory() as temp:
            p, r = Path(temp)/"p.png", Path(temp)/"r.png"
            Image.new("L", (64,64), 255).save(p); Image.new("L", (32,32), 255).save(r)
            with self.assertRaisesRegex(ValueError, "dimensions differ"):
                BENCH.evaluate_pair(p, r)

    def test_manifest_aggregates_categories_and_never_approves(self):
        with TemporaryDirectory() as temp:
            root = Path(temp)
            self._mask(root/"pred.png", (10,10,40,50)); self._mask(root/"ref.png", (10,10,40,50))
            manifest = root/"manifest.jsonl"
            manifest.write_text(json.dumps({"assetId":"p1","predictedMask":"pred.png","referenceMask":"ref.png","category":"hair"})+"\n", encoding="utf-8")
            report = BENCH.run_benchmark(root, "manifest.jsonl")
            self.assertEqual(report["sampleCount"], 1)
            self.assertEqual(report["byCategory"]["hair"]["sampleCount"], 1)
            self.assertFalse(report["approvalGranted"])
            self.assertTrue(report["humanReviewRequired"])

    def test_manifest_rejects_path_escape(self):
        with TemporaryDirectory() as temp:
            root = Path(temp)
            manifest = root/"manifest.jsonl"
            manifest.write_text(json.dumps({"assetId":"p1","predictedMask":"../outside.png","referenceMask":"ref.png","category":"hair"}), encoding="utf-8")
            with self.assertRaisesRegex(ValueError, "path escapes"):
                BENCH.run_benchmark(root, "manifest.jsonl")

if __name__ == "__main__":
    unittest.main()
