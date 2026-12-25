#!/usr/bin/env python3
"""Validate provider-ID crosswalk candidates without canonicalizing player identities."""
from __future__ import annotations

import argparse
import csv
import re
from pathlib import Path
from urllib.parse import urlparse

FIELDS = {
    "league_code", "league_name", "season_label", "club_source_display_name",
    "pl_source_player_display_name", "source_record_id", "pl_player_id_candidate",
    "pl_player_profile_url", "arsenal_squad_page_url", "shirt_number_candidate",
    "identity_match_status", "canonical_player_id", "canonical_club_id", "review_note",
}
EXPECTED_SOURCE = "SRC-PL-SQUAD-LISTS-202627"
EXPECTED_STATUS = "PROVIDER_ID_CANDIDATE_NOT_CANONICAL"
PLAYER_ID_RE = re.compile(r"^[0-9]+$")


def validate(path: Path) -> list[str]:
    errors: list[str] = []
    try:
        with path.open(newline="", encoding="utf-8-sig") as stream:
            reader = csv.DictReader(stream)
            missing = FIELDS - set(reader.fieldnames or [])
            if missing:
                return [f"{path}: missing columns: {', '.join(sorted(missing))}"]
            rows = list(reader)
    except OSError as exc:
        return [f"{path}: cannot read CSV: {exc}"]

    if not rows:
        return [f"{path}: crosswalk candidate file must contain at least one row"]

    seen_names: set[str] = set()
    seen_ids: set[str] = set()
    for line, row in enumerate(rows, start=2):
        prefix = f"{path}:{line}"
        required = (
            "club_source_display_name", "pl_source_player_display_name",
            "source_record_id", "pl_player_id_candidate", "pl_player_profile_url",
            "arsenal_squad_page_url", "shirt_number_candidate", "review_note",
        )
        for field in required:
            if not row[field].strip():
                errors.append(f"{prefix}: {field} is required")

        if row["league_code"] != "PL" or row["league_name"] != "Premier League":
            errors.append(f"{prefix}: this provider-ID crosswalk accepts Premier League rows only")
        if row["season_label"] != "2026/27":
            errors.append(f"{prefix}: season_label must be 2026/27")
        if row["club_source_display_name"].casefold() != "arsenal":
            errors.append(f"{prefix}: current source scope is Arsenal only")
        if row["source_record_id"] != EXPECTED_SOURCE:
            errors.append(f"{prefix}: source_record_id does not match the registered squad-list source")
        if not PLAYER_ID_RE.fullmatch(row["pl_player_id_candidate"]):
            errors.append(f"{prefix}: pl_player_id_candidate must be a numeric provider ID")

        for field in ("pl_player_profile_url", "arsenal_squad_page_url"):
            parsed = urlparse(row[field])
            if parsed.scheme != "https" or parsed.hostname != "www.premierleague.com":
                errors.append(f"{prefix}: {field} must use the official Premier League HTTPS host")
        expected_fragment = f"/players/{row['pl_player_id_candidate']}/"
        if expected_fragment not in row["pl_player_profile_url"]:
            errors.append(f"{prefix}: player profile URL does not contain the candidate provider ID")
        if "/clubs/3/arsenal/squad" not in row["arsenal_squad_page_url"]:
            errors.append(f"{prefix}: club corroboration URL is outside the registered Arsenal squad page")

        if row["identity_match_status"] != EXPECTED_STATUS:
            errors.append(f"{prefix}: identity_match_status must remain candidate-only")
        if row["canonical_player_id"].strip() or row["canonical_club_id"].strip():
            errors.append(f"{prefix}: canonical IDs must remain blank until human crosswalk approval")

        name_key = row["pl_source_player_display_name"].strip().casefold()
        id_key = row["pl_player_id_candidate"].strip()
        if name_key in seen_names:
            errors.append(f"{prefix}: duplicate source player display name")
        if id_key in seen_ids:
            errors.append(f"{prefix}: duplicate Premier League provider ID")
        seen_names.add(name_key)
        seen_ids.add(id_key)

    return errors


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("csv_path", type=Path)
    args = parser.parse_args()
    errors = validate(args.csv_path)
    if errors:
        print("\n".join(errors))
        return 1
    print("PASS: provider-ID crosswalk candidates are structurally valid; no identity was canonicalized.")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
