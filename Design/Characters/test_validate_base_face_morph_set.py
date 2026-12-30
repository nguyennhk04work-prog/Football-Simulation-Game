import json
import unittest
from pathlib import Path

from validate_base_face_morph_set import validate_manifest


ROOT = Path(__file__).resolve().parent
SCHEMA = json.loads((ROOT / "base_face_morph_set.schema.json").read_text(encoding="utf-8"))


def valid_manifest():
    return {
        "schemaVersion": "0.1.0",
        "status": "CANDIDATE_ONLY",
        "baseMesh": {
            "meshId": "fictional-head-blockout-candidate",
            "revision": 1,
            "topologyRevision": 1,
            "coordinateSpace": "NORMALIZED_HEAD_LOCAL",
            "unitConvention": "ENGINE_INDEPENDENT_UNIT"
        },
        "neutralReference": {"pose": "NEUTRAL", "expression": "NEUTRAL", "gaze": "FORWARD"},
        "landmarks": [
            {"id": group + "-ref", "group": group,
             "normalizedPosition": [0.0, 0.0, 0.0],
             "normalizedAgainst": "NEUTRAL_HEAD_BOUNDS"}
            for group in ("cranial", "orbital", "nose", "midface", "mouth", "lower_face", "ears", "neck")
        ],
        "morphSet": {
            "revision": 1,
            "targets": [
                {"id": "jaw-width", "group": "lower_face", "semanticClass": "IDENTITY_SHAPE",
                 "controlType": "MORPH_TARGET", "range": {"minimum": -1.0, "maximum": 1.0},
                 "units": "NORMALIZED_WEIGHT", "compatibleWith": ["jaw-angle"],
                 "incompatibleWith": []},
                {"id": "jaw-angle", "group": "lower_face", "semanticClass": "IDENTITY_SHAPE",
                 "controlType": "MORPH_TARGET", "range": {"minimum": -1.0, "maximum": 1.0},
                 "units": "NORMALIZED_WEIGHT", "compatibleWith": ["jaw-width"],
                 "incompatibleWith": []},
                {"id": "blink", "group": "expression", "semanticClass": "EXPRESSION_ANIMATION",
                 "controlType": "RIG_CONTROL", "range": {"minimum": 0.0, "maximum": 1.0},
                 "units": "NORMALIZED_WEIGHT", "compatibleWith": [],
                 "incompatibleWith": []}
            ]
        },
        "captureSet": {
            "views": ["FRONTAL", "THREE_QUARTER_LEFT", "THREE_QUARTER_RIGHT", "PROFILE_LEFT", "PROFILE_RIGHT"],
            "states": ["NEUTRAL", "BLINK_CLOSED", "GAZE_LEFT", "GAZE_RIGHT", "JAW_OPEN", "COMBINED_STRESS"]
        },
        "provenance": {"authoringSource": "ARTIST_AUTHORED", "authorId": "artist-candidate-01",
                       "sourceRevision": "blockout-r1"},
        "reviewDisposition": "HOLD_FOR_EVIDENCE"
    }


class BaseFaceMorphManifestTests(unittest.TestCase):
    def test_valid_candidate_manifest_passes(self):
        self.assertEqual(validate_manifest(valid_manifest(), SCHEMA), [])

    def test_identity_and_expression_controls_cannot_be_mixed(self):
        manifest = valid_manifest()
        manifest["morphSet"]["targets"][0]["group"] = "expression"
        self.assertTrue(any("identity shape must be" in e for e in validate_manifest(manifest, SCHEMA)))

    def test_duplicate_landmark_and_morph_ids_are_rejected(self):
        manifest = valid_manifest()
        manifest["landmarks"][1]["id"] = manifest["landmarks"][0]["id"]
        manifest["morphSet"]["targets"][1]["id"] = manifest["morphSet"]["targets"][0]["id"]
        errors = validate_manifest(manifest, SCHEMA)
        self.assertTrue(any("landmark IDs must be unique" in e for e in errors))
        self.assertTrue(any("morph target IDs must be unique" in e for e in errors))

    def test_unknown_compatibility_reference_is_rejected(self):
        manifest = valid_manifest()
        manifest["morphSet"]["targets"][0]["compatibleWith"] = ["not-a-target"]
        self.assertTrue(any("unknown compatibility references" in e
                            for e in validate_manifest(manifest, SCHEMA)))

    def test_demographic_or_unknown_fields_are_rejected(self):
        manifest = valid_manifest()
        manifest["demographicLabel"] = "not-allowed"
        self.assertTrue(any("Additional properties are not allowed" in e
                            for e in validate_manifest(manifest, SCHEMA)))

    def test_invalid_morph_range_is_rejected(self):
        manifest = valid_manifest()
        manifest["morphSet"]["targets"][0]["range"] = {"minimum": 0.5, "maximum": 0.5}
        self.assertTrue(any("minimum must be less than maximum" in e
                            for e in validate_manifest(manifest, SCHEMA)))


if __name__ == "__main__":
    unittest.main()
