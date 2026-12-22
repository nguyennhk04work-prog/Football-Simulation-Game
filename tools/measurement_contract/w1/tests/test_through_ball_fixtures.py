"""Focused synthetic fixture tests for TECH_08 through-ball attribution."""
import json
import unittest
from pathlib import Path

from tools.measurement_contract.w1.cli import validate_file


ROOT = Path(__file__).resolve().parents[4]
FIXTURE_DIR = ROOT / "fixtures" / "aud002_w1" / "tech_08"


class ThroughBallFixtureTests(unittest.TestCase):
    def fixture(self, fixture_id):
        return FIXTURE_DIR / f"{fixture_id}_synthetic.json"

    def load(self, fixture_id):
        return json.loads(self.fixture(fixture_id).read_text(encoding="utf-8"))

    def validate(self, fixture_id):
        result = validate_file(self.fixture(fixture_id))
        self.assertEqual("VALID", result["status"], result.get("errors"))
        return self.load(fixture_id)

    def test_tb01_declared_corridor_feasible_run_and_fitting_trajectory(self):
        item = self.validate("TB-01")
        self.assertEqual("ELIGIBLE", item["opportunities"][0]["eligibility_state"])
        values = {x["variable_id"]: x["value"] for x in item["observations"]}
        self.assertEqual("DECLARED", values["corridor_state"])
        self.assertEqual("FEASIBLE", values["receiver_run_feasibility"])
        self.assertEqual("FITS", values["trajectory_corridor_fit"])
        self.assertEqual("VALID", values["delivery_assessment"])
        self.assertFalse(any("receiver_outcome" in x["variable_id"] for x in item["observations"]))

    def test_tb02_unsuitable_release_pace_is_passer_delivery_issue(self):
        item = self.validate("TB-02")
        values = {x["variable_id"]: x["value"] for x in item["observations"]}
        self.assertEqual("FITS", values["trajectory_corridor_fit"])
        self.assertEqual("UNSUITABLE", values["release_pace_state"])
        self.assertEqual("PACE_ERROR", values["delivery_assessment"])
        self.assertFalse(any("receiver_error" in x["variable_id"] for x in item["observations"]))

    def test_tb03_late_receiver_run_does_not_invalidate_accurate_pass(self):
        item = self.validate("TB-03")
        values = {x["variable_id"]: x["value"] for x in item["observations"]}
        self.assertEqual("VALID", values["delivery_assessment"])
        self.assertEqual("LATE", values["receiver_run_timing"])
        self.assertEqual("FITS", values["trajectory_corridor_fit"])

    def test_tb04_defender_interception_is_separate_from_delivery_error(self):
        item = self.validate("TB-04")
        values = {x["variable_id"]: x["value"] for x in item["observations"]}
        events = {x["event_type"] for x in item["events"]}
        self.assertEqual("FITS", values["trajectory_corridor_fit"])
        self.assertEqual("AVAILABLE", values["defender_access_state"])
        self.assertEqual("INTERCEPTED", values["defender_interception_state"])
        self.assertIn("DEFENDER_INTERCEPTION", events)
        self.assertEqual("FEASIBLE_DELIVERY_DEFENDER_INTERCEPTION", values["delivery_assessment"])

    def test_tb05_no_feasible_receiver_corridor_means_no_execution_opportunity(self):
        item = self.validate("TB-05")
        self.assertEqual([], item["opportunities"])
        self.assertEqual([], item["observations"])
        self.assertEqual("NO_FEASIBLE_CORRIDOR", item["scenario"]["conditions"]["corridor_state"])
        self.assertFalse(any(x["event_type"] == "THROUGH_PASS_RELEASE" for x in item["events"]))


if __name__ == "__main__":
    unittest.main()
