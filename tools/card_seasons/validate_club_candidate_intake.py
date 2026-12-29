#!/usr/bin/env python3
"""Validate the source-candidate club intake without approving canonical identities."""
from __future__ import annotations

import argparse
import csv
from pathlib import Path

CLUB_FIELDS = {
    "league_code", "league_name", "season_label", "source_record_id",
    "source_display_name", "source_url", "source_locator", "record_status",
    "canonical_club_id", "review_note",
}
COVERAGE_FIELDS = {
    "league_code", "league_name", "season_label", "source_record_id",
    "source_url", "direct_retrieval_status", "usable_club_records", "notes",
}
ALLOWED_LEAGUES = {"PL", "LALIGA", "BL", "SA", "L1"}


def read_csv(path: Path, required: set[str], errors: list[str]) -> list[dict[str, str]]:
    try:
        with path.open(newline="", encoding="utf-8-sig") as stream:
            reader = csv.DictReader(stream)
            fields = set(reader.fieldnames or [])
            missing = required - fields
            if missing:
                errors.append(f"{path}: missing columns: {', '.join(sorted(missing))}")
                return []
            return list(reader)
    except OSError as exc:
        errors.append(f"{path}: cannot read CSV: {exc}")
        return []


def validate_intake(club_path: Path, coverage_path: Path) -> list[str]:
    errors: list[str] = []
    clubs = read_csv(club_path, CLUB_FIELDS, errors)
    coverage = read_csv(coverage_path, COVERAGE_FIELDS, errors)

    seen_clubs: set[tuple[str, str]] = set()
    counts: dict[str, int] = {}
    for index, row in enumerate(clubs, start=2):
        prefix = f"{club_path}:{index}"
        for field in CLUB_FIELDS:
            if field not in row or row[field] is None:
                errors.append(f"{prefix}: missing value for {field}")
        code = row.get("league_code", "")
        name = row.get("source_display_name", "").strip()
        if code not in ALLOWED_LEAGUES - {"L1"}:
            errors.append(f"{prefix}: unsupported candidate league_code {code!r}")
        if row.get("season_label") != "2026/27":
            errors.append(f"{prefix}: unexpected season_label {row.get('season_label')!r}")
        if not name:
            errors.append(f"{prefix}: source_display_name must be non-empty")
        key = (code, name.casefold())
        if key in seen_clubs:
            errors.append(f"{prefix}: duplicate source display name within league: {name!r}")
        seen_clubs.add(key)
        counts[code] = counts.get(code, 0) + 1
        if row.get("record_status") != "SOURCE_CANDIDATE_NOT_CANONICAL":
            errors.append(f"{prefix}: candidate status must remain SOURCE_CANDIDATE_NOT_CANONICAL")
        if row.get("canonical_club_id", "").strip():
            errors.append(f"{prefix}: canonical_club_id must remain blank until crosswalk review")
        if not row.get("source_record_id", "").strip():
            errors.append(f"{prefix}: source_record_id is required")
        if not row.get("source_url", "").startswith("https://"):
            errors.append(f"{prefix}: source_url must be HTTPS")
        if not row.get("source_locator", "").strip():
            errors.append(f"{prefix}: source_locator is required")

    seen_coverage: set[str] = set()
    for index, row in enumerate(coverage, start=2):
        prefix = f"{coverage_path}:{index}"
        code = row.get("league_code", "")
        if code not in ALLOWED_LEAGUES:
            errors.append(f"{prefix}: unsupported league_code {code!r}")
        if code in seen_coverage:
            errors.append(f"{prefix}: duplicate coverage row for {code}")
        seen_coverage.add(code)
        if row.get("season_label") != "2026/27":
            errors.append(f"{prefix}: unexpected season_label")
        try:
            declared = int(row.get("usable_club_records", ""))
        except ValueError:
            errors.append(f"{prefix}: usable_club_records must be an integer")
            continue
        actual = counts.get(code, 0)
        if declared != actual:
            errors.append(f"{prefix}: declared {declared} club candidates but CSV contains {actual}")
        if declared == 0 and row.get("direct_retrieval_status") != "OFFICIAL_ENDPOINT_NO_DATA":
            errors.append(f"{prefix}: zero candidates must carry OFFICIAL_ENDPOINT_NO_DATA status")
        if declared > 0 and row.get("direct_retrieval_status") == "OFFICIAL_ENDPOINT_NO_DATA":
            errors.append(f"{prefix}: no-data status conflicts with candidate rows")

    if seen_coverage != ALLOWED_LEAGUES:
        errors.append(f"{coverage_path}: coverage must contain exactly {sorted(ALLOWED_LEAGUES)}")
    if set(counts) - seen_coverage:
        errors.append(f"{club_path}: candidate league missing from coverage register")
    return errors


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("club_candidates", type=Path)
    parser.add_argument("source_coverage", type=Path)
    args = parser.parse_args()
    errors = validate_intake(args.club_candidates, args.source_coverage)
    if errors:
        print("\n".join(errors))
        return 1
    print("PASS: source-candidate club intake and league coverage reconcile; canonical IDs remain unassigned.")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
