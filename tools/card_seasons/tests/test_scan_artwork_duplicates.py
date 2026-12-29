import importlib.util
import tempfile
import unittest
from pathlib import Path

from PIL import Image, ImageDraw

MODULE = Path(__file__).parents[1] / "scan_artwork_duplicates.py"
SPEC = importlib.util.spec_from_file_location("artwork_duplicates", MODULE)
DUPLICATES = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(DUPLICATES)


class ArtworkDuplicateTests(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.root = Path(self.tmp.name)

    def tearDown(self):
        self.tmp.cleanup()

    def make_image(self, name, color, marker=False):
        image = Image.new("RGB", (96, 96), color)
        if marker:
            draw = ImageDraw.Draw(image)
            draw.rectangle((20, 20, 70, 70), fill=(240, 240, 240))
        path = self.root / name
        image.save(path)
        return path

    def test_exact_duplicates_are_grouped_by_sha256(self):
        first = self.make_image("one.png", (30, 60, 90))
        (self.root / "copy.png").write_bytes(first.read_bytes())
        report = DUPLICATES.scan(self.root)
        self.assertEqual(report["exactDuplicates"], [["copy.png", "one.png"]])

    def test_similar_images_are_reported_as_candidates(self):
        self.make_image("one.png", (30, 60, 90), marker=True)
        self.make_image("two.png", (31, 60, 90), marker=True)
        report = DUPLICATES.scan(self.root, threshold=8)
        self.assertEqual(len(report["perceptualCandidates"]), 1)

    def test_different_images_are_not_exact_duplicates(self):
        self.make_image("one.png", (0, 0, 0))
        self.make_image("two.png", (255, 255, 255))
        report = DUPLICATES.scan(self.root, threshold=0)
        self.assertEqual(report["exactDuplicates"], [])

    def test_invalid_images_are_reported(self):
        (self.root / "broken.png").write_bytes(b"bad")
        report = DUPLICATES.scan(self.root)
        self.assertEqual(len(report["errors"]), 1)

    def test_symlink_to_image_outside_root_is_rejected(self):
        with tempfile.TemporaryDirectory() as external_tmp:
            external = Path(external_tmp) / "outside.png"
            Image.new("RGB", (16, 16), (10, 20, 30)).save(external)
            link = self.root / "linked.png"
            try:
                link.symlink_to(external)
            except (OSError, NotImplementedError):
                self.skipTest("symlinks are not available on this platform")
            report = DUPLICATES.scan(self.root)
            self.assertEqual(report["scanned"], 1)
            self.assertEqual(report["decoded"], 0)
            self.assertEqual(len(report["errors"]), 1)
            self.assertEqual(report["errors"][0]["path"], "linked.png")
            self.assertIn("outside artwork root", report["errors"][0]["error"])


if __name__ == "__main__":
    unittest.main()
