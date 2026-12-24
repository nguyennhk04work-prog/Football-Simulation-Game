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

SCHEMA_MODULE = Path(__file__).parents[1] / "validate_artwork_schema.py"
SCHEMA_SPEC = importlib.util.spec_from_file_location("artwork_schema_validator", SCHEMA_MODULE)
SCHEMA_VALIDATOR = importlib.util.module_from_spec(SCHEMA_SPEC)
SCHEMA_SPEC.loader.exec_module(SCHEMA_VALIDATOR)
SCHEMA_PATH = Path(__file__).parents[3] / "schemas" / "card_seasons" / "artwork_asset.schema.json"


class ArtworkValidatorTests(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.root = Path(self.tmp.name)
        (self.root / "artwork").mkdir()
        png = b"\x89PNG\r\n\x1a\n" + b"\x00\x00\x00\x0dIHDR" + struct.pack(">II", 120, 180) + b"\x08\x06\x00\x00\x00"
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

    def test_metadata_passes_json_schema(self):
        metadata_path = self.root / "metadata.json"
        metadata_path.write_text(json.dumps(self.data), encoding="utf-8")
        self.assertEqual(SCHEMA_VALIDATOR.validate_schema(SCHEMA_PATH, metadata_path), [])

    def test_schema_rejects_unknown_metadata_property(self):
        schema = json.loads(SCHEMA_PATH.read_text(encoding="utf-8"))
        from jsonschema import Draft202012Validator, FormatChecker
        self.data["unexpected"] = True
        errors = list(Draft202012Validator(schema, format_checker=FormatChecker()).iter_errors(self.data))
        self.assertTrue(errors)


if __name__ == "__main__":
    unittest.main()
