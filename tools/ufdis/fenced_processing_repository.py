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


    def record_human_review_event(self, lease: ProcessingLease, *,
                                  queue_item_id: str, reviewer_id: str,
                                  disposition: str, note: str,
                                  idempotency_key: str, now: str) -> int:
        """Append or replay one disposition inside the fenced transaction."""
        if not isinstance(idempotency_key, str) or not idempotency_key.strip():
            raise ValueError("review_idempotency_key_required")
        if not reviewer_id.strip():
            raise ValueError("reviewer_identity_required")
        if disposition not in {"needs_more_evidence", "conflict_escalated", "not_actionable"}:
            raise ValueError("review_disposition_invalid")

        def write(db):
            # Ensure older databases are upgraded in the same fenced write
            # transaction, regardless of which component initialized first.
            columns = {row["name"] for row in db.execute(
                "PRAGMA table_info(ufdis_review_events)").fetchall()}
            if "idempotency_key" not in columns:
                db.execute("ALTER TABLE ufdis_review_events ADD COLUMN idempotency_key TEXT")
            db.execute("""CREATE UNIQUE INDEX IF NOT EXISTS
                idx_ufdis_review_events_idempotency
                ON ufdis_review_events(queue_item_id,reviewer_id,idempotency_key)
                WHERE idempotency_key IS NOT NULL""")
            stage = db.execute(
                "SELECT state,artifact_ids_json FROM ufdis_processing_lifecycle WHERE run_id=?",
                (lease.run_id,),
            ).fetchone()
            if stage is None or stage["state"] not in {"review_pending", "review_completed"}:
                raise RuntimeError("run_not_waiting_for_review")
            artifact_ids = json.loads(stage["artifact_ids_json"])
            if not artifact_ids:
                raise RuntimeError("review_queue_item_not_in_run")
            placeholders = ",".join("?" for _ in artifact_ids)
            queue = db.execute(f"""SELECT q.queue_item_id FROM ufdis_review_queue q
                JOIN ufdis_parse_artifacts a ON a.artifact_id=q.artifact_id
                WHERE q.queue_item_id=? AND q.artifact_id IN ({placeholders})
                  AND a.state='published'""",
                [queue_item_id, *artifact_ids]).fetchone()
            if queue is None:
                raise RuntimeError("review_queue_item_not_in_run_or_unpublished")
            existing = db.execute("""SELECT event_id,disposition,note
                FROM ufdis_review_events
                WHERE queue_item_id=? AND reviewer_id=? AND idempotency_key=?""",
                (queue_item_id, reviewer_id, idempotency_key)).fetchone()
            if existing is not None:
                if (existing["disposition"], existing["note"]) != (disposition, note):
                    raise RuntimeError("review_idempotency_key_payload_conflict")
                # A committed operation must remain replayable even if another
                # request completed the review stage before this retry arrived.
                return int(existing["event_id"])
            if stage["state"] != "review_pending":
                raise RuntimeError("run_not_waiting_for_review")
            cursor = db.execute("""INSERT INTO ufdis_review_events
                (queue_item_id,reviewer_id,disposition,note,recorded_at,idempotency_key)
                VALUES(?,?,?,?,?,?)""",
                (queue_item_id, reviewer_id, disposition, note, now, idempotency_key))
            return int(cursor.lastrowid)
        return self.leases.run_fenced_transaction(lease, write)

    def complete_human_review(self, lease: ProcessingLease, *,
                              reviewer_id: str, reason: str, now: str) -> dict[str, Any]:
        """Atomically verify every inbox item and close the review stage."""
        if not reviewer_id.strip() or not reason.strip():
            raise ValueError("processing_lifecycle_metadata_required")

        def write(db):
            stage = db.execute(
                "SELECT * FROM ufdis_processing_lifecycle WHERE run_id=?",
                (lease.run_id,),
            ).fetchone()
            if stage is None or stage["state"] != "review_pending":
                raise RuntimeError("run_not_waiting_for_review")
            artifact_ids = json.loads(stage["artifact_ids_json"])
            count = 0
            if artifact_ids:
                placeholders = ",".join("?" for _ in artifact_ids)
                artifacts = db.execute(f"""SELECT artifact_id,state
                    FROM ufdis_parse_artifacts WHERE artifact_id IN ({placeholders})""",
                    artifact_ids).fetchall()
                published_ids = {row["artifact_id"] for row in artifacts
                                 if row["state"] == "published"}
                if published_ids != set(artifact_ids):
                    raise RuntimeError("parse_artifacts_not_published")
                queue_rows = db.execute(f"""SELECT q.queue_item_id,
                    EXISTS(SELECT 1 FROM ufdis_review_events e
                           WHERE e.queue_item_id=q.queue_item_id
                             AND e.disposition IN
                               ('needs_more_evidence','conflict_escalated','not_actionable')
                    ) AS reviewed
                    FROM ufdis_review_queue q
                    WHERE q.artifact_id IN ({placeholders})""", artifact_ids).fetchall()
                if any(not row["reviewed"] for row in queue_rows):
                    raise RuntimeError("review_queue_items_remain_unreviewed")
                count = len(queue_rows)
            metadata = {"reviewedQueueItemCount": count}
            db.execute("""UPDATE ufdis_processing_lifecycle
                SET state='review_completed',metadata_json=?,updated_at=?
                WHERE run_id=? AND state='review_pending'""",
                (json.dumps({**json.loads(stage["metadata_json"]), **metadata},
                            sort_keys=True), now, lease.run_id))
            db.execute("""INSERT INTO ufdis_processing_lifecycle_events
                (run_id,from_state,to_state,actor,reason,metadata_json,occurred_at)
                VALUES(?,'review_pending','review_completed',?,?,?,?)""",
                (lease.run_id, reviewer_id, reason,
                 json.dumps(metadata, sort_keys=True), now))
            return {"run_id": lease.run_id, "state": "review_completed",
                    "artifact_ids": artifact_ids, "reviewed_queue_item_count": count}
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


    def finalize_base_run(self, lease: ProcessingLease, *, actor: str,
                          reason: str, run_outcome: str | None,
                          now: str) -> dict[str, Any]:
        """Atomically finalize the base run state and append its terminal event.

        The run-ledger projection is deliberately synchronized by the caller
        after this commit; a retry can safely reconcile that projection.
        """
        if not actor.strip() or not reason.strip():
            raise ValueError("run_finalization_metadata_required")
        allowed_outcomes = {"completed", "partial", "failed"}
        if run_outcome is not None and run_outcome not in allowed_outcomes:
            raise ValueError("run_outcome_invalid")

        allowed_from = {
            "discovery_completed", "acquisition_completed",
            "discovery_failed", "acquisition_failed", "failed", "interrupted",
        }

        def write(db):
            row = db.execute(
                "SELECT * FROM ufdis_run_lifecycle WHERE run_id=?",
                (lease.run_id,),
            ).fetchone()
            if row is None:
                raise KeyError(f"unknown_run:{lease.run_id}")

            metadata = json.loads(row["metadata_json"])
            if row["state"] == "finalized":
                events = db.execute("""SELECT metadata_json FROM ufdis_run_lifecycle_events
                    WHERE run_id=? AND to_state='finalized' ORDER BY event_id""",
                    (lease.run_id,)).fetchall()
                if not events:
                    raise RuntimeError("finalized_run_event_missing")
                if len(events) != 1:
                    raise RuntimeError("finalized_run_event_projection_conflict")
                outcome = metadata.get("runOutcome", "completed")
                event_metadata = json.loads(events[0]["metadata_json"])
                if outcome not in allowed_outcomes:
                    raise RuntimeError("finalized_run_event_projection_conflict")
                if event_metadata.get("runOutcome") != outcome:
                    raise RuntimeError("finalized_run_event_projection_conflict")
                if run_outcome is not None and run_outcome != outcome:
                    raise RuntimeError("finalized_run_outcome_conflict")
                return {"run_id": lease.run_id, "state": "finalized",
                        "run_outcome": outcome, "already_finalized": True}

            current = row["state"]
            if current not in allowed_from:
                raise RuntimeError(f"run_state_not_finalizable:{current}")

            if current == "acquisition_completed":
                processing = db.execute(
                    "SELECT state FROM ufdis_processing_lifecycle WHERE run_id=?",
                    (lease.run_id,),
                ).fetchone()
                if processing is None or processing["state"] != "review_completed":
                    raise RuntimeError("parse_and_human_review_required_before_finalize")

            if run_outcome is not None:
                outcome = run_outcome
            elif current in {"discovery_failed", "acquisition_failed", "failed", "interrupted"}:
                outcome = "failed"
            else:
                outcome = "partial" if metadata.get("partialResults") else "completed"

            event_metadata = {"runOutcome": outcome}
            merged = {**metadata, **event_metadata}
            cursor = db.execute("""UPDATE ufdis_run_lifecycle
                SET state='finalized',metadata_json=?,updated_at=?
                WHERE run_id=? AND state=?""",
                (json.dumps(merged, sort_keys=True), now, lease.run_id, current))
            if cursor.rowcount != 1:
                raise RuntimeError("run_finalization_state_conflict")
            db.execute("""INSERT INTO ufdis_run_lifecycle_events
                (run_id,from_state,to_state,actor,reason,metadata_json,occurred_at)
                VALUES(?,?,'finalized',?,?,?,?)""",
                (lease.run_id, current, actor, reason,
                 json.dumps(event_metadata, sort_keys=True), now))
            return {"run_id": lease.run_id, "state": "finalized",
                    "run_outcome": outcome, "already_finalized": False}

        return self.leases.run_fenced_transaction(lease, write)
