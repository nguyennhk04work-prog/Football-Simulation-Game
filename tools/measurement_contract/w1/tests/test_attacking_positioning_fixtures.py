"""Focused synthetic fixture tests for ATTACK_01 positioning snapshots."""
import json
import unittest
from pathlib import Path

from tools.measurement_contract.w1.cli import validate_file


ROOT = Path(__file__).resolve().parents[4]
FIXTURE_DIR = ROOT / "fixtures" / "aud002_w1" / "attack_01"


class AttackingPositioningFixtureTests(unittest.TestCase):
    def fixture(self, fixture_id):
        return FIXTURE_DIR / f"{fixture_id}_synthetic.json"

    def validate(self, fixture_id):
        result = validate_file(self.fixture(fixture_id))
        self.assertEqual("VALID", result["status"], result.get("errors"))
        return json.loads(self.fixture(fixture_id).read_text(encoding="utf-8"))

    def test_ap01_multiple_feasible_position_choices_without_unapproved_score(self):
        item = self.validate("AP-01")
        self.assertEqual(3, item["scenario"]["conditions"]["feasible_position_choices"].__len__())
        self.assertEqual("UNAVAILABLE", next(x for x in item["opportunities"][0]["endpoint_assessments"] if x["endpoint_id"] == "occupied_position_quality")["assessment_state"])
        self.assertEqual("UNAVAILABLE", item["scenario"]["conditions"]["position_quality_rubric_ref"])

    def test_ap02_same_endpoint_position_is_separate_from_movement_path(self):
        ap01 = self.validate("AP-01")
        ap02 = self.validate("AP-02")
        self.assertEqual(ap01["scenario"]["conditions"]["selected_endpoint_position"], ap02["scenario"]["conditions"]["selected_endpoint_position"])
        self.assertEqual(ap01["scenario"]["conditions"]["selected_endpoint_position"], ap02["observations"][[x["variable_id"] for x in ap02["observations"]].index("endpoint_position_id")]["value"])
        self.assertNotEqual(ap01["scenario"]["conditions"]["movement_path_id"], ap02["scenario"]["conditions"]["movement_path_id"])

    def test_ap03_fixed_set_piece_assignment_has_no_choice_opportunity(self):
        item = self.validate("AP-03")
        opportunity = item["opportunities"][0]
        self.assertEqual("INELIGIBLE", opportunity["eligibility_state"])
        self.assertEqual("NOT_ASSESSED", opportunity["observation_state"])
        self.assertEqual("NO_POSITION_CHOICE_FIXED_ASSIGNMENT", opportunity["exclusion_reason"])
        self.assertFalse(opportunity["denominator_memberships"][0]["included"])
        self.assertEqual([], item["observations"])

    def test_ap04_no_reception_does_not_downgrade_useful_position(self):
        item = self.validate("AP-04")
        values = {x["variable_id"]: x["value"] for x in item["observations"]}
        self.assertEqual("USEFUL_POSITION_DECLARED", values["position_usefulness"])
        self.assertEqual("NO_RECEPTION", values["reception_state"])
        self.assertEqual("PARTIAL", item["opportunities"][0]["observation_state"])
        self.assertEqual("UNAVAILABLE", next(x for x in item["opportunities"][0]["endpoint_assessments"] if x["endpoint_id"] == "occupied_position_quality")["assessment_state"])


if __name__ == "__main__":
    unittest.main()
