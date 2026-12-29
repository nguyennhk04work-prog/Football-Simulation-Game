"""Row-specific isolated tests for DOC-062 v0.5.0 typed-draft scenarios.

These fixtures validate only the unpromoted draft schema and structural semantics.
They are not production v0.4.0 CLI fixtures or domain-approved measurements.
"""
import json
import unittest
from pathlib import Path

from jsonschema import Draft202012Validator

from tools.measurement_contract.w1.draft_v050_semantic_validator import validate_v050_extensions


ROOT = Path(__file__).resolve().parents[4]
SCHEMA_PATH = ROOT / "schemas" / "aud002_w1" / "fixture.schema.v0.5.0.draft.json"
FIXTURE_ROOT = ROOT / "fixtures" / "aud002_w1" / "v050_draft"


class V050ScenarioFixtureTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.schema = json.loads(SCHEMA_PATH.read_text(encoding="utf-8"))
        Draft202012Validator.check_schema(cls.schema)
        cls.validator = Draft202012Validator(cls.schema)

    def validate_fixture(self, relative_path):
        path = FIXTURE_ROOT / relative_path
        item = json.loads(path.read_text(encoding="utf-8"))
        schema_errors = sorted(self.validator.iter_errors(item), key=lambda e: list(e.path))
        self.assertEqual([], [e.message for e in schema_errors], relative_path)
        self.assertEqual([], validate_v050_extensions(item), relative_path)
        return item

    def test_first_touch_rows_ft01_ft02_ft03_ft04_ft06_ft07(self):
        for n in (1, 2, 3, 4, 5, 6, 7):
            with self.subTest(fixture=f"FT-{n:02d}"):
                item = self.validate_fixture(f"first_touch/FT-{n:02d}_draft.json")
                ext = item["extensions"]["shared_first_touch"]
                self.assertEqual(["ATTR_TECH_02", "ATTR_BALL_01"], ext["attribute_refs"])
                self.assertEqual(1, len(item["opportunities"]))
                self.assertEqual(1, len(ext["incoming_state_observation_refs"]))
                if n in (4, 5):
                    self.assertEqual("NO_PLAYER_CONTACT", ext["contact_state"])
                    self.assertNotIn("first_contact_event_id", ext)
                    self.assertEqual([], ext["contact_observation_refs"])
                    self.assertEqual([], ext["post_contact_observation_refs"])
                else:
                    self.assertEqual("CONTACTED", ext["contact_state"])
                    self.assertEqual(1, len(ext["contact_observation_refs"]))
                    self.assertEqual(1, len(ext["post_contact_observation_refs"]))

    def test_exploiting_space_rows_es01_to_es05(self):
        for n in range(1, 6):
            with self.subTest(fixture=f"ES-{n:02d}"):
                item = self.validate_fixture(f"attack_05/ES-{n:02d}_draft.json")
                ext = item["extensions"]["ATTR_ATTACK_05"]
                self.assertEqual(item["actor"]["actor_id"], ext["actor_view"][0]["actor_id"])
                self.assertTrue(ext["cue_windows"])
                if n == 5:
                    self.assertNotIn("decision_responses", ext)
                if n == 4:
                    self.assertTrue(ext.get("decision_responses"))

    def test_defensive_awareness_rows_da01_to_da05(self):
        for n in range(1, 6):
            with self.subTest(fixture=f"DA-{n:02d}"):
                item = self.validate_fixture(f"def_01/DA-{n:02d}_draft.json")
                ext = item["extensions"]["ATTR_DEF_01"]
                self.assertEqual(item["actor"]["actor_id"], ext["actor_view"][0]["actor_id"])
                if n == 3:
                    self.assertEqual(1, len(ext["non_cue_opportunities"]))
                if n == 5:
                    refs = ext["detection_responses"][0]["evidence_refs"]
                    self.assertNotIn("DA-05-EV-OUTCOME", refs)

    def test_defensive_awareness_traceability_repaired_rows(self):
        for n in range(1, 6):
            with self.subTest(fixture=f"DA-{n:02d}-repaired"):
                item = self.validate_fixture(f"def_01/repaired/DA-{n:02d}_traceability_repaired.json")
                ext = item["extensions"]["ATTR_DEF_01"]
                self.assertEqual(["ATTR_DEF_01"], item["attribute_ids"])
                self.assertEqual("DEF01-COGNITION-SYNTHETIC", item["scenario"]["task_id"])
                self.assertEqual("UNKNOWN", item["opportunities"][0]["eligibility_state"])
                self.assertEqual("UNRESOLVED", item["opportunities"][0]["observation_state"])
                self.assertEqual([], item["opportunities"][0]["denominator_memberships"])
                self.assertEqual(item["actor"]["actor_id"], ext["actor_view"][0]["actor_id"])
                self.assertNotIn("PHY03", json.dumps(item))
                if n == 3:
                    self.assertEqual(1, len(ext["non_cue_opportunities"]))
                    self.assertIn(
                        ext["non_cue_opportunities"][0]["event_id"],
                        {event["event_id"] for event in item["events"]},
                    )
                    self.assertFalse(
                        any(event["event_type"] == "DEFENSIVE_RUNNER_CUE" for event in item["events"])
                    )
                if n == 5:
                    refs = ext["detection_responses"][0]["evidence_refs"]
                    self.assertNotIn("DA-05-EV-OUTCOME", refs)
                    self.assertEqual("UNRESOLVED", ext["detection_responses"][0]["response_state"])


    def test_defensive_awareness_traceability_repaired_rows(self):
        for n in range(1, 6):
            with self.subTest(fixture=f"DA-{n:02d}-repaired"):
                item = self.validate_fixture(f"def_01/repaired/DA-{n:02d}_traceability_repaired.json")
                ext = item["extensions"]["ATTR_DEF_01"]
                self.assertEqual(["ATTR_DEF_01"], item["attribute_ids"])
                self.assertEqual("DEF01-COGNITION-SYNTHETIC", item["scenario"]["task_id"])
                self.assertEqual("UNKNOWN", item["opportunities"][0]["eligibility_state"])
                self.assertEqual("UNRESOLVED", item["opportunities"][0]["observation_state"])
                self.assertEqual([], item["opportunities"][0]["denominator_memberships"])
                self.assertEqual(item["actor"]["actor_id"], ext["actor_view"][0]["actor_id"])
                self.assertNotIn("PHY03", json.dumps(item))
                if n == 3:
                    self.assertEqual(1, len(ext["non_cue_opportunities"]))
                    self.assertIn(
                        ext["non_cue_opportunities"][0]["event_id"],
                        {event["event_id"] for event in item["events"]},
                    )
                    self.assertFalse(
                        any(event["event_type"] == "DEFENSIVE_RUNNER_CUE" for event in item["events"])
                    )
                if n == 5:
                    refs = ext["detection_responses"][0]["evidence_refs"]
                    self.assertNotIn("DA-05-EV-OUTCOME", refs)
                    self.assertEqual("UNRESOLVED", ext["detection_responses"][0]["response_state"])


if __name__ == "__main__":
    unittest.main()
