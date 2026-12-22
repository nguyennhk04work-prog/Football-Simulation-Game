"""Structural guard for the AUD-002 88-attribute staging registry.

This validates registry integrity only. It does not validate measurement science,
source evidence, player ratings, gameplay behavior, or production persistence.
"""
from __future__ import annotations

import csv
from pathlib import Path

REQUIRED_COLUMNS = {
    "attribute_id", "group_id", "group_name", "name_vi",
    "contract_status", "data_shape", "unit_code",
    "runtime_binding", "ovr_policy",
}
EXPECTED_ROW_COUNT = 88


def validate_registry(path: str | Path) -> list[str]:
    errors: list[str] = []
    with Path(path).open("r", encoding="utf-8-sig", newline="") as handle:
        reader = csv.DictReader(handle)
        columns = set(reader.fieldnames or [])
        missing = REQUIRED_COLUMNS - columns
        if missing:
            return [f"MISSING_COLUMNS:{','.join(sorted(missing))}"]

        rows = list(reader)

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


def main() -> int:
    repo_root = Path(__file__).resolve().parents[2]
    registry = repo_root / "data" / "measurement_contract" / "attribute_registry.csv"
    errors = validate_registry(registry)
    if errors:
        for error in errors:
            print(error)
        return 1
    print("AUD-002 registry structural validation: 88/88 PASS")
    print("Measurement decomposition and empirical validation: NOT COVERED")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
