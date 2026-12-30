#!/usr/bin/env python3
"""Validate the SS06–SS26 Season Card edition register."""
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


def validate_register(data: dict[str, Any]) -> list[str]:
    errors: list[str] = []
    if data.get("schemaVersion") != "1.0.0":
        errors.append("schemaVersion must be 1.0.0")
    if data.get("status") != "CATALOGUE_SCOPE_CONFIRMED; PER-SEASON DATA AND RELEASE CONTENT NOT VERIFIED":
        errors.append("register status must preserve the scope-vs-data distinction")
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
        if item.get("seasonBoundaryStatus") != "NOT_REGISTERED":
            errors.append(f"{item.get('displayCode')}: unverified boundaries must remain NOT_REGISTERED")
        if item.get("catalogueScopeStatus") != "OWNER_CONFIRMED_RANGE_2026_12_30":
            errors.append(f"{item.get('displayCode')}: missing owner-confirmed catalogue scope")
    if actual != expected:
        errors.append("season slots must be contiguous SS06/07 through SS26/27 with canonical IDs")
    scope = data.get("familyScope", [])
    family_codes = {item.get("familyCode") for item in scope if isinstance(item, dict)}
    if family_codes != EXPECTED_FAMILIES:
        errors.append("familyScope must contain exactly the eight season-scoped family codes")
    for item in scope:
        if not isinstance(item, dict):
            continue
        if item.get("familyCode") == "CARD_UECL" and item.get("editionRange") != "SS21–SS26 campaign applicability":
            errors.append("UECL campaign applicability must start at SS21 (2021/22)")
    optional = {item.get("familyCode") for item in data.get("optionalSeasonLinkFamilies", [])}
    tournaments = {item.get("familyCode") for item in data.get("tournamentEditionFamilies", [])}
    historical = {item.get("familyCode") for item in data.get("historicalPeriodFamilies", [])}
    if optional != OPTIONAL_FAMILIES:
        errors.append("year/event/national-team/manager-event families must remain optional season links")
    if tournaments != TOURNAMENT_FAMILIES:
        errors.append("tournament families must remain tournament-edition scoped")
    if historical != HISTORICAL_FAMILIES:
        errors.append("icon/legend families must remain historical-period scoped")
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
    print("Season Card register valid: 21 slots, SS06–SS26, family scopes consistent.")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
