import hashlib
import importlib.util
import json
import tempfile
import unittest
from pathlib import Path

from PIL import Image

MODULE = Path(__file__).parents[1] / "verify_artwork_benchmark_assets.py"
SPEC = importlib.util.spec_from_file_location("verify_artwork_benchmark_assets", MODULE)
VERIFIER = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(VERIFIER)


class ArtworkBenchmarkAssetTests(unittest.TestCase):
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory()
        self.addCleanup(self.temp.cleanup)
        self.root = Path(self.temp.name) / "assets"
        self.root.mkdir()
        self.image_path = self.root / "photos" / "player.png"
        self.image_path.parent.mkdir()
        Image.new("RGB", (19, 13), (20, 40, 60)).save(self.image_path, format="PNG")
        self.image_bytes = self.image_path.read_bytes()
        self.digest = hashlib.sha256(self.image_bytes).hexdigest()

    def sample(self, **overrides):
        result = {
            "candidateId": "candidate-001",
            "sourceImagePath": "photos/player.png",
            "sourceImageSha256": self.digest,
        }
        result.update(overrides)
        return result

    def test_verifies_hash_and_fully_decodes_image(self):
        result = VERIFIER.verify_sample_asset(self.root, self.sample())
        self.assertEqual(result["sourceImageSha256"], self.digest)
        self.assertEqual(result["format"], "PNG")
        self.assertEqual((result["width"], result["height"]), (19, 13))
        self.assertEqual(result["byteCount"], len(self.image_bytes))

    def test_rejects_hash_mismatch(self):
        with self.assertRaisesRegex(ValueError, "SHA-256 mismatch"):
            VERIFIER.verify_sample_asset(self.root, self.sample(sourceImageSha256="0" * 64))

    def test_rejects_missing_asset(self):
        with self.assertRaisesRegex(ValueError, "does not exist"):
            VERIFIER.verify_sample_asset(self.root, self.sample(sourceImagePath="missing.png"))

    def test_rejects_parent_traversal_and_absolute_paths(self):
        for path in ("../outside.png", "/tmp/outside.png"):
            with self.subTest(path=path), self.assertRaisesRegex(ValueError, "must not be absolute"):
                VERIFIER.verify_sample_asset(self.root, self.sample(sourceImagePath=path))

    def test_rejects_symlink_in_any_path_component(self):
        target = self.root / "real"
        target.mkdir()
        (target / "player.png").write_bytes(self.image_bytes)
        link = self.root / "linked"
        try:
            link.symlink_to(target, target_is_directory=True)
        except (OSError, NotImplementedError):
            self.skipTest("symlinks are not available on this platform")
        with self.assertRaisesRegex(ValueError, "symbolic links"):
            VERIFIER.verify_sample_asset(
                self.root, self.sample(sourceImagePath="linked/player.png")
            )

    def test_rejects_corrupt_image_even_when_hash_matches(self):
        corrupt = self.root / "corrupt.png"
        corrupt.write_bytes(b"not an image")
        sample = self.sample(
            sourceImagePath="corrupt.png",
            sourceImageSha256=hashlib.sha256(corrupt.read_bytes()).hexdigest(),
        )
        with self.assertRaisesRegex(ValueError, "cannot be fully decoded"):
            VERIFIER.verify_sample_asset(self.root, sample)

    def test_rejects_unsupported_image_format(self):
        gif = self.root / "animated.gif"
        Image.new("RGB", (2, 2)).save(gif, format="GIF")
        sample = self.sample(
            sourceImagePath="animated.gif",
            sourceImageSha256=hashlib.sha256(gif.read_bytes()).hexdigest(),
        )
        with self.assertRaisesRegex(ValueError, "unsupported source image format"):
            VERIFIER.verify_sample_asset(self.root, sample)

    def test_dataset_report_fails_closed_if_any_asset_is_invalid(self):
        data = {"datasetId": "pilot", "samples": [self.sample(), self.sample(candidateId="bad", sourceImagePath="absent.png")]}
        with self.assertRaisesRegex(ValueError, "asset verification failed"):
            VERIFIER.verify_dataset_assets(data, self.root)

    def test_dataset_report_counts_verified_assets(self):
        data = {"datasetId": "pilot", "samples": [self.sample()]}
        report = VERIFIER.verify_dataset_assets(data, self.root)
        self.assertEqual(report["verifiedAssetCount"], 1)
        self.assertEqual(report["totalBytes"], len(self.image_bytes))
        self.assertIn("not human adjudication", report["limitations"][2])


if __name__ == "__main__":
    unittest.main()
