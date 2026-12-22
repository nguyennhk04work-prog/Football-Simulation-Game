"""Isolated structural tests for the unpromoted AUD-002 W1 v0.5.0 draft.

These tests do not change the production CLI or v0.4.0 validator.
All inputs are synthetic and only exercise JSON Schema shape constraints.
"""
import copy
import json
import unittest
from pathlib import Path

from jsonschema import Draft202012Validator


ROOT = Path(__file__).resolve().parents[4]
DRAFT_PATH = ROOT / "schemas" / "aud002_w1" / "fixture.schema.v0.5.0.draft.json"
BASE_FIXTURE_PATH = ROOT / "fixtures" / "aud002_w1" / "phy_03" / "AG-01_preplanned_valid_synthetic.json"
BASE_SCHEMA_PATH = ROOT / "schemas" / "aud002_w1" / "fixture.schema.json"


class DraftV050SchemaTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.schema = json.loads(DRAFT_PATH.read_text(encoding="utf-8"))
        cls.base = json.loads(BASE_FIXTURE_PATH.read_text(encoding="utf-8"))
        cls.baseline_schema = json.loads(BASE_SCHEMA_PATH.read_text(encoding="utf-8"))
        Draft202012Validator.check_schema(cls.schema)
        cls.validator = Draft202012Validator(cls.schema)

    def fixture(self):
        item = copy.deepcopy(self.base)
        item["schema_version"] = "0.5.0"
        return item

    def cognition_extension(self, *, non_cue=False, detection_event=True):
        event_id = self.base["events"][1]["event_id"]
        response = {
            "response_id": "SYN-RESP-01",
            "actor_id": self.base["actor"]["actor_id"],
            "response_state": "DETECTED",
            "evidence_refs": [event_id],
            "adjudication_state": "UNRESOLVED",
        }
        if non_cue:
            response["non_cue_opportunity_id"] = "SYN-NON-CUE-01"
        else:
            response["cue_id"] = "SYN-CUE-01"
        if detection_event:
            response["detection_event_id"] = event_id
        ext = {
            "extension_id": "AUD002_W1_ACTOR_COGNITION",
            "extension_version": "0.1.0",
            "protocol_ref": {"document_id": "DOC-061", "version": "0.2.0"},
            "actor_view": [{
                "actor_view_id": "SYN-VIEW-01",
                "actor_id": self.base["actor"]["actor_id"],
                "event_id": self.base["events"][0]["event_id"],
                "view_basis": "SYNTHETIC_ONLY",
                "visibility_state": "UNRESOLVED",
                "visibility_rule_ref": "SYNTHETIC_RULE_0.1",
                "evidence_refs": [self.base["events"][0]["event_id"]],
                "adjudication_state": "UNRESOLVED",
            }],
            "cue_windows": [],
            "detection_responses": [response],
        }
        if non_cue:
            ext["non_cue_opportunities"] = [{
                "non_cue_opportunity_id": "SYN-NON-CUE-01",
                "actor_id": self.base["actor"]["actor_id"],
                "event_id": event_id,
                "evidence_refs": [event_id],
                "adjudication_state": "UNRESOLVED",
            }]
        return ext

    def shared_first_touch_extension(self, *, attribute_refs=None, intent_state="UNAVAILABLE"):
        ext = {
            "extension_id": "AUD002_W1_SHARED_FIRST_TOUCH",
            "extension_version": "0.1.0",
            "protocol_ref": {"document_id": "DOC-061", "version": "0.2.0"},
            "reception_track_id": "SYN-RECEPTION-01",
            "attribute_refs": attribute_refs or ["ATTR_TECH_02", "ATTR_BALL_01"],
            "opportunity_id": self.base["opportunities"][0]["opportunity_id"],
            "first_contact_event_id": self.base["events"][1]["event_id"],
            "incoming_state_observation_refs": [self.base["observations"][0]["observation_id"]],
            "reachability_adjudication_ref": "SYN-REACHABILITY-ADJ-01",
            "contact_observation_refs": [],
            "post_contact_observation_refs": [],
            "intent_state": intent_state,
            "deduplication_assertion_ref": "SYN-DEDUP-ASSERT-01",
        }
        return ext

    def test_existing_envelope_remains_structurally_compatible(self):
        self.validator.validate(self.fixture())

    def test_common_envelope_and_existing_definitions_are_unchanged(self):
        self.assertEqual(self.schema["required"], self.baseline_schema["required"])
        for key, value in self.baseline_schema["properties"].items():
            if key not in {"schema_version", "extensions"}:
                self.assertEqual(self.schema["properties"][key], value, key)
        for name, definition in self.baseline_schema["$defs"].items():
            self.assertEqual(self.schema["$defs"][name], definition, name)

    def test_detected_response_requires_detection_event(self):
        item = self.fixture()
        item["extensions"] = {"ATTR_DEF_01": self.cognition_extension(detection_event=False)}
        self.assertTrue(list(self.validator.iter_errors(item)))

    def test_detected_response_with_event_is_valid(self):
        item = self.fixture()
        item["extensions"] = {"ATTR_DEF_01": self.cognition_extension()}
        self.validator.validate(item)

    def test_non_cue_opportunity_can_be_represented(self):
        item = self.fixture()
        item["extensions"] = {"ATTR_DEF_01": self.cognition_extension(non_cue=True)}
        self.validator.validate(item)

    def test_shared_first_touch_requires_both_attribute_ids(self):
        item = self.fixture()
        item["extensions"] = {"shared_first_touch": self.shared_first_touch_extension(attribute_refs=["ATTR_TECH_02"])}
        self.assertTrue(list(self.validator.iter_errors(item)))

    def test_declared_intent_requires_declaration_reference(self):
        item = self.fixture()
        item["extensions"] = {"shared_first_touch": self.shared_first_touch_extension(intent_state="DECLARED")}
        self.assertTrue(list(self.validator.iter_errors(item)))


if __name__ == "__main__":
    unittest.main()
