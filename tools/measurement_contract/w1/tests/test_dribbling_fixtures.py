"""Focused synthetic fixture tests for TECH_04 dribbling opportunity handling."""
import json
import unittest
from pathlib import Path

from tools.measurement_contract.w1.cli import validate_file


ROOT = Path(__file__).resolve().parents[4]
FIXTURE_DIR = ROOT / "fixtures" / "aud002_w1" / "tech_04"


class DribblingFixtureTests(unittest.TestCase):
    def fixture(self, fixture_id):
        return FIXTURE_DIR / f"{fixture_id}_synthetic.json"

    def load(self, fixture_id):
        return json.loads(self.fixture(fixture_id).read_text(encoding="utf-8"))

    def test_dr01_bypass_with_retained_control_is_assessed(self):
        result = validate_file(self.fixture("DR-01"))
        self.assertEqual("VALID", result["status"], result.get("errors"))
        item = self.load("DR-01")
        self.assertEqual("ELIGIBLE", item["opportunities"][0]["eligibility_state"])
        self.assertEqual("BYPASSED", next(x for x in item["observations"] if x["variable_id"] == "take_on_outcome")["value"])
        self.assertEqual("RETAINED", next(x for x in item["observations"] if x["variable_id"] == "post_bypass_control_state")["value"])

    def test_dr02_bypass_with_immediate_loss_is_not_successful_retained_take_on(self):
        result = validate_file(self.fixture("DR-02"))
        self.assertEqual("VALID", result["status"], result.get("errors"))
        item = self.load("DR-02")
        self.assertEqual("BYPASSED", next(x for x in item["observations"] if x["variable_id"] == "take_on_outcome")["value"])
        self.assertEqual("LOST", next(x for x in item["observations"] if x["variable_id"] == "post_bypass_control_state")["value"])

    def test_dr03_inactive_or_out_of_reach_defender_is_not_assessed(self):
        result = validate_file(self.fixture("DR-03"))
        self.assertEqual("VALID", result["status"], result.get("errors"))
        item = self.load("DR-03")
        opportunity = item["opportunities"][0]
        self.assertEqual("INELIGIBLE", opportunity["eligibility_state"])
        self.assertEqual("NOT_ASSESSED", opportunity["observation_state"])
        self.assertFalse(opportunity["denominator_memberships"][0]["included"])
        self.assertEqual([], item["observations"])

    def test_dr04_pass_selection_is_not_a_take_on_attempt(self):
        result = validate_file(self.fixture("DR-04"))
        self.assertEqual("VALID", result["status"], result.get("errors"))
        item = self.load("DR-04")
        self.assertEqual("PASS", item["scenario"]["conditions"]["selected_action"])
        self.assertFalse(item["scenario"]["conditions"]["take_on_attempted"])
        self.assertEqual("INELIGIBLE", item["opportunities"][0]["eligibility_state"])
        self.assertFalse(item["opportunities"][0]["denominator_memberships"][0]["included"])
        self.assertFalse(any(x["event_type"] == "TAKE_ON_ATTEMPT" for x in item["events"]))



    def test_dr05_foul_contact_interrupts_and_censors_outcome(self):
        result = validate_file(self.fixture("DR-05"))
        self.assertEqual("VALID", result["status"], result.get("errors"))
        item = self.load("DR-05")
        opportunity = item["opportunities"][0]
        self.assertEqual("ELIGIBLE", opportunity["eligibility_state"])
        self.assertEqual("CENSORED", opportunity["observation_state"])
        self.assertTrue(opportunity["denominator_memberships"][0]["included"])
        endpoint = opportunity["endpoint_assessments"][0]
        self.assertEqual("CENSORED", endpoint["assessment_state"])
        self.assertTrue(endpoint["expected_absent_observation"])
        self.assertEqual([], item["observations"])
        event_types = [event["event_type"] for event in item["events"]]
        self.assertEqual(["DRIBBLING_SCENE_START", "TAKE_ON_ATTEMPT", "FOUL_CONTACT_INTERRUPTION"], event_types)
        self.assertFalse(any(x["event_type"] in {"DEFENDER_BYPASSED", "CONTROL_RETAINED", "CONTROL_LOST"} for x in item["events"]))

if __name__ == "__main__":
    unittest.main()
