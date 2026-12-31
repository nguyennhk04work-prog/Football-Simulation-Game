import importlib.util
import tempfile
import unittest
from pathlib import Path
from PIL import Image

MODULE = Path(__file__).parents[1] / "propose_artwork_mask.py"
SPEC = importlib.util.spec_from_file_location("propose_artwork_mask", MODULE)
PROPOSER = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(PROPOSER)


class MaskProposalPolicyTests(unittest.TestCase):
    def test_only_local_models_are_allowlisted(self):
        self.assertIn("u2net_human_seg", PROPOSER.ALLOWED_MODELS)
        self.assertNotIn("withoutbg", PROPOSER.ALLOWED_MODELS)
        self.assertNotIn("cloud", PROPOSER.ALLOWED_MODELS)

    def test_model_allowlist_is_explicit(self):
        self.assertEqual(
            PROPOSER.ALLOWED_MODELS,
            {"u2net_human_seg", "u2net", "u2netp", "isnet-general-use"}
        )

    def test_output_path_rejects_source_alias(self):
        with tempfile.TemporaryDirectory() as tmp:
            source = Path(tmp) / "source.png"
            Image.new("RGB", (8, 8)).save(source)
            with self.assertRaisesRegex(ValueError, "must not overwrite source"):
                PROPOSER.validate_output_path(source, source)

    def test_output_path_refuses_existing_mask_without_modifying_it(self):
        with tempfile.TemporaryDirectory() as tmp:
            source = Path(tmp) / "source.png"
            output = Path(tmp) / "mask.png"
            Image.new("RGB", (8, 8)).save(source)
            output.write_bytes(b"reviewed mask must survive")
            with self.assertRaises(FileExistsError):
                PROPOSER.validate_output_path(source, output)
            self.assertEqual(output.read_bytes(), b"reviewed mask must survive")

    def test_output_path_rejects_symlink(self):
        with tempfile.TemporaryDirectory() as tmp:
            source = Path(tmp) / "source.png"
            target = Path(tmp) / "target.png"
            link = Path(tmp) / "mask.png"
            Image.new("RGB", (8, 8)).save(source)
            target.write_bytes(b"preserve")
            try:
                link.symlink_to(target)
            except (OSError, NotImplementedError):
                self.skipTest("symlinks are not available on this platform")
            with self.assertRaisesRegex(ValueError, "symbolic link"):
                PROPOSER.validate_output_path(source, link)
            self.assertEqual(target.read_bytes(), b"preserve")

    def test_atomic_mask_writer_creates_decodable_grayscale_png(self):
        with tempfile.TemporaryDirectory() as tmp:
            output = Path(tmp) / "nested" / "mask.png"
            mask = Image.new("L", (13, 17), 127)
            PROPOSER.save_mask_exclusive(mask, output)
            with Image.open(output) as decoded:
                decoded.load()
                self.assertEqual(decoded.mode, "L")
                self.assertEqual(decoded.size, (13, 17))
            self.assertEqual(list(output.parent.glob(".mask.png.*.tmp")), [])

    def test_atomic_mask_writer_never_overwrites_existing_file(self):
        with tempfile.TemporaryDirectory() as tmp:
            output = Path(tmp) / "mask.png"
            output.write_bytes(b"human reviewed mask")
            with self.assertRaises(FileExistsError):
                PROPOSER.save_mask_exclusive(Image.new("L", (2, 2)), output)
            self.assertEqual(output.read_bytes(), b"human reviewed mask")


if __name__ == "__main__":
    unittest.main()
