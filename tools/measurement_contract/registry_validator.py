"""Structural guards for AUD-002 attribute and candidate-brief registries.

These checks validate coverage and safety-state integrity only. They do not
validate measurement science, candidate constructs, player ratings, gameplay,
or production persistence.
"""
from __future__ import annotations

import csv
from pathlib import Path

REQUIRED_COLUMNS = {
    "attribute_id", "group_id", "group_name", "name_vi",
    "contract_status", "data_shape", "unit_code",
    "runtime_binding", "ovr_policy",
}
BRIEF_COLUMNS = {
    "attribute_id", "candidate_brief_document", "brief_coverage_status",
    "component_decomposition_status", "measure_id",
    "empirical_validation_status", "runtime_binding", "ovr_policy",
}
EXPECTED_ROW_COUNT = 88


def _read_csv(path: str | Path) -> tuple[list[dict[str, str]], set[str]]:
    with Path(path).open("r", encoding="utf-8-sig", newline="") as handle:
        reader = csv.DictReader(handle)
        return list(reader), set(reader.fieldnames or [])


def validate_registry(path: str | Path) -> list[str]:
    errors: list[str] = []
    rows, columns = _read_csv(path)
    missing = REQUIRED_COLUMNS - columns
    if missing:
        return [f"MISSING_COLUMNS:{','.join(sorted(missing))}"]
    if len(rows) != EXPECTED_ROW_COUNT:
        errors.append(f"ROW_COUNT:{len(rows)}:EXPECTED:{EXPECTED_ROW_COUNT}")

    seen: set[str] = set()
    for line_number, row in enumerate(rows, start=2):
        attribute_id = (row.get("attribute_id") or "").strip()
        if not attribute_id:
            errors.append(f"EMPTY_ATTRIBUTE_ID:LINE:{line_number}")
        elif attribute_id in seen:
            errors.append(f"DUPLICATE_ATTRIBUTE_ID:{attribute_id}")
        seen.add(attribute_id)

        for field in ("group_id", "group_name", "name_vi"):
            if not (row.get(field) or "").strip():
                errors.append(f"EMPTY_FIELD:{field}:LINE:{line_number}")

        expected = {
            "contract_status": "PENDING_DECOMPOSITION",
            "data_shape": "TBD",
            "unit_code": "TBD",
            "runtime_binding": "NOT_AUTHORIZED",
            "ovr_policy": "EXCLUDED_BY_DEFAULT",
        }
        for field, value in expected.items():
            if (row.get(field) or "").strip() != value:
                errors.append(f"UNSAFE_OR_INVALID_VALUE:{field}:LINE:{line_number}")
    return errors


def validate_brief_coverage(path: str | Path) -> list[str]:
    errors: list[str] = []
    rows, columns = _read_csv(path)
    missing = BRIEF_COLUMNS - columns
    if missing:
        return [f"BRIEF_MISSING_COLUMNS:{','.join(sorted(missing))}"]
    if len(rows) != EXPECTED_ROW_COUNT:
        errors.append(f"BRIEF_ROW_COUNT:{len(rows)}:EXPECTED:{EXPECTED_ROW_COUNT}")

    seen: set[str] = set()
    for line_number, row in enumerate(rows, start=2):
        attribute_id = (row.get("attribute_id") or "").strip()
        if not attribute_id:
            errors.append(f"BRIEF_EMPTY_ATTRIBUTE_ID:LINE:{line_number}")
        elif attribute_id in seen:
            errors.append(f"BRIEF_DUPLICATE_ATTRIBUTE_ID:{attribute_id}")
        seen.add(attribute_id)

        expected = {
            "brief_coverage_status": "DRAFTED_NOT_APPROVED",
            "component_decomposition_status": "PENDING_DOMAIN_REVIEW",
            "measure_id": "NOT_CREATED",
            "empirical_validation_status": "NOT_VALIDATED",
            "runtime_binding": "NOT_AUTHORIZED",
            "ovr_policy": "EXCLUDED_BY_DEFAULT",
        }
        for field, value in expected.items():
            if (row.get(field) or "").strip() != value:
                errors.append(f"BRIEF_UNSAFE_OR_INVALID:{field}:LINE:{line_number}")
        if not (row.get("candidate_brief_document") or "").strip():
            errors.append(f"BRIEF_MISSING_DOCUMENT:LINE:{line_number}")
    return errors


def main() -> int:
    repo_root = Path(__file__).resolve().parents[2]
    data_root = repo_root / "data" / "measurement_contract"
    checks = [
        ("attribute registry", validate_registry(data_root / "attribute_registry.csv")),
        ("candidate brief coverage", validate_brief_coverage(data_root / "brief_coverage.csv")),
    ]
    failed = False
    for label, errors in checks:
        if errors:
            failed = True
            for error in errors:
                print(f"{label}: {error}")
        else:
            print(f"AUD-002 {label}: 88/88 STRUCTURAL PASS")
    print("Measurement decomposition and empirical validation: NOT COVERED")
    return 1 if failed else 0


if __name__ == "__main__":
    raise SystemExit(main())
