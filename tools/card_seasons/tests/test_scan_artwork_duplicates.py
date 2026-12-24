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


    def test_bk_tree_matches_brute_force_hamming_search(self):
        values = [0, 1, 3, 7, 15, 31, 63, 127, 255, 1023, 65535]
        tree = DUPLICATES.BKTree()
        for value in values:
            tree.add(value, value)
        for query in (0, 5, 42, 100, 65535):
            for radius in (0, 1, 3, 6):
                indexed = {(distance, payload) for distance, payload in tree.search(query, radius)}
                expected = {
                    (DUPLICATES.hamming_distance(query, value), value)
                    for value in values
                    if DUPLICATES.hamming_distance(query, value) <= radius
                }
                self.assertEqual(indexed, expected)


if __name__ == "__main__":
    unittest.main()
