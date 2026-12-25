"""Lease-fenced SQL operations for the UFDIS processing lifecycle.

All methods require the lifecycle, artifact and lease tables to reside in the
same SQLite database file. Filesystem publication remains an intent/reconcile
protocol and is deliberately outside these transactions.
"""
from __future__ import annotations

import json
from typing import Any

from .processing_lease import ProcessingLease, SQLiteProcessingLeaseStore


class FencedProcessingRepository:
    """Small transaction boundary for lifecycle and artifact state mutations."""

    def __init__(self, lease_store: SQLiteProcessingLeaseStore,
                 lifecycle_database_path: str,
                 artifact_database_path: str) -> None:
        expected = lease_store.path
        from pathlib import Path
        if Path(lifecycle_database_path).resolve() != Path(expected).resolve():
            raise ValueError("lifecycle_database_must_match_lease_database")
        if Path(artifact_database_path).resolve() != Path(expected).resolve():
            raise ValueError("artifact_database_must_match_lease_database")
        self.leases = lease_store

    def begin_lifecycle(self, lease: ProcessingLease, *, actor: str,
                        reason: str, now: str) -> dict[str, Any]:
        if not actor.strip() or not reason.strip():
            raise ValueError("processing_lifecycle_metadata_required")

        def write(db):
            row = db.execute(
                "SELECT state FROM ufdis_processing_lifecycle WHERE run_id=?",
                (lease.run_id,),
            ).fetchone()
            if row is None:
                db.execute("""INSERT INTO ufdis_processing_lifecycle
                    (run_id,state,artifact_ids_json,metadata_json,created_at,updated_at)
                    VALUES(?,'parsing_running','[]','{}',?,?)""",
                    (lease.run_id, now, now))
                before = None
            elif row["state"] in {"failed", "parsing_running"}:
                # A new lease generation may take over a worker that crashed
                # while the durable lifecycle state was parsing_running. The
                # fenced transaction proves this caller owns the current lease.
                before = row["state"]
                db.execute("""UPDATE ufdis_processing_lifecycle
                    SET state='parsing_running',updated_at=? WHERE run_id=? AND state=?""",
                    (now, lease.run_id, before))
            else:
                raise RuntimeError("processing_stage_already_in_progress")
            db.execute("""INSERT INTO ufdis_processing_lifecycle_events
                (run_id,from_state,to_state,actor,reason,metadata_json,occurred_at)
                VALUES(?,?,'parsing_running',?,?,?,?)""",
                (lease.run_id, before, actor, reason, "{}", now))
            return {"run_id": lease.run_id, "state": "parsing_running"}
        return self.leases.run_fenced_transaction(lease, write)

    def transition_lifecycle(self, lease: ProcessingLease, *,
                             expected_state: str, target_state: str,
                             actor: str, reason: str, metadata: dict[str, Any],
                             now: str) -> dict[str, Any]:
        if not actor.strip() or not reason.strip():
            raise ValueError("processing_lifecycle_metadata_required")

        def write(db):
            row = db.execute(
                "SELECT * FROM ufdis_processing_lifecycle WHERE run_id=?",
                (lease.run_id,),
            ).fetchone()
            if row is None or row["state"] != expected_state:
                raise RuntimeError("processing_lifecycle_state_conflict")
            artifact_ids = metadata.get("artifactIds", json.loads(row["artifact_ids_json"]))
            merged = {**json.loads(row["metadata_json"]),
                      **{k: v for k, v in metadata.items() if k != "artifactIds"}}
            db.execute("""UPDATE ufdis_processing_lifecycle
                SET state=?,artifact_ids_json=?,metadata_json=?,updated_at=?
                WHERE run_id=? AND state=?""",
                (target_state, json.dumps(artifact_ids),
                 json.dumps(merged, sort_keys=True), now,
                 lease.run_id, expected_state))
            db.execute("""INSERT INTO ufdis_processing_lifecycle_events
                (run_id,from_state,to_state,actor,reason,metadata_json,occurred_at)
                VALUES(?,?,?,?,?,?,?)""",
                (lease.run_id, expected_state, target_state, actor, reason,
                 json.dumps(metadata, sort_keys=True), now))
            return {"run_id": lease.run_id, "state": target_state,
                    "artifact_ids": artifact_ids}
        return self.leases.run_fenced_transaction(lease, write)

    def publish_artifact_state(self, lease: ProcessingLease, *,
                               artifact_id: str, content_sha256: str,
                               storage_path: str, now: str) -> None:
        """Fence DB publication and review-queue visibility after file verification."""
        def write(db):
            row = db.execute("""SELECT content_sha256,state FROM ufdis_parse_artifacts
                WHERE artifact_id=?""", (artifact_id,)).fetchone()
            if row is None or row["content_sha256"] != content_sha256:
                raise RuntimeError("parse_artifact_intent_missing_or_changed")
            if row["state"] not in {"prepared", "retry_required", "published"}:
                raise RuntimeError("parse_artifact_state_not_publishable")
            db.execute("""UPDATE ufdis_parse_artifacts SET state='published',
                storage_path=?,updated_at=? WHERE artifact_id=? AND content_sha256=?""",
                (storage_path, now, artifact_id, content_sha256))
        self.leases.run_fenced_transaction(lease, write)
