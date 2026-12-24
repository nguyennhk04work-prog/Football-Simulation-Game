#!/usr/bin/env python3
"""Validate the ten-real-player card preview batch before production rendering.

This gate deliberately requires source-backed player/season identity and approved
artwork evidence. It does not invent taxonomy records or accept layout-only mocks.
"""
from __future__ import annotations

import argparse
import hashlib
import json
from pathlib import Path
from urllib.parse import urlparse

REQUIRED = (
    "slot_id", "player_id", "player_name", "season_profile_id", "season_label",
    "season_source_url", "artwork_path", "artwork_sha256", "source_url",
    "event_label", "event_source_url", "layout", "palette",
)
APPROVAL_FIELDS = (
    "identity_review_status", "moment_review_status", "doc095_review_status",
)
EXPECTED_SLOTS = {f"player-{i:02d}" for i in range(1, 11)}


def _https(value: object) -> bool:
    parsed = urlparse(value if isinstance(value, str) else "")
    return parsed.scheme == "https" and bool(parsed.netloc)


def validate_batch(manifest_path: Path, repository_root: Path) -> list[str]:
    errors: list[str] = []
    try:
        manifest = json.loads(manifest_path.read_text(encoding="utf-8"))
    except (OSError, json.JSONDecodeError) as exc:
        return [f"cannot read manifest: {exc}"]

    if manifest.get("target_player_count") != 10:
        errors.append("target_player_count must be exactly 10")
    entries = manifest.get("entries")
    if not isinstance(entries, list) or len(entries) != 10:
        return errors + ["entries must contain exactly 10 real player/season records"]

    slots, players, hashes = set(), set(), set()
    root = repository_root.resolve()
    for index, entry in enumerate(entries):
        prefix = f"entries[{index}]"
        if not isinstance(entry, dict):
            errors.append(f"{prefix} must be an object")
            continue
        missing = [key for key in REQUIRED if not isinstance(entry.get(key), str)
                   or not entry[key].strip()]
        if missing:
            errors.append(f"{prefix} missing required fields: {', '.join(missing)}")
            continue
        slot = entry["slot_id"]
        if slot not in EXPECTED_SLOTS or slot in slots:
            errors.append(f"{prefix} has invalid or duplicate slot_id: {slot}")
        slots.add(slot)
        if entry["player_id"] in players:
            errors.append(f"{prefix} repeats player_id; ten distinct players are required")
        players.add(entry["player_id"])
        if entry["artwork_sha256"] in hashes:
            errors.append(f"{prefix} reuses artwork_sha256; each player needs a distinct source")
        hashes.add(entry["artwork_sha256"])
        for field in ("season_source_url", "source_url", "event_source_url"):
            if not _https(entry[field]):
                errors.append(f"{prefix}.{field} must be an HTTPS evidence URL")
        for field in APPROVAL_FIELDS:
            if entry.get(field) != "approved":
                errors.append(f"{prefix}.{field} must be approved before preview generation")
        artwork = (root / entry["artwork_path"]).resolve()
        if root not in artwork.parents:
            errors.append(f"{prefix}.artwork_path escapes repository root")
            continue
        if not artwork.is_file():
            errors.append(f"{prefix}.artwork_path does not exist: {entry['artwork_path']}")
            continue
        digest = hashlib.sha256(artwork.read_bytes()).hexdigest()
        if digest != entry["artwork_sha256"]:
            errors.append(f"{prefix}.artwork_sha256 does not match acquired binary")
            continue
        try:
            from PIL import Image
            with Image.open(artwork) as image:
                image.verify()
            with Image.open(artwork) as image:
                image.load()
                if image.width < 320 or image.height < 320:
                    errors.append(f"{prefix}.artwork_path resolution is below 320px on one axis")
        except Exception as exc:
            errors.append(f"{prefix}.artwork_path is not a decodable image: {exc}")
    if slots != EXPECTED_SLOTS:
        errors.append("entries must cover player-01 through player-10 exactly once")
    return errors


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--manifest", type=Path, required=True)
    parser.add_argument("--repository-root", type=Path, default=Path.cwd())
    args = parser.parse_args()
    errors = validate_batch(args.manifest, args.repository_root)
    if errors:
        print(json.dumps({"valid": False, "errors": errors}, indent=2))
        return 1
    print(json.dumps({"valid": True, "entryCount": 10,
                      "distinctPlayers": 10, "distinctArtworkSources": 10}, indent=2))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
