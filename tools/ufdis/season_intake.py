"""Strict PR66-to-UFDIS intake bridge.

Converts source-backed season CSV rows into deterministic acquisition intents.
It does not fetch sources, assert claims, create entity candidates, or approve sources.
The UFDIS RegistryGuardedAdapter remains the runtime authority gate.
"""
from __future__ import annotations

import argparse
import csv
import hashlib
import json
from pathlib import Path
from typing import Any
from urllib.parse import urlsplit

REQUIRED_CSV_FIELDS = {
    "source_record_id", "source_url", "season_label", "league_code",
    "source_locator",
}
DISPLAY_FIELDS = (
    "source_display_name", "player_source_display_name",
    "manager_source_display_name", "club_source_display_name",
)
MAPPING_FIELDS = {"source_id", "publisher_id", "adapter_id", "adapter_version"}


def _canonical(value: Any) -> str:
    return json.dumps(value, ensure_ascii=False, sort_keys=True, separators=(",", ":"))


def _stable_id(prefix: str, value: Any) -> str:
    digest = hashlib.sha256(_canonical(value).encode("utf-8")).hexdigest()
    return f"{prefix}-{digest[:24].upper()}"


def _required_text(row: dict[str, str], field: str, row_number: int) -> str:
    value = (row.get(field) or "").strip()
    if not value:
        raise ValueError(f"row_{row_number}_missing_{field}")
    return value


def _validate_https_url(value: str, row_number: int) -> None:
    parsed = urlsplit(value)
    if parsed.scheme != "https" or not parsed.netloc or parsed.username or parsed.password:
        raise ValueError(f"row_{row_number}_invalid_https_source_url")


def build_acquisition_intents(
    csv_path: str | Path,
    source_mapping: dict[str, dict[str, str]],
) -> dict[str, Any]:
    """Build deterministic UFDIS AcquisitionRequest-shaped JSONL records."""
    path = Path(csv_path)
    with path.open("r", encoding="utf-8-sig", newline="") as handle:
        reader = csv.DictReader(handle)
        headers = set(reader.fieldnames or ())
        missing_headers = sorted(REQUIRED_CSV_FIELDS - headers)
        if missing_headers:
            raise ValueError("csv_missing_headers:" + ",".join(missing_headers))

        grouped: dict[tuple[str, str, str, str], dict[str, Any]] = {}
        row_count = 0
        for row_number, raw in enumerate(reader, start=2):
            row_count += 1
            row = {key: (value or "").strip() for key, value in raw.items() if key}
            source_record_id = _required_text(row, "source_record_id", row_number)
            source_url = _required_text(row, "source_url", row_number)
            season_label = _required_text(row, "season_label", row_number)
            league_code = _required_text(row, "league_code", row_number)
            locator = _required_text(row, "source_locator", row_number)
            _validate_https_url(source_url, row_number)

            mapping = source_mapping.get(source_record_id)
            if not isinstance(mapping, dict):
                raise ValueError(f"row_{row_number}_source_mapping_missing:{source_record_id}")
            missing_mapping = sorted(MAPPING_FIELDS - set(mapping))
            if missing_mapping or any(not str(mapping.get(k, "")).strip() for k in MAPPING_FIELDS):
                raise ValueError(
                    f"row_{row_number}_source_mapping_incomplete:{source_record_id}"
                )

            key = (source_record_id, source_url, season_label, league_code)
            group = grouped.setdefault(key, {
                "source_record_id": source_record_id,
                "source_url": source_url,
                "season_label": season_label,
                "league_code": league_code,
                "source_mapping": {field: str(mapping[field]).strip()
                                   for field in sorted(MAPPING_FIELDS)},
                "source_locators": [],
                "candidate_labels": [],
            })
            if group["source_mapping"] != {
                field: str(mapping[field]).strip() for field in sorted(MAPPING_FIELDS)
            }:
                raise ValueError(f"conflicting_source_mapping:{source_record_id}")
            if locator not in group["source_locators"]:
                group["source_locators"].append(locator)
            label = next((row.get(field, "").strip() for field in DISPLAY_FIELDS
                          if row.get(field, "").strip()), "")
            if label and label not in group["candidate_labels"]:
                group["candidate_labels"].append(label)

    intents = []
    for key in sorted(grouped):
        group = grouped[key]
        mapping = group.pop("source_mapping")
        scope = {
            "domain": "football_season_candidate_intake",
            "seasonLabel": group["season_label"],
            "leagueCode": group["league_code"],
            "sourceRecordId": group["source_record_id"],
            "sourceUrl": group["source_url"],
            "sourceLocators": sorted(group["source_locators"]),
            "candidateLabels": sorted(group["candidate_labels"]),
            "candidateCount": len(group["candidate_labels"]),
            "inputContract": "pr66_season_csv_v1",
        }
        identity = {
            "sourceId": mapping["source_id"],
            "publisherId": mapping["publisher_id"],
            "scope": scope,
        }
        task_id = _stable_id("SEASON", identity)
        intents.append({
            "schemaVersion": "1.0.0",
            "request": {
                "runId": "ASSIGN_UFDIS_RUN_ID",
                "taskId": task_id,
                "sourceId": mapping["source_id"],
                "publisherId": mapping["publisher_id"],
                "scope": scope,
                "idempotencyKey": _stable_id("IDEM", identity),
            },
            "adapterBinding": {
                "adapterId": mapping["adapter_id"],
                "adapterVersion": mapping["adapter_version"],
            },
            "governance": {
                "sourceApproval": "must_be_checked_by_ufdis_registry_at_runtime",
                "fetchPerformed": False,
                "entityCandidatesCreated": False,
                "claimsCreated": False,
                "canonicalizationPerformed": False,
            },
        })

    return {
        "schemaVersion": "1.0.0",
        "contract": "pr66_csv_to_ufdis_acquisition_intents_v1",
        "inputRowCount": row_count,
        "acquisitionIntentCount": len(intents),
        "intents": intents,
    }


def read_mapping(path: str | Path) -> dict[str, dict[str, str]]:
    payload = json.loads(Path(path).read_text(encoding="utf-8"))
    if payload.get("schemaVersion") != "1.0.0" or not isinstance(payload.get("sources"), dict):
        raise ValueError("invalid_source_mapping_document")
    return payload["sources"]


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("input_csv", type=Path)
    parser.add_argument("source_mapping_json", type=Path)
    parser.add_argument("output_json", type=Path)
    args = parser.parse_args()
    report = build_acquisition_intents(args.input_csv, read_mapping(args.source_mapping_json))
    args.output_json.parent.mkdir(parents=True, exist_ok=True)
    args.output_json.write_text(
        json.dumps(report, ensure_ascii=False, indent=2) + "\n", encoding="utf-8"
    )
    print(json.dumps({
        "inputRowCount": report["inputRowCount"],
        "acquisitionIntentCount": report["acquisitionIntentCount"],
        "fetchPerformed": False,
    }))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
