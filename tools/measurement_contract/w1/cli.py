"""CLI: python -m tools.measurement_contract.w1.cli <file-or-directory>."""
from __future__ import annotations
import argparse
import json
from pathlib import Path
import sys
from typing import Any
from .schema_validator import validate_schema
from .semantic_validator import validate_semantics


def validate_file(path: Path) -> dict[str, Any]:
    try:
        with path.open("r", encoding="utf-8") as handle:
            document = json.load(handle)
    except (OSError, UnicodeError, json.JSONDecodeError) as exc:
        return {"fixture": str(path), "status": "INVALID", "errors": [f"JSON_PARSE_ERROR:{exc}"]}
    if not isinstance(document, dict):
        return {"fixture": str(path), "status": "INVALID", "errors": ["JSON_ROOT_MUST_BE_OBJECT"]}
    if document.get("schema_id") == "AUD002_W1_FIXTURE" and document.get("schema_version") != "0.4.0":
        return {"fixture": str(path), "fixture_id": document.get("fixture_id"), "status": "UNSUPPORTED_VERSION", "errors": ["UNSUPPORTED_SCHEMA_VERSION:" + str(document.get("schema_version"))]}
    schema_errors = validate_schema(document)
    if schema_errors:
        return {"fixture": str(path), "fixture_id": document.get("fixture_id"), "status": "INVALID", "errors": schema_errors}
    semantic_errors = validate_semantics(document)
    if semantic_errors:
        status = "INVALID"
    elif document.get("expected_execution", {}).get("status") in {"UNSUPPORTED_VERSION", "QUARANTINED"}:
        status = document["expected_execution"]["status"]
    elif any(x.get("assessment_state") == "UNRESOLVED" for x in document.get("expected_assessment", {}).get("opportunity_expectations", [])):
        status = "UNRESOLVED"
    else:
        status = "VALID"
    return {"fixture": str(path), "fixture_id": document.get("fixture_id"), "status": status, "errors": semantic_errors, "limitations": ["STRUCTURAL_AND_SEMANTIC_CHECKS_ONLY", "SYNTHETIC_FIXTURES_ARE_NOT_PLAYER_DATA_OR_EMPIRICAL_VALIDATION"]}


def main() -> int:
    parser = argparse.ArgumentParser(description="Validate AUD-002 W1 JSON fixtures (candidate implementation).")
    parser.add_argument("path", type=Path, help="A fixture JSON file or directory containing JSON files")
    args = parser.parse_args()
    paths = sorted(args.path.glob("*.json")) if args.path.is_dir() else [args.path]
    if not paths:
        print(json.dumps({"status": "INVALID", "errors": ["NO_JSON_FIXTURES_FOUND"]}, ensure_ascii=False))
        return 2
    results = [validate_file(path) for path in paths]
    print(json.dumps({"status": "VALID" if all(x["status"] == "VALID" for x in results) else "INVALID", "results": results}, ensure_ascii=False, indent=2))
    if all(x["status"] == "VALID" for x in results):
        return 0
    if any(x["status"] in {"UNRESOLVED", "QUARANTINED", "UNSUPPORTED_VERSION"} for x in results):
        return 2
    return 1

if __name__ == "__main__":
    sys.exit(main())
