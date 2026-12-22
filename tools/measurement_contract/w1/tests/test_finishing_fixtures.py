"""Focused synthetic fixture tests for TECH_11 finishing attribution."""
import json
import unittest
from pathlib import Path

from tools.measurement_contract.w1.cli import validate_file


ROOT = Path(__file__).resolve().parents[4]
FIXTURE_DIR = ROOT / "fixtures" / "aud002_w1" / "tech_11"


class FinishingFixtureTests(unittest.TestCase):
    def fixture(self, fixture_id):
        return FIXTURE_DIR / f"{fixture_id}_synthetic.json"

    def validate(self, fixture_id):
        result = validate_file(self.fixture(fixture_id))
        self.assertEqual("VALID", result["status"], result.get("errors"))
        return json.loads(self.fixture(fixture_id).read_text(encoding="utf-8"))

    def test_fn01_predeclared_target_allows_target_plane_descriptor(self):
        item = self.validate("FN-01")
        self.assertEqual("DECLARED_BEFORE_STRIKE", item["scenario"]["conditions"]["target_intent_state"])
        error = next(x for x in item["observations"] if x["variable_id"] == "target_plane_error_m")
        self.assertEqual("m", error["unit"])
        self.assertIsInstance(error["value"], (int, float))

    def test_fn02_unrecorded_target_intent_makes_target_metric_unavailable(self):
        item = self.validate("FN-02")
        self.assertEqual("NOT_RECORDED", item["scenario"]["conditions"]["target_intent_state"])
        self.assertTrue(any(x["variable_id"] == "release_trajectory_state" for x in item["observations"]))
        endpoint = next(x for x in item["opportunities"][0]["endpoint_assessments"] if x["endpoint_id"] == "target_plane_error_m")
        self.assertEqual("UNAVAILABLE", endpoint["assessment_state"])
        self.assertIsNone(endpoint["observation_id"])
        self.assertFalse(any(x["variable_id"] == "target_plane_error_m" for x in item["observations"]))

    def test_fn03_goalkeeper_save_is_separate_from_shot_execution(self):
        item = self.validate("FN-03")
        self.assertIn("GOALKEEPER_SAVE", {x["event_type"] for x in item["events"]})
        self.assertTrue(any(x["variable_id"] == "target_plane_error_m" for x in item["observations"]))
        self.assertNotEqual("UNAVAILABLE", next(x for x in item["opportunities"][0]["endpoint_assessments"] if x["endpoint_id"] == "target_plane_error_m")["assessment_state"])

    def test_fn04_goal_after_keeper_error_does_not_relabel_poor_execution(self):
        item = self.validate("FN-04")
        error = next(x for x in item["observations"] if x["variable_id"] == "target_plane_error_m")
        self.assertGreater(error["value"], 1.0)
        events = {x["event_type"] for x in item["events"]}
        self.assertIn("GOALKEEPER_ERROR_DEFLECTION", events)
        self.assertIn("GOAL", events)

    def test_fn05_block_before_contact_is_not_valid_strike_execution(self):
        item = self.validate("FN-05")
        opportunity = item["opportunities"][0]
        self.assertEqual("INELIGIBLE", opportunity["eligibility_state"])
        self.assertEqual("NOT_ASSESSED", opportunity["observation_state"])
        self.assertEqual("BLOCKED_BEFORE_CONTACT", opportunity["exclusion_reason"])
        self.assertFalse(opportunity["denominator_memberships"][0]["included"])
        self.assertEqual([], item["observations"])
        self.assertFalse(any(x["event_type"] == "SHOT_RELEASE" for x in item["events"]))
        self.assertIn("DEFENDER_BLOCK_BEFORE_SHOOTER_CONTACT", {x["event_type"] for x in item["events"]})


if __name__ == "__main__":
    unittest.main()
