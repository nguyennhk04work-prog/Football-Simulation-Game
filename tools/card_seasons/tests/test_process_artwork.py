import importlib.util
import tempfile
import unittest
from pathlib import Path
from PIL import Image

MODULE = Path(__file__).parents[1] / "process_artwork.py"
SPEC = importlib.util.spec_from_file_location("process_artwork", MODULE)
PROCESSOR = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(PROCESSOR)


class ArtworkProcessorTests(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.root = Path(self.tmp.name)
        Image.new("RGB", (20, 30), (20, 40, 60)).save(self.root / "source.png")
        mask = Image.new("L", (20, 30), 0)
        for y in range(5, 25):
            for x in range(5, 15):
                mask.putpixel((x, y), 255)
        mask.save(self.root / "mask.png")

    def tearDown(self):
        self.tmp.cleanup()

    def test_cutout_uses_supplied_mask_and_preserves_alpha(self):
        output = self.root / "out" / "cutout.png"
        PROCESSOR.process_cutout(self.root / "source.png", self.root / "mask.png", output)
        with Image.open(output) as image:
            self.assertEqual(image.mode, "RGBA")
            self.assertEqual(image.getchannel("A").getextrema(), (0, 255))

    def test_cutout_rejects_wrong_mask_dimensions(self):
        Image.new("L", (2, 2), 255).save(self.root / "bad.png")
        with self.assertRaises(ValueError):
            PROCESSOR.process_cutout(self.root / "source.png", self.root / "bad.png", self.root / "bad-out.png")

    def test_contextual_crop_preserves_group_pixels(self):
        output = self.root / "crop.png"
        size = PROCESSOR.process_contextual(self.root / "source.png", output, (0.1, 0.1, 0.5, 0.5))
        self.assertEqual(size, (10, 15))
        with Image.open(output) as image:
            self.assertEqual(image.getpixel((0, 0)), (20, 40, 60))

    def test_contextual_crop_rejects_out_of_bounds(self):
        with self.assertRaises(ValueError):
            PROCESSOR.process_contextual(self.root / "source.png", self.root / "bad.png", (0.8, 0.8, 0.5, 0.5))


if __name__ == '__main__':\n    unittest.main()\n
