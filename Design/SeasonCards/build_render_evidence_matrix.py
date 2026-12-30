"""Build and validate the 18-family annual card artwork evidence matrix.

The manifest records required evidence slots; it never creates renders, marks
artwork reviewed automatically, or approves a family.
"""
from __future__ import annotations

import argparse
import hashlib
import json
import re
import struct
from pathlib import Path
from typing import Any

FAMILIES = (
    "SEASON_CORE",
    "TOTS_PERFORMANCE",
    "POTM",
    "CONTINENTAL_CUP",
    "HERITAGE_ICON",
    "EVENT_SPECIAL",
    "NATIONAL_TEAM",
    "MANAGER_SEASON",
    "MANAGER_EVENT",
)
EDITIONS = ("SS2627", "SS2728")
SIZES = ("portrait", "collection_tile", "small_thumbnail", "monochrome_silhouette")
STATUSES = {"NOT_REVIEWED", "REVIEWED", "REJECTED", "HOLD_FOR_EVIDENCE"}
SHA256_PATTERN = re.compile(r"^[0-9a-f]{64}$")
PNG_SIGNATURE = b"\\x89PNG\\r\\n\\x1a\\n"
EVIDENCE_REQUIRED_STATUSES = {"REVIEWED", "REJECTED"}


def build() -> dict[str, Any]:
    return {
        "schema_version": 1,
        "catalogue_scope": {
            "first_season": "SS06",
            "last_season": "SS26",
            "season_slots": 21,
        },
        "families": [
            {
                "family": family,
                "edition": edition,
                "evidence": [
                    {
                        "size": size,
                        "status": "NOT_REVIEWED",
                        "render_path": None,
                        "sha256": None,
                        "reviewer_disposition": None,
                    }
                    for size in SIZES
                ],
            }
            for family in FAMILIES
            for edition in EDITIONS
        ],
    }


def _validate_render_evidence(
    item: dict[str, Any],
    key: tuple[Any, Any],
    root: Path | None,
) -> list[str]:
    errors: list[str] = []
    status = item.get("status")
    if status not in STATUSES:
        return [f"{key}: invalid status"]

    if status not in EVIDENCE_REQUIRED_STATUSES:
        return errors

    size = item.get("size")
    render_path = item.get("render_path")
    digest = item.get("sha256")
    disposition = item.get("reviewer_disposition")

    if not isinstance(render_path, str) or not render_path.strip():
        errors.append(f"{key}/{size}: evidence path is required")
    if not isinstance(digest, str) or not SHA256_PATTERN.fullmatch(digest):
        errors.append(f"{key}/{size}: SHA-256 must be 64 lowercase hexadecimal characters")
    if not isinstance(disposition, str) or not disposition.strip():
        errors.append(f"{key}/{size}: reviewer disposition is required")

    if root is None or not isinstance(render_path, str) or not render_path.strip():
        return errors
    if Path(render_path).is_absolute():
        errors.append(f"{key}/{size}: render path must be relative to evidence root")
        return errors

    evidence_root = root.resolve()
    candidate = (evidence_root / render_path).resolve()
    try:
        candidate.relative_to(evidence_root)
    except ValueError:
        errors.append(f"{key}/{size}: render path escapes evidence root")
        return errors

    if not candidate.is_file():
        errors.append(f"{key}/{size}: referenced raster evidence does not exist")
        return errors

    raster_bytes = candidate.read_bytes()
    # Evidence slots are specifically PNG review renders. A file extension or
    # matching hash alone must not allow arbitrary text/SVG data to pass as raster.
    if (
        len(raster_bytes) < 24
        or raster_bytes[:8] != PNG_SIGNATURE
        or raster_bytes[12:16] != b"IHDR"
    ):
        errors.append(f"{key}/{size}: raster evidence must have a valid PNG signature and IHDR header")
    else:
        width, height = struct.unpack(">II", raster_bytes[16:24])
        if width == 0 or height == 0:
            errors.append(f"{key}/{size}: PNG width and height must be positive")

    if isinstance(digest, str) and SHA256_PATTERN.fullmatch(digest):
        actual = hashlib.sha256(raster_bytes).hexdigest()
        if actual != digest:
            errors.append(f"{key}/{size}: raster SHA-256 does not match manifest")
    return errors


def validate(data: dict[str, Any], evidence_root: Path | None = None) -> list[str]:
    errors: list[str] = []
    if data.get("schema_version") != 1:
        errors.append("unsupported schema version")

    rows = data.get("families", [])
    if not isinstance(rows, list):
        return errors + ["families must be a list"]
    if len(rows) != 18:
        errors.append(f"expected 18 family-edition rows, got {len(rows)}")

    seen: set[tuple[Any, Any]] = set()
    for row in rows:
        if not isinstance(row, dict):
            errors.append("family-edition row must be an object")
            continue
        key = (row.get("family"), row.get("edition"))
        if key in seen:
            errors.append(f"duplicate family edition {key}")
        seen.add(key)

        evidence = row.get("evidence", [])
        if not isinstance(evidence, list):
            errors.append(f"{key}: evidence must be a list")
            continue
        sizes = [
            item.get("size") for item in evidence if isinstance(item, dict)
        ]
        if len(sizes) != len(SIZES) or set(sizes) != set(SIZES):
            errors.append(f"{key}: incomplete or duplicate size set")

        for item in evidence:
            if not isinstance(item, dict):
                errors.append(f"{key}: evidence item must be an object")
                continue
            errors.extend(_validate_render_evidence(item, key, evidence_root))

    expected = {(family, edition) for family in FAMILIES for edition in EDITIONS}
    if len(seen) != 18:
        errors.append("family/edition coverage incomplete")
    if seen != expected:
        errors.append("expected all nine families in both editions")
    return errors


def main() -> None:
    parser = argparse.ArgumentParser()
    parser.add_argument("output", type=Path)
    args = parser.parse_args()

    candidate = build()
    errors = validate(candidate, args.output.parent)
    if errors:
        raise SystemExit("\n".join(errors))
    args.output.write_text(
        json.dumps(candidate, indent=2) + "\n",
        encoding="utf-8",
    )
    print(
        "Season Card review matrix generated: 18 family-editions × "
        "4 evidence sizes; all NOT_REVIEWED"
    )


if __name__ == "__main__":
    main()
