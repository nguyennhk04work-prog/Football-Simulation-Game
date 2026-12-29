#!/usr/bin/env python3
"""Validate a source-backed PSCIS export and select reproducible player-season targets.

The tool consumes an explicit export; it never invents players, profiles, variants,
ratings or taxonomy. A selected target is eligible only when its identity/profile/
variant links and source evidence are complete and marked verified.
"""
from __future__ import annotations

import argparse
import json
import random
from pathlib import Path
from urllib.parse import urlparse


def _valid_https(value):
    parsed = urlparse(value if isinstance(value, str) else "")
    return parsed.scheme == "https" and bool(parsed.netloc)


def validate_pscis_export(data):
    errors = []
    if not isinstance(data, dict) or data.get("schemaVersion") != "1.0.0":
        return ["schemaVersion must be 1.0.0 and root must be an object"]
    collections = {}
    for key in ("players", "seasonProfiles", "cardVariants"):
        value = data.get(key)
        if not isinstance(value, list):
            errors.append(f"{key} must be an array")
            collections[key] = []
        else:
            collections[key] = value

    def index_records(collection, id_key, label):
        result = {}
        for i, item in enumerate(collection):
            if not isinstance(item, dict):
                errors.append(f"{label}[{i}] must be an object")
                continue
            identifier = item.get(id_key)
            if not isinstance(identifier, str) or not identifier.strip():
                errors.append(f"{label}[{i} missing {id_key}")
            elif identifier in result:
                errors.append(f"duplicate {label} ID: {identifier}")
            else:
                result[identifier] = item
        return result

    players = index_records(collections["players"], "playerId", "players")
    profiles = index_records(collections["seasonProfiles"], "seasonProfileId", "seasonProfiles")
    variants = index_records(collections["cardVariants"], "cardVariantId", "cardVariants")

    for player_id, player in players.items():
        if not isinstance(player.get("displayName"), str) or not player["displayName"].strip():
            errors.append(f"player {player_id} missing displayName")
        if player.get("identityStatus") != "verified":
            errors.append(f"player {player_id} identityStatus must be verified")
        evidence = player.get("identityEvidence")
        if not isinstance(evidence, list) or not evidence or not all(_valid_https(x) for x in evidence):
            errors.append(f"player {player_id} needs HTTPS identityEvidence")

    for profile_id, profile in profiles.items():
        player_id = profile.get("playerId")
        if player_id not in players:
            errors.append(f"season profile {profile_id} references unknown playerId {player_id}")
        if not isinstance(profile.get("seasonLabel"), str) or not profile["seasonLabel"].strip():
            errors.append(f"season profile {profile_id} missing seasonLabel")
        if profile.get("profileStatus") != "verified":
            errors.append(f"season profile {profile_id} profileStatus must be verified")
        evidence = profile.get("seasonEvidence")
        if not isinstance(evidence, list) or not evidence or not all(_valid_https(x) for x in evidence):
            errors.append(f"season profile {profile_id} needs HTTPS seasonEvidence")

    for variant_id, variant in variants.items():
        profile_id = variant.get("seasonProfileId")
        if profile_id not in profiles:
            errors.append(f"card variant {variant_id} references unknown seasonProfileId {profile_id}")
        if variant.get("variantStatus") != "verified":
            errors.append(f"card variant {variant_id} variantStatus must be verified")
        if not isinstance(variant.get("variantLabel"), str) or not variant["variantLabel"].strip():
            errors.append(f"card variant {variant_id} missing variantLabel")
        evidence = variant.get("variantEvidence")
        if not isinstance(evidence, list) or not evidence or not all(_valid_https(x) for x in evidence):
            errors.append(f"card variant {variant_id} needs HTTPS variantEvidence")
        moment = variant.get("artworkMomentBrief")
        if not isinstance(moment, str) or not moment.strip():
            errors.append(f"card variant {variant_id} needs a specific artworkMomentBrief")
        moment_evidence = variant.get("momentEvidence")
        if not isinstance(moment_evidence, list) or not moment_evidence or not all(_valid_https(x) for x in moment_evidence):
            errors.append(f"card variant {variant_id} needs HTTPS momentEvidence")

    return errors


def eligible_targets(data):
    players = {x["playerId"]: x for x in data["players"]}
    profiles = {x["seasonProfileId"]: x for x in data["seasonProfiles"]}
    targets = []
    for variant in data["cardVariants"]:
        profile = profiles[variant["seasonProfileId"]]
        player = players[profile["playerId"]]
        targets.append({
            "subjectType": "player",
            "subjectId": player["playerId"],
            "subjectName": player["displayName"],
            "seasonProfileId": profile["seasonProfileId"],
            "seasonLabel": profile["seasonLabel"],
            "cardVariantId": variant["cardVariantId"],
            "cardVariantLabel": variant["variantLabel"],
            "moment": variant["artworkMomentBrief"],
            "identityEvidence": player["identityEvidence"],
            "seasonEvidence": profile["seasonEvidence"],
            "variantEvidence": variant["variantEvidence"],
            "momentEvidence": variant["momentEvidence"],
        })
    return targets


def select_targets(data, count=10, seed=20261224):
    errors = validate_pscis_export(data)
    if errors:
        raise ValueError("invalid PSCIS export: " + "; ".join(errors))
    candidates = eligible_targets(data)
    by_player = {}
    for candidate in candidates:
        by_player.setdefault(candidate["subjectId"], []).append(candidate)
    if len(by_player) < count:
        raise ValueError(f"need at least {count} distinct verified players; found {len(by_player)}")
    rng = random.Random(seed)
    player_ids = sorted(by_player)
    chosen_players = rng.sample(player_ids, count)
    chosen = []
    for player_id in chosen_players:
        options = sorted(by_player[player_id], key=lambda x: (x["seasonProfileId"], x["cardVariantId"]))
        chosen.append(rng.choice(options))
    return chosen


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--input", type=Path, required=True, help="source-backed PSCIS JSON export")
    parser.add_argument("--output", type=Path, required=True)
    parser.add_argument("--count", type=int, default=10)
    parser.add_argument("--seed", type=int, default=20261224)
    args = parser.parse_args()
    data = json.loads(args.input.read_text(encoding="utf-8"))
    errors = validate_pscis_export(data)
    if errors:
        print(json.dumps({"valid": False, "errors": errors}, indent=2, ensure_ascii=False))
        return 1
    try:
        selected = select_targets(data, args.count, args.seed)
    except ValueError as exc:
        print(json.dumps({"valid": False, "error": str(exc)}, indent=2, ensure_ascii=False))
        return 1
    output = {"selectionVersion": "1.0.0", "seed": args.seed,
              "selectionCount": len(selected), "targets": selected}
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(output, indent=2, ensure_ascii=False) + "\n", encoding="utf-8")
    print(json.dumps({"valid": True, "selectedCount": len(selected),
                      "distinctPlayers": len({x["subjectId"] for x in selected}),
                      "output": str(args.output), "seed": args.seed}, indent=2))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
