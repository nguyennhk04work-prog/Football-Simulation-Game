#!/usr/bin/env python3
"""Validate base-face morph-set candidate manifests without approving assets."""
from __future__ import annotations

import argparse
import json
from pathlib import Path
from typing import Any

from jsonschema import Draft202012Validator


REQUIRED_LANDMARK_GROUPS = {
    "cranial", "orbital", "nose", "midface", "mouth", "lower_face", "ears", "neck"
}


def validate_manifest(data: dict[str, Any], schema: dict[str, Any]) -> list[str]:
    Draft202012Validator.check_schema(schema)
    errors = [error.message for error in Draft202012Validator(schema).iter_errors(data)]
    if errors:
        return errors

    landmarks = data["landmarks"]
    landmark_ids = [item["id"] for item in landmarks]
    if len(set(landmark_ids)) != len(landmark_ids):
        errors.append("landmark IDs must be unique")
    groups = {item["group"] for item in landmarks}
    missing = REQUIRED_LANDMARK_GROUPS - groups
    if missing:
        errors.append("missing required landmark groups: " + ", ".join(sorted(missing)))

    targets = data["morphSet"]["targets"]
    target_ids = [item["id"] for item in targets]
    if len(set(target_ids)) != len(target_ids):
        errors.append("morph target IDs must be unique")
    known = set(target_ids)
    for target in targets:
        if target["range"]["minimum"] >= target["range"]["maximum"]:
            errors.append(f"{target['id']}: morph range minimum must be less than maximum")
        if target["semanticClass"] == "IDENTITY_SHAPE":
            if target["group"] == "expression" or target["controlType"] != "MORPH_TARGET":
                errors.append(f"{target['id']}: identity shape must be a non-expression morph target")
        if target["semanticClass"] == "EXPRESSION_ANIMATION" and target["group"] != "expression":
            errors.append(f"{target['id']}: expression/animation controls must use expression group")
        references = set(target["compatibleWith"]) | set(target["incompatibleWith"])
        unknown = references - known
        if unknown:
            errors.append(f"{target['id']}: unknown compatibility references: " + ", ".join(sorted(unknown)))
        if target["id"] in references:
            errors.append(f"{target['id']}: target cannot reference itself")
        conflict = set(target["compatibleWith"]) & set(target["incompatibleWith"])
        if conflict:
            errors.append(f"{target['id']}: compatibility conflict: " + ", ".join(sorted(conflict)))
    return errors


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("schema", type=Path)
    parser.add_argument("manifest", type=Path)
    args = parser.parse_args()
    try:
        schema = json.loads(args.schema.read_text(encoding="utf-8"))
        manifest = json.loads(args.manifest.read_text(encoding="utf-8"))
    except (OSError, json.JSONDecodeError) as exc:
        parser.error(str(exc))
    errors = validate_manifest(manifest, schema)
    if errors:
        for error in errors:
            print(f"ERROR: {error}")
        return 1
    print("Base-face morph-set candidate manifest valid; no asset approval implied.")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
