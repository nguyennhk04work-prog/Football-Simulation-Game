import json
import unittest

try:
    from domain_review_record import (
        DIMENSIONS,
        _reject_duplicate_json_keys,
        build_report,
        validate_review,
    )
except ModuleNotFoundError as exc:
    if exc.name != "domain_review_record":
        raise
    raise unittest.SkipTest("domain review validator is introduced by its own pending PR")


def valid_record():
    return {
        "scenario_id": "build_up_001",
        "fixture_revision": "sha256:fixture",
        "seed": 7,
        "code_commit": "a" * 40,
        "profile_revision": "level4-fixture-v1",
        "difficulty_level": 4,
        "control_mode": "autonomous_ai_vs_ai",
        "phase_ranges": [{"phase_id": "build_up", "start_frame": 0, "end_frame": 60}],
        "evidence_packet": {
            "actor_ownership_map": "ownership.json",
            "initial_fixture_separate": True,
            "observation_belief_timeline": "beliefs.json",
            "candidate_decision_command_runtime": "events.json",
            "replay_digest": "sha256:trace",
        },
        "reviewer": {"role_or_qualification": "football analyst", "review_date": "2026-12-31"},
        "dimensions": {
            name: {"disposition": "Good", "evidence_refs": ["frame:12/event:4"]}
            for name in DIMENSIONS
        },
        "strengths": ["Support options remain distinct."],
        "failures": [],
        "unobservable_facts": [],
        "follow_up": ["Repeat with a blocked passing lane."],
    }


class DomainReviewRecordTests(unittest.TestCase):
    def test_accepts_complete_review_without_creating_quality_score(self):
        record = valid_record()
        self.assertEqual(validate_review(record), [])
        report = build_report(record)
        self.assertEqual(report["dimension_count"], 9)
        self.assertIsNone(report["quality_score"])
        self.assertEqual(report["disposition_counts"]["Good"], 9)

    def test_json_parser_rejects_duplicate_object_keys_at_any_depth(self):
        for payload in (
            '{"code_commit":"trusted","code_commit":"overridden"}',
            '{"reviewer":{"role":"analyst","role":"unknown"}}',
        ):
            with self.subTest(payload=payload):
                with self.assertRaisesRegex(ValueError, "duplicate JSON object key"):
                    json.loads(payload, object_pairs_hook=_reject_duplicate_json_keys)

    def test_requires_full_canonical_git_commit_sha(self):
        for invalid in ("abc123", "g" * 40, "A" * 40, "a" * 64):
            with self.subTest(code_commit=invalid):
                record = valid_record()
                record["code_commit"] = invalid
                self.assertTrue(any(
                    "code_commit must be a full 40-character lowercase Git commit SHA" in error
                    for error in validate_review(record)
                ))

    def test_requires_all_nine_dimensions(self):
        record = valid_record()
        record["dimensions"].pop("pressing")
        self.assertTrue(any("missing dimensions" in error for error in validate_review(record)))

    def test_requires_evidence_for_observable_dispositions(self):
        record = valid_record()
        record["dimensions"]["pass_selection"]["evidence_refs"] = []
        self.assertTrue(any("requires evidence_refs" in error for error in validate_review(record)))

    def test_not_observable_requires_rationale_and_is_reported_separately(self):
        record = valid_record()
        record["dimensions"]["execution_quality"] = {
            "disposition": "Not Observable",
            "evidence_refs": [],
            "rationale": "Trace does not include authoritative runtime deltas.",
        }
        self.assertEqual(validate_review(record), [])
        report = build_report(record)
        self.assertEqual(report["not_observable_dimensions"], ["execution_quality"])
        self.assertEqual(report["disposition_counts"]["Not Observable"], 1)
        self.assertIsNone(report["quality_score"])

    def test_rejects_incomplete_evidence_packet(self):
        record = valid_record()
        record["evidence_packet"]["observation_belief_timeline"] = False
        self.assertTrue(any("observation_belief_timeline" in error for error in validate_review(record)))

    def test_rejects_invalid_phase_range_and_difficulty(self):
        record = valid_record()
        record["difficulty_level"] = 9
        record["phase_ranges"][0]["end_frame"] = -1
        errors = validate_review(record)
        self.assertTrue(any("difficulty_level" in error for error in errors))
        self.assertTrue(any("end_frame" in error for error in errors))

    def test_unhashable_enum_values_are_reported_not_raised(self):
        record = valid_record()
        record["control_mode"] = []
        record["dimensions"]["pressing"]["disposition"] = []
        errors = validate_review(record)
        self.assertTrue(any("unsupported control_mode" in error for error in errors))
        self.assertTrue(any("disposition must be one of" in error for error in errors))

    def test_rejects_unknown_dimensions_and_dispositions(self):
        record = valid_record()
        record["dimensions"]["pressing"]["disposition"] = "Excellent"
        record["dimensions"]["invented_metric"] = {"disposition": "Good", "evidence_refs": ["frame:1"]}
        errors = validate_review(record)
        self.assertTrue(any("unknown dimensions" in error for error in errors))
        self.assertTrue(any("disposition must be one of" in error for error in errors))

    def test_mixed_type_unknown_dimension_keys_return_validation_errors(self):
        record = valid_record()
        record["dimensions"]["invented_metric"] = {
            "disposition": "Good", "evidence_refs": ["frame:1"]
        }
        record["dimensions"][7] = {
            "disposition": "Good", "evidence_refs": ["frame:2"]
        }
        errors = validate_review(record)
        self.assertTrue(any("unknown dimensions" in error for error in errors))

    def test_rejects_overlapping_or_out_of_order_phase_ranges(self):
        record = valid_record()
        record["phase_ranges"] = [
            {"phase_id": "build_up", "start_frame": 0, "end_frame": 60},
            {"phase_id": "transition", "start_frame": 55, "end_frame": 90},
        ]
        self.assertTrue(any("overlaps or is out of chronological order" in error
                            for error in validate_review(record)))

    def test_rejects_duplicate_phase_ids(self):
        record = valid_record()
        record["phase_ranges"] = [
            {"phase_id": "build_up", "start_frame": 0, "end_frame": 20},
            {"phase_id": "build_up", "start_frame": 21, "end_frame": 40},
        ]
        self.assertTrue(any("phase_id must be unique" in error
                            for error in validate_review(record)))

    def test_rejects_invalid_calendar_date(self):
        record = valid_record()
        record["reviewer"]["review_date"] = "2026-02-30"
        self.assertTrue(any("ISO-8601 calendar date" in error
                            for error in validate_review(record)))

    def test_evidence_references_cannot_be_boolean_placeholders(self):
        record = valid_record()
        record["evidence_packet"]["replay_digest"] = True
        self.assertTrue(any("replay_digest must identify available evidence" in error
                            for error in validate_review(record)))


if __name__ == "__main__":
    unittest.main()
