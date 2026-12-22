"""Focused synthetic fixture tests for GK_03 catchability and handling."""
import json
import unittest
from pathlib import Path

from tools.measurement_contract.w1.cli import validate_file


ROOT = Path(__file__).resolve().parents[4]
FIXTURE_DIR = ROOT / "fixtures" / "aud002_w1" / "gk_03"
NEGATIVE_FIXTURE = Path(__file__).resolve().parent / "fixtures" / "GK-05_circular_ground_truth_negative.json"


class GoalkeeperCatchingFixtureTests(unittest.TestCase):
    def fixture(self, fixture_id):
        return FIXTURE_DIR / f"{fixture_id}_synthetic.json"

    def validate(self, fixture_id):
        result = validate_file(self.fixture(fixture_id))
        self.assertEqual("VALID", result["status"], result.get("errors"))
        return json.loads(self.fixture(fixture_id).read_text(encoding="utf-8"))

    def test_gk01_independent_catchability_and_secure_catch(self):
        item = self.validate("GK-01")
        values = {x["variable_id"]: x["value"] for x in item["observations"]}
        self.assertEqual("CATCH_ELIGIBLE", values["catchability_state"])
        self.assertEqual("CATCH", values["keeper_action"])
        self.assertEqual("SECURE_CATCH", values["handling_outcome"])

    def test_gk02_catch_eligible_ball_spills_after_contact(self):
        item = self.validate("GK-02")
        values = {x["variable_id"]: x["value"] for x in item["observations"]}
        self.assertEqual("CATCH_ELIGIBLE", values["catchability_state"])
        self.assertEqual("SPILL_AFTER_CONTACT", values["handling_outcome"])

    def test_gk03_safe_punch_is_not_a_failed_catch(self):
        item = self.validate("GK-03")
        values = {x["variable_id"]: x["value"] for x in item["observations"]}
        self.assertEqual("PUNCH", values["keeper_action"])
        self.assertEqual("SAFE_PUNCH", values["handling_outcome"])
        self.assertFalse(item["opportunities"][0]["denominator_memberships"][0]["included"])
        self.assertEqual("PUNCH_NOT_CATCH_ATTEMPT", item["opportunities"][0]["exclusion_reason"])

    def test_gk04_outside_catchable_envelope_is_excluded(self):
        item = self.validate("GK-04")
        opportunity = item["opportunities"][0]
        self.assertEqual("INELIGIBLE", opportunity["eligibility_state"])
        self.assertEqual("OUTSIDE_CATCHABLE_ENVELOPE", opportunity["exclusion_reason"])
        self.assertFalse(opportunity["denominator_memberships"][0]["included"])
        self.assertEqual([], item["observations"])

    def test_gk05_eventual_catch_result_cannot_define_catchability(self):
        result = validate_file(NEGATIVE_FIXTURE)
        self.assertEqual("INVALID", result["status"])
        self.assertTrue(any("SEM_CIRCULAR_CATCHABILITY_GROUND_TRUTH" in error for error in result.get("errors", [])))

    def test_gk06_tracking_traffic_uncertainty_remains_ambiguous(self):
        item = self.validate("GK-06")
        opportunity = item["opportunities"][0]
        self.assertEqual("UNKNOWN", opportunity["eligibility_state"])
        self.assertEqual("AMBIGUOUS", opportunity["observation_state"])
        self.assertFalse(opportunity["denominator_memberships"][0]["included"])
        self.assertEqual("AMBIGUOUS", opportunity["endpoint_assessments"][0]["assessment_state"])
        self.assertTrue(item["uncertainty"])


if __name__ == "__main__":
    unittest.main()
