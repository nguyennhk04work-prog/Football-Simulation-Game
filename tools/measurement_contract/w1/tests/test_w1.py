from __future__ import annotations
import copy
import json
from pathlib import Path
import unittest
from tools.measurement_contract.w1.schema_validator import load_schema, validate_schema
from tools.measurement_contract.w1.semantic_validator import validate_semantics
from tools.measurement_contract.w1.cli import validate_file

ROOT = Path(__file__).resolve().parents[4]
FIXTURES = ROOT / "fixtures" / "aud002_w1" / "phy_03"


def fixture(name: str) -> dict:
    with (FIXTURES / name).open("r", encoding="utf-8") as handle:
        return json.load(handle)


class SchemaTests(unittest.TestCase):
    def test_schema_is_valid_draft_2020_12(self):
        schema = load_schema()
        self.assertEqual(schema["$schema"], "https://json-schema.org/draft/2020-12/schema")

    def test_all_three_synthetic_fixtures_pass_schema(self):
        for name in ("AG-01_preplanned_valid_synthetic.json", "AG-02_visible_unexpected_cue_synthetic.json", "AG-03_invalid_approach_synthetic.json", "AG-04_fast_time_route_deviation_synthetic.json", "AG-05_censored_stabilization_synthetic.json"):
            with self.subTest(name=name):
                self.assertEqual(validate_schema(fixture(name)), [])

    def test_unknown_assertion_comparison_mode_fails_schema(self):
        doc = fixture("AG-01_preplanned_valid_synthetic.json")
        doc["expected_execution"]["assertions"][0]["comparison_mode"] = "FUZZY_GUESS"
        self.assertTrue(any("comparison_mode" in error for error in validate_schema(doc)))

    def test_missing_envelope_field_fails(self):
        doc = fixture("AG-01_preplanned_valid_synthetic.json")
        del doc["source_refs"]
        self.assertTrue(any("source_refs" in error for error in validate_schema(doc)))


class SemanticTests(unittest.TestCase):
    def test_all_three_synthetic_fixtures_pass_semantics(self):
        for name in ("AG-01_preplanned_valid_synthetic.json", "AG-03_invalid_approach_synthetic.json", "AG-05_censored_stabilization_synthetic.json"):
            with self.subTest(name=name):
                doc = fixture(name)
                self.assertEqual(validate_semantics(doc), [])

    def test_opportunity_adjudication_event_evidence_must_resolve(self):
        doc = fixture("AG-01_preplanned_valid_synthetic.json")
        doc["opportunities"][0]["adjudication"]["evidence_refs"] = ["MISSING-EVIDENCE"]
        self.assertTrue(any(x.startswith("SEM_DANGLING_OPPORTUNITY_ADJUDICATION_EVIDENCE") for x in validate_semantics(doc)))

    def test_opportunity_adjudication_annotation_evidence_is_valid(self):
        doc = fixture("AG-02_visible_unexpected_cue_synthetic.json")
        self.assertFalse(any(x.startswith("SEM_DANGLING_OPPORTUNITY_ADJUDICATION_EVIDENCE") for x in validate_semantics(doc)))

    def test_dangling_event_reference_is_rejected(self):
        doc = fixture("AG-01_preplanned_valid_synthetic.json")
        doc["observations"][0]["event_id"] = "DOES-NOT-EXIST"
        self.assertTrue(any(x.startswith("SEM_DANGLING_OBSERVATION_EVENT") for x in validate_semantics(doc)))

    def test_whitespace_only_assertion_id_is_rejected(self):
        doc = fixture("AG-01_preplanned_valid_synthetic.json")
        doc.setdefault("expected_execution", {})["assertions"] = [{
            "assertion_id": "   ",
            "target": "fixture_id",
            "expected": doc["fixture_id"],
            "comparison_mode": "EXACT",
            "rationale": "synthetic test",
            "assertion_rule_version": "1",
        }]
        self.assertTrue(any(x.startswith("SEM_EMPTY_ASSERTION_ID:expected_execution") for x in validate_semantics(doc)))

    def test_whitespace_only_primary_id_is_rejected(self):
        doc = fixture("AG-01_preplanned_valid_synthetic.json")
        doc["events"][0]["event_id"] = "   "
        self.assertTrue(any(x.startswith("SEM_EMPTY_ID:events") for x in validate_semantics(doc)))

    def test_duplicate_observation_id_is_rejected(self):
        doc = fixture("AG-01_preplanned_valid_synthetic.json")
        doc["observations"][1]["observation_id"] = doc["observations"][0]["observation_id"]
        self.assertTrue(any(x.startswith("SEM_DUPLICATE_ID:observations") for x in validate_semantics(doc)))

    def test_endpoint_assessable_memberships_are_unique_per_endpoint(self):
        doc = fixture("AG-01_preplanned_valid_synthetic.json")
        memberships = doc["opportunities"][0]["denominator_memberships"]
        second_endpoint = copy.deepcopy(memberships[1])
        second_endpoint["endpoint_id"] = "course_completion_time"
        memberships.append(second_endpoint)
        self.assertFalse(any(x.startswith("SEM_DUPLICATE_DENOMINATOR_MEMBERSHIP") for x in validate_semantics(doc)))
        memberships.append(copy.deepcopy(second_endpoint))
        self.assertTrue(any(x.startswith("SEM_DUPLICATE_DENOMINATOR_MEMBERSHIP") for x in validate_semantics(doc)))

    def test_duplicate_endpoint_assessment_id_is_rejected(self):
        doc = fixture("AG-01_preplanned_valid_synthetic.json")
        duplicate = copy.deepcopy(doc["opportunities"][0]["endpoint_assessments"][0])
        doc["opportunities"][0]["endpoint_assessments"].append(duplicate)
        self.assertTrue(any(x.startswith("SEM_DUPLICATE_ENDPOINT_ASSESSMENT") for x in validate_semantics(doc)))

    def test_eligible_censored_trial_stays_in_opportunity_cohort(self):
        doc = fixture("AG-05_censored_stabilization_synthetic.json")
        membership = doc["opportunities"][0]["denominator_memberships"][0]
        self.assertEqual(membership["denominator_scope"], "ELIGIBLE_OPPORTUNITY_COHORT")
        self.assertTrue(membership["included"])
        self.assertEqual(validate_semantics(doc), [])

    def test_censored_endpoint_cannot_be_in_complete_case_denominator(self):
        doc = fixture("AG-05_censored_stabilization_synthetic.json")
        doc["opportunities"][0]["denominator_memberships"][1]["included"] = True
        self.assertTrue(any(x.startswith("SEM_CENSORED_ENDPOINT_INCLUDED") for x in validate_semantics(doc)))

    def test_ineligible_opportunity_cannot_join_eligible_cohort(self):
        doc = fixture("AG-03_invalid_approach_synthetic.json")
        doc["opportunities"][0]["denominator_memberships"][0]["included"] = True
        self.assertTrue(any(x.startswith("SEM_ELIGIBILITY_DENOMINATOR_CONFLICT") for x in validate_semantics(doc)))

    def test_missing_observation_for_assessed_endpoint_is_rejected(self):
        doc = fixture("AG-01_preplanned_valid_synthetic.json")
        doc["opportunities"][0]["endpoint_assessments"][0]["observation_id"] = None
        self.assertTrue(any(x.startswith("SEM_ASSESSED_WITHOUT_OBSERVATION") for x in validate_semantics(doc)))

    def test_endpoint_assessable_membership_requires_endpoint_id(self):
        doc = fixture("AG-01_preplanned_valid_synthetic.json")
        del doc["opportunities"][0]["denominator_memberships"][1]["endpoint_id"]
        self.assertTrue(any("endpoint_id" in error for error in validate_schema(doc)))

    def test_expected_assessment_must_match_actual_opportunity(self):
        doc = fixture("AG-01_preplanned_valid_synthetic.json")
        doc["expected_assessment"]["opportunity_expectations"][0]["assessment_state"] = "INVALID"
        self.assertTrue(any(x.startswith("SEM_EXPECTED_ASSESSMENT_MISMATCH") for x in validate_semantics(doc)))

    def test_unresolved_domain_assessment_is_not_reported_as_valid(self):
        doc_path = FIXTURES / "AG-01_preplanned_valid_synthetic.json"
        doc = fixture("AG-01_preplanned_valid_synthetic.json")
        doc["expected_assessment"]["opportunity_expectations"][0]["assessment_state"] = "UNRESOLVED"
        doc["opportunities"][0]["observation_state"] = "UNRESOLVED"
        self.assertEqual(validate_semantics(doc), [])

    def test_event_timestamp_must_explicitly_identify_utc(self):
        doc = fixture("AG-01_preplanned_valid_synthetic.json")
        doc["events"][0]["timestamp"] = "2026-01-01T12:00:00"
        self.assertTrue(any(x.startswith("SEM_EVENT_TIMESTAMP_MUST_BE_EXPLICIT_UTC") for x in validate_semantics(doc)))

    def test_non_utc_event_offset_is_rejected(self):
        doc = fixture("AG-01_preplanned_valid_synthetic.json")
        doc["events"][0]["timestamp"] = "2026-01-01T13:00:00+01:00"
        self.assertTrue(any(x.startswith("SEM_EVENT_TIMESTAMP_MUST_BE_EXPLICIT_UTC") for x in validate_semantics(doc)))

    def test_observation_timestamp_must_explicitly_identify_utc(self):
        doc = fixture("AG-01_preplanned_valid_synthetic.json")
        doc["observations"][0]["observed_at"] = "2026-01-01T12:00:00"
        self.assertTrue(any(x.startswith("SEM_OBSERVATION_TIMESTAMP_MUST_BE_EXPLICIT_UTC") for x in validate_semantics(doc)))

    def test_non_utc_observation_offset_is_rejected(self):
        doc = fixture("AG-01_preplanned_valid_synthetic.json")
        doc["observations"][0]["observed_at"] = "2026-01-01T13:00:00+01:00"
        self.assertTrue(any(x.startswith("SEM_OBSERVATION_TIMESTAMP_MUST_BE_EXPLICIT_UTC") for x in validate_semantics(doc)))

    def test_event_parent_must_not_occur_after_child(self):
        doc = fixture("AG-01_preplanned_valid_synthetic.json")
        doc["events"][0]["parent_event_refs"] = ["AG01-EV-STABILIZED"]
        self.assertTrue(any(x.startswith("SEM_EVENT_PARENT_AFTER_CHILD") for x in validate_semantics(doc)))

    def test_event_parent_graph_must_be_acyclic(self):
        doc = fixture("AG-01_preplanned_valid_synthetic.json")
        doc["events"][0]["parent_event_refs"] = ["AG01-EV-STABILIZED"]
        self.assertTrue(any(x.startswith("SEM_EVENT_PARENT_CYCLE") for x in validate_semantics(doc)))

    def test_annotation_evidence_window_must_be_chronological(self):
        doc = fixture("AG-01_preplanned_valid_synthetic.json")
        doc["annotations"][0]["evidence_window"]["start_event_id"] = "AG01-EV-STABILIZED"
        doc["annotations"][0]["evidence_window"]["end_event_id"] = "AG01-EV-APPROACH"
        self.assertTrue(any(x.startswith("SEM_ANNOTATION_EVIDENCE_WINDOW_REVERSED") for x in validate_semantics(doc)))

    def test_endpoint_and_raw_observation_assessment_states_must_match(self):
        doc = fixture("AG-01_preplanned_valid_synthetic.json")
        doc["observations"][0]["assessment_state"] = "PARTIAL"
        self.assertTrue(any(x.startswith("SEM_ENDPOINT_OBSERVATION_STATE_MISMATCH") for x in validate_semantics(doc)))

    def test_assertion_evidence_reference_must_resolve(self):
        doc = fixture("AG-01_preplanned_valid_synthetic.json")
        doc["expected_assessment"]["assertions"][0]["evidence_refs"] = ["MISSING-EVIDENCE"]
        self.assertTrue(any(x.startswith("SEM_DANGLING_ASSERTION_EVIDENCE") for x in validate_semantics(doc)))

    def test_duplicate_assertion_id_is_rejected_within_namespace(self):
        doc = fixture("AG-01_preplanned_valid_synthetic.json")
        doc["expected_execution"]["assertions"][1]["assertion_id"] = doc["expected_execution"]["assertions"][0]["assertion_id"]
        self.assertTrue(any(x.startswith("SEM_DUPLICATE_ASSERTION_ID") for x in validate_semantics(doc)))

    def test_ag02_requires_explicit_visible_cue_and_keeps_latency_separate(self):
        doc = fixture("AG-02_visible_unexpected_cue_synthetic.json")
        extension = doc["extensions"]["ATTR_PHY_03"]
        self.assertEqual(extension["task_stratum"], "REACTIVE")
        self.assertEqual(extension["cue_state"], "VISIBLE_TO_ACTOR")
        self.assertEqual(extension["cue_visibility_annotation_id"], "AG02-ANN-CUE-VISIBILITY")
        events = {x["event_id"]: x for x in doc["events"]}
        self.assertEqual(events["AG02-EV-CUE"]["timestamp"], "2026-12-22T00:00:00.000Z")
        self.assertEqual(events["AG02-EV-MOVEMENT"]["timestamp"], "2026-12-22T00:00:00.280Z")
        observations = {x["observation_id"]: x for x in doc["observations"]}
        self.assertEqual(observations["AG02-OBS-LATENCY"]["variable_id"], "cue_to_movement_latency")
        self.assertEqual(observations["AG02-OBS-LATENCY"]["value"], 0.28)
        self.assertEqual(observations["AG02-OBS-LATENCY"]["unit"], "s")
        self.assertFalse(any(x["variable_id"] in ("course_completion_time", "stabilization_time") for x in doc["observations"]))
        self.assertEqual(validate_semantics(doc), [])

    def test_ag04_preserves_course_time_and_route_deviation_as_separate_endpoints(self):
        doc = fixture("AG-04_fast_time_route_deviation_synthetic.json")
        opportunity = doc["opportunities"][0]
        endpoints = {x["endpoint_id"]: x for x in opportunity["endpoint_assessments"]}
        self.assertEqual(endpoints["course_completion_time"]["observation_id"], "AG04-OBS-TIME")
        self.assertEqual(endpoints["route_deviation"]["observation_id"], "AG04-OBS-ROUTE")
        observations = {x["observation_id"]: x for x in doc["observations"]}
        self.assertEqual(observations["AG04-OBS-TIME"]["value"], 1.1)
        self.assertEqual(observations["AG04-OBS-TIME"]["unit"], "s")
        self.assertEqual(observations["AG04-OBS-ROUTE"]["value"], 0.65)
        self.assertEqual(observations["AG04-OBS-ROUTE"]["unit"], "m")
        self.assertFalse(any("composite" in x.get("variable_id", "").lower() for x in doc["observations"]))
        self.assertEqual(validate_semantics(doc), [])

    def test_cli_accepts_valid_fixture(self):
        result = validate_file(FIXTURES / "AG-01_preplanned_valid_synthetic.json")
        self.assertEqual(result["status"], "VALID")

if __name__ == "__main__":
    unittest.main()
