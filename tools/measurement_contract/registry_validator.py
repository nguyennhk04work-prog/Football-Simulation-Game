"""Structural guards for AUD-002 registries and overlap-review ledger.

These checks validate structure and safety-state integrity only. They do not
validate measurement science, construct distinctness, player ratings, gameplay,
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
OVERLAP_COLUMNS = {
    "cluster_id", "cluster_name", "attribute_ids", "overlap_risk",
    "candidate_boundary", "review_status", "disposition", "empirical_status",
}
EXPECTED_ROW_COUNT = 88
EXPECTED_OVERLAP_COUNT = 14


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


def validate_overlap_review(path: str | Path, registry_path: str | Path) -> list[str]:
    errors: list[str] = []
    rows, columns = _read_csv(path)
    missing = OVERLAP_COLUMNS - columns
    if missing:
        return [f"OVERLAP_MISSING_COLUMNS:{','.join(sorted(missing))}"]
    if len(rows) != EXPECTED_OVERLAP_COUNT:
        errors.append(f"OVERLAP_ROW_COUNT:{len(rows)}:EXPECTED:{EXPECTED_OVERLAP_COUNT}")

    registry_rows, registry_columns = _read_csv(registry_path)
    if "attribute_id" not in registry_columns:
        return errors + ["OVERLAP_REGISTRY_MISSING_ATTRIBUTE_ID"]
    known_ids = {(row.get("attribute_id") or "").strip() for row in registry_rows}
    seen: set[str] = set()
    for line_number, row in enumerate(rows, start=2):
        cluster_id = (row.get("cluster_id") or "").strip()
        if not cluster_id:
            errors.append(f"OVERLAP_EMPTY_CLUSTER_ID:LINE:{line_number}")
        elif cluster_id in seen:
            errors.append(f"OVERLAP_DUPLICATE_CLUSTER_ID:{cluster_id}")
        seen.add(cluster_id)

        ids = [value.strip() for value in (row.get("attribute_ids") or "").split(";") if value.strip()]
        if len(ids) < 2:
            errors.append(f"OVERLAP_TOO_FEW_ATTRIBUTES:LINE:{line_number}")
        if len(ids) != len(set(ids)):
            errors.append(f"OVERLAP_DUPLICATE_ATTRIBUTE_REFERENCE:LINE:{line_number}")
        for attribute_id in ids:
            if attribute_id not in known_ids:
                errors.append(f"OVERLAP_UNKNOWN_ATTRIBUTE:{attribute_id}:LINE:{line_number}")

        if not (row.get("cluster_name") or "").strip() or not (row.get("candidate_boundary") or "").strip():
            errors.append(f"OVERLAP_MISSING_DESCRIPTION:LINE:{line_number}")
        expected = {
            "review_status": "PENDING_DOMAIN_REVIEW",
            "disposition": "NOT_DECIDED",
            "empirical_status": "NOT_TESTED",
        }
        for field, value in expected.items():
            if (row.get(field) or "").strip() != value:
                errors.append(f"OVERLAP_UNSAFE_OR_INVALID:{field}:LINE:{line_number}")
        if (row.get("overlap_risk") or "").strip() not in {"HIGH", "MEDIUM_HIGH", "MEDIUM", "LOW"}:
            errors.append(f"OVERLAP_INVALID_RISK:LINE:{line_number}")
    return errors


BACKLOG_COLUMNS = {
    "attribute_id", "group_id", "group_name", "name_vi", "priority_wave",
    "pilot_validator_status", "validator_scope", "priority_reason",
    "next_action", "runtime_binding", "ovr_policy",
}
PILOT_VALIDATOR_IDS = {
    "ATTR_TECH_01", "ATTR_PHY_01", "ATTR_MENTAL_03",
    "ATTR_GK_02", "ATTR_COND_03", "ATTR_COND_04",
}
SPECIAL_GATED_IDS = {
    "ATTR_GK_06", "ATTR_GK_07", "ATTR_BALL_05",
    "ATTR_MOVE_05", "ATTR_COND_01", "ATTR_COND_05",
}
ALLOWED_BACKLOG_WAVES = {"W0", "W1", "W2", "W3"}


def validate_validator_backlog(path: str | Path, registry_path: str | Path) -> list[str]:
    """Validate the 88-row prioritization ledger; not measurement science."""
    errors: list[str] = []
    rows, columns = _read_csv(path)
    missing = BACKLOG_COLUMNS - columns
    if missing:
        return [f"BACKLOG_MISSING_COLUMNS:{','.join(sorted(missing))}"]
    registry_rows, registry_columns = _read_csv(registry_path)
    if "attribute_id" not in registry_columns:
        return ["BACKLOG_REGISTRY_MISSING_ATTRIBUTE_ID"]
    known_ids = {(row.get("attribute_id") or "").strip() for row in registry_rows}
    if len(rows) != EXPECTED_ROW_COUNT:
        errors.append(f"BACKLOG_ROW_COUNT:{len(rows)}:EXPECTED:{EXPECTED_ROW_COUNT}")
    seen: set[str] = set()
    wave_counts: dict[str, int] = {}
    for line_number, row in enumerate(rows, start=2):
        attribute_id = (row.get("attribute_id") or "").strip()
        if not attribute_id:
            errors.append(f"BACKLOG_EMPTY_ATTRIBUTE_ID:LINE:{line_number}")
        elif attribute_id in seen:
            errors.append(f"BACKLOG_DUPLICATE_ATTRIBUTE_ID:{attribute_id}")
        elif attribute_id not in known_ids:
            errors.append(f"BACKLOG_UNKNOWN_ATTRIBUTE:{attribute_id}")
        seen.add(attribute_id)
        wave = (row.get("priority_wave") or "").strip()
        if wave not in ALLOWED_BACKLOG_WAVES:
            errors.append(f"BACKLOG_INVALID_WAVE:{wave}:LINE:{line_number}")
        wave_counts[wave] = wave_counts.get(wave, 0) + 1
        expected_pilot = "PILOT_CONTRACT_EXISTS" if attribute_id in PILOT_VALIDATOR_IDS else "NOT_COVERED"
        if (row.get("pilot_validator_status") or "").strip() != expected_pilot:
            errors.append(f"BACKLOG_PILOT_STATUS_MISMATCH:{attribute_id}:LINE:{line_number}")
        if attribute_id in PILOT_VALIDATOR_IDS and wave != "W0":
            errors.append(f"BACKLOG_PILOT_NOT_W0:{attribute_id}")
        if attribute_id in SPECIAL_GATED_IDS and wave != "W3":
            errors.append(f"BACKLOG_SPECIAL_NOT_W3:{attribute_id}")
        if (row.get("runtime_binding") or "").strip() != "NOT_AUTHORIZED":
            errors.append(f"BACKLOG_RUNTIME_UNLOCK:{attribute_id}")
        if (row.get("ovr_policy") or "").strip() != "EXCLUDED_BY_DEFAULT":
            errors.append(f"BACKLOG_OVR_UNLOCK:{attribute_id}")
        for field in ("group_id", "group_name", "name_vi", "validator_scope", "priority_reason", "next_action"):
            if not (row.get(field) or "").strip():
                errors.append(f"BACKLOG_EMPTY_FIELD:{field}:LINE:{line_number}")
    if seen != known_ids:
        errors.append(f"BACKLOG_REGISTRY_SET_MISMATCH:MISSING:{len(known_ids-seen)}:EXTRA:{len(seen-known_ids)}")
    expected_counts = {"W0": 6, "W1": 21, "W2": 55, "W3": 6}
    if wave_counts != expected_counts:
        errors.append(f"BACKLOG_WAVE_COUNTS:{wave_counts}:EXPECTED:{expected_counts}")
    return errors

def main() -> int:
    repo_root = Path(__file__).resolve().parents[2]
    data_root = repo_root / "data" / "measurement_contract"
    registry = data_root / "attribute_registry.csv"
    checks = [
        ("attribute registry", validate_registry(registry), "88/88 STRUCTURAL PASS"),
        ("candidate brief coverage", validate_brief_coverage(data_root / "brief_coverage.csv"), "88/88 STRUCTURAL PASS"),
        ("cross-attribute overlap review", validate_overlap_review(data_root / "overlap_review.csv", registry), "14/14 STRUCTURAL PASS"),
        ("validator priority backlog", validate_validator_backlog(data_root / "validator_backlog.csv", registry), "88/88 STRUCTURAL PASS (6 pilot; 21 W1; 55 W2; 6 gated W3)"),
    ]
    failed = False
    for label, errors, success_message in checks:
        if errors:
            failed = True
            for error in errors:
                print(f"{label}: {error}")
        else:
            print(f"AUD-002 {label}: {success_message}")
    print("Measurement decomposition, construct distinctness and empirical validation: NOT COVERED")
    return 1 if failed else 0


if __name__ == "__main__":
    raise SystemExit(main())
