"""Focused executable fixture tests for the synthetic TECH_03 CC-01 case."""
import json
import unittest
from pathlib import Path

from tools.measurement_contract.w1.cli import validate_file


ROOT = Path(__file__).resolve().parents[4]
FIXTURE = ROOT / "fixtures" / "aud002_w1" / "tech_03" / "CC-01_multi_touch_sequence_synthetic.json"
CC03_FIXTURE = ROOT / "fixtures" / "aud002_w1" / "tech_03" / "CC-03_intentional_release_synthetic.json"
CC05_FIXTURE = ROOT / "fixtures" / "aud002_w1" / "tech_03" / "CC-05_tracking_dropout_synthetic.json"
CC02_FIXTURE = ROOT / "fixtures" / "aud002_w1" / "tech_03" / "CC-02_playable_envelope_loss_synthetic.json"
CC04_FIXTURE = ROOT / "fixtures" / "aud002_w1" / "tech_03" / "CC-04_opponent_challenge_preemption_synthetic.json"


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

    def test_cc03_intentional_release_is_not_uncontrolled_loss(self):
        result = validate_file(CC03_FIXTURE)
        self.assertEqual("VALID", result["status"], result.get("errors"))
        item = json.loads(CC03_FIXTURE.read_text(encoding="utf-8"))
        self.assertEqual(1, len(item["opportunities"]))
        release = next(e for e in item["events"] if e["event_type"] == "BALL_RELEASE_PASS")
        intent = next(a for a in item["annotations"] if a["annotation_type"] == "INTENT")
        self.assertEqual(release["event_id"], intent["target_id"])
        end_state = next(o for o in item["observations"] if o["variable_id"] == "sequence_end_state")
        self.assertEqual("INTENTIONAL_RELEASE", end_state["value"])
        self.assertFalse(any("uncontrolled_loss" in str(k).lower() for k in item.keys()))

    def test_cc03_keeps_intent_as_explicit_annotation(self):
        item = json.loads(CC03_FIXTURE.read_text(encoding="utf-8"))
        intent = next(a for a in item["annotations"] if a["annotation_type"] == "INTENT")
        self.assertEqual("CONFIRMED", intent["adjudication_state"])
        self.assertEqual("NOT_CALIBRATED", intent["confidence"])
        self.assertEqual("CC03-EV-RELEASE", intent["target_id"])


    def test_cc05_tracking_dropout_is_valid_and_partial(self):
        result = validate_file(CC05_FIXTURE)
        self.assertEqual("VALID", result["status"], result.get("errors"))
        item = json.loads(CC05_FIXTURE.read_text(encoding="utf-8"))
        opportunity = item["opportunities"][0]
        self.assertEqual("PARTIAL", opportunity["observation_state"])
        censored = next(x for x in opportunity["endpoint_assessments"] if x["endpoint_id"] == "ball_player_distance_touch_3")
        self.assertEqual("PARTIAL", censored["assessment_state"])
        marker = next(x for x in item["observations"] if x["observation_id"] == censored["observation_id"])
        self.assertIsNone(marker["value"])
        self.assertEqual("DROPPED", marker["quality_state"])
        self.assertEqual("PARTIAL", marker["assessment_state"])

    def test_cc05_preserves_observed_values_without_imputing_dropout(self):
        item = json.loads(CC05_FIXTURE.read_text(encoding="utf-8"))
        distances = [x for x in item["observations"] if x["variable_id"] == "ball_player_distance"]
        measured = [x for x in distances if isinstance(x["value"], (int, float))]
        missing = [x for x in distances if x["value"] is None]
        self.assertEqual(2, len(measured))
        self.assertEqual(1, len(missing))
        self.assertEqual({"VALID"}, {x["quality_state"] for x in measured})
        self.assertEqual({"ASSESSED"}, {x["assessment_state"] for x in measured})
        self.assertEqual("DROPPED", missing[0]["quality_state"])
        self.assertEqual("PARTIAL", missing[0]["assessment_state"])
        self.assertEqual(2, len([x for x in item["opportunities"][0]["endpoint_assessments"] if x["assessment_state"] == "ASSESSED"]))
        self.assertFalse(any(x.get("value") == 0 for x in measured))

    def test_cc05_dropout_is_separate_from_control_loss(self):
        item = json.loads(CC05_FIXTURE.read_text(encoding="utf-8"))
        gap = item["scenario"]["conditions"]["tracking_dropout"]
        self.assertEqual("DROPPED", gap["state"])
        self.assertEqual({"BALL_POSITION", "PLAYER_POSITION"}, set(gap["affected_streams"]))
        self.assertEqual("TRACKING_DROPOUT", item["opportunities"][0]["endpoint_assessments"][-1]["reason_code"])
        self.assertTrue(any(x["value"] is None and x["quality_state"] == "DROPPED" for x in item["observations"]))
        self.assertEqual("PARTIAL", item["opportunities"][0]["observation_state"])


    def test_cc02_playable_envelope_exit_is_not_hidden_by_close_proximity(self):
        result = validate_file(CC02_FIXTURE)
        self.assertEqual("VALID", result["status"], result.get("errors"))
        item = json.loads(CC02_FIXTURE.read_text(encoding="utf-8"))
        distances = [x for x in item["observations"] if x["variable_id"] == "ball_player_distance"]
        self.assertEqual(3, len(distances))
        self.assertTrue(all(isinstance(x["value"], (int, float)) for x in distances))
        envelope = next(x for x in item["observations"] if x["variable_id"] == "playable_envelope_state")
        end_state = next(x for x in item["observations"] if x["variable_id"] == "sequence_end_state")
        self.assertEqual("OUTSIDE", envelope["value"])
        self.assertEqual("UNCONTROLLED_LOSS", end_state["value"])
        self.assertFalse(any("score" in str(k).lower() for k in item.keys()))

    def test_cc04_opponent_preemption_is_excluded_not_scored_as_control_failure(self):
        result = validate_file(CC04_FIXTURE)
        self.assertEqual("VALID", result["status"], result.get("errors"))
        item = json.loads(CC04_FIXTURE.read_text(encoding="utf-8"))
        opportunity = item["opportunities"][0]
        self.assertEqual("INELIGIBLE", opportunity["eligibility_state"])
        self.assertEqual("NOT_ASSESSED", opportunity["observation_state"])
        self.assertEqual("OPPONENT_CHALLENGE_PREEMPTS_VALID_WINDOW", opportunity["exclusion_reason"])
        self.assertFalse(opportunity["denominator_memberships"][0]["included"])
        self.assertEqual([], opportunity["endpoint_assessments"])
        self.assertEqual([], item["observations"])
        tackle = next(x for x in item["events"] if x["event_type"] == "OPPONENT_TACKLE")
        self.assertLess(tackle["timestamp"], "2026-12-22T00:00:00.100Z")

if __name__ == "__main__":
    unittest.main()
