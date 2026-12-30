#!/usr/bin/env python3
"""Validate the SS06–SS26 Season Card edition register and family applicability matrix."""
from __future__ import annotations

import argparse
import json
from pathlib import Path
from typing import Any

EXPECTED_FAMILIES = {
    "CARD_SS", "CARD_TOTS", "CARD_POTM", "CARD_UCL",
    "CARD_UEL", "CARD_UECL", "CARD_CLUB", "MGR_SS",
}
OPTIONAL_FAMILIES = {"CARD_TOTY", "CARD_NT", "CARD_EVT", "MGR_EVT"}
TOURNAMENT_FAMILIES = {"CARD_EURO", "CARD_WC", "CARD_COPA"}
HISTORICAL_FAMILIES = {"CARD_IC", "CARD_LEG", "CARD_ICON"}


def expected_applicability(sequence: int, family: str) -> str:
    if family == "CARD_UECL" and sequence < 21:
        return "NOT_APPLICABLE_COMPETITION_NOT_EXISTED"
    if family == "CARD_UEL" and sequence < 9:
        return "PREDECESSOR_UEFA_CUP_REQUIRES_HISTORICAL_ALIAS"
    if family == "CARD_CLUB":
        return "CONDITIONAL_CLUB_PERIOD_SLOT_REQUIRES_EVIDENCE"
    return "CATALOGUE_SLOT_REQUIRES_SOURCE_EVIDENCE"


def validate_register(data: dict[str, Any]) -> list[str]:
    errors: list[str] = []
    if data.get("schemaVersion") != "1.0.0":
        errors.append("schemaVersion must be 1.0.0")
    if data.get("status") != "CATALOGUE_SCOPE_CONFIRMED; PER-SEASON DATA AND RELEASE CONTENT NOT VERIFIED":
        errors.append("register status must preserve the scope-vs-data distinction")
    range_data = data.get("range", {})
    if (range_data.get("firstDisplayCode"), range_data.get("lastDisplayCode"),
        range_data.get("count"), range_data.get("inclusive")) != ("SS06", "SS26", 21, True):
        errors.append("range metadata must declare inclusive SS06–SS26 (21 seasons)")

    seasons = data.get("seasons")
    if not isinstance(seasons, list) or len(seasons) != 21:
        errors.append("seasons must contain exactly 21 inclusive slots")
        seasons = seasons if isinstance(seasons, list) else []
    expected = []
    for index in range(21):
        year = 2006 + index
        code = f"SS{index + 6:02d}"
        expected.append((index + 6, f"SS_{year}_{year + 1}", code,
                         f"SS {index + 6:02d}/{(year + 1) % 100:02d}"))
    actual = []
    for item in seasons:
        if not isinstance(item, dict):
            errors.append("each season entry must be an object")
            continue
        actual.append((item.get("seasonSequence"), item.get("seasonId"),
                       item.get("displayCode"), item.get("displayLabel")))
        sequence = item.get("seasonSequence")
        if isinstance(sequence, int):
            year = 2000 + sequence
            if item.get("startYear") != year or item.get("endYear") != year + 1:
                errors.append(f"{item.get('displayCode')}: season year fields do not match canonical SS index")
        if item.get("seasonBoundaryStatus") != "NOT_REGISTERED":
            errors.append(f"{item.get('displayCode')}: unverified boundaries must remain NOT_REGISTERED")
        if item.get("catalogueScopeStatus") != "OWNER_CONFIRMED_RANGE_2026_12_30":
            errors.append(f"{item.get('displayCode')}: missing owner-confirmed catalogue scope")
        if item.get("realWorldCampaignDataStatus") != "NOT_ASSERTED_BY_RANGE_APPROVAL":
            errors.append(f"{item.get('displayCode')}: range approval must not assert real campaign data")
    if actual != expected:
        errors.append("season slots must be contiguous SS06/07 through SS26/27 with canonical IDs")

    scope = data.get("familyScope", [])
    family_codes = [item.get("familyCode") for item in scope if isinstance(item, dict)]
    if set(family_codes) != EXPECTED_FAMILIES or len(family_codes) != len(EXPECTED_FAMILIES):
        errors.append("familyScope must contain exactly eight unique season-scoped family codes")
    for item in scope:
        if not isinstance(item, dict):
            continue
        code = item.get("familyCode")
        if code == "CARD_UECL" and item.get("editionRange") != "SS21–SS26 campaign applicability":
            errors.append("UECL campaign applicability must start at SS21 (2021/22)")
        if code in {"CARD_SS", "CARD_TOTS", "CARD_POTM", "CARD_UCL", "MGR_SS"} and item.get("editionRange") != "SS06–SS26":
            errors.append(f"{code}: season catalogue range must cover SS06–SS26")
        if code == "CARD_UEL" and item.get("editionRange") != "SS06–SS26 catalogue envelope":
            errors.append("UEL must preserve the SS06–SS26 catalogue envelope with predecessor naming review")
        if code == "CARD_CLUB" and item.get("seasonScoped") != "conditional":
            errors.append("CARD_CLUB must remain conditional on a sourced club period")

    optional = [item.get("familyCode") for item in data.get("optionalSeasonLinkFamilies", [])]
    tournaments = [item.get("familyCode") for item in data.get("tournamentEditionFamilies", [])]
    historical = [item.get("familyCode") for item in data.get("historicalPeriodFamilies", [])]
    if set(optional) != OPTIONAL_FAMILIES or len(optional) != len(OPTIONAL_FAMILIES):
        errors.append("optional season-link families must contain four unique codes")
    if set(tournaments) != TOURNAMENT_FAMILIES or len(tournaments) != len(TOURNAMENT_FAMILIES):
        errors.append("tournament families must contain three unique codes")
    if set(historical) != HISTORICAL_FAMILIES or len(historical) != len(HISTORICAL_FAMILIES):
        errors.append("historical families must contain three unique codes")
    all_codes = family_codes + optional + tournaments + historical
    if len(all_codes) != 18 or len(set(all_codes)) != 18:
        errors.append("the four family classes must cover exactly 18 unique family codes")

    matrix = data.get("seasonFamilyApplicability")
    if not isinstance(matrix, list) or len(matrix) != 21:
        errors.append("seasonFamilyApplicability must contain one row for each SS06–SS26 season")
        matrix = matrix if isinstance(matrix, list) else []
    expected_matrix_keys = [(item[1], item[2]) for item in expected]
    actual_matrix_keys = []
    for row in matrix:
        if not isinstance(row, dict):
            errors.append("each season applicability row must be an object")
            continue
        actual_matrix_keys.append((row.get("seasonId"), row.get("displayCode")))
        sequence = row.get("seasonSequence")
        # The season sequence is recovered from the canonical ID to avoid relying on display text.
        try:
            sequence = int(str(row.get("displayCode"))[2:])
        except (TypeError, ValueError):
            sequence = -1
        slots = row.get("familySlots", [])
        slot_codes = [slot.get("familyCode") for slot in slots if isinstance(slot, dict)]
        if set(slot_codes) != EXPECTED_FAMILIES or len(slot_codes) != len(EXPECTED_FAMILIES):
            errors.append(f"{row.get('displayCode')}: applicability row must contain eight unique family slots")
        for slot in slots:
            if not isinstance(slot, dict):
                continue
            code = slot.get("familyCode")
            if slot.get("catalogueApplicability") != expected_applicability(sequence, code):
                errors.append(f"{row.get('displayCode')}/{code}: incorrect historical catalogue applicability")
            if slot.get("realWorldIssuanceStatus") != "NOT_VERIFIED":
                errors.append(f"{row.get('displayCode')}/{code}: matrix must not assert actual card issuance")
            if not isinstance(slot.get("note"), str) or not slot["note"].strip():
                errors.append(f"{row.get('displayCode')}/{code}: explanatory applicability note is required")
    if actual_matrix_keys != expected_matrix_keys:
        errors.append("applicability matrix must align in order with all canonical season slots")
    return errors


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("register", type=Path)
    args = parser.parse_args()
    try:
        data = json.loads(args.register.read_text(encoding="utf-8"))
    except (OSError, json.JSONDecodeError) as exc:
        parser.error(str(exc))
    errors = validate_register(data)
    if errors:
        for error in errors:
            print(f"ERROR: {error}")
        return 1
    print("Season Card register valid: 21 seasons, 18 families, 8 season-family applicability slots per season.")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
