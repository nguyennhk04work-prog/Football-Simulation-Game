#!/usr/bin/env python3
"""Convert a verified PSCIS export into review-only Season Identity candidates.

This adapter deliberately does not create PR65 Player Season Profile records.
It preserves PSCIS identifiers/evidence and fails closed on ambiguous source data.
"""
from __future__ import annotations

import argparse
import json
from pathlib import Path
from typing import Any


class CandidateExportError(ValueError):
    pass


def _unique_index(rows: list[dict[str, Any]], key: str, collection: str) -> dict[str, dict[str, Any]]:
    result: dict[str, dict[str, Any]] = {}
    for row in rows:
        value = row.get(key)
        if not isinstance(value, str) or not value.strip():
            raise CandidateExportError(f"{collection}: missing {key}")
        if value in result:
            raise CandidateExportError(f"{collection}: duplicate {key} {value!r}")
        result[value] = row
    return result


def _https_list(row: dict[str, Any], key: str, label: str) -> list[str]:
    values = row.get(key)
    if not isinstance(values, list) or not values:
        raise CandidateExportError(f"{label}: {key} must be a non-empty list")
    for url in values:
        if not isinstance(url, str) or not url.startswith("https://"):
            raise CandidateExportError(f"{label}: {key} contains a non-HTTPS evidence URL")
    return list(values)


def build_candidates(export: dict[str, Any]) -> dict[str, Any]:
    if export.get("schemaVersion") != "1.0.0":
        raise CandidateExportError("unsupported or missing PSCIS schemaVersion")
    for key in ("players", "seasonProfiles", "cardVariants"):
        if not isinstance(export.get(key), list):
            raise CandidateExportError(f"missing collection: {key}")

    players = _unique_index(export["players"], "playerId", "players")
    profiles = _unique_index(export["seasonProfiles"], "seasonProfileId", "seasonProfiles")
    variants = _unique_index(export["cardVariants"], "cardVariantId", "cardVariants")

    for pid, player in players.items():
        if player.get("identityStatus") != "verified":
            raise CandidateExportError(f"player {pid}: identity is not verified")
        _https_list(player, "identityEvidence", f"player {pid}")

    for profile_id, profile in profiles.items():
        pid = profile.get("playerId")
        if pid not in players:
            raise CandidateExportError(f"profile {profile_id}: unknown playerId {pid!r}")
        if profile.get("profileStatus") != "verified":
            raise CandidateExportError(f"profile {profile_id}: profile is not verified")
        if not isinstance(profile.get("seasonLabel"), str) or not profile["seasonLabel"].strip():
            raise CandidateExportError(f"profile {profile_id}: missing seasonLabel")
        _https_list(profile, "seasonEvidence", f"profile {profile_id}")

    for variant_id, variant in variants.items():
        profile_id = variant.get("seasonProfileId")
        if profile_id not in profiles:
            raise CandidateExportError(f"variant {variant_id}: unknown seasonProfileId {profile_id!r}")
        if variant.get("variantStatus") != "verified":
            raise CandidateExportError(f"variant {variant_id}: variant is not verified")
        if not isinstance(variant.get("variantLabel"), str) or not variant["variantLabel"].strip():
            raise CandidateExportError(f"variant {variant_id}: missing variantLabel")
        if not isinstance(variant.get("artworkMomentBrief"), str) or not variant["artworkMomentBrief"].strip():
            raise CandidateExportError(f"variant {variant_id}: missing specific artworkMomentBrief")
        _https_list(variant, "variantEvidence", f"variant {variant_id}")
        _https_list(variant, "momentEvidence", f"variant {variant_id}")

    candidates = []
    for variant_id, variant in sorted(variants.items()):
        profile = profiles[variant["seasonProfileId"]]
        player = players[profile["playerId"]]
        candidates.append({
            "candidateStatus": "integration_review_required",
            "source": "PSCIS",
            "subjectId": player["playerId"],
            "subjectName": player["displayName"],
            "seasonProfileId": profile["seasonProfileId"],
            "seasonLabel": profile["seasonLabel"],
            "cardVariantId": variant["cardVariantId"],
            "variantLabel": variant["variantLabel"],
            "identityEvidence": list(player["identityEvidence"]),
            "seasonEvidence": list(profile["seasonEvidence"]),
            "variantEvidence": list(variant["variantEvidence"]),
            "moment": variant["artworkMomentBrief"],
            "momentEvidence": list(variant["momentEvidence"]),
            "canonicalSeasonId": None,
            "pr65ProfileId": None,
            "pr65Status": "not_created",
            "unresolvedFields": [
                "canonicalSeasonId", "teamContext", "primaryPosition", "purpose",
                "strengths", "limitations", "dnaMappings", "claimEvidenceRecords",
                "confidence", "humanReview"
            ]
        })
    return {"schemaVersion": "1.0.0", "candidateCount": len(candidates), "candidates": candidates}


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--input", required=True, type=Path)
    parser.add_argument("--output", required=True, type=Path)
    args = parser.parse_args()
    try:
        export = json.loads(args.input.read_text(encoding="utf-8"))
        result = build_candidates(export)
    except (OSError, json.JSONDecodeError, CandidateExportError) as exc:
        parser.error(str(exc))
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(result, indent=2, ensure_ascii=False) + "\n", encoding="utf-8")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
