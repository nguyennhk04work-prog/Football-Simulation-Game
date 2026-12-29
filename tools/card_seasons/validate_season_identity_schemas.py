#!/usr/bin/env python3
"""Validate card-season JSON Schemas and checked-in example fixtures."""
from __future__ import annotations
import argparse
import json
from pathlib import Path
from jsonschema import Draft202012Validator, FormatChecker

def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("schema_dir", type=Path)
    parser.add_argument("fixture_dir", type=Path)
    args = parser.parse_args()
    schemas = {}
    for path in sorted(args.schema_dir.glob("*.schema.json")):
        schema = json.loads(path.read_text(encoding="utf-8"))
        Draft202012Validator.check_schema(schema)
        schemas[path.name] = schema
    if not schemas:
        raise SystemExit("No card-season schemas found")
    validator_errors = []
    fixture_count = 0
    for path in sorted(args.fixture_dir.glob("*.json")):
        fixture = json.loads(path.read_text(encoding="utf-8"))
        schema_name = fixture.pop("$schemaFile", None)
        if schema_name not in schemas:
            validator_errors.append(f"{path}: unknown $schemaFile {schema_name!r}")
            continue
        errors = sorted(Draft202012Validator(schemas[schema_name], format_checker=FormatChecker()).iter_errors(fixture), key=lambda e: list(map(str, e.absolute_path)))
        if errors:
            validator_errors.extend(f"{path}: {'/'.join(map(str, e.absolute_path))}: {e.message}" for e in errors)
        fixture_count += 1
    if validator_errors:
        print("\\n".join(validator_errors))
        return 1
    print(f"PASS: {len(schemas)} JSON Schemas valid; {fixture_count} example fixtures valid.")
    return 0

if __name__ == "__main__":
    raise SystemExit(main())
