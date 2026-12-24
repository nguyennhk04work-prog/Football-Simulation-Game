import hashlib
import importlib.util
import json
import tempfile
import unittest
from pathlib import Path
from PIL import Image

MODULE = Path(__file__).parents[1] / "generate_artwork_renditions.py"
SPEC = importlib.util.spec_from_file_location("renditions", MODULE)
RENDITIONS = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(RENDITIONS)


class ArtworkRenditionTests(unittest.TestCase):
    def make_asset(self, root):
        source_dir = root / "master"
        source_dir.mkdir()
        source = source_dir / "source.png"
        image = Image.new("RGB", (1200, 1800), (42, 87, 129))
        image.save(source)
        metadata = {
            "assetId": "player-test-001",
            "file": {"path": "master/source.png"},
            "composition": {"mode": "contextual_group", "cropRect": {"x": 0, "y": 0, "width": 1, "height": 1},
                            "focalPoint": {"x": 0.5, "y": 0.4}}
        }
        path = root / "metadata.json"
        path.write_text(json.dumps(metadata))
        return source, path

    def test_generates_three_renditions_and_preserves_master(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            source, metadata = self.make_asset(root)
            before = hashlib.sha256(source.read_bytes()).hexdigest()
            manifest = RENDITIONS.generate(metadata, root)
            self.assertEqual([x["name"] for x in manifest["renditions"]], ["thumbnail", "card", "hero"])
            self.assertEqual(hashlib.sha256(source.read_bytes()).hexdigest(), before)
            self.assertTrue(manifest["sourcePreserved"])
            for item in manifest["renditions"]:
                self.assertTrue((root / "renditions" / item["path"]).is_file())

    def test_output_is_deterministic(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            _, metadata = self.make_asset(root)
            first = RENDITIONS.generate(metadata, root)
            hashes1 = [x["checksumSha256"] for x in first["renditions"]]
            second = RENDITIONS.generate(metadata, root)
            hashes2 = [x["checksumSha256"] for x in second["renditions"]]
            self.assertEqual(hashes1, hashes2)


    def test_isolated_cutout_preserves_transparent_alpha_as_png(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            source_dir = root / "master"
            source_dir.mkdir()
            source = source_dir / "cutout.png"
            image = Image.new("RGBA", (1200, 1800), (200, 20, 30, 255))
            for px in range(500, 700):
                for py in range(800, 1000):
                    image.putpixel((px, py), (200, 20, 30, 0))
            image.save(source)
            metadata = root / "metadata.json"
            metadata.write_text(json.dumps({
                "assetId": "player-cutout-001",
                "file": {"path": "master/cutout.png"},
                "composition": {"mode": "isolated_cutout",
                    "cropRect": {"x": 0, "y": 0, "width": 1, "height": 1},
                    "focalPoint": {"x": 0.5, "y": 0.4}}
            }))
            manifest = RENDITIONS.generate(metadata, root)
            self.assertTrue(manifest["alphaPreserved"])
            self.assertEqual(manifest["compositionMode"], "isolated_cutout")
            for item in manifest["renditions"]:
                self.assertEqual(item["format"], "png")
                with Image.open(root / "renditions" / item["path"]) as rendered:
                    self.assertEqual(rendered.mode, "RGBA")
                    self.assertEqual(rendered.getchannel("A").getextrema()[0], 0)

    def test_isolated_cutout_rejects_opaque_source(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            source_dir = root / "master"
            source_dir.mkdir()
            Image.new("RGB", (1200, 1800), (20, 30, 40)).save(source_dir / "opaque.jpg")
            metadata = root / "metadata.json"
            metadata.write_text(json.dumps({
                "assetId": "opaque-cutout",
                "file": {"path": "master/opaque.jpg"},
                "composition": {"mode": "isolated_cutout",
                    "cropRect": {"x": 0, "y": 0, "width": 1, "height": 1},
                    "focalPoint": {"x": 0.5, "y": 0.5}}
            }))
            with self.assertRaisesRegex(ValueError, "alpha channel"):
                RENDITIONS.generate(metadata, root)

    def test_rejects_path_escape(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            _, metadata = self.make_asset(root)
            data = json.loads(metadata.read_text())
            data["file"]["path"] = "../outside.png"
            metadata.write_text(json.dumps(data))
            with self.assertRaisesRegex(ValueError, "escapes"):
                RENDITIONS.generate(metadata, root)

    def test_rejects_invalid_crop(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            _, metadata = self.make_asset(root)
            data = json.loads(metadata.read_text())
            data["composition"]["cropRect"]["width"] = 2
            metadata.write_text(json.dumps(data))
            with self.assertRaisesRegex(ValueError, "cropRect"):
                RENDITIONS.generate(metadata, root)


if __name__ == "__main__":
    unittest.main()
