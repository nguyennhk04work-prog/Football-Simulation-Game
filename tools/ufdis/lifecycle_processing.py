"""Durable parsing/review gate layered onto the existing UFDIS run lifecycle.

Parsing replays already-published snapshots; this module never reacquires source data.
Review completion means every generated inbox item has a human-authored disposition.
It does not mean approval, canonicalization, or acceptance of an identity/claim.
"""
from __future__ import annotations

import asyncio
import json
import sqlite3
from datetime import datetime, timezone
from pathlib import Path
from typing import Any


def _now() -> str:
    return datetime.now(timezone.utc).isoformat(timespec="seconds").replace("+00:00", "Z")


class ProcessingLifecycleError(RuntimeError):
    pass


class SQLiteProcessingLifecycleStore:
    """CAS-protected parsing/review stage record with append-only events."""

    def __init__(self, database_path: str | Path) -> None:
        self.path = str(Path(database_path).resolve())
        Path(self.path).parent.mkdir(parents=True, exist_ok=True)
        with self._connect() as db:
            db.executescript("""
                CREATE TABLE IF NOT EXISTS ufdis_processing_lifecycle (
                    run_id TEXT PRIMARY KEY,
                    state TEXT NOT NULL CHECK(state IN
                      ('parsing_running','review_pending','review_completed','failed')),
                    artifact_ids_json TEXT NOT NULL,
                    metadata_json TEXT NOT NULL,
                    created_at TEXT NOT NULL,
                    updated_at TEXT NOT NULL
                );
                CREATE TABLE IF NOT EXISTS ufdis_processing_lifecycle_events (
                    event_id INTEGER PRIMARY KEY AUTOINCREMENT,
                    run_id TEXT NOT NULL,
                    from_state TEXT,
                    to_state TEXT NOT NULL,
                    actor TEXT NOT NULL,
                    reason TEXT NOT NULL,
                    metadata_json TEXT NOT NULL,
                    occurred_at TEXT NOT NULL,
                    FOREIGN KEY(run_id) REFERENCES ufdis_processing_lifecycle(run_id)
                );
                CREATE TRIGGER IF NOT EXISTS ufdis_processing_events_no_update
                  BEFORE UPDATE ON ufdis_processing_lifecycle_events
                  BEGIN SELECT RAISE(ABORT, 'processing_event_immutable'); END;
                CREATE TRIGGER IF NOT EXISTS ufdis_processing_events_no_delete
                  BEFORE DELETE ON ufdis_processing_lifecycle_events
                  BEGIN SELECT RAISE(ABORT, 'processing_event_immutable'); END;
            """)

    def _connect(self):
        db = sqlite3.connect(self.path, timeout=30, isolation_level=None)
        db.row_factory = sqlite3.Row
        db.execute("PRAGMA foreign_keys=ON")
        db.execute("PRAGMA busy_timeout=30000")
        return db

    async def begin(self, run_id: str, actor: str, reason: str) -> dict:
        return await asyncio.to_thread(self._begin, run_id, actor, reason)

    def _begin(self, run_id, actor, reason):
        if not run_id.strip() or not actor.strip() or not reason.strip():
            raise ValueError("processing_lifecycle_metadata_required")
        now = _now()
        with self._connect() as db:
            db.execute("BEGIN IMMEDIATE")
            try:
                row = db.execute("SELECT * FROM ufdis_processing_lifecycle WHERE run_id=?",
                                 (run_id,)).fetchone()
                if row:
                    if row["state"] in {"review_pending", "review_completed"}:
                        db.commit()
                        return self._get(run_id)
                    if row["state"] == "failed":
                        db.execute("""UPDATE ufdis_processing_lifecycle
                            SET state='parsing_running', updated_at=? WHERE run_id=?""",
                            (now, run_id))
                        self._event(db, run_id, "failed", "parsing_running", actor,
                                    reason, {"retry": True})
                        db.commit()
                        return self._get(run_id)
                    raise ProcessingLifecycleError("processing_stage_already_in_progress")
                db.execute("""INSERT INTO ufdis_processing_lifecycle
                    (run_id,state,artifact_ids_json,metadata_json,created_at,updated_at)
                    VALUES(?,'parsing_running','[]','{}',?,?)""", (run_id, now, now))
                self._event(db, run_id, None, "parsing_running", actor, reason, {})
                db.commit()
            except Exception:
                db.rollback()
                raise
        return self._get(run_id)

    def _event(self, db, run_id, before, after, actor, reason, metadata):
        db.execute("""INSERT INTO ufdis_processing_lifecycle_events
            (run_id,from_state,to_state,actor,reason,metadata_json,occurred_at)
            VALUES(?,?,?,?,?,?,?)""",
            (run_id, before, after, actor, reason, json.dumps(metadata, sort_keys=True), _now()))

    def _get(self, run_id):
        with self._connect() as db:
            row = db.execute("SELECT * FROM ufdis_processing_lifecycle WHERE run_id=?",
                             (run_id,)).fetchone()
            if row is None:
                return None
            value = dict(row)
            value["artifact_ids"] = json.loads(value.pop("artifact_ids_json"))
            value["metadata"] = json.loads(value.pop("metadata_json"))
            value["events"] = [dict(x) for x in db.execute(
                "SELECT * FROM ufdis_processing_lifecycle_events WHERE run_id=? ORDER BY event_id",
                (run_id,)).fetchall()]
            return value

    async def get(self, run_id: str) -> dict | None:
        return await asyncio.to_thread(self._get, run_id)

    async def parsing_completed(self, run_id: str, artifact_ids: list[str], *,
                                actor: str, reason: str) -> dict:
        return await asyncio.to_thread(self._transition, run_id, "parsing_running",
            "review_pending", actor, reason, {"artifactIds": artifact_ids})

    async def review_completed(self, run_id: str, *, actor: str, reason: str,
                               queue_item_count: int) -> dict:
        return await asyncio.to_thread(self._transition, run_id, "review_pending",
            "review_completed", actor, reason, {"reviewedQueueItemCount": queue_item_count})

    def _transition(self, run_id, expected, target, actor, reason, metadata):
        if not actor.strip() or not reason.strip():
            raise ValueError("processing_lifecycle_metadata_required")
        with self._connect() as db:
            db.execute("BEGIN IMMEDIATE")
            try:
                row = db.execute("SELECT * FROM ufdis_processing_lifecycle WHERE run_id=?",
                                 (run_id,)).fetchone()
                if row is None:
                    raise KeyError(f"processing_run_not_found:{run_id}")
                if row["state"] != expected:
                    raise ProcessingLifecycleError("processing_lifecycle_state_conflict")
                artifact_ids = metadata.get("artifactIds",
                    json.loads(row["artifact_ids_json"]))
                merged = {**json.loads(row["metadata_json"]),
                          **{k:v for k,v in metadata.items() if k != "artifactIds"}}
                db.execute("""UPDATE ufdis_processing_lifecycle SET state=?,
                    artifact_ids_json=?,metadata_json=?,updated_at=? WHERE run_id=?""",
                    (target, json.dumps(artifact_ids), json.dumps(merged, sort_keys=True),
                     _now(), run_id))
                self._event(db, run_id, expected, target, actor, reason, metadata)
                db.commit()
            except Exception:
                db.rollback()
                raise
        return self._get(run_id)


class RunLifecycleProcessingManager:
    """Adds a mandatory parse/review gate before the base lifecycle can finalize."""

    def __init__(self, lifecycle_manager: Any, processing_runner: Any,
                 artifact_store: Any, processing_store: SQLiteProcessingLifecycleStore) -> None:
        self.lifecycle = lifecycle_manager
        self.processing_runner = processing_runner
        self.artifact_store = artifact_store
        self.processing_store = processing_store

    async def process_acquired_run(self, run_id: str, *, actor: str,
                                   reason: str = "replay_persisted_snapshots") -> dict:
        base = await self.lifecycle.store.get(run_id)
        if base is None or base["state"] != "acquisition_completed":
            raise ProcessingLifecycleError("run_must_be_acquisition_completed")
        await self.processing_store.begin(run_id, actor, reason)
        try:
            # This path reads the durable descriptor catalog; it never calls acquisition.
            artifacts = self.processing_runner.process_persisted_run(run_id=run_id)
            artifact_ids = [item["artifactId"] for item in artifacts]
            return await self.processing_store.parsing_completed(
                run_id, artifact_ids, actor=actor, reason="snapshot_replay_and_parse_completed")
        except Exception as exc:
            current = await self.processing_store.get(run_id)
            if current and current["state"] == "parsing_running":
                self.processing_store._transition(run_id, "parsing_running", "failed",
                    "system", "snapshot_parse_failed",
                    {"failureType": type(exc).__name__, "failureMessage": str(exc)})
            raise

    async def complete_human_review(self, run_id: str, *, reviewer_id: str,
                                    reason: str) -> dict:
        stage = await self.processing_store.get(run_id)
        if stage is None or stage["state"] != "review_pending":
            raise ProcessingLifecycleError("run_not_waiting_for_review")
        artifact_ids = stage["artifact_ids"]
        if artifact_ids:
            db = self.artifact_store.database
            placeholders = ",".join("?" for _ in artifact_ids)
            with db.connect() as conn:
                published = conn.execute(f"""SELECT artifact_id, state
                    FROM ufdis_parse_artifacts
                    WHERE artifact_id IN ({placeholders})""", artifact_ids).fetchall()
                published_ids = {
                    row["artifact_id"] for row in published
                    if row["state"] == "published"
                }
                if published_ids != set(artifact_ids):
                    raise ProcessingLifecycleError("parse_artifacts_not_published")
                rows = conn.execute(f"""SELECT q.queue_item_id,
                    EXISTS(SELECT 1 FROM ufdis_review_events e
                           WHERE e.queue_item_id=q.queue_item_id
                             AND e.disposition IN
                               ('needs_more_evidence','conflict_escalated','not_actionable')
                    ) AS reviewed
                    FROM ufdis_review_queue q
                    WHERE q.artifact_id IN ({placeholders})""", artifact_ids).fetchall()
            if any(not row["reviewed"] for row in rows):
                raise ProcessingLifecycleError("review_queue_items_remain_unreviewed")
            count = len(rows)
        else:
            count = 0
        return await self.processing_store.review_completed(
            run_id, actor=reviewer_id, reason=reason, queue_item_count=count)

    async def finalize_run(self, run_id: str, *, actor: str, reason: str,
                           run_outcome: str | None = None) -> dict:
        base = await self.lifecycle.store.get(run_id)
        if base and base["state"] == "acquisition_completed":
            stage = await self.processing_store.get(run_id)
            if stage is None or stage["state"] != "review_completed":
                raise ProcessingLifecycleError("parse_and_human_review_required_before_finalize")
        return await self.lifecycle.finalize_run(
            run_id, actor=actor, reason=reason, run_outcome=run_outcome)
