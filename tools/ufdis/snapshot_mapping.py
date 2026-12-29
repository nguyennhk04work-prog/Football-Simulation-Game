"""Deterministic JSON snapshot parsing and candidate/claim mapping.

The parser reads, but never mutates, a content-addressed raw snapshot. Source-specific
field mappings are explicit configuration; no identity or factual inference is performed.
"""
from __future__ import annotations

import hashlib
import json
from dataclasses import dataclass
from pathlib import Path
from typing import Any
from urllib.parse import urlsplit

from .models import SnapshotDescriptor
from .validate_schemas import load_schema, validate_instance


class SnapshotIntegrityError(ValueError):
    pass


class SnapshotParseError(ValueError):
    pass


class DuplicateSourceRecordError(SnapshotParseError):
    pass


@dataclass(frozen=True)
class ClaimFieldMapping:
    claim_type: str
    value_path: str
    scope: dict[str, str]
    unit: str | None = None


@dataclass(frozen=True)
class SnapshotParserConfig:
    parser_id: str
    parser_version: str
    adapter_id: str
    adapter_version: str
    retrieved_at: str
    records_path: str
    source_record_id_path: str
    display_name_path: str
    locator_path: str
    entity_type: str
    claims: tuple[ClaimFieldMapping, ...]
    capture_mode: str = "full_content"
    retention_state: str = "retained"
    provider_namespace: str | None = None


def _canonical(value: Any) -> str:
    return json.dumps(value, ensure_ascii=False, sort_keys=True, separators=(",", ":"))


def _stable_id(prefix: str, value: Any) -> str:
    return f"{prefix}-{hashlib.sha256(_canonical(value).encode('utf-8')).hexdigest()[:24].upper()}"


def _path_value(value: Any, path: str) -> Any:
    if not path:
        return value
    current = value
    for part in path.split("."):
        if not isinstance(current, dict) or part not in current:
            raise SnapshotParseError(f"missing_field_path:{path}")
        current = current[part]
    return current


def _required_text(value: Any, field: str) -> str:
    if not isinstance(value, str) or not value.strip():
        raise SnapshotParseError(f"missing_or_invalid_{field}")
    return value.strip()


def _validate_snapshot_bytes(descriptor: SnapshotDescriptor) -> bytes:
    path = Path(descriptor.storage_path)
    try:
        content = path.read_bytes()
    except OSError as exc:
        raise SnapshotIntegrityError("snapshot_unreadable") from exc
    digest = hashlib.sha256(content).hexdigest()
    if digest != descriptor.content_sha256:
        raise SnapshotIntegrityError("snapshot_content_hash_mismatch")
    if descriptor.snapshot_id != f"sha256:{digest}":
        raise SnapshotIntegrityError("snapshot_id_hash_mismatch")
    if descriptor.byte_length != len(content):
        raise SnapshotIntegrityError("snapshot_byte_length_mismatch")
    if descriptor.source_id.strip() == "" or descriptor.run_id.strip() == "":
        raise SnapshotIntegrityError("snapshot_provenance_missing")
    return content


def _snapshot_contract(descriptor: SnapshotDescriptor, config: SnapshotParserConfig) -> dict[str, Any]:
    if config.capture_mode == "full_content":
        storage_uri = Path(descriptor.storage_path).resolve().as_uri()
    else:
        storage_uri = None
    result: dict[str, Any] = {
        "schemaVersion": "1.0.0",
        "snapshotId": descriptor.snapshot_id,
        "runId": descriptor.run_id,
        "sourceId": descriptor.source_id,
        "adapterId": config.adapter_id,
        "adapterVersion": config.adapter_version,
        "retrievedAt": config.retrieved_at,
        "contentType": descriptor.content_type,
        "sha256": descriptor.content_sha256,
        "byteLength": descriptor.byte_length,
        "captureMode": config.capture_mode,
        "retentionState": config.retention_state,
    }
    if storage_uri:
        result["storageUri"] = storage_uri
    if descriptor.locator:
        result["locator"] = descriptor.locator
    return result


def parse_snapshot(
    descriptor: SnapshotDescriptor,
    config: SnapshotParserConfig,
) -> dict[str, Any]:
    """Parse one verified JSON snapshot into schema-valid candidate records.

    Repeated identical source records are collapsed. Repeated source record IDs with
    different payloads fail closed. Conflicting values for the same candidate/claim
    type/scope are retained as separate conflict claims with contradiction evidence.
    """
    if not config.parser_id.strip() or not config.parser_version.strip():
        raise SnapshotParseError("parser_identity_required")
    if not config.adapter_id.strip() or not config.adapter_version.strip():
        raise SnapshotParseError("adapter_identity_required")
    if config.entity_type not in {
        "player", "club", "manager", "competition", "season", "team",
        "match", "venue", "person", "other",
    }:
        raise SnapshotParseError("unsupported_entity_type")
    if not config.claims:
        raise SnapshotParseError("claim_mapping_required")

    content = _validate_snapshot_bytes(descriptor)
    try:
        payload = json.loads(content.decode("utf-8"))
    except (UnicodeDecodeError, json.JSONDecodeError) as exc:
        raise SnapshotParseError("snapshot_is_not_valid_utf8_json") from exc

    records = _path_value(payload, config.records_path)
    if not isinstance(records, list):
        raise SnapshotParseError("records_path_must_resolve_to_array")

    unique_records: dict[str, dict[str, Any]] = {}
    for raw in records:
        if not isinstance(raw, dict):
            raise SnapshotParseError("record_must_be_object")
        source_record_id = _required_text(
            _path_value(raw, config.source_record_id_path), "source_record_id"
        )
        if source_record_id in unique_records:
            if _canonical(unique_records[source_record_id]) != _canonical(raw):
                raise DuplicateSourceRecordError(
                    f"duplicate_source_record_conflict:{source_record_id}"
                )
            continue
        unique_records[source_record_id] = raw

    snapshot_contract = _snapshot_contract(descriptor, config)
    snapshot_errors = validate_instance(load_schema("source_snapshot.schema.json"), snapshot_contract)
    if snapshot_errors:
        raise SnapshotParseError("snapshot_descriptor_schema_invalid:" + ";".join(snapshot_errors))

    candidates: list[dict[str, Any]] = []
    claims: list[dict[str, Any]] = []
    claim_groups: dict[tuple[str, str, str], list[int]] = {}

    for source_record_id in sorted(unique_records):
        raw = unique_records[source_record_id]
        display_name = _required_text(
            _path_value(raw, config.display_name_path), "display_name"
        )
        locator = _required_text(_path_value(raw, config.locator_path), "source_locator")
        candidate_id = _stable_id("CAND", {
            "sourceId": descriptor.source_id,
            "sourceRecordId": source_record_id,
        })
        candidate: dict[str, Any] = {
            "schemaVersion": "1.0.0",
            "candidateId": candidate_id,
            "entityType": config.entity_type,
            "sourceIdentity": {
                "sourceId": descriptor.source_id,
                "sourceRecordId": source_record_id,
            },
            "displayName": display_name,
            "sourceSnapshotId": descriptor.snapshot_id,
            "status": "parsed_candidate",
        }
        if config.provider_namespace:
            candidate["sourceIdentity"]["providerNamespace"] = config.provider_namespace
        candidate_errors = validate_instance(load_schema("entity_candidate.schema.json"), candidate)
        if candidate_errors:
            raise SnapshotParseError("entity_candidate_schema_invalid:" + ";".join(candidate_errors))
        candidates.append(candidate)

        for mapping in config.claims:
            value = _path_value(raw, mapping.value_path)
            if not mapping.claim_type or not isinstance(mapping.scope, dict):
                raise SnapshotParseError("claim_mapping_invalid")
            claim_identity = {
                "sourceId": descriptor.source_id,
                "sourceRecordId": source_record_id,
                "claimType": mapping.claim_type,
                "scope": mapping.scope,
                "value": value,
                "snapshotId": descriptor.snapshot_id,
                "locator": locator,
            }
            claim_id = _stable_id("CLM", claim_identity)
            claim: dict[str, Any] = {
                "schemaVersion": "1.0.0",
                "claimId": claim_id,
                "claimType": mapping.claim_type,
                "subject": {
                    "entityType": config.entity_type,
                    "entityRef": f"candidate:{candidate_id}",
                },
                "scope": mapping.scope,
                "value": value,
                "status": "parsed_candidate",
                "evidence": [{
                    "snapshotId": descriptor.snapshot_id,
                    "sourceId": descriptor.source_id,
                    "locator": locator,
                    "evidenceRole": "direct_support",
                    "contentHash": descriptor.content_sha256,
                }],
            }
            if mapping.unit:
                claim["unit"] = mapping.unit
            claim_errors = validate_instance(load_schema("claim_evidence.schema.json"), claim)
            if claim_errors:
                raise SnapshotParseError("claim_evidence_schema_invalid:" + ";".join(claim_errors))
            group_key = (candidate_id, mapping.claim_type, _canonical(mapping.scope))
            claim_groups.setdefault(group_key, []).append(len(claims))
            claims.append(claim)

    for indices in claim_groups.values():
        distinct_values = {_canonical(claims[index]["value"]) for index in indices}
        if len(distinct_values) > 1:
            for index in indices:
                claims[index]["status"] = "conflict"
                claims[index]["evidence"][0]["evidenceRole"] = "contradiction"

    # Revalidate after conflict-state assignment; no approved state is ever emitted.
    for claim in claims:
        errors = validate_instance(load_schema("claim_evidence.schema.json"), claim)
        if errors:
            raise SnapshotParseError("claim_evidence_schema_invalid:" + ";".join(errors))

    return {
        "schemaVersion": "1.0.0",
        "parser": {"parserId": config.parser_id, "parserVersion": config.parser_version},
        "snapshot": snapshot_contract,
        "entityCandidates": candidates,
        "claims": claims,
        "summary": {
            "inputRecordCount": len(records),
            "uniqueSourceRecordCount": len(unique_records),
            "entityCandidateCount": len(candidates),
            "claimCount": len(claims),
            "conflictClaimCount": sum(1 for claim in claims if claim["status"] == "conflict"),
            "canonicalizationPerformed": False,
        },
    }
