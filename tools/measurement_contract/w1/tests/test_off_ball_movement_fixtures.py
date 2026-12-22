"""Focused synthetic fixture tests for ATTACK_02 off-ball movement."""
import json
import unittest
from pathlib import Path

from tools.measurement_contract.w1.cli import validate_file


ROOT = Path(__file__).resolve().parents[4]
FIXTURE_DIR = ROOT / "fixtures" / "aud002_w1" / "attack_02"


class OffBallMovementFixtureTests(unittest.TestCase):
    def fixture(self, fixture_id):
        return FIXTURE_DIR / f"{fixture_id}_synthetic.json"

    def validate(self, fixture_id):
        result = validate_file(self.fixture(fixture_id))
        self.assertEqual("VALID", result["status"], result.get("errors"))
        return json.loads(self.fixture(fixture_id).read_text(encoding="utf-8"))

    def test_om01_short_movement_opens_lane_without_unapproved_individual_credit(self):
        item = self.validate("OM-01")
        values = {x["variable_id"]: x["value"] for x in item["observations"]}
        self.assertEqual("FEASIBLE_PASSING_LANE_OPENED", values["lane_change_state"])
        self.assertEqual("UNAVAILABLE_NO_APPROVED_RULE", values["individual_attribution_state"])

    def test_om02_long_run_without_new_option_is_not_high_utility_by_volume(self):
        item = self.validate("OM-02")
        values = {x["variable_id"]: x["value"] for x in item["observations"]}
        self.assertGreater(values["movement_distance_m"], 10.0)
        self.assertEqual("NO_ADDITIONAL_OPTION", values["lane_change_state"])

    def test_om03_decoy_run_team_space_effect_separate_from_individual_credit(self):
        item = self.validate("OM-03")
        events = {x["event_type"] for x in item["events"]}
        values = {x["variable_id"]: x["value"] for x in item["observations"]}
        self.assertIn("DEFENDER_PINNED", events)
        self.assertEqual("TEAMMATE_SPACE_OPENED", values["team_space_effect"])
        self.assertEqual("UNAVAILABLE_NO_APPROVED_RULE", values["individual_attribution_state"])

    def test_om04_shared_space_opening_is_not_double_credited(self):
        item = self.validate("OM-04")
        self.assertEqual(2, len(item["scenario"]["conditions"]["runner_ids"]))
        self.assertEqual(1, len([x for x in item["events"] if x["event_type"] == "TEAM_SPACE_OPENED_SHARED"]))
        opportunity = item["opportunities"][0]
        self.assertEqual("PARTIAL", opportunity["observation_state"])
        allocation = next(x for x in opportunity["endpoint_assessments"] if x["endpoint_id"] == "individual_space_allocation")
        self.assertEqual("UNRESOLVED", allocation["assessment_state"])
        self.assertIsNone(allocation["observation_id"])

    def test_om05_stationary_support_does_not_require_movement_distance(self):
        item = self.validate("OM-05")
        values = {x["variable_id"]: x["value"] for x in item["observations"]}
        self.assertEqual("HOLD_SUPPORT", values["support_classification"])
        self.assertNotIn("movement_distance_m", values)


if __name__ == "__main__":
    unittest.main()
