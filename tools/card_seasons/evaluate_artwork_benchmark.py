#!/usr/bin/env python3
"""Evaluate human-adjudicated real-photo artwork discovery benchmark datasets.

This is a diagnostic evaluator, not an identity verifier or artwork approver.
All labels must be independently reviewed and adjudicated before evaluation.
"""
from __future__ import annotations

import argparse
import json
import math
import re
from pathlib import Path
from typing import Any

SHA256_RE = re.compile(r"^[0-9a-f]{64}$")
COMPOSITION_MODES = {"isolated_cutout", "contextual_group"}
EDGE_SEVERITIES = {"none", "minor", "major", "not_applicable"}


def validate_dataset(data: Any) -> list[str]:
    errors: list[str] = []
    if not isinstance(data, dict):
        return ["dataset must be a JSON object"]
    if data.get("schemaVersion") != 1:
        errors.append("schemaVersion must be 1")
    for field in ("datasetId", "annotationPolicyVersion"):
        if not isinstance(data.get(field), str) or not data[field].strip():
            errors.append(f"{field} must be a non-empty string")
    samples = data.get("samples")
    if not isinstance(samples, list) or not samples:
        return errors + ["samples must be a non-empty array"]

    seen: set[str] = set()
    for index, sample in enumerate(samples):
        prefix = f"samples[{index}]"
        if not isinstance(sample, dict):
            errors.append(f"{prefix} must be an object")
            continue
        candidate_id = sample.get("candidateId")
        if not isinstance(candidate_id, str) or not candidate_id.strip():
            errors.append(f"{prefix}.candidateId must be a non-empty string")
        elif candidate_id in seen:
            errors.append(f"{prefix}.candidateId is duplicated")
        else:
            seen.add(candidate_id)

        digest = sample.get("sourceImageSha256")
        if not isinstance(digest, str) or not SHA256_RE.fullmatch(digest):
            errors.append(f"{prefix}.sourceImageSha256 must be 64 lowercase hexadecimal characters")
        for field in ("sourcePageUrl", "sourceLicense"):
            if not isinstance(sample.get(field), str) or not sample[field].strip():
                errors.append(f"{prefix}.{field} must be a non-empty string")

        for field in ("subjectMatch", "momentMatch", "rankerHardReject", "adjudicated"):
            if type(sample.get(field)) is not bool:
                errors.append(f"{prefix}.{field} must be boolean")
        if sample.get("adjudicated") is not True:
            errors.append(f"{prefix}.adjudicated must be true")
        reviewer_count = sample.get("independentReviewerCount")
        if type(reviewer_count) is not int or reviewer_count < 2:
            errors.append(f"{prefix}.independentReviewerCount must be an integer >= 2")

        score = sample.get("rankerScore")
        if type(score) not in (int, float) or not math.isfinite(score) or not 0 <= score <= 1:
            errors.append(f"{prefix}.rankerScore must be finite and in [0,1]")
        rank = sample.get("rankerRank")
        if type(rank) is not int or rank < 1:
            errors.append(f"{prefix}.rankerRank must be an integer >= 1")
        review_seconds = sample.get("reviewSeconds")
        if type(review_seconds) not in (int, float) or not math.isfinite(review_seconds) or review_seconds < 0:
            errors.append(f"{prefix}.reviewSeconds must be finite and >= 0")

        mode = sample.get("compositionMode")
        if mode not in COMPOSITION_MODES:
            errors.append(f"{prefix}.compositionMode must be isolated_cutout or contextual_group")
        severity = sample.get("maskEdgeDefectSeverity")
        if severity not in EDGE_SEVERITIES:
            errors.append(f"{prefix}.maskEdgeDefectSeverity is invalid")
        elif mode == "isolated_cutout" and severity == "not_applicable":
            errors.append(f"{prefix}.maskEdgeDefectSeverity is required for isolated_cutout")
        elif mode == "contextual_group" and severity != "not_applicable":
            errors.append(f"{prefix}.maskEdgeDefectSeverity must be not_applicable for contextual_group")

    return errors


def evaluate_dataset(data: dict[str, Any], top_k: int = 5) -> dict[str, Any]:
    if type(top_k) is not int or top_k < 1:
        raise ValueError("top_k must be an integer >= 1")
    errors = validate_dataset(data)
    if errors:
        raise ValueError("invalid benchmark dataset: " + "; ".join(errors))

    samples = data["samples"]
    relevant = [s for s in samples if s["subjectMatch"] and s["momentMatch"]]
    hard_rejected_relevant = [s for s in relevant if s["rankerHardReject"]]
    eligible_wrong = [
        s for s in samples
        if not s["rankerHardReject"] and not (s["subjectMatch"] and s["momentMatch"])
    ]
    ordered_relevant = sorted(relevant, key=lambda s: s["rankerRank"])
    isolated = [s for s in samples if s["compositionMode"] == "isolated_cutout"]
    defects = [s for s in isolated if s["maskEdgeDefectSeverity"] in {"minor", "major"}]

    return {
        "schemaVersion": 1,
        "datasetId": data["datasetId"],
        "sampleCount": len(samples),
        "fullyRelevantCount": len(relevant),
        "rankerTriage": {
            "hardRejectFalseRejectCount": len(hard_rejected_relevant),
            "hardRejectFalseRejectRate": (
                len(hard_rejected_relevant) / len(relevant) if relevant else None
            ),
            "eligibleWrongSubjectOrMomentCount": len(eligible_wrong),
            "eligibleWrongSubjectOrMomentRate": (
                len(eligible_wrong) / len(samples) if samples else None
            ),
            "interpretation": (
                "Triage diagnostics only. Eligible candidates are not approved; "
                "human identity, moment, rights and visual review remain mandatory."
            ),
        },
        "ranking": {
            "recallAtK": (
                sum(1 for s in relevant if s["rankerRank"] <= top_k) / len(relevant)
                if relevant else None
            ),
            "meanReciprocalRank": (
                sum(1 / s["rankerRank"] for s in relevant) / len(relevant)
                if relevant else None
            ),
            "topK": top_k,
        },
        "humanReview": {
            "meanReviewSeconds": sum(s["reviewSeconds"] for s in samples) / len(samples),
            "isolatedCutoutCount": len(isolated),
            "maskEdgeDefectCount": len(defects),
            "maskEdgeDefectRate": len(defects) / len(isolated) if isolated else None,
            "majorMaskEdgeDefectCount": sum(
                1 for s in isolated if s["maskEdgeDefectSeverity"] == "major"
            ),
        },
        "limitations": [
            "Results describe only this adjudicated sample set and its annotation policy.",
            "Text metadata matches do not authenticate player identity or historical moment.",
            "Triage eligibility is not approval for prototype or production use.",
            "No result here establishes legal permission beyond the recorded source-license metadata.",
        ],
    }


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("dataset", type=Path)
    parser.add_argument("--top-k", type=int, default=5)
    parser.add_argument("--output", type=Path)
    args = parser.parse_args()
    try:
        dataset = json.loads(args.dataset.read_text(encoding="utf-8"))
        report = evaluate_dataset(dataset, args.top_k)
    except (OSError, json.JSONDecodeError, ValueError) as exc:
        parser.error(str(exc))
    rendered = json.dumps(report, indent=2, ensure_ascii=False) + "\n"
    if args.output:
        args.output.parent.mkdir(parents=True, exist_ok=True)
        args.output.write_text(rendered, encoding="utf-8")
    else:
        print(rendered, end="")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
