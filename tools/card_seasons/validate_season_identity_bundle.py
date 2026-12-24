#!/usr/bin/env python3
"""Cross-record integrity checks for an exported season-identity data bundle.

Bundle files are JSON arrays. This tool deliberately validates references and
scope consistency only; it is not a database migration or evidence truth audit.
"""
from __future__ import annotations

import argparse
import json
from pathlib import Path
from typing import Any


FILES = {
    "player_profiles": "player_season_profiles.json",
    "competition_seasons": "competition_seasons.json",
    "evidence": "evidence_records.json",
    "manager_profiles": "manager_season_profiles.json",
    "manager_tenures": "manager_tenures.json",
}


def load_array(path: Path, label: str, errors: list[str]) -> list[dict[str, Any]]:
    if not path.exists():
        errors.append(f"{path}: required bundle file is missing")
        return []
    try:
        value = json.loads(path.read_text(encoding="utf-8"))
    except (OSError, json.JSONDecodeError) as exc:
        errors.append(f"{path}: cannot read JSON: {exc}")
        return []
    if not isinstance(value, list) or any(not isinstance(row, dict) for row in value):
        errors.append(f"{path}: expected a JSON array of objects")
        return []
    return value


def unique_index(rows: list[dict[str, Any]], key: str, label: str, errors: list[str]) -> dict[str, dict[str, Any]]:
    result: dict[str, dict[str, Any]] = {}
    for i, row in enumerate(rows):
        value = row.get(key)
        if not isinstance(value, str) or not value:
            errors.append(f"{label}[{i}]: missing non-empty {key}")
            continue
        if value in result:
            errors.append(f"{label}[{i}]: duplicate {key}={value!r}")
        else:
            result[value] = row
    return result


def refs_from_player(profile: dict[str, Any]) -> set[str]:
    refs: set[str] = set()
    purpose = profile.get("purpose", {})
    for claim_group in ("strengths", "limitations"):
        for claim in purpose.get(claim_group, []) if isinstance(purpose, dict) else []:
            refs.update(x for x in claim.get("evidenceRefs", []) if isinstance(x, str))
    for mapping in profile.get("dnaMappings", []):
        refs.update(x for x in mapping.get("evidenceRefs", []) if isinstance(x, str))
    overrides = profile.get("overrides", {})
    if isinstance(overrides, dict):
        purpose = overrides.get("purpose", {})
        for claim_group in ("strengths", "limitations"):
            for claim in purpose.get(claim_group, []) if isinstance(purpose, dict) else []:
                refs.update(x for x in claim.get("evidenceRefs", []) if isinstance(x, str))
        for mapping in overrides.get("dnaMappings", []):
            refs.update(x for x in mapping.get("evidenceRefs", []) if isinstance(x, str))
    return refs


def refs_from_manager(profile: dict[str, Any]) -> set[str]:
    refs = set(x for x in profile.get("evidenceRefs", []) if isinstance(x, str))
    tactical = profile.get("tacticalIdentity", {})
    if isinstance(tactical, dict):
        for value in tactical.values():
            if isinstance(value, dict):
                refs.update(x for x in value.get("evidenceRefs", []) if isinstance(x, str))
            elif isinstance(value, list):
                for claim in value:
                    if isinstance(claim, dict):
                        refs.update(x for x in claim.get("evidenceRefs", []) if isinstance(x, str))
    return refs


def validate_bundle(bundle_dir: Path) -> list[str]:
    errors: list[str] = []
    data = {key: load_array(bundle_dir / filename, key, errors) for key, filename in FILES.items()}
    players = unique_index(data["player_profiles"], "profileId", "player_season_profiles", errors)
    competitions = unique_index(data["competition_seasons"], "competitionSeasonId", "competition_seasons", errors)
    evidence = unique_index(data["evidence"], "evidenceId", "evidence_records", errors)
    managers = unique_index(data["manager_profiles"], "managerSeasonProfileId", "manager_season_profiles", errors)
    tenures = unique_index(data["manager_tenures"], "managerTenureId", "manager_tenures", errors)

    for profile_id, profile in players.items():
        scope = profile.get("scope")
        if scope == "season":
            if "parentSeasonProfileId" in profile or "competitionSeasonId" in profile:
                errors.append(f"player profile {profile_id}: season scope cannot declare competition parent fields")
        elif scope == "competition":
            parent_id = profile.get("parentSeasonProfileId")
            comp_id = profile.get("competitionSeasonId")
            parent = players.get(parent_id) if isinstance(parent_id, str) else None
            competition = competitions.get(comp_id) if isinstance(comp_id, str) else None
            if parent is None:
                errors.append(f"player profile {profile_id}: parentSeasonProfileId {parent_id!r} does not resolve")
            else:
                if parent.get("scope") != "season":
                    errors.append(f"player profile {profile_id}: parent {parent_id} is not a season-scope profile")
                if parent.get("playerId") != profile.get("playerId"):
                    errors.append(f"player profile {profile_id}: parent belongs to a different player")
                if parent.get("seasonId") != profile.get("seasonId"):
                    errors.append(f"player profile {profile_id}: parent belongs to a different season")
            if competition is None:
                errors.append(f"player profile {profile_id}: competitionSeasonId {comp_id!r} does not resolve")
            elif competition.get("seasonId") != profile.get("seasonId"):
                errors.append(f"player profile {profile_id}: competition season belongs to a different season")
        else:
            errors.append(f"player profile {profile_id}: unsupported scope {scope!r}")
        for evidence_id in sorted(refs_from_player(profile)):
            if evidence_id not in evidence:
                errors.append(f"player profile {profile_id}: unresolved evidence reference {evidence_id!r}")

    for profile_id, profile in managers.items():
        tenure_id = profile.get("managerTenureId")
        tenure = tenures.get(tenure_id) if isinstance(tenure_id, str) else None
        if tenure is None:
            errors.append(f"manager profile {profile_id}: managerTenureId {tenure_id!r} does not resolve")
        else:
            for field in ("managerId", "teamId"):
                if tenure.get(field) != profile.get(field):
                    errors.append(f"manager profile {profile_id}: {field} differs from referenced manager tenure")
            if tenure.get("seasonId") not in (None, profile.get("seasonId")):
                errors.append(f"manager profile {profile_id}: manager tenure belongs to a different season")
        if profile.get("scope") == "competition_edition":
            comp_id = profile.get("competitionSeasonId")
            competition = competitions.get(comp_id) if isinstance(comp_id, str) else None
            if competition is None:
                errors.append(f"manager profile {profile_id}: competitionSeasonId {comp_id!r} does not resolve")
            elif competition.get("seasonId") != profile.get("seasonId"):
                errors.append(f"manager profile {profile_id}: competition season belongs to a different season")
        for evidence_id in sorted(refs_from_manager(profile)):
            if evidence_id not in evidence:
                errors.append(f"manager profile {profile_id}: unresolved evidence reference {evidence_id!r}")
    return errors


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("bundle_dir", type=Path, help="Directory containing the documented JSON-array bundle files")
    args = parser.parse_args()
    errors = validate_bundle(args.bundle_dir)
    if errors:
        print("\\n".join(errors))
        return 1
    print("PASS: cross-record season identity references and scope links are consistent.")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
