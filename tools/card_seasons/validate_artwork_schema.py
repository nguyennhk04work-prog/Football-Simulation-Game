#!/usr/bin/env python3
"""Validate a Card Seasons metadata document against its JSON Schema."""
import argparse
import json
import sys
from pathlib import Path

from jsonschema import Draft202012Validator, FormatChecker


def validate_schema(schema_path: Path, metadata_path: Path | None = None):
    schema = json.loads(schema_path.read_text(encoding="utf-8"))
    Draft202012Validator.check_schema(schema)
    if metadata_path is None:
        return []
    metadata = json.loads(metadata_path.read_text(encoding="utf-8"))
    validator = Draft202012Validator(schema, format_checker=FormatChecker())
    errors = sorted(validator.iter_errors(metadata), key=lambda error: list(map(str, error.absolute_path)))
    return [
        f"{'.'.join(map(str, error.absolute_path)) or '<root>'}: {error.message}"
        for error in errors
    ]


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("schema", type=Path)
    parser.add_argument("metadata", type=Path, nargs="?")
    args = parser.parse_args()
    try:
        errors = validate_schema(args.schema, args.metadata)
    except (OSError, json.JSONDecodeError, ValueError) as exc:
        print(f"ERROR: {exc}", file=sys.stderr)
        return 2
    if errors:
        for error in errors:
            print(f"ERROR: {error}", file=sys.stderr)
        return 1
    target = f" and {args.metadata}" if args.metadata else ""
    print(f"JSON Schema valid: {args.schema}{target}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
