#!/usr/bin/env python3
"""Deterministic JSONL snapshot triage. Candidate routing only; never canonicalizes."""
from __future__ import annotations
import argparse
import hashlib
import json
import re
from collections import defaultdict
from pathlib import Path
from typing import Any

REQUIRED = ("source_record_id", "source_url", "retrieved_at", "entity_type",
            "source_display_name", "claim_type", "claim_scope", "claim_value",
            "evidence_locator", "source_authority")
ALLOWED_AUTHORITIES = {"governing_body", "official_club", "official_league",
                       "official_federation", "approved_statistics_provider",
                       "reputable_reporting", "match_record"}
ALLOWED_TRIAGE = {"BATCH_REVIEW_READY", "NEEDS_CORROBORATION", "CONFLICT",
                  "QUARANTINED", "DUPLICATE"}

def _canonical(value: Any) -> str:
    return json.dumps(value, ensure_ascii=False, sort_keys=True, separators=(",", ":"))

def _hash(value: Any) -> str:
    return hashlib.sha256(_canonical(value).encode("utf-8")).hexdigest()

def _norm(value: str) -> str:
    return re.sub(r"\s+", " ", value.casefold().strip())

def triage_records(records: list[dict[str, Any]]) -> dict[str, Any]:
    """Return stable candidate output for a supplied, already captured snapshot."""
    seen_source: dict[tuple[str, str], str] = {}
    claim_groups: dict[tuple[str, str, str, str], list[tuple[int, str]]] = defaultdict(list)
    output: list[dict[str, Any]] = []
    for index, raw in enumerate(records):
        record = dict(raw)
        missing = [key for key in REQUIRED if record.get(key) in (None, "")]
        source_url = str(record.get("source_url", ""))
        if source_url and not source_url.startswith("https://"):
            missing.append("source_url_https")
        if record.get("source_authority") not in ALLOWED_AUTHORITIES:
            missing.append("recognized_source_authority")
        if missing:
            output.append({"input_index": index, "triage": "QUARANTINED",
                           "reason_codes": sorted(set("missing_or_invalid:" + x for x in missing)),
                           "record": record, "record_hash": _hash(record)})
            continue
        payload_hash = _hash(record)
        source_key = (str(record["source_record_id"]), payload_hash)
        if source_key in seen_source:
            output.append({"input_index": index, "triage": "DUPLICATE",
                           "reason_codes": ["same_source_record_and_payload"],
                           "duplicate_of_record_hash": seen_source[source_key],
                           "record_hash": payload_hash, "record": record})
            continue
        seen_source[source_key] = payload_hash
        entity_key = _norm(str(record["source_display_name"]))
        claim_key = (str(record["entity_type"]), entity_key,
                     str(record["claim_type"]), str(record["claim_scope"]))
        claim_groups[claim_key].append((len(output), _canonical(record["claim_value"])))
        triage = "BATCH_REVIEW_READY"
        reasons = ["required_provenance_present", "no_conflict_in_input_batch"]
        if record["source_authority"] in {"reputable_reporting", "approved_statistics_provider"}:
            triage = "NEEDS_CORROBORATION"
            reasons = ["secondary_or_provider_evidence_requires_claim_specific_review"]
        output.append({"input_index": index, "triage": triage, "reason_codes": reasons,
                       "record_hash": payload_hash, "record": record})
    # Conflicts are scoped to the same normalized entity + claim type + scope.
    for key, members in claim_groups.items():
        values = {value for _, value in members}
        if len(values) > 1:
            for output_index, _ in members:
                item = output[output_index]
                item["triage"] = "CONFLICT"
                item["reason_codes"] = sorted(set(item["reason_codes"] + ["conflicting_claim_values_in_batch"]))
    counts = {state: sum(1 for item in output if item["triage"] == state)
              for state in sorted(ALLOWED_TRIAGE)}
    return {"schema_version": "1.0.0", "policy": "candidate_triage_only_no_canonicalization",
            "input_count": len(records), "output_count": len(output),
            "counts": counts, "records": output}

def read_jsonl(path: Path) -> list[dict[str, Any]]:
    records = []
    for line_number, line in enumerate(path.read_text(encoding="utf-8").splitlines(), 1):
        if not line.strip():
            continue
        try:
            item = json.loads(line)
        except json.JSONDecodeError as exc:
            raise ValueError(f"invalid JSON on line {line_number}: {exc}") from exc
        if not isinstance(item, dict):
            raise ValueError(f"line {line_number} must contain a JSON object")
        records.append(item)
    return records

def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("input", type=Path, help="Captured source snapshot JSONL")
    parser.add_argument("output", type=Path, help="Triage report JSON")
    args = parser.parse_args()
    report = triage_records(read_jsonl(args.input))
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, ensure_ascii=False, indent=2) + "\n", encoding="utf-8")
    print(json.dumps({"output": str(args.output), "counts": report["counts"]}, ensure_ascii=False))
    return 0

if __name__ == "__main__":
    raise SystemExit(main())
