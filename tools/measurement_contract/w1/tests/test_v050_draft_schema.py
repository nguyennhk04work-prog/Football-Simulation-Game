"""Isolated structural tests for the unpromoted AUD-002 W1 v0.5.0 draft.

These tests do not change the production CLI or v0.4.0 validator.
All inputs are synthetic and only exercise JSON Schema shape constraints.
"""
import copy
import json
import unittest
from pathlib import Path

from jsonschema import Draft202012Validator

from tools.measurement_contract.w1.draft_v050_semantic_validator import validate_v050_extensions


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
        # Synthetic structural adjudication only: no reachable/unreachable
        # football judgment is encoded by this annotation.
        item["annotations"].append({
            "annotation_id": "SYN-REACHABILITY-ADJ-01",
            "target_id": item["opportunities"][0]["opportunity_id"],
            "annotation_type": "OTHER",
            "label": "REACHABILITY_ADJUDICATION_UNRESOLVED_SYNTHETIC",
            "label_vocabulary_version": "SYNTHETIC_REACHABILITY_RULE_0.1",
            "annotator_tool_class": "SYNTHETIC_FIXTURE_AUTHORING",
            "evidence_window": {
                "start_event_id": item["events"][0]["event_id"],
                "end_event_id": item["events"][0]["event_id"],
            },
            "confidence": "NOT_CALIBRATED",
            "adjudication_state": "UNRESOLVED",
        }) 
        item["annotations"].append({
            "annotation_id": "SYN-DEDUP-ASSERT-01",
            "target_id": item["events"][1]["event_id"],
            "annotation_type": "OTHER",
            "label": "SHARED_EVENT_ID_DEDUP_ASSERTION_UNRESOLVED_SYNTHETIC",
            "label_vocabulary_version": "SYNTHETIC_DEDUP_ASSERTION_0.1",
            "annotator_tool_class": "SYNTHETIC_FIXTURE_AUTHORING",
            "evidence_window": {
                "start_event_id": item["events"][1]["event_id"],
                "end_event_id": item["events"][1]["event_id"],
            },
            "confidence": "NOT_CALIBRATED",
            "adjudication_state": "UNRESOLVED",
        })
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
            "cue_windows": [{
                "cue_id": "SYN-CUE-01",
                "actor_id": self.base["actor"]["actor_id"],
                "cue_category_ref": "SYNTHETIC_CUE_0.1",
                "onset_event_id": self.base["events"][0]["event_id"],
                "actor_view_ref": "SYN-VIEW-01",
                "evidence_refs": [self.base["events"][0]["event_id"]],
                "adjudication_state": "UNRESOLVED",
            }] if not non_cue else [],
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

    def shared_first_touch_extension(self, *, attribute_refs=None, intent_state="UNAVAILABLE", contact_state="CONTACTED"):
        ext = {
            "extension_id": "AUD002_W1_SHARED_FIRST_TOUCH",
            "extension_version": "0.1.0",
            "protocol_ref": {"document_id": "DOC-061", "version": "0.2.0"},
            "reception_track_id": "SYN-RECEPTION-01",
            "attribute_refs": attribute_refs or ["ATTR_TECH_02", "ATTR_BALL_01"],
            "opportunity_id": self.base["opportunities"][0]["opportunity_id"],
            "contact_state": contact_state,
            "reception_terminal_event_id": self.base["events"][1]["event_id"],
            "first_contact_event_id": self.base["events"][1]["event_id"],
            "incoming_state_observation_refs": [self.base["observations"][0]["observation_id"]],
            "reachability_adjudication_ref": "SYN-REACHABILITY-ADJ-01",
            "contact_observation_refs": [],
            "post_contact_observation_refs": [],
            "intent_state": intent_state,
            "deduplication_assertion_ref": "SYN-DEDUP-ASSERT-01",
        }
        if contact_state != "CONTACTED":
            ext.pop("first_contact_event_id", None)
            ext["contact_observation_refs"] = []
            ext["post_contact_observation_refs"] = []
        return ext


    def test_no_player_contact_is_representable_without_fabricated_contact(self):
        item = self.fixture()
        ext = self.shared_first_touch_extension(contact_state="NO_PLAYER_CONTACT")
        item["events"][1]["actor_id"] = "SYNTH-OPPONENT-01"
        item["annotations"][1]["target_id"] = item["events"][1]["event_id"]
        item["extensions"] = {"shared_first_touch": ext}
        self.validator.validate(item)
        self.assertEqual([], validate_v050_extensions(item))

    def test_no_player_contact_rejects_first_contact_reference(self):
        item = self.fixture()
        ext = self.shared_first_touch_extension(contact_state="NO_PLAYER_CONTACT")
        ext["first_contact_event_id"] = self.base["events"][1]["event_id"]
        item["events"][1]["actor_id"] = "SYNTH-OPPONENT-01"
        item["annotations"][1]["target_id"] = item["events"][1]["event_id"]
        item["extensions"] = {"shared_first_touch": ext}
        self.assertTrue(list(self.validator.iter_errors(item)))
        self.assertIn("V050_NON_CONTACT_STATE_HAS_FIRST_CONTACT:SYN-RECEPTION-01:NO_PLAYER_CONTACT", validate_v050_extensions(item))

    def test_contacted_requires_player_first_contact_and_contact_observation(self):
        item = self.fixture()
        ext = self.shared_first_touch_extension()
        ext["contact_observation_refs"] = []
        item["extensions"] = {"shared_first_touch": ext}
        self.assertTrue(list(self.validator.iter_errors(item)))

    def test_existing_envelope_remains_structurally_compatible(self):
        self.validator.validate(self.fixture())

    def test_common_envelope_and_existing_definitions_are_unchanged(self):
        self.assertEqual(self.schema["required"], self.baseline_schema["required"])
        for key, value in self.baseline_schema["properties"].items():
            if key not in {"schema_version", "extensions"}:
                self.assertEqual(self.schema["properties"][key], value, key)
        for name, definition in self.baseline_schema["$defs"].items():
            if name == "event":
                draft_event = copy.deepcopy(self.schema["$defs"][name])
                draft_event["properties"].pop("source_system_id", None)
                draft_event["properties"].pop("source_event_id", None)
                self.assertEqual(draft_event, definition, name)
            else:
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


    def test_cognition_semantic_references_resolve(self):
        item = self.fixture()
        item["extensions"] = {"ATTR_DEF_01": self.cognition_extension()}
        self.assertEqual([], validate_v050_extensions(item))

    def test_dangling_cue_is_rejected(self):
        item = self.fixture()
        ext = self.cognition_extension()
        ext["detection_responses"][0]["cue_id"] = "MISSING-CUE"
        item["extensions"] = {"ATTR_DEF_01": ext}
        self.assertIn("V050_DANGLING_DETECTION_CUE:ATTR_DEF_01:SYN-RESP-01:MISSING-CUE", validate_v050_extensions(item))

    def test_actor_mismatch_is_rejected(self):
        item = self.fixture()
        ext = self.cognition_extension()
        ext["detection_responses"][0]["actor_id"] = "OTHER-ACTOR"
        item["extensions"] = {"ATTR_DEF_01": ext}
        self.assertIn("V050_DETECTION_ACTOR_MISMATCH:ATTR_DEF_01:SYN-RESP-01", validate_v050_extensions(item))

    def test_naive_event_timestamp_is_rejected_by_semantic_validator(self):
        item = self.fixture()
        item["events"][0]["timestamp"] = "2026-01-01T10:00:00"
        self.assertIn(
            "V050_INVALID_EVENT_TIMESTAMP:AG01-EV-APPROACH",
            validate_v050_extensions(item),
        )

    def test_mixed_timezone_offsets_are_compared_without_crashing(self):
        item = self.fixture()
        item["events"][0]["timestamp"] = "2026-01-01T10:00:00+07:00"
        item["events"][1]["timestamp"] = "2026-01-01T03:00:01Z"
        self.assertEqual([], validate_v050_extensions(item))

    def test_hindsight_evidence_is_rejected(self):
        item = self.fixture()
        ext = self.cognition_extension()
        ext["detection_responses"][0]["evidence_refs"] = [self.base["events"][2]["event_id"]]
        item["extensions"] = {"ATTR_DEF_01": ext}
        self.assertTrue(any(x.startswith("V050_HINDSIGHT_EVIDENCE:ATTR_DEF_01:SYN-RESP-01") for x in validate_v050_extensions(item)))

    def test_non_cue_semantic_references_resolve(self):
        item = self.fixture()
        item["extensions"] = {"ATTR_DEF_01": self.cognition_extension(non_cue=True)}
        self.assertEqual([], validate_v050_extensions(item))

    def test_shared_first_touch_references_resolve(self):
        item = self.fixture()
        item["extensions"] = {"shared_first_touch": self.shared_first_touch_extension()}
        self.assertEqual([], validate_v050_extensions(item))

    def test_shared_first_touch_rejects_duplicate_canonical_opportunity_record(self):
        item = self.fixture()
        item["extensions"] = {"shared_first_touch": self.shared_first_touch_extension()}
        item["opportunities"].append(copy.deepcopy(item["opportunities"][0]))
        errors = validate_v050_extensions(item)
        self.assertIn(
            f"V050_DUPLICATE_OPPORTUNITY_ID:opportunities:{item['opportunities'][0]['opportunity_id']}",
            errors,
        )
        self.assertTrue(any(x.startswith("V050_NON_UNIQUE_RECEPTION_OPPORTUNITY:") for x in errors))

    def test_shared_first_touch_rejects_duplicate_canonical_contact_event_record(self):
        item = self.fixture()
        item["extensions"] = {"shared_first_touch": self.shared_first_touch_extension()}
        contact_id = item["extensions"]["shared_first_touch"]["first_contact_event_id"]
        contact = next(x for x in item["events"] if x["event_id"] == contact_id)
        item["events"].append(copy.deepcopy(contact))
        self.assertIn(
            f"V050_DUPLICATE_EVENT_ID:events:{contact_id}",
            validate_v050_extensions(item),
        )

    def test_whitespace_only_envelope_primary_id_is_rejected(self):
        item = self.fixture()
        item["extensions"] = {"shared_first_touch": self.shared_first_touch_extension()}
        item["events"][0]["event_id"] = "   "
        self.assertIn(
            "V050_EMPTY_PRIMARY_ID:events.event_id",
            validate_v050_extensions(item),
        )

    def test_envelope_duplicate_ids_are_rejected_without_extensions(self):
        item = self.fixture()
        item.pop("extensions", None)
        item["observations"].append(copy.deepcopy(item["observations"][0]))
        obs_id = item["observations"][0]["observation_id"]
        self.assertIn(
            f"V050_DUPLICATE_OBSERVATION_ID:observations:{obs_id}",
            validate_v050_extensions(item),
        )

    def test_envelope_duplicate_ids_are_rejected_when_extensions_are_malformed(self):
        item = self.fixture()
        item["extensions"] = []
        item["events"].append(copy.deepcopy(item["events"][0]))
        event_id = item["events"][0]["event_id"]
        self.assertIn(
            f"V050_DUPLICATE_EVENT_ID:events:{event_id}",
            validate_v050_extensions(item),
        )

    def test_duplicate_observation_primary_ids_are_rejected(self):
        item = self.fixture()
        item["extensions"] = {"shared_first_touch": self.shared_first_touch_extension()}
        item["observations"].append(copy.deepcopy(item["observations"][0]))
        obs_id = item["observations"][0]["observation_id"]
        self.assertIn(
            f"V050_DUPLICATE_OBSERVATION_ID:observations:{obs_id}",
            validate_v050_extensions(item),
        )

    def test_duplicate_annotation_primary_ids_are_rejected(self):
        item = self.fixture()
        item["extensions"] = {"shared_first_touch": self.shared_first_touch_extension()}
        item["annotations"].append(copy.deepcopy(item["annotations"][0]))
        annotation_id = item["annotations"][0]["annotation_id"]
        self.assertIn(
            f"V050_DUPLICATE_ANNOTATION_ID:annotations:{annotation_id}",
            validate_v050_extensions(item),
        )

    def test_shared_first_touch_rejects_duplicate_denominator_membership(self):
        item = self.fixture()
        item["extensions"] = {"shared_first_touch": self.shared_first_touch_extension()}
        memberships = item["opportunities"][0]["denominator_memberships"]
        self.assertTrue(memberships)
        memberships.append(copy.deepcopy(memberships[0]))
        self.assertTrue(any(
            x.startswith("V050_DUPLICATE_RECEPTION_DENOMINATOR_MEMBERSHIP:")
            for x in validate_v050_extensions(item)
        ))

    def test_shared_first_touch_rejects_dangling_reachability_adjudication(self):
        item = self.fixture()
        ext = self.shared_first_touch_extension()
        ext["reachability_adjudication_ref"] = "MISSING-REACHABILITY-ADJ"
        item["extensions"] = {"shared_first_touch": ext}
        self.assertIn(
            "V050_DANGLING_REACHABILITY_ADJUDICATION:SYN-RECEPTION-01:MISSING-REACHABILITY-ADJ",
            validate_v050_extensions(item),
        )

    def test_shared_first_touch_rejects_reachability_adjudication_for_other_opportunity(self):
        item = self.fixture()
        ext = self.shared_first_touch_extension()
        reachability = next(x for x in item["annotations"] if x["annotation_id"] == "SYN-REACHABILITY-ADJ-01")
        reachability["target_id"] = "OTHER-OPPORTUNITY"
        item["extensions"] = {"shared_first_touch": ext}
        self.assertIn(
            "V050_REACHABILITY_ADJUDICATION_WRONG_OPPORTUNITY:SYN-RECEPTION-01:SYN-REACHABILITY-ADJ-01",
            validate_v050_extensions(item),
        )

    def test_shared_first_touch_rejects_dangling_deduplication_assertion(self):
        item = self.fixture()
        ext = self.shared_first_touch_extension()
        ext["deduplication_assertion_ref"] = "MISSING-DEDUP-ASSERTION"
        item["extensions"] = {"shared_first_touch": ext}
        self.assertIn(
            "V050_DANGLING_DEDUPLICATION_ASSERTION:SYN-RECEPTION-01:MISSING-DEDUP-ASSERTION",
            validate_v050_extensions(item),
        )

    def test_shared_first_touch_rejects_deduplication_assertion_for_other_event(self):
        item = self.fixture()
        ext = self.shared_first_touch_extension()
        assertion = next(x for x in item["annotations"] if x["annotation_id"] == "SYN-DEDUP-ASSERT-01")
        assertion["target_id"] = "OTHER-EVENT"
        item["extensions"] = {"shared_first_touch": ext}
        self.assertIn(
            "V050_DEDUPLICATION_ASSERTION_WRONG_EVENT:SYN-RECEPTION-01:SYN-DEDUP-ASSERT-01",
            validate_v050_extensions(item),
        )

    def test_shared_first_touch_rejects_wrong_opportunity_observation(self):
        item = self.fixture()
        ext = self.shared_first_touch_extension()
        ext["opportunity_id"] = "OTHER-OPPORTUNITY"
        ext["incoming_state_observation_refs"] = [self.base["observations"][0]["observation_id"]]
        item["extensions"] = {"shared_first_touch": ext}
        self.assertIn("V050_RECEPTION_OBSERVATION_WRONG_OPPORTUNITY:SYN-RECEPTION-01:AG01-OBS-APPROACH", validate_v050_extensions(item))

    def test_shared_first_touch_rejects_incoming_observation_at_contact_time(self):
        item = self.fixture()
        ext = self.shared_first_touch_extension()
        item["observations"][0]["event_id"] = self.base["events"][1]["event_id"]
        item["extensions"] = {"shared_first_touch": ext}
        self.assertIn(
            "V050_INCOMING_OBSERVATION_NOT_BEFORE_CONTACT:SYN-RECEPTION-01:AG01-OBS-APPROACH",
            validate_v050_extensions(item),
        )

    def test_shared_first_touch_rejects_contact_observation_after_contact(self):
        item = self.fixture()
        ext = self.shared_first_touch_extension()
        ext["contact_observation_refs"] = ["AG01-OBS-EXIT"]
        item["extensions"] = {"shared_first_touch": ext}
        self.assertIn(
            "V050_CONTACT_OBSERVATION_AFTER_CONTACT:SYN-RECEPTION-01:AG01-OBS-EXIT",
            validate_v050_extensions(item),
        )

    def test_shared_first_touch_accepts_contact_observation_at_contact(self):
        item = self.fixture()
        contact_event_id = self.base["events"][1]["event_id"]
        observation = copy.deepcopy(self.base["observations"][0])
        observation["observation_id"] = "SYN-OBS-AT-CONTACT"
        observation["event_id"] = contact_event_id
        observation["opportunity_id"] = self.base["opportunities"][0]["opportunity_id"]
        item["observations"].append(observation)
        ext = self.shared_first_touch_extension()
        ext["contact_observation_refs"] = ["SYN-OBS-AT-CONTACT"]
        item["extensions"] = {"shared_first_touch": ext}
        self.assertEqual([], validate_v050_extensions(item))

    def test_shared_first_touch_rejects_post_contact_observation_at_contact(self):
        item = self.fixture()
        contact_event_id = self.base["events"][1]["event_id"]
        observation = copy.deepcopy(self.base["observations"][0])
        observation["observation_id"] = "SYN-OBS-AT-CONTACT"
        observation["event_id"] = contact_event_id
        observation["opportunity_id"] = self.base["opportunities"][0]["opportunity_id"]
        item["observations"].append(observation)
        ext = self.shared_first_touch_extension()
        ext["post_contact_observation_refs"] = ["SYN-OBS-AT-CONTACT"]
        item["extensions"] = {"shared_first_touch": ext}
        self.assertIn(
            "V050_POST_CONTACT_OBSERVATION_NOT_AFTER_CONTACT:SYN-RECEPTION-01:SYN-OBS-AT-CONTACT",
            validate_v050_extensions(item),
        )

    def test_shared_first_touch_accepts_post_contact_observation_after_contact(self):
        item = self.fixture()
        ext = self.shared_first_touch_extension()
        ext["post_contact_observation_refs"] = ["AG01-OBS-EXIT"]
        item["extensions"] = {"shared_first_touch": ext}
        self.assertEqual([], validate_v050_extensions(item))

    def test_shared_first_touch_rejects_observation_for_wrong_opportunity(self):
        item = self.fixture()
        observation = copy.deepcopy(item["observations"][-1])
        observation["observation_id"] = "SYN-OBS-WRONG-OPPORTUNITY"
        observation["opportunity_id"] = "SYN-OTHER-OPPORTUNITY"
        item["observations"].append(observation)
        ext = self.shared_first_touch_extension()
        ext["incoming_state_observation_refs"] = ["SYN-OBS-WRONG-OPPORTUNITY"]
        item["extensions"] = {"shared_first_touch": ext}
        self.assertIn(
            "V050_RECEPTION_OBSERVATION_WRONG_OPPORTUNITY:SYN-RECEPTION-01:SYN-OBS-WRONG-OPPORTUNITY",
            validate_v050_extensions(item),
        )

    def test_shared_first_touch_rejects_unresolved_observation_event(self):
        item = self.fixture()
        observation = copy.deepcopy(item["observations"][0])
        observation["observation_id"] = "SYN-OBS-UNRESOLVED-EVENT"
        observation["event_id"] = "MISSING-EVENT"
        item["observations"].append(observation)
        ext = self.shared_first_touch_extension()
        ext["incoming_state_observation_refs"] = ["SYN-OBS-UNRESOLVED-EVENT"]
        item["extensions"] = {"shared_first_touch": ext}
        self.assertIn(
            "V050_RECEPTION_OBSERVATION_EVENT_UNRESOLVED:SYN-RECEPTION-01:SYN-OBS-UNRESOLVED-EVENT:MISSING-EVENT",
            validate_v050_extensions(item),
        )

    def test_shared_first_touch_rejects_dangling_observation_reference(self):
        item = self.fixture()
        ext = self.shared_first_touch_extension()
        ext["incoming_state_observation_refs"] = ["MISSING-OBSERVATION"]
        item["extensions"] = {"shared_first_touch": ext}
        self.assertIn(
            "V050_DANGLING_RECEPTION_OBSERVATION:SYN-RECEPTION-01:incoming_state_observation_refs:MISSING-OBSERVATION",
            validate_v050_extensions(item),
        )

    def test_shared_first_touch_rejects_post_contact_observation_before_contact(self):
        item = self.fixture()
        ext = self.shared_first_touch_extension()
        ext["post_contact_observation_refs"] = [self.base["observations"][0]["observation_id"]]
        item["extensions"] = {"shared_first_touch": ext}
        self.assertIn("V050_POST_CONTACT_OBSERVATION_NOT_AFTER_CONTACT:SYN-RECEPTION-01:AG01-OBS-APPROACH", validate_v050_extensions(item))


    def test_duplicate_cue_ids_are_rejected(self):
        item = self.fixture()
        ext = self.cognition_extension()
        ext["cue_windows"].append(copy.deepcopy(ext["cue_windows"][0]))
        item["extensions"] = {"ATTR_DEF_01": ext}
        self.assertIn("V050_DUPLICATE_CUE_ID:ATTR_DEF_01:SYN-CUE-01", validate_v050_extensions(item))

    def test_detection_cannot_precede_non_cue_opportunity(self):
        item = self.fixture()
        ext = self.cognition_extension(non_cue=True)
        ext["detection_responses"][0]["detection_event_id"] = self.base["events"][0]["event_id"]
        item["extensions"] = {"ATTR_DEF_01": ext}
        self.assertIn("V050_DETECTION_PRECEDES_NON_CUE_OPPORTUNITY:ATTR_DEF_01:SYN-RESP-01", validate_v050_extensions(item))

    def test_decision_response_references_resolve(self):
        item = self.fixture()
        ext = self.cognition_extension()
        ext["decision_responses"] = [{
            "decision_id": "SYN-DECISION-01",
            "actor_id": self.base["actor"]["actor_id"],
            "cue_id": "SYN-CUE-01",
            "selected_action_ref": "SYN-ACTION-01",
            "decision_event_id": self.base["events"][1]["event_id"],
            "feasible_action_set_ref": "SYN-ACTION-SET-01",
            "evidence_refs": [self.base["events"][1]["event_id"]],
            "adjudication_state": "UNRESOLVED",
        }]
        item["extensions"] = {"ATTR_DEF_01": ext}
        self.assertEqual([], validate_v050_extensions(item))

    def test_reception_observation_cannot_belong_to_multiple_temporal_phases(self):
        item = self.fixture()
        ext = self.shared_first_touch_extension()
        obs_id = item["observations"][0]["observation_id"]
        ext["post_contact_observation_refs"] = [obs_id]
        item["extensions"] = {"shared_first_touch": ext}
        errors = validate_v050_extensions(item)
        self.assertIn(
            "V050_RECEPTION_OBSERVATION_PHASE_OVERLAP:SYN-RECEPTION-01:"
            f"{obs_id}:incoming_state_observation_refs:post_contact_observation_refs",
            errors,
        )
    def test_reception_observation_reference_cannot_repeat_within_same_phase(self):
        item = self.fixture()
        ext = self.shared_first_touch_extension()
        obs_id = item["observations"][0]["observation_id"]
        ext["incoming_state_observation_refs"].append(obs_id)
        item["extensions"] = {"shared_first_touch": ext}
        self.assertIn(
            f"V050_DUPLICATE_RECEPTION_PHASE_OBSERVATION_REF:SYN-RECEPTION-01:"
            f"{obs_id}:incoming_state_observation_refs",
            validate_v050_extensions(item),
        )

    def test_source_event_identity_requires_both_namespace_and_id(self):
        item = self.fixture()
        item["events"][0]["source_event_id"] = "SRC-EVENT-01"
        errors = validate_v050_extensions(item)
        self.assertIn(
            "V050_INCOMPLETE_SOURCE_EVENT_IDENTITY:AG01-EV-APPROACH:None:SRC-EVENT-01",
            errors,
        )

    def test_source_event_identity_rejects_duplicate_key_within_namespace(self):
        item = self.fixture()
        item["events"][0]["source_system_id"] = "TRACKING-A"
        item["events"][0]["source_event_id"] = "SRC-EVENT-01"
        item["events"][1]["source_system_id"] = "TRACKING-A"
        item["events"][1]["source_event_id"] = "SRC-EVENT-01"
        self.assertIn(
            "V050_DUPLICATE_SOURCE_EVENT_IDENTITY:TRACKING-A:SRC-EVENT-01",
            validate_v050_extensions(item),
        )

    def test_source_event_identity_rejects_whitespace_only_values(self):
        item = self.fixture()
        item["events"][0]["source_system_id"] = "   "
        item["events"][0]["source_event_id"] = "SRC-EVENT-01"
        self.assertIn(
            "V050_INVALID_SOURCE_EVENT_IDENTITY:AG01-EV-APPROACH",
            validate_v050_extensions(item),
        )

    def test_source_event_id_can_repeat_across_distinct_namespaces(self):
        item = self.fixture()
        item["events"][0]["source_system_id"] = "TRACKING-A"
        item["events"][0]["source_event_id"] = "SRC-EVENT-01"
        item["events"][1]["source_system_id"] = "TRACKING-B"
        item["events"][1]["source_event_id"] = "SRC-EVENT-01"
        self.assertEqual([], validate_v050_extensions(item))

    def test_cue_closure_cannot_precede_cue_onset(self):
        item = self.fixture()
        ext = self.cognition_extension()
        ext["cue_windows"][0]["onset_event_id"] = self.base["events"][1]["event_id"]
        ext["cue_windows"][0]["closure_event_id"] = self.base["events"][0]["event_id"]
        item["extensions"] = {"ATTR_DEF_01": ext}
        self.assertIn(
            "V050_CUE_CLOSURE_PRECEDES_ONSET:ATTR_DEF_01:SYN-CUE-01",
            validate_v050_extensions(item),
        )

    def test_decision_cannot_precede_cue_onset(self):
        item = self.fixture()
        ext = self.cognition_extension()
        ext["cue_windows"][0]["onset_event_id"] = self.base["events"][1]["event_id"]
        ext["decision_responses"] = [{
            "decision_id": "SYN-DECISION-01",
            "actor_id": self.base["actor"]["actor_id"],
            "cue_id": "SYN-CUE-01",
            "selected_action_ref": "SYN-ACTION-01",
            "decision_event_id": self.base["events"][0]["event_id"],
            "feasible_action_set_ref": "SYN-ACTION-SET-01",
            "evidence_refs": [self.base["events"][0]["event_id"]],
            "adjudication_state": "UNRESOLVED",
        }]
        item["extensions"] = {"ATTR_DEF_01": ext}
        self.assertIn("V050_DECISION_PRECEDES_CUE:ATTR_DEF_01:SYN-DECISION-01", validate_v050_extensions(item))


    def test_detection_after_known_cue_closure_is_rejected(self):
        item = self.fixture()
        ext = self.cognition_extension()
        ext["cue_windows"][0]["closure_event_id"] = self.base["events"][1]["event_id"]
        ext["detection_responses"][0]["detection_event_id"] = self.base["events"][2]["event_id"]
        item["extensions"] = {"ATTR_DEF_01": ext}
        self.assertIn(
            "V050_DETECTION_AFTER_CUE_CLOSURE:ATTR_DEF_01:SYN-RESP-01",
            validate_v050_extensions(item),
        )

    def test_detection_at_known_cue_closure_is_not_rejected_by_order_guard(self):
        item = self.fixture()
        ext = self.cognition_extension()
        ext["cue_windows"][0]["closure_event_id"] = self.base["events"][1]["event_id"]
        ext["detection_responses"][0]["detection_event_id"] = self.base["events"][1]["event_id"]
        item["extensions"] = {"ATTR_DEF_01": ext}
        self.assertNotIn(
            "V050_DETECTION_AFTER_CUE_CLOSURE:ATTR_DEF_01:SYN-RESP-01",
            validate_v050_extensions(item),
        )

    def test_decision_after_known_cue_closure_is_rejected(self):
        item = self.fixture()
        ext = self.cognition_extension()
        ext["cue_windows"][0]["closure_event_id"] = self.base["events"][1]["event_id"]
        ext["decision_responses"] = [{
            "decision_id": "SYN-DECISION-02",
            "actor_id": self.base["actor"]["actor_id"],
            "cue_id": "SYN-CUE-01",
            "selected_action_ref": "SYN-ACTION-01",
            "decision_event_id": self.base["events"][2]["event_id"],
            "feasible_action_set_ref": "SYN-ACTION-SET-01",
            "evidence_refs": [self.base["events"][2]["event_id"]],
            "adjudication_state": "UNRESOLVED",
        }]
        item["extensions"] = {"ATTR_DEF_01": ext}
        self.assertIn(
            "V050_DECISION_AFTER_CUE_CLOSURE:ATTR_DEF_01:SYN-DECISION-02",
            validate_v050_extensions(item),
        )

    def test_decision_at_known_cue_closure_is_not_rejected_by_order_guard(self):
        item = self.fixture()
        ext = self.cognition_extension()
        ext["cue_windows"][0]["closure_event_id"] = self.base["events"][1]["event_id"]
        ext["decision_responses"] = [{
            "decision_id": "SYN-DECISION-03",
            "actor_id": self.base["actor"]["actor_id"],
            "cue_id": "SYN-CUE-01",
            "selected_action_ref": "SYN-ACTION-01",
            "decision_event_id": self.base["events"][1]["event_id"],
            "feasible_action_set_ref": "SYN-ACTION-SET-01",
            "evidence_refs": [self.base["events"][1]["event_id"]],
            "adjudication_state": "UNRESOLVED",
        }]
        item["extensions"] = {"ATTR_DEF_01": ext}
        self.assertNotIn(
            "V050_DECISION_AFTER_CUE_CLOSURE:ATTR_DEF_01:SYN-DECISION-03",
            validate_v050_extensions(item),
        )


if __name__ == "__main__":
    unittest.main()
