#!/usr/bin/env python3
"""Validate candidate manager-tenure and player-registration intake without canonicalizing identities."""
from __future__ import annotations

import argparse
import csv
from pathlib import Path

MANAGER_FIELDS = {
    "league_code","league_name","season_label","club_source_display_name",
    "manager_source_display_name","source_record_id","source_url","source_locator",
    "source_published_date","tenure_start_candidate","tenure_end_candidate",
    "tenure_note","record_status","canonical_manager_id","canonical_club_id","review_note",
}
PLAYER_FIELDS = {
    "league_code","league_name","season_label","club_source_display_name",
    "player_source_display_name","source_record_id","source_url","source_locator",
    "source_published_date","source_retrieved_at","source_snapshot_as_of","source_record_kind","squad_category","eligibility_basis","registration_start_candidate","registration_end_candidate",
    "registration_status","record_status","canonical_player_id","canonical_club_id","review_note",
}
ALLOWED = {"PL","LALIGA","BL","SA","L1"}


def load(path: Path, required: set[str], errors: list[str]) -> list[dict[str, str]]:
    try:
        with path.open(newline="", encoding="utf-8-sig") as stream:
            reader = csv.DictReader(stream)
            missing = required - set(reader.fieldnames or [])
            if missing:
                errors.append(f"{path}: missing columns: {', '.join(sorted(missing))}")
                return []
            return list(reader)
    except OSError as exc:
        errors.append(f"{path}: cannot read CSV: {exc}")
        return []


def validate_manager_rows(path: Path) -> list[str]:
    errors: list[str] = []
    rows = load(path, MANAGER_FIELDS, errors)
    seen: set[tuple[str, str, str]] = set()
    for line, row in enumerate(rows, start=2):
        prefix = f"{path}:{line}"
        if row["league_code"] not in ALLOWED or row["season_label"] != "2026/27":
            errors.append(f"{prefix}: unsupported league or season")
        for field in ("club_source_display_name","manager_source_display_name","source_record_id","source_locator","tenure_note","review_note"):
            if not row[field].strip():
                errors.append(f"{prefix}: {field} is required")
        if not row["source_url"].startswith("https://"):
            errors.append(f"{prefix}: source_url must be HTTPS")
        if row["record_status"] != "SOURCE_CANDIDATE_AS_OF_SOURCE_DATE":
            errors.append(f"{prefix}: candidate status must remain source-date scoped")
        if row["canonical_manager_id"].strip() or row["canonical_club_id"].strip():
            errors.append(f"{prefix}: canonical IDs must remain blank pending crosswalk review")
        key=(row["league_code"],row["club_source_display_name"].casefold(),row["manager_source_display_name"].casefold())
        if key in seen:
            errors.append(f"{prefix}: duplicate club/manager candidate")
        seen.add(key)
    return errors


def validate_player_rows(path: Path) -> list[str]:
    errors: list[str] = []
    rows = load(path, PLAYER_FIELDS, errors)
    seen: set[tuple[str, str, str, str]] = set()
    for line, row in enumerate(rows, start=2):
        prefix = f"{path}:{line}"
        if row["league_code"] not in ALLOWED or row["season_label"] != "2026/27":
            errors.append(f"{prefix}: unsupported league or season")
        for field in ("club_source_display_name","player_source_display_name","source_record_id","source_locator","source_retrieved_at","source_record_kind","squad_category","eligibility_basis","registration_status","review_note"):
            if not row[field].strip():
                errors.append(f"{prefix}: {field} is required")
        if not row["source_url"].startswith("https://"):
            errors.append(f"{prefix}: source_url must be HTTPS")
        if not row["source_retrieved_at"].endswith("Z"):
            errors.append(f"{prefix}: source_retrieved_at must be an ISO 8601 UTC timestamp ending in Z")
        if row["record_status"] != "SOURCE_CANDIDATE_NOT_CANONICAL":
            errors.append(f"{prefix}: player record must remain candidate-only")
        if row["canonical_player_id"].strip() or row["canonical_club_id"].strip():
            errors.append(f"{prefix}: canonical IDs must remain blank pending crosswalk review")
        key=(row["league_code"],row["club_source_display_name"].casefold(),row["player_source_display_name"].casefold(),row["source_record_id"])
        if key in seen:
            errors.append(f"{prefix}: duplicate player source candidate")
        seen.add(key)
    return errors


def main() -> int:
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--managers", type=Path)
    parser.add_argument("--players", type=Path)
    args=parser.parse_args()
    if not args.managers and not args.players:
        parser.error("provide --managers and/or --players")
    errors=[]
    if args.managers:
        errors.extend(validate_manager_rows(args.managers))
    if args.players:
        errors.extend(validate_player_rows(args.players))
    if errors:
        print("\n".join(errors))
        return 1
    print("PASS: candidate intake structure is valid; canonical IDs remain unassigned.")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
