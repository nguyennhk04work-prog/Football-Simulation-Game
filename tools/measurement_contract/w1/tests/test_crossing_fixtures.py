"""Focused synthetic fixture tests for TECH_09 crossing delivery families."""
import json
import unittest
from pathlib import Path

from tools.measurement_contract.w1.cli import validate_file


ROOT = Path(__file__).resolve().parents[4]
FIXTURE_DIR = ROOT / "fixtures" / "aud002_w1" / "tech_09"


class CrossingFixtureTests(unittest.TestCase):
    def fixture(self, fixture_id):
        return FIXTURE_DIR / f"{fixture_id}_synthetic.json"

    def validate(self, fixture_id):
        result = validate_file(self.fixture(fixture_id))
        self.assertEqual("VALID", result["status"], result.get("errors"))
        return json.loads(self.fixture(fixture_id).read_text(encoding="utf-8"))

    def test_cr01_open_play_cross_with_declared_target_corridor(self):
        item = self.validate("CR-01")
        values = {x["variable_id"]: x["value"] for x in item["observations"]}
        self.assertEqual("OPEN_PLAY", values["delivery_family"])
        self.assertEqual("PREDECLARED", values["target_corridor_state"])
        self.assertEqual("FITS", values["trajectory_target_fit"])
        self.assertEqual("REACHED", values["delivery_target_state"])

    def test_cr02_receiver_cannot_contest_but_delivery_is_retained(self):
        item = self.validate("CR-02")
        values = {x["variable_id"]: x["value"] for x in item["observations"]}
        self.assertEqual("REACHED", values["delivery_target_state"])
        self.assertEqual("NOT_FEASIBLE", values["receiver_contest_feasibility"])
        self.assertEqual("FITS", values["trajectory_target_fit"])

    def test_cr03_set_piece_uses_separate_stratum(self):
        item = self.validate("CR-03")
        self.assertEqual("SET_PIECE", item["scenario"]["conditions"]["delivery_family"])
        membership = item["opportunities"][0]["denominator_memberships"][0]
        self.assertEqual("TECH09_CROSS_SET_PIECE_COHORT", membership["denominator_id"])

    def test_cr04_cut_back_uses_separate_stratum(self):
        item = self.validate("CR-04")
        self.assertEqual("CUT_BACK", item["scenario"]["conditions"]["delivery_family"])
        membership = item["opportunities"][0]["denominator_memberships"][0]
        self.assertEqual("TECH09_CROSS_CUT_BACK_COHORT", membership["denominator_id"])

    def test_cr05_block_before_release_is_not_an_execution_attempt(self):
        item = self.validate("CR-05")
        self.assertTrue(item["scenario"]["conditions"]["blocked_before_release"])
        self.assertEqual([], item["opportunities"])
        self.assertEqual([], item["observations"])
        self.assertFalse(any(x["event_type"] == "CROSS_RELEASE" for x in item["events"]))
        self.assertIn("CROSS_BLOCKED_BEFORE_RELEASE", {x["event_type"] for x in item["events"]})


if __name__ == "__main__":
    unittest.main()
