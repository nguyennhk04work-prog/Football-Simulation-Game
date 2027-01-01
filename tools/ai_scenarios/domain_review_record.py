#!/usr/bin/env python3
"""Validate human football-domain AI trace review records.

This validates review-record completeness and evidence references only. It does
not score football decisions, rank reviewers, or infer AI quality.
"""
from __future__ import annotations

import argparse
import json
import re
from datetime import date
from pathlib import Path
from typing import Any

DIMENSIONS = {
    "possession_support",
    "on_ball_choice",
    "pass_selection",
    "pressing",
    "cover_recovery",
    "perception_honesty",
    "execution_quality",
    "human_ownership",
    "phase_adaptation",
}
DISPOSITIONS = {"Good", "Concern", "Failure", "Not Observable"}
REQUIRED_TOP_LEVEL = {
    "scenario_id", "fixture_revision", "seed", "code_commit",
    "profile_revision", "difficulty_level", "control_mode", "phase_ranges",
    "evidence_packet", "reviewer", "dimensions", "strengths", "failures",
    "unobservable_facts", "follow_up",
}
REQUIRED_EVIDENCE = {
    "actor_ownership_map", "initial_fixture_separate",
    "observation_belief_timeline", "candidate_decision_command_runtime",
    "replay_digest",
}


def _nonempty_string(value: Any) -> bool:
    return isinstance(value, str) and bool(value.strip())


def _is_git_commit_sha(value: Any) -> bool:
    # GitHub commit object IDs in this repository use the full SHA-1 form.
    return isinstance(value, str) and re.fullmatch(r"[0-9a-f]{40}", value) is not None


def validate_review(record: Any) -> list[str]:
    errors: list[str] = []
    if not isinstance(record, dict):
        return ["review root must be an object"]

    missing = sorted(REQUIRED_TOP_LEVEL - record.keys())
    if missing:
        return [f"missing required fields: {missing}"]

    for key in ("scenario_id", "fixture_revision", "profile_revision"):
        if not _nonempty_string(record[key]):
            errors.append(f"{key} must be a non-empty string")
    if not _is_git_commit_sha(record["code_commit"]):
        errors.append("code_commit must be a full 40-character lowercase Git commit SHA")

    seed = record["seed"]
    if not isinstance(seed, int) or isinstance(seed, bool) or seed < 0:
        errors.append("seed must be a non-negative integer")
    level = record["difficulty_level"]
    if not isinstance(level, int) or isinstance(level, bool) or level not in range(1, 9):
        errors.append("difficulty_level must be an integer in 1..8")
    if not isinstance(record["control_mode"], str) or record["control_mode"] not in {"autonomous_ai_vs_ai", "human_controlled_actor"}:
        errors.append("unsupported control_mode")

    if not isinstance(record["phase_ranges"], list) or not record["phase_ranges"]:
        errors.append("phase_ranges must be a non-empty array")
    else:
        seen_phase_ids: set[str] = set()
        previous_end: int | None = None
        for index, item in enumerate(record["phase_ranges"]):
            if not isinstance(item, dict):
                errors.append(f"phase_ranges[{index}] must be an object")
                continue
            phase_id = item.get("phase_id")
            if not _nonempty_string(phase_id):
                errors.append(f"phase_ranges[{index}].phase_id is required")
            elif phase_id in seen_phase_ids:
                errors.append(f"phase_ranges[{index}].phase_id must be unique")
            else:
                seen_phase_ids.add(phase_id)
            valid_bounds = True
            for key in ("start_frame", "end_frame"):
                value = item.get(key)
                if not isinstance(value, int) or isinstance(value, bool) or value < 0:
                    errors.append(f"phase_ranges[{index}].{key} must be a non-negative integer")
                    valid_bounds = False
            if valid_bounds:
                start, end = item["start_frame"], item["end_frame"]
                if end < start:
                    errors.append(f"phase_ranges[{index}] end_frame precedes start_frame")
                else:
                    if previous_end is not None and start <= previous_end:
                        errors.append(f"phase_ranges[{index}] overlaps or is out of chronological order")
                    previous_end = end

    evidence = record["evidence_packet"]
    if not isinstance(evidence, dict):
        errors.append("evidence_packet must be an object")
    else:
        for key in sorted(REQUIRED_EVIDENCE):
            if key not in evidence:
                errors.append(f"evidence_packet.{key} is missing")
            elif key == "initial_fixture_separate":
                if evidence[key] is not True:
                    errors.append("evidence_packet.initial_fixture_separate must be true")
            elif not _nonempty_string(evidence[key]):
                errors.append(f"evidence_packet.{key} must identify available evidence")

    reviewer = record["reviewer"]
    if not isinstance(reviewer, dict):
        errors.append("reviewer must be an object")
    else:
        for key in ("role_or_qualification", "review_date"):
            if not _nonempty_string(reviewer.get(key)):
                errors.append(f"reviewer.{key} is required")
        review_date = reviewer.get("review_date")
        if _nonempty_string(review_date):
            try:
                if date.fromisoformat(review_date).isoformat() != review_date:
                    raise ValueError
            except ValueError:
                errors.append("reviewer.review_date must be a valid ISO-8601 calendar date (YYYY-MM-DD)")

    dimensions = record["dimensions"]
    if not isinstance(dimensions, dict):
        errors.append("dimensions must be an object")
    else:
        missing_dimensions = sorted(DIMENSIONS - dimensions.keys())
        extra_dimensions = dimensions.keys() - DIMENSIONS
        if missing_dimensions:
            errors.append(f"missing dimensions: {missing_dimensions}")
        if extra_dimensions:
            stable_extras = sorted(
                extra_dimensions,
                key=lambda value: (type(value).__name__, repr(value)),
            )
            errors.append(f"unknown dimensions: {stable_extras}")
        for name in sorted(DIMENSIONS & dimensions.keys()):
            item = dimensions[name]
            prefix = f"dimensions.{name}"
            if not isinstance(item, dict):
                errors.append(f"{prefix} must be an object")
                continue
            disposition = item.get("disposition")
            if not isinstance(disposition, str) or disposition not in DISPOSITIONS:
                errors.append(f"{prefix}.disposition must be one of {sorted(DISPOSITIONS)}")
                continue
            refs = item.get("evidence_refs")
            if not isinstance(refs, list):
                errors.append(f"{prefix}.evidence_refs must be an array")
            elif disposition != "Not Observable" and not refs:
                errors.append(f"{prefix} requires evidence_refs for {disposition}")
            elif any(not _nonempty_string(ref) for ref in refs):
                errors.append(f"{prefix}.evidence_refs must contain non-empty frame/event references")
            if disposition == "Not Observable" and not _nonempty_string(item.get("rationale")):
                errors.append(f"{prefix}.rationale is required for Not Observable")

    for key in ("strengths", "failures", "unobservable_facts", "follow_up"):
        if not isinstance(record[key], list):
            errors.append(f"{key} must be an array")
        elif any(not _nonempty_string(value) for value in record[key]):
            errors.append(f"{key} must contain only non-empty strings")

    return errors


def build_report(record: dict[str, Any]) -> dict[str, Any]:
    """Return completeness counts, never a quality score."""
    dispositions = {
        name: record["dimensions"][name]["disposition"]
        for name in sorted(DIMENSIONS)
    }
    counts = {label: sum(value == label for value in dispositions.values())
              for label in sorted(DISPOSITIONS)}
    return {
        "schema_version": 1,
        "validation": "PASS",
        "diagnostic_only": True,
        "quality_score": None,
        "interpretation": (
            "Counts describe reviewer dispositions only; they are not an AI "
            "quality score and must not be used to rank difficulty levels."
        ),
        "dimension_count": len(dispositions),
        "disposition_counts": counts,
        "not_observable_dimensions": [
            name for name, value in dispositions.items() if value == "Not Observable"
        ],
    }


def _reject_duplicate_json_keys(pairs: list[tuple[str, Any]]) -> dict[str, Any]:
    """Reject duplicate object keys instead of silently accepting the last value."""
    result: dict[str, Any] = {}
    for key, value in pairs:
        if key in result:
            raise ValueError(f"duplicate JSON object key: {key}")
        result[key] = value
    return result


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("review", type=Path)
    parser.add_argument("--output", type=Path)
    args = parser.parse_args()
    try:
        record = json.loads(
            args.review.read_text(encoding="utf-8"),
            object_pairs_hook=_reject_duplicate_json_keys,
        )
        errors = validate_review(record)
        if errors:
            raise ValueError("; ".join(errors))
        report = build_report(record)
        rendered = json.dumps(report, sort_keys=True, indent=2, allow_nan=False) + "\n"
        if args.output:
            args.output.write_text(rendered, encoding="utf-8")
        else:
            print(rendered, end="")
    except (OSError, json.JSONDecodeError, ValueError) as exc:
        parser.error(str(exc))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
