"""Focused synthetic fixture tests for BALL_03 shielding eligibility and attribution."""
import json
import unittest
from pathlib import Path

from tools.measurement_contract.w1.cli import validate_file


ROOT = Path(__file__).resolve().parents[4]
FIXTURE_DIR = ROOT / "fixtures" / "aud002_w1" / "ball_03"


class ShieldingFixtureTests(unittest.TestCase):
    def fixture(self, fixture_id):
        return FIXTURE_DIR / f"{fixture_id}_synthetic.json"

    def validate(self, fixture_id):
        result = validate_file(self.fixture(fixture_id))
        self.assertEqual("VALID", result["status"], result.get("errors"))
        return json.loads(self.fixture(fixture_id).read_text(encoding="utf-8"))

    def test_sh01_retained_control_under_eligible_challenge(self):
        item = self.validate("SH-01")
        self.assertEqual("ELIGIBLE", item["opportunities"][0]["eligibility_state"])
        values = {x["variable_id"]: x["value"] for x in item["observations"]}
        self.assertEqual("RETAINED", values["control_outcome"])
        self.assertIn("OPPONENT_CHALLENGE", {x["event_type"] for x in item["events"]})

    def test_sh02_close_ball_does_not_override_clear_access_path_and_loss(self):
        item = self.validate("SH-02")
        values = {x["variable_id"]: x["value"] for x in item["observations"]}
        self.assertLess(values["ball_player_distance_m"], 0.5)
        self.assertEqual("CLEAR", values["opponent_access_path"])
        self.assertEqual("LOST_TO_OPPONENT", values["control_outcome"])

    def test_sh03_nearby_but_unreachable_opponent_is_ineligible(self):
        item = self.validate("SH-03")
        opportunity = item["opportunities"][0]
        self.assertEqual("INELIGIBLE", opportunity["eligibility_state"])
        self.assertEqual("NOT_ASSESSED", opportunity["observation_state"])
        self.assertEqual("NO_ELIGIBLE_PRESSURE_CHALLENGE", opportunity["exclusion_reason"])
        self.assertFalse(opportunity["denominator_memberships"][0]["included"])
        self.assertEqual([], item["observations"])

    def test_sh04_intentional_pass_release_is_not_shielding_failure(self):
        item = self.validate("SH-04")
        release = next(x for x in item["events"] if x["event_type"] == "BALL_RELEASE_PASS")
        state = next(x for x in item["observations"] if x["variable_id"] == "sequence_end_state")
        self.assertEqual("INTENTIONAL_RELEASE", state["value"])
        self.assertEqual(release["event_id"], state["event_id"])

    def test_sh05_tracking_dropout_keeps_attribution_partial(self):
        item = self.validate("SH-05")
        opportunity = item["opportunities"][0]
        self.assertEqual("ELIGIBLE", opportunity["eligibility_state"])
        self.assertEqual("PARTIAL", opportunity["observation_state"])
        marker = next(x for x in item["observations"] if x["variable_id"] == "control_loss_attribution")
        self.assertIsNone(marker["value"])
        self.assertEqual("DROPPED", marker["quality_state"])
        self.assertEqual("PARTIAL", marker["assessment_state"])
        self.assertEqual([], [x for x in item["events"] if x["event_type"] == "CONTROL_LOST_TO_OPPONENT"])


if __name__ == "__main__":
    unittest.main()
