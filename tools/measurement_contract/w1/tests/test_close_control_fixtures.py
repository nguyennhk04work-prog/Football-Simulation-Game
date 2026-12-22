"""Focused executable fixture tests for the synthetic TECH_03 CC-01 case."""
import json
import unittest
from pathlib import Path

from tools.measurement_contract.w1.cli import validate_file


ROOT = Path(__file__).resolve().parents[4]
FIXTURE = ROOT / "fixtures" / "aud002_w1" / "tech_03" / "CC-01_multi_touch_sequence_synthetic.json"


class CloseControlFixtureTests(unittest.TestCase):
    def test_cc01_is_valid_under_existing_v040_contract(self):
        result = validate_file(FIXTURE)
        self.assertEqual("VALID", result["status"], result.get("errors"))

    def test_three_touches_share_one_sequence_opportunity(self):
        item = json.loads(FIXTURE.read_text(encoding="utf-8"))
        self.assertEqual(1, len(item["opportunities"]))
        self.assertEqual(3, len([e for e in item["events"] if e["event_type"] == "PLAYER_BALL_TOUCH"]))
        self.assertEqual({"CC01-OP-001"}, {o["opportunity_id"] for o in item["observations"]})
        self.assertEqual(3, len(item["observations"]))
        self.assertEqual({"ball_player_distance"}, {o["variable_id"] for o in item["observations"]})
        self.assertEqual({"m"}, {o["unit"] for o in item["observations"]})

    def test_fixture_does_not_encode_a_close_control_threshold_or_composite_score(self):
        item = json.loads(FIXTURE.read_text(encoding="utf-8"))
        self.assertEqual("NONE_DEFINED", item["scenario"]["conditions"]["thresholds"])
        self.assertFalse(any("score" in str(k).lower() for k in item.keys()))
        self.assertNotIn("extensions", item)


if __name__ == "__main__":
    unittest.main()
