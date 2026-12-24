import importlib.util
import json
import struct
import tempfile
import unittest
from pathlib import Path

MODULE = Path(__file__).parents[1] / "validate_artwork_asset.py"
SPEC = importlib.util.spec_from_file_location("artwork_validator", MODULE)
VALIDATOR = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(VALIDATOR)

class ArtworkValidatorTests(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.root = Path(self.tmp.name)
        (self.root / "artwork").mkdir()
        # Minimal PNG header carrying dimensions; validator intentionally checks header only.
        png = b"\\x89PNG\\r\\n\\x1a\\n" + b"\\x00\\x00\\x00\\x0dIHDR" + struct.pack(">II", 120, 180) + b"\\x08\\x06\\x00\\x00\\x00"
        (self.root / "artwork" / "test.png").write_bytes(png)
        self.data = {
            "schemaVersion": "1.0.0", "assetId": "player-photo-001", "revision": 1,
            "assetKind": "player_photo",
            "subject": {"subjectType": "player", "subjectId": "player-001"},
            "source": {"sourceUrl": None, "sourceLabel": None},
            "file": {"path": "artwork/test.png", "format": "png", "width": 120, "height": 180, "colorSpace": "sRGB"},
            "composition": {"focalPoint": {"x": 0.5, "y": 0.4}, "cropRect": {"x": 0, "y": 0, "width": 1, "height": 1}},
            "validation": {"sourceIdentityReviewed": False, "momentReviewed": False, "doc095Reviewed": False, "visualQaPassed": False},
            "status": "candidate"
        }

    def tearDown(self):
        self.tmp.cleanup()

    def test_valid_candidate_passes_with_source_warning(self):
        errors, warnings = VALIDATOR.validate(self.data, self.root)
        self.assertEqual(errors, [])
        self.assertTrue(any("source reference absent" in x for x in warnings))

    def test_crop_out_of_bounds_fails(self):
        self.data["composition"]["cropRect"]["x"] = 0.8
        errors, _ = VALIDATOR.validate(self.data, self.root)
        self.assertTrue(any("exceeds image bounds" in x for x in errors))

    def test_approved_requires_all_reviews(self):
        self.data["status"] = "approved_for_prototype"
        errors, _ = VALIDATOR.validate(self.data, self.root)
        self.assertTrue(any("requires validation" in x for x in errors))

    def test_wrong_subject_type_fails(self):
        self.data["subject"]["subjectType"] = "manager"
        errors, _ = VALIDATOR.validate(self.data, self.root)
        self.assertTrue(any("incompatible" in x for x in errors))

if __name__ == "__main__":
    unittest.main()
