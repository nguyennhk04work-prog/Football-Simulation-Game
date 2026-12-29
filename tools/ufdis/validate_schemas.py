"""Validate UFDIS JSON Schemas and representative synthetic contract fixtures."""
from __future__ import annotations

import json
from pathlib import Path

from jsonschema import Draft202012Validator, FormatChecker

ROOT = Path(__file__).resolve().parents[2]
SCHEMA_DIR = ROOT / "schemas" / "ufdis"


def load_schema(name: str) -> dict:
    return json.loads((SCHEMA_DIR / name).read_text(encoding="utf-8"))


def validate_instance(schema: dict, instance: dict) -> list[str]:
    validator = Draft202012Validator(schema, format_checker=FormatChecker())
    return [error.message for error in validator.iter_errors(instance)]


def fixtures() -> dict[str, dict]:
    return {
        "source_manifest.schema.json": {
            "schemaVersion": "1.0.0", "sourceId": "SRC-FIXTURE-001",
            "publisher": {"publisherId": "PUB-FIXTURE", "displayName": "Synthetic Publisher"},
            "sourceKind": "official_api", "authorityClass": "league",
            "baseUri": "https://example.invalid/api", "supportedClaimTypes": ["squad_list_membership"],
            "accessPolicy": {"reviewStatus": "approved", "collectionMethod": "documented_api",
                "termsReviewed": True, "robotsReviewed": True, "rateLimitPolicy": "synthetic fixture only",
                "reviewedAt": "2026-01-01T00:00:00Z", "reviewedBy": "test", "policyReference": "https://example.invalid/policy"},
            "adapter": {"adapterId": "fixture.adapter", "version": "1.0.0", "capabilities": ["pagination"]},
            "status": "approved_for_collection"
        },
        "ingestion_run.schema.json": {
            "schemaVersion": "1.0.0", "runId": "RUN-FIXTURE-001", "pipelineVersion": "0.1.0",
            "scope": {"entityTypes": ["player"], "claimTypes": ["squad_list_membership"]},
            "sourceIds": ["SRC-FIXTURE-001"], "policyVersions": {"collection": "1.0.0"},
            "status": "succeeded", "startedAt": "2026-01-01T00:00:00Z", "finishedAt": "2026-01-01T00:01:00Z"
        },
        "source_snapshot.schema.json": {
            "schemaVersion": "1.0.0", "snapshotId": "sha256:fixture", "runId": "RUN-FIXTURE-001",
            "sourceId": "SRC-FIXTURE-001", "adapterId": "fixture.adapter", "adapterVersion": "1.0.0",
            "retrievedAt": "2026-01-01T00:00:00Z", "contentType": "application/json",
            "sha256": "a" * 64, "byteLength": 10, "captureMode": "full_content",
            "storageUri": "https://storage.example.invalid/snapshot", "retentionState": "retained"
        },
        "claim_evidence.schema.json": {
            "schemaVersion": "1.0.0", "claimId": "CLM-FIXTURE-001", "claimType": "squad_list_membership",
            "subject": {"entityType": "player", "entityRef": "candidate:player:fixture"},
            "scope": {"seasonRef": "season:synthetic"}, "value": True, "status": "source_candidate",
            "evidence": [{"snapshotId": "sha256:fixture", "sourceId": "SRC-FIXTURE-001",
                "locator": "synthetic fixture row 1", "evidenceRole": "direct_support"}]
        },
        "entity_candidate.schema.json": {
            "schemaVersion": "1.0.0", "candidateId": "CAND-FIXTURE-001", "entityType": "player",
            "sourceIdentity": {"sourceId": "SRC-FIXTURE-001", "sourceRecordId": "provider-player-1"},
            "displayName": "Synthetic Player", "sourceSnapshotId": "sha256:fixture", "status": "source_candidate"
        },
        "provider-registry.schema.json": {
            "schemaVersion": "1.0.0",
            "providers": [{
                "providerId": "fixture.search",
                "enabled": True,
                "priority": 10,
                "capabilities": {
                    "countries": ["ENG"], "competitions": ["Premier League"],
                    "seasons": ["2026/27"], "entityTypes": ["player"],
                    "claimTypes": ["squad_list_membership"], "languages": ["en"]
                },
                "maxConcurrency": 2,
                "resultLimit": 10,
                "quotaProfileId": "fixture.quota",
                "circuitPolicyId": "fixture.circuit"
            }]
        }
    }


def main() -> int:
    failures: list[str] = []
    examples = fixtures()
    for path in sorted(SCHEMA_DIR.glob("*.schema.json")):
        schema = json.loads(path.read_text(encoding="utf-8"))
        Draft202012Validator.check_schema(schema)
        if path.name not in examples:
            failures.append(f"missing synthetic fixture: {path.name}")
            continue
        errors = validate_instance(schema, examples[path.name])
        if errors:
            failures.extend(f"{path.name}: {error}" for error in errors)
    if failures:
        for failure in failures:
            print(f"FAIL: {failure}")
        return 1
    print(f"UFDIS schema validation passed: {len(examples)} schemas with synthetic fixtures")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
