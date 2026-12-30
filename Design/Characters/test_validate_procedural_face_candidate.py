import json
import tempfile
import unittest
from pathlib import Path
from validate_procedural_face_candidate import validate

ROOT = Path(__file__).resolve().parents[1]
SCHEMA = ROOT / "Characters" / "procedural_face_candidate.schema.json"

def valid_candidate():
    names = [
        "cranialWidth","cranialHeight","foreheadSlope","occipitalDepth",
        "cheekProjection","cheekWidth","midfaceHeight","zygomaticDefinition",
        "jawWidth","jawAngle","chinWidth","chinProjection","chinHeight",
        "browDepth","browHeight","eyeSpacing","eyeSocketDepth","upperLidVolume",
        "lowerLidVolume","bridgeWidth","bridgeDepth","noseLength","tipProjection",
        "alarWidth","mouthWidth","upperLipVolume","lowerLipVolume","philtrumLength",
        "mouthProjection","earSize","earProtrusion","earRotation","poreScale",
        "wrinkleIntensity","roughnessVariation"
    ]
    return {
        "candidateId":"candidate.test.001","generatorVersion":"0.1",
        "baseMeshRevision":"base.1","topologyRevision":"topology.1",
        "archetypeId":"balanced","seed":42,"constraintModelRevision":"constraints.1",
        "morphTargetSetRevision":"morphs.1","materialSetRevision":"materials.1",
        "parameterVector":{name:0.0 for name in names},
        "disposition":"HOLD_FOR_EVIDENCE"
    }

class CandidateValidatorTests(unittest.TestCase):
    def check(self, candidate):
        with tempfile.TemporaryDirectory() as directory:
            path = Path(directory) / "candidate.json"
            path.write_text(json.dumps(candidate), encoding="utf-8")
            return validate(path, SCHEMA)

    def test_valid_manifest(self):
        self.assertEqual(self.check(valid_candidate()), [])

    def test_out_of_range_morph_rejected(self):
        candidate = valid_candidate()
        candidate["parameterVector"]["jawWidth"] = 1.01
        self.assertTrue(self.check(candidate))

    def test_unknown_demographic_field_rejected(self):
        candidate = valid_candidate()
        candidate["ethnicity"] = "not-allowed"
        self.assertTrue(self.check(candidate))

    def test_unknown_parameter_rejected(self):
        candidate = valid_candidate()
        candidate["parameterVector"]["nationality"] = 0.0
        self.assertTrue(self.check(candidate))

if __name__ == "__main__":
    unittest.main()
