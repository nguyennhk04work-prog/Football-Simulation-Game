#!/usr/bin/env python3
"""Validate a procedural face candidate manifest against the v0.1 JSON Schema."""
from __future__ import annotations
import argparse
import json
import sys
from pathlib import Path

def validate(path: Path, schema_path: Path) -> list[str]:
    try:
        import jsonschema
    except ImportError:
        return ["Missing optional dependency 'jsonschema'; install with: python -m pip install jsonschema"]
    try:
        schema = json.loads(schema_path.read_text(encoding="utf-8"))
        candidate = json.loads(path.read_text(encoding="utf-8"))
    except (OSError, json.JSONDecodeError) as exc:
        return [f"Cannot read valid JSON input: {exc}"]
    validator = jsonschema.Draft202012Validator(schema, format_checker=jsonschema.FormatChecker())
    return [f"{'.'.join(map(str, error.absolute_path)) or '$'}: {error.message}"
            for error in sorted(validator.iter_errors(candidate),
                                key=lambda item: tuple(map(str, item.absolute_path)))]

def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("candidate", type=Path)
    parser.add_argument("--schema", type=Path,
        default=Path(__file__).with_name("procedural_face_candidate.schema.json"))
    args = parser.parse_args()
    errors = validate(args.candidate, args.schema)
    if errors:
        print("\n".join(errors), file=sys.stderr)
        return 1
    print("Procedural face candidate manifest: schema PASS")
    return 0

if __name__ == "__main__":
    raise SystemExit(main())
