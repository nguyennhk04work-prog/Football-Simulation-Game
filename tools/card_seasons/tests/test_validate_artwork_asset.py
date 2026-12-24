import importlib.util
import json
import tempfile
import unittest
from pathlib import Path

from PIL import Image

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
        Image.new("RGB", (120, 180), (30, 80, 120)).save(self.root / "artwork" / "test.png")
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

    def test_contextual_group_candidate_is_allowed(self):
        self.data["composition"]["mode"] = "contextual_group"
        errors, _ = VALIDATOR.validate(self.data, self.root)
        self.assertEqual(errors, [])

    def test_approved_contextual_group_requires_visual_priority_review(self):
        self.data["composition"]["mode"] = "contextual_group"
        self.data["status"] = "approved_for_prototype"
        self.data["validation"].update({
            "sourceIdentityReviewed": True,
            "momentReviewed": True,
            "doc095Reviewed": True,
            "visualQaPassed": True
        })
        errors, _ = VALIDATOR.validate(self.data, self.root)
        self.assertTrue(any("primarySubjectDominant" in x for x in errors))
        self.assertTrue(any("supportingPeopleRelevant" in x for x in errors))
        self.data["validation"].update({
            "primarySubjectDominant": True,
            "supportingPeopleRelevant": True
        })
        errors, _ = VALIDATOR.validate(self.data, self.root)
        self.assertEqual(errors, [])

    def test_invalid_composition_mode_fails(self):
        self.data["composition"]["mode"] = "crowded"
        errors, _ = VALIDATOR.validate(self.data, self.root)
        self.assertTrue(any("composition.mode" in x for x in errors))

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

    def test_jpeg_is_fully_decoded(self):
        path = self.root / "artwork" / "photo.jpg"
        Image.new("RGB", (64, 96), (200, 20, 10)).save(path, quality=90)
        facts = VALIDATOR.inspect_image(path)
        self.assertEqual(facts["format"], "jpeg")
        self.assertEqual((facts["width"], facts["height"]), (64, 96))

    def test_declared_dimensions_must_match_binary(self):
        self.data["file"]["width"] = 999
        errors, _ = VALIDATOR.validate(self.data, self.root)
        self.assertTrue(any("declared dimensions do not match decoded image" in x for x in errors))

    def test_extension_must_match_binary_format(self):
        path = self.root / "artwork" / "mislabelled.jpg"
        Image.new("RGB", (20, 20)).save(path, format="PNG")
        self.data["file"].update({"path": "artwork/mislabelled.jpg", "format": "jpeg", "width": 20, "height": 20})
        errors, _ = VALIDATOR.validate(self.data, self.root)
        self.assertTrue(any("binary image format does not match file extension" in x for x in errors))

    def test_corrupt_image_is_rejected(self):
        path = self.root / "artwork" / "broken.png"
        path.write_bytes(b"not an image")
        self.data["file"].update({"path": "artwork/broken.png", "format": "png"})
        errors, _ = VALIDATOR.validate(self.data, self.root)
        self.assertTrue(any("cannot be fully decoded" in x for x in errors))

    def test_transparency_is_reported(self):
        path = self.root / "artwork" / "alpha.png"
        Image.new("RGBA", (120, 180), (30, 80, 120, 100)).save(path)
        self.data["file"].update({"path": "artwork/alpha.png", "format": "png"})
        errors, warnings = VALIDATOR.validate(self.data, self.root)
        self.assertEqual(errors, [])
        self.assertTrue(any("transparency" in x for x in warnings))


if __name__ == "__main__":
    unittest.main()
