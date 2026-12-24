import importlib.util
import tempfile
import unittest
from pathlib import Path
from PIL import Image

MODULE = Path(__file__).resolve().parents[1] / "analyze_artwork_quality.py"
SPEC = importlib.util.spec_from_file_location("quality", MODULE)
QUALITY = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(QUALITY)


class ArtworkQualityTests(unittest.TestCase):
    def test_quality_report_is_diagnostic_only(self):
        with tempfile.TemporaryDirectory() as temp:
            path = Path(temp) / "photo.png"
            Image.new("RGB", (1200, 1800), (90, 110, 130)).save(path)
            result = QUALITY.analyze_image(path)
            self.assertEqual(result["dimensions"], {"width": 1200, "height": 1800})
            self.assertTrue(result["reviewRequired"])
            self.assertFalse(result["identityVerified"])
            self.assertFalse(result["momentVerified"])
            self.assertFalse(result["approvalGranted"])
            self.assertIn("low_edge_detail_or_possible_soft_focus", result["warnings"])

    def test_detects_small_resolution_and_transparency(self):
        with tempfile.TemporaryDirectory() as temp:
            path = Path(temp) / "cutout.png"
            image = Image.new("RGBA", (120, 180), (255, 0, 0, 255))
            image.putpixel((0, 0), (255, 0, 0, 0))
            image.save(path)
            result = QUALITY.analyze_image(path)
            self.assertIn("low_resolution_for_card_rendition", result["warnings"])
            self.assertIn("source_contains_transparency", result["observations"])
            self.assertGreater(result["metrics"]["transparentPixelRatio"], 0)

    def test_rejects_metadata_path_escape(self):
        with tempfile.TemporaryDirectory() as temp:
            root = Path(temp)
            outside = root.parent / "metadata-outside.json"
            outside.write_text("{}")
            with self.assertRaisesRegex(ValueError, "inside asset root"):
                QUALITY.analyze_metadata(outside, root)

    def test_metadata_report_preserves_identity_mapping(self):
        import json
        with tempfile.TemporaryDirectory() as temp:
            root = Path(temp)
            image_dir = root / "master"
            image_dir.mkdir()
            Image.new("RGB", (900, 1350), (120, 90, 70)).save(image_dir / "photo.jpg")
            metadata = root / "metadata.json"
            metadata.write_text(json.dumps({
                "assetId": "asset-1",
                "file": {"path": "master/photo.jpg"},
                "composition": {"mode": "contextual_group"},
                "subject": {"subjectId": "player-1", "seasonProfileId": "profile-1",
                            "cardVariantId": "variant-1"}
            }))
            result = QUALITY.analyze_metadata(metadata, root)
            self.assertEqual(result["assetId"], "asset-1")
            self.assertEqual(result["compositionMode"], "contextual_group")
            self.assertEqual(result["subjectId"], "player-1")
            self.assertEqual(result["seasonProfileId"], "profile-1")
            self.assertEqual(result["cardVariantId"], "variant-1")


if __name__ == "__main__":
    unittest.main()
