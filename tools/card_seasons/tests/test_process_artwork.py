import importlib.util
import tempfile
import unittest
from unittest import mock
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

    def test_contextual_publish_does_not_overwrite_concurrent_winner(self):
        output = self.root / "raced.png"
        winner = b"concurrent-winner"
        real_link = PROCESSOR.os.link

        def publish_winner_then_link(source, destination):
            Path(destination).write_bytes(winner)
            return real_link(source, destination)

        with mock.patch.object(PROCESSOR.os, "link", side_effect=publish_winner_then_link):
            with self.assertRaises(FileExistsError):
                PROCESSOR.process_contextual(self.root / "source.png", output, (0.1, 0.1, 0.5, 0.5))
        self.assertEqual(output.read_bytes(), winner)
        self.assertEqual(list(self.root.glob(".raced.png.*.tmp")), [])

    def test_contextual_crop_refuses_existing_output(self):
        output = self.root / "existing.png"
        original = b"keep-existing-output"
        output.write_bytes(original)
        with self.assertRaises(FileExistsError):
            PROCESSOR.process_contextual(self.root / "source.png", output, (0.1, 0.1, 0.5, 0.5))
        self.assertEqual(output.read_bytes(), original)

    def test_contextual_crop_refuses_source_as_output(self):
        original = (self.root / "source.png").read_bytes()
        with self.assertRaisesRegex(ValueError, "differ from source"):
            PROCESSOR.process_contextual(self.root / "source.png", self.root / "source.png", (0.1, 0.1, 0.5, 0.5))
        self.assertEqual((self.root / "source.png").read_bytes(), original)

    def test_cutout_publish_does_not_overwrite_concurrent_winner(self):
        output = self.root / "raced-cutout.png"
        winner = b"concurrent-winner"
        real_link = PROCESSOR.os.link

        def publish_winner_then_link(source, destination):
            Path(destination).write_bytes(winner)
            return real_link(source, destination)

        with mock.patch.object(PROCESSOR.os, "link", side_effect=publish_winner_then_link):
            with self.assertRaises(FileExistsError):
                PROCESSOR.process_cutout(self.root / "source.png", self.root / "mask.png", output)
        self.assertEqual(output.read_bytes(), winner)
        self.assertEqual(list(self.root.glob(".raced-cutout.png.*.tmp")), [])

    def test_cutout_refuses_existing_output(self):
        output = self.root / "existing-cutout.png"
        original = b"keep-existing-cutout"
        output.write_bytes(original)
        with self.assertRaises(FileExistsError):
            PROCESSOR.process_cutout(self.root / "source.png", self.root / "mask.png", output)
        self.assertEqual(output.read_bytes(), original)

    def test_cutout_refuses_source_as_output(self):
        original = (self.root / "source.png").read_bytes()
        with self.assertRaisesRegex(ValueError, "differ from source"):
            PROCESSOR.process_cutout(self.root / "source.png", self.root / "mask.png", self.root / "source.png")
        self.assertEqual((self.root / "source.png").read_bytes(), original)

    def test_cutout_refuses_reviewed_mask_as_output(self):
        original = (self.root / "mask.png").read_bytes()
        with self.assertRaisesRegex(ValueError, "differ from reviewed mask"):
            PROCESSOR.process_cutout(self.root / "source.png", self.root / "mask.png", self.root / "mask.png")
        self.assertEqual((self.root / "mask.png").read_bytes(), original)

    def test_contextual_crop_rejects_mismatched_output_extension(self):
        with self.assertRaisesRegex(ValueError, "extension must be .png or .webp"):
            PROCESSOR.process_contextual(self.root / "source.png", self.root / "crop.jpg", (0.1, 0.1, 0.5, 0.5))

    def test_contextual_crop_writes_webp_for_webp_extension(self):
        output = self.root / "crop.webp"
        PROCESSOR.process_contextual(self.root / "source.png", output, (0.1, 0.1, 0.5, 0.5))
        with Image.open(output) as image:
            self.assertEqual(image.format, "WEBP")

    def test_cutout_rejects_non_png_output_extension(self):
        with self.assertRaisesRegex(ValueError, "extension must be .png"):
            PROCESSOR.process_cutout(self.root / "source.png", self.root / "mask.png", self.root / "cutout.jpg")


if __name__ == '__main__':
    unittest.main()

