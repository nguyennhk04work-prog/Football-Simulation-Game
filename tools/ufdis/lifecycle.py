"""Durable lifecycle coordination for a discovery-to-acquisition UFDIS run.

The lifecycle store is a local SQLite coordination primitive. It records state
transitions independently from task attempts and provenance links.
"""
from __future__ import annotations

import asyncio
import json
import sqlite3
from contextlib import contextmanager
from datetime import datetime, timezone
from pathlib import Path
from typing import Any


def _now() -> str:
    return datetime.now(timezone.utc).isoformat(timespec="seconds").replace("+00:00", "Z")


_TRANSITIONS = {
    "planned": {"configuration_bound", "failed"},
    "configuration_bound": {"discovery_running", "failed"},
    "discovery_running": {"discovery_completed", "discovery_failed", "interrupted"},
    "discovery_completed": {"acquisition_running", "finalized", "failed"},
    "acquisition_running": {"acquisition_completed", "acquisition_failed", "interrupted"},
    "acquisition_completed": {"finalized"},
    "discovery_failed": {"discovery_running", "finalized"},
    "acquisition_failed": {"acquisition_running", "finalized"},
    "interrupted": {"discovery_running", "acquisition_running", "finalized"},
    "failed": {"finalized"},
    "finalized": set(),
}


class SQLiteRunLifecycleStore:
    """CAS-protected current state plus immutable lifecycle event history."""

    def __init__(self, database_path: str | Path) -> None:
        self.database_path = str(Path(database_path).resolve())
        Path(self.database_path).parent.mkdir(parents=True, exist_ok=True)
        with self._connect() as db:
            db.executescript("""
                CREATE TABLE IF NOT EXISTS ufdis_run_lifecycle (
                    run_id TEXT PRIMARY KEY,
                    state TEXT NOT NULL,
                    resume_state TEXT,
                    configuration_snapshot_id TEXT,
                    metadata_json TEXT NOT NULL,
                    created_at TEXT NOT NULL,
                    updated_at TEXT NOT NULL
                );
                CREATE TABLE IF NOT EXISTS ufdis_run_lifecycle_events (
                    event_id INTEGER PRIMARY KEY AUTOINCREMENT,
                    run_id TEXT NOT NULL,
                    from_state TEXT,
                    to_state TEXT NOT NULL,
                    actor TEXT NOT NULL,
                    reason TEXT NOT NULL,
                    metadata_json TEXT NOT NULL,
                    occurred_at TEXT NOT NULL,
                    FOREIGN KEY(run_id) REFERENCES ufdis_run_lifecycle(run_id)
                );
                CREATE INDEX IF NOT EXISTS idx_ufdis_run_lifecycle_state
                    ON ufdis_run_lifecycle(state, updated_at);
                CREATE TRIGGER IF NOT EXISTS ufdis_run_lifecycle_events_no_update
                    BEFORE UPDATE ON ufdis_run_lifecycle_events
                    BEGIN SELECT RAISE(ABORT, 'run_lifecycle_event_immutable'); END;
                CREATE TRIGGER IF NOT EXISTS ufdis_run_lifecycle_events_no_delete
                    BEFORE DELETE ON ufdis_run_lifecycle_events
                    BEGIN SELECT RAISE(ABORT, 'run_lifecycle_event_immutable'); END;
            """)

    @contextmanager
    def _connect(self):
        db = sqlite3.connect(self.database_path, timeout=30, isolation_level=None)
        db.row_factory = sqlite3.Row
        db.execute("PRAGMA foreign_keys=ON")
        db.execute("PRAGMA busy_timeout=30000")
        try:
            yield db
        finally:
            db.close()

    async def create(self, run_id: str, metadata: dict[str, Any] | None = None) -> dict:
        return await asyncio.to_thread(self._create, run_id, metadata or {})

    def _create(self, run_id, metadata):
        if not run_id.strip():
            raise ValueError("run_id_required")
        now = _now()
        with self._connect() as db:
            db.execute("BEGIN IMMEDIATE")
            try:
                db.execute("""INSERT INTO ufdis_run_lifecycle
                    (run_id,state,metadata_json,created_at,updated_at)
                    VALUES (?,'planned',?,?,?)""",
                    (run_id, json.dumps(metadata, sort_keys=True), now, now))
                self._event(db, run_id, None, "planned", "system", "run_created", metadata)
                db.commit()
            except Exception:
                db.rollback()
                raise
        return self._get(run_id)

    def _event(self, db, run_id, from_state, to_state, actor, reason, metadata):
        db.execute("""INSERT INTO ufdis_run_lifecycle_events
            (run_id,from_state,to_state,actor,reason,metadata_json,occurred_at)
            VALUES (?,?,?,?,?,?,?)""",
            (run_id, from_state, to_state, actor, reason,
             json.dumps(metadata, sort_keys=True), _now()))

    async def transition(self, run_id: str, to_state: str, *, expected_state: str,
                         actor: str, reason: str, metadata: dict[str, Any] | None = None,
                         configuration_snapshot_id: str | None = None) -> dict:
        return await asyncio.to_thread(
            self._transition, run_id, to_state, expected_state, actor, reason,
            metadata or {}, configuration_snapshot_id)

    def _transition(self, run_id, to_state, expected_state, actor, reason, metadata, snapshot_id):
        if to_state not in _TRANSITIONS or not actor.strip() or not reason.strip():
            raise ValueError("lifecycle_transition_metadata_invalid")
        with self._connect() as db:
            db.execute("BEGIN IMMEDIATE")
            try:
                row = db.execute("SELECT * FROM ufdis_run_lifecycle WHERE run_id=?",
                                 (run_id,)).fetchone()
                if row is None:
                    raise KeyError(f"unknown_run:{run_id}")
                current = row["state"]
                if current != expected_state:
                    raise ValueError("run_lifecycle_state_conflict")
                if to_state not in _TRANSITIONS[current]:
                    raise ValueError(f"run_lifecycle_transition_not_allowed:{current}:{to_state}")
                if current == "interrupted" and row["resume_state"] and to_state != row["resume_state"]:
                    raise ValueError("run_lifecycle_resume_stage_mismatch")
                if row["configuration_snapshot_id"] and snapshot_id and row["configuration_snapshot_id"] != snapshot_id:
                    raise ValueError("run_configuration_snapshot_immutable")
                resume_state = row["resume_state"]
                if to_state == "interrupted":
                    resume_state = current
                elif current == "interrupted" and to_state in {"discovery_running", "acquisition_running"}:
                    resume_state = None
                db.execute("""UPDATE ufdis_run_lifecycle SET state=?, resume_state=?,
                    configuration_snapshot_id=COALESCE(configuration_snapshot_id,?),
                    metadata_json=?,updated_at=? WHERE run_id=?""",
                    (to_state, resume_state, snapshot_id,
                     json.dumps({**json.loads(row["metadata_json"]), **metadata}, sort_keys=True),
                     _now(), run_id))
                self._event(db, run_id, current, to_state, actor, reason, metadata)
                db.commit()
            except Exception:
                db.rollback()
                raise
        return self._get(run_id)

    def _get(self, run_id):
        with self._connect() as db:
            row = db.execute("SELECT * FROM ufdis_run_lifecycle WHERE run_id=?",
                             (run_id,)).fetchone()
            if row is None:
                return None
            result = dict(row)
            result["metadata"] = json.loads(result.pop("metadata_json"))
            result["events"] = [dict(item) for item in db.execute(
                "SELECT * FROM ufdis_run_lifecycle_events WHERE run_id=? ORDER BY event_id",
                (run_id,)).fetchall()]
            return result

    async def get(self, run_id: str) -> dict | None:
        return await asyncio.to_thread(self._get, run_id)

    async def list_nonterminal(self) -> list[dict]:
        return await asyncio.to_thread(self._list_nonterminal)

    def _list_nonterminal(self):
        with self._connect() as db:
            rows = db.execute("""SELECT run_id FROM ufdis_run_lifecycle
                WHERE state != 'finalized' ORDER BY created_at""").fetchall()
        return [self._get(row["run_id"]) for row in rows]


class RunLifecycleManager:
    """Coordinates lifecycle state with the existing run ledger and provenance store."""

    def __init__(self, store: SQLiteRunLifecycleStore, run_ledger: Any,
                 provenance_store: Any) -> None:
        self.store = store
        self.run_ledger = run_ledger
        self.provenance_store = provenance_store

    async def create_run(self, run_id: str, manifest: dict[str, Any], *,
                         actor: str, reason: str) -> dict:
        if manifest.get("runId") != run_id:
            raise ValueError("manifest_run_id_mismatch")
        await self.run_ledger.create_run({**manifest, "status": "planned"})
        state = await self.store.create(run_id, {"manifest": manifest})
        try:
            binding = await asyncio.to_thread(self.provenance_store.bind_run, run_id)
            snapshot_id = binding["snapshotId"]
            await self.run_ledger.set_run_status(run_id, "configuration_bound", manifest_updates={
                "configurationSnapshotId": snapshot_id, "provenanceEnabled": True,
                "lifecycleState": "configuration_bound",
            })
            return await self.store.transition(
                run_id, "configuration_bound", expected_state="planned",
                actor=actor, reason=reason,
                metadata={"configurationSnapshotId": snapshot_id},
                configuration_snapshot_id=snapshot_id)
        except Exception:
            await self.store.transition(
                run_id, "failed", expected_state="planned", actor="system",
                reason="configuration_binding_failed")
            await self.run_ledger.finish_run(run_id, "failed",
                manifest_updates={"failureStage": "configuration_binding"})
            raise

    async def transition(self, run_id: str, to_state: str, *, expected_state: str,
                         actor: str, reason: str, metadata: dict[str, Any] | None = None) -> dict:
        state = await self.store.transition(
            run_id, to_state, expected_state=expected_state, actor=actor,
            reason=reason, metadata=metadata)
        updates = {"lifecycleState": to_state, **(metadata or {})}
        if to_state == "finalized":
            outcome = (metadata or {}).get("runOutcome", "completed")
            await self.run_ledger.finish_run(run_id, outcome, manifest_updates=updates)
        else:
            await self.run_ledger.set_run_status(run_id, to_state, manifest_updates=updates)
        return state

    async def _begin_stage(self, run_id: str, stage: str, *, actor: str, reason: str) -> None:
        current = await self.store.get(run_id)
        if current is None:
            raise KeyError(f"unknown_run:{run_id}")
        state = current["state"]
        target = f"{stage}_running"
        await self.transition(run_id, target, expected_state=state,
                              actor=actor, reason=reason,
                              metadata={"stage": stage})

    async def execute_discovery(self, run_id: str, discovery_engine: Any,
                                queries: Any, *, actor: str = "orchestrator") -> dict:
        await self._begin_stage(run_id, "discovery", actor=actor, reason="discovery_stage_started")
        try:
            result = await discovery_engine.discover(queries, run_id=run_id)
        except Exception as exc:
            await self.transition(run_id, "discovery_failed",
                                  expected_state="discovery_running", actor=actor,
                                  reason="discovery_stage_failed",
                                  metadata={"failureType": type(exc).__name__,
                                            "failureMessage": str(exc)})
            raise
        await self.transition(run_id, "discovery_completed",
                              expected_state="discovery_running", actor=actor,
                              reason="discovery_stage_completed",
                              metadata={"discoverySummary": result})
        return result

    async def execute_acquisition(self, run_id: str, acquisition_runner: Any,
                                  jobs: Any, *, actor: str = "orchestrator") -> list:
        await self._begin_stage(run_id, "acquisition", actor=actor,
                                reason="acquisition_stage_started")
        try:
            results = await acquisition_runner.run_many(jobs)
        except Exception as exc:
            await self.transition(run_id, "acquisition_failed",
                                  expected_state="acquisition_running", actor=actor,
                                  reason="acquisition_stage_failed",
                                  metadata={"failureType": type(exc).__name__,
                                            "failureMessage": str(exc)})
            raise
        failures = []
        partial = False
        for index, result in enumerate(results):
            if isinstance(result, Exception):
                failures.append({"index": index, "errorType": type(result).__name__,
                                 "error": str(result)})
                continue
            status = getattr(result.status, "value", str(result.status))
            if status == "partial":
                partial = True
            elif status != "succeeded":
                failures.append({"index": index, "status": status,
                                 "errorCode": getattr(result, "error_code", None)})
        if failures:
            await self.transition(run_id, "acquisition_failed",
                                  expected_state="acquisition_running", actor=actor,
                                  reason="acquisition_tasks_failed",
                                  metadata={"taskFailures": failures,
                                            "resultCount": len(results)})
        else:
            await self.transition(run_id, "acquisition_completed",
                                  expected_state="acquisition_running", actor=actor,
                                  reason="acquisition_stage_completed",
                                  metadata={"partialResults": partial,
                                            "resultCount": len(results)})
        return results

    async def finalize_run(self, run_id: str, *, actor: str, reason: str,
                           run_outcome: str | None = None) -> dict:
        current = await self.store.get(run_id)
        if current is None:
            raise KeyError(f"unknown_run:{run_id}")
        if run_outcome is not None:
            outcome = run_outcome
        elif current["state"] in {"discovery_failed", "acquisition_failed", "failed", "interrupted"}:
            outcome = "failed"
        else:
            outcome = "partial" if current["metadata"].get("partialResults") else "completed"
        return await self.transition(
            run_id, "finalized", expected_state=current["state"],
            actor=actor, reason=reason, metadata={"runOutcome": outcome})

    async def recover_interrupted_runs(self, *, actor: str, reason: str) -> list[dict]:
        recovered = []
        for item in await self.store.list_nonterminal():
            if item["state"] not in {"discovery_running", "acquisition_running"}:
                continue
            interrupted = await self.store.transition(
                item["run_id"], "interrupted", expected_state=item["state"],
                actor=actor, reason=reason,
                metadata={"recoveryRequired": True, "resumeFrom": item["state"]})
            await self.run_ledger.set_run_status(
                item["run_id"], "interrupted",
                manifest_updates={"lifecycleState": "interrupted",
                                  "recoveryRequired": True,
                                  "resumeFrom": item["state"]})
            recovered.append(interrupted)
        return recovered
