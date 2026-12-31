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
    ranks_by_query: dict[str, set[int]] = {}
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

        query_id = sample.get("queryId")
        if not isinstance(query_id, str) or not query_id.strip():
            errors.append(f"{prefix}.queryId must be a non-empty string")
        digest = sample.get("sourceImageSha256")
        if not isinstance(digest, str) or not SHA256_RE.fullmatch(digest):
            errors.append(f"{prefix}.sourceImageSha256 must be 64 lowercase hexadecimal characters")
        source_page_url = sample.get("sourcePageUrl")
        if not isinstance(source_page_url, str) or not source_page_url.startswith("https://"):
            errors.append(f"{prefix}.sourcePageUrl must be an HTTPS URL")
        if not isinstance(sample.get("sourceLicense"), str) or not sample["sourceLicense"].strip():
            errors.append(f"{prefix}.sourceLicense must be a non-empty string")

        for field in ("subjectMatch", "momentMatch", "rankerHardReject", "adjudicated"):
            if type(sample.get(field)) is not bool:
                errors.append(f"{prefix}.{field} must be boolean")
        if sample.get("adjudicated") is not True:
            errors.append(f"{prefix}.adjudicated must be true")
        mode = sample.get("compositionMode")
        reviewer_count = sample.get("independentReviewerCount")
        reviewer_ids = sample.get("reviewerIds")
        reviews = sample.get("reviews")
        valid_reviewer_ids = (
            isinstance(reviewer_ids, list)
            and all(isinstance(reviewer_id, str) and reviewer_id.strip() for reviewer_id in reviewer_ids)
        )
        if not valid_reviewer_ids:
            errors.append(f"{prefix}.reviewerIds must be an array of non-empty pseudonymous IDs")
        else:
            if len(reviewer_ids) < 2:
                errors.append(f"{prefix}.reviewerIds must contain at least two independent reviewers")
            if len(set(reviewer_ids)) != len(reviewer_ids):
                errors.append(f"{prefix}.reviewerIds must be unique")
        if type(reviewer_count) is not int or reviewer_count < 2:
            errors.append(f"{prefix}.independentReviewerCount must be an integer >= 2")
        elif valid_reviewer_ids and reviewer_count != len(reviewer_ids):
            errors.append(f"{prefix}.independentReviewerCount must equal len(reviewerIds)")

        adjudicator_id = sample.get("adjudicatorId")
        if not isinstance(adjudicator_id, str) or not adjudicator_id.strip():
            errors.append(f"{prefix}.adjudicatorId must be a non-empty pseudonymous ID")
        elif valid_reviewer_ids and adjudicator_id in reviewer_ids:
            errors.append(f"{prefix}.adjudicatorId must be independent from reviewerIds")

        if not isinstance(reviews, list) or len(reviews) < 2:
            errors.append(f"{prefix}.reviews must contain at least two independent review records")
        else:
            review_ids = []
            review_times = []
            for review_index, review in enumerate(reviews):
                review_prefix = f"{prefix}.reviews[{review_index}]"
                if not isinstance(review, dict):
                    errors.append(f"{review_prefix} must be an object")
                    continue
                reviewer_id = review.get("reviewerId")
                if not isinstance(reviewer_id, str) or not reviewer_id.strip():
                    errors.append(f"{review_prefix}.reviewerId must be a non-empty pseudonymous ID")
                else:
                    review_ids.append(reviewer_id)
                for field in ("subjectMatch", "momentMatch"):
                    if type(review.get(field)) is not bool:
                        errors.append(f"{review_prefix}.{field} must be boolean")
                review_time = review.get("reviewSeconds")
                if type(review_time) not in (int, float) or not math.isfinite(review_time) or review_time < 0:
                    errors.append(f"{review_prefix}.reviewSeconds must be finite and >= 0")
                else:
                    review_times.append(float(review_time))
                review_edge = review.get("maskEdgeDefectSeverity")
                if not isinstance(review_edge, str) or review_edge not in EDGE_SEVERITIES:
                    errors.append(f"{review_prefix}.maskEdgeDefectSeverity is invalid")
                elif mode == "isolated_cutout" and review_edge == "not_applicable":
                    errors.append(f"{review_prefix}.maskEdgeDefectSeverity is required for isolated_cutout")
                elif mode == "contextual_group" and review_edge != "not_applicable":
                    errors.append(f"{review_prefix}.maskEdgeDefectSeverity must be not_applicable for contextual_group")
            if len(review_ids) != len(set(review_ids)):
                errors.append(f"{prefix}.reviews must have unique reviewerId values")
            if valid_reviewer_ids and set(review_ids) != set(reviewer_ids):
                errors.append(f"{prefix}.reviewerIds must match the reviewerId values in reviews")
            if review_times and len(review_times) == len(reviews):
                mean_review_time = sum(review_times) / len(review_times)
                reported_review_time = sample.get("reviewSeconds")
                if (type(reported_review_time) not in (int, float)
                        or not math.isfinite(reported_review_time)
                        or not math.isclose(float(reported_review_time), mean_review_time, rel_tol=1e-6, abs_tol=1e-6)):
                    errors.append(f"{prefix}.reviewSeconds must equal the mean of reviews[].reviewSeconds")

        adjudication = sample.get("adjudication")
        if not isinstance(adjudication, dict):
            errors.append(f"{prefix}.adjudication must be an object")
        else:
            if adjudication.get("adjudicatorId") != adjudicator_id:
                errors.append(f"{prefix}.adjudication.adjudicatorId must match adjudicatorId")
            for field in ("subjectMatch", "momentMatch", "maskEdgeDefectSeverity"):
                if adjudication.get(field) != sample.get(field):
                    errors.append(f"{prefix}.adjudication.{field} must match the adjudicated sample field")
            rationale = adjudication.get("rationale")
            if not isinstance(rationale, str) or not rationale.strip():
                errors.append(f"{prefix}.adjudication.rationale must be a non-empty string")
            if isinstance(reviews, list) and len(reviews) >= 2 and all(isinstance(review, dict) for review in reviews):
                disagreements = any(
                    any(review.get(field) != reviews[0].get(field) for review in reviews[1:])
                    for field in ("subjectMatch", "momentMatch", "maskEdgeDefectSeverity")
                )
                if disagreements and isinstance(rationale, str) and len(rationale.strip()) < 20:
                    errors.append(f"{prefix}.adjudication.rationale must explain reviewer disagreement (>= 20 characters)")


        score = sample.get("rankerScore")
        if type(score) not in (int, float) or not math.isfinite(score) or not 0 <= score <= 1:
            errors.append(f"{prefix}.rankerScore must be finite and in [0,1]")
        rank = sample.get("rankerRank")
        if type(rank) is not int or rank < 1:
            errors.append(f"{prefix}.rankerRank must be an integer >= 1")
        elif isinstance(query_id, str) and query_id.strip():
            ranks = ranks_by_query.setdefault(query_id, set())
            if rank in ranks:
                errors.append(f"{prefix}.rankerRank is duplicated within queryId {query_id}")
            ranks.add(rank)
        review_seconds = sample.get("reviewSeconds")
        if type(review_seconds) not in (int, float) or not math.isfinite(review_seconds) or review_seconds < 0:
            errors.append(f"{prefix}.reviewSeconds must be finite and >= 0")

        mode = sample.get("compositionMode")
        if not isinstance(mode, str) or mode not in COMPOSITION_MODES:
            errors.append(f"{prefix}.compositionMode must be isolated_cutout or contextual_group")
        severity = sample.get("maskEdgeDefectSeverity")
        if not isinstance(severity, str) or severity not in EDGE_SEVERITIES:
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
    queries: dict[str, list[dict[str, Any]]] = {}
    for sample in samples:
        queries.setdefault(sample["queryId"], []).append(sample)
    query_recall = []
    reciprocal_ranks = []
    for query_samples in queries.values():
        query_relevant = [
            s for s in query_samples if s["subjectMatch"] and s["momentMatch"]
        ]
        if query_relevant:
            query_recall.append(
                sum(1 for s in query_relevant if s["rankerRank"] <= top_k)
                / len(query_relevant)
            )
            first_relevant_rank = min(s["rankerRank"] for s in query_relevant)
            reciprocal_ranks.append(1 / first_relevant_rank)
        else:
            # A query with no relevant candidate contributes zero to MRR.
            reciprocal_ranks.append(0.0)

    isolated = [s for s in samples if s["compositionMode"] == "isolated_cutout"]
    defects = [s for s in isolated if s["maskEdgeDefectSeverity"] in {"minor", "major"}]

    return {
        "schemaVersion": 1,
        "datasetId": data["datasetId"],
        "sampleCount": len(samples),
        "queryCount": len(queries),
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
            "macroRecallAtK": sum(query_recall) / len(query_recall) if query_recall else None,
            "meanReciprocalRank": sum(reciprocal_ranks) / len(reciprocal_ranks),
            "queriesWithRelevantCandidates": len(query_recall),
            "queriesWithoutRelevantCandidates": len(queries) - len(query_recall),
            "topK": top_k,
            "aggregation": "per-query; MRR assigns zero to queries without a relevant candidate",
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
