"""Explicit snapshot-to-parse-artifact orchestration.

This processor consumes only SnapshotDescriptor objects already emitted by
AcquisitionRunner. It never fetches, selects an adapter, or approves a source.
When a lease is supplied it is propagated to the lease-fenced artifact store.
"""
from __future__ import annotations

from dataclasses import dataclass
from typing import Any

from .models import SnapshotDescriptor, TaskResult
from .parse_artifacts import SQLiteParseArtifactStore
from .processing_lease import ProcessingLease
from .snapshot_mapping import SnapshotParserConfig, parse_snapshot


class SnapshotProcessingError(RuntimeError):
    pass


@dataclass(frozen=True)
class SourceParserBinding:
    source_id: str
    parser_config: SnapshotParserConfig

    def __post_init__(self) -> None:
        if not self.source_id.strip():
            raise ValueError("source_parser_binding_source_required")
        if not self.parser_config.parser_id.strip() or not self.parser_config.parser_version.strip():
            raise ValueError("source_parser_binding_parser_identity_required")


def parser_config_document(config: SnapshotParserConfig) -> dict[str, Any]:
    """Stable JSON-compatible representation used in artifact identity."""
    return {
        "parserId": config.parser_id,
        "parserVersion": config.parser_version,
        "adapterId": config.adapter_id,
        "adapterVersion": config.adapter_version,
        "retrievedAt": config.retrieved_at,
        "recordsPath": config.records_path,
        "sourceRecordIdPath": config.source_record_id_path,
        "displayNamePath": config.display_name_path,
        "locatorPath": config.locator_path,
        "entityType": config.entity_type,
        "claims": [
            {
                "claimType": claim.claim_type,
                "valuePath": claim.value_path,
                "scope": claim.scope,
                "unit": claim.unit,
            }
            for claim in config.claims
        ],
        "captureMode": config.capture_mode,
        "retentionState": config.retention_state,
        "providerNamespace": config.provider_namespace,
    }


class SnapshotProcessingRunner:
    """Runs explicitly bound parsers and persists immutable output/review items."""

    def __init__(
        self,
        artifact_store: SQLiteParseArtifactStore,
        parser_bindings: dict[str, SourceParserBinding],
        snapshot_catalog=None,
    ) -> None:
        if not parser_bindings:
            raise ValueError("source_parser_bindings_required")
        for source_id, binding in parser_bindings.items():
            if source_id != binding.source_id:
                raise ValueError("source_parser_binding_key_mismatch")
        self.artifact_store = artifact_store
        self.parser_bindings = dict(parser_bindings)
        self.snapshot_catalog = snapshot_catalog

    def process_persisted_snapshot(
        self, *, snapshot_id: str, run_id: str, source_id: str,
        lease: ProcessingLease | None = None,
    ) -> dict[str, Any]:
        """Reprocess a previously catalogued snapshot after process restart."""
        if self.snapshot_catalog is None:
            raise SnapshotProcessingError("snapshot_descriptor_catalog_required")
        descriptor = self.snapshot_catalog.get(
            snapshot_id=snapshot_id, run_id=run_id, source_id=source_id)
        if descriptor is None:
            raise SnapshotProcessingError("persisted_snapshot_descriptor_not_found")
        return self.process_snapshot(
            descriptor, expected_run_id=run_id, lease=lease)

    def process_persisted_run(
        self, *, run_id: str, source_id: str | None = None,
        lease: ProcessingLease | None = None,
    ) -> list[dict[str, Any]]:
        """Replay catalogued snapshots for a run without repeating acquisition."""
        if self.snapshot_catalog is None:
            raise SnapshotProcessingError("snapshot_descriptor_catalog_required")
        if lease is not None and lease.run_id != run_id:
            raise SnapshotProcessingError("processing_lease_run_binding_mismatch")
        descriptors = self.snapshot_catalog.list_for_run(run_id, source_id=source_id)
        return [
            self.process_snapshot(descriptor, expected_run_id=run_id, lease=lease)
            for descriptor in descriptors
        ]

    def process_snapshot(
        self, descriptor: SnapshotDescriptor, *, expected_run_id: str,
        lease: ProcessingLease | None = None,
    ) -> dict[str, Any]:
        if descriptor.run_id != expected_run_id:
            raise SnapshotProcessingError("snapshot_run_binding_mismatch")
        if lease is not None and lease.run_id != expected_run_id:
            raise SnapshotProcessingError("processing_lease_run_binding_mismatch")
        binding = self.parser_bindings.get(descriptor.source_id)
        if binding is None:
            raise SnapshotProcessingError("source_parser_binding_not_registered")
        config = binding.parser_config
        payload = parse_snapshot(descriptor, config)
        arguments = {
            "snapshot_id": descriptor.snapshot_id,
            "parser_id": config.parser_id,
            "parser_version": config.parser_version,
            "config": parser_config_document(config),
            "payload": payload,
        }
        if lease is not None:
            # Never silently drop a supplied lease and fall back to an unfenced store.
            try:
                return self.artifact_store.publish(**arguments, lease=lease)
            except TypeError as exc:
                if "lease" not in str(exc):
                    raise
                raise SnapshotProcessingError(
                    "lease_supplied_but_artifact_store_is_not_lease_fenced") from exc
        return self.artifact_store.publish(**arguments)

    def process_task_result(
        self, result: TaskResult, *, expected_run_id: str,
        lease: ProcessingLease | None = None,
    ) -> list[dict[str, Any]]:
        if not isinstance(result, TaskResult):
            raise TypeError("task_result_required")
        if not expected_run_id.strip():
            raise ValueError("expected_run_id_required")
        if lease is not None and lease.run_id != expected_run_id:
            raise SnapshotProcessingError("processing_lease_run_binding_mismatch")
        artifacts: list[dict[str, Any]] = []
        for descriptor in result.snapshots:
            artifacts.append(self.process_snapshot(
                descriptor, expected_run_id=expected_run_id, lease=lease))
        return artifacts

    def recover(self) -> dict[str, int]:
        return self.artifact_store.recover()
