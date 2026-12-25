"""Run-level provenance index for UFDIS acquisition and discovery.

This index links existing durable records without changing source approval semantics.
SQLite is a single-host provenance backend; callers must share the same database file.
"""
from __future__ import annotations

import asyncio
import json
import sqlite3
from datetime import datetime, timezone
from typing import Any


def _now() -> str:
    return datetime.now(timezone.utc).isoformat(timespec="seconds").replace("+00:00", "Z")


class SQLiteRunProvenance:
    """Append-only links and provider attempts, with a run-centric read API."""

    def __init__(self, database_path: str, configuration_store: Any | None = None) -> None:
        self.database_path = database_path
        self.configuration_store = configuration_store
        with self._connect() as db:
            db.executescript("""
                CREATE TABLE IF NOT EXISTS ufdis_run_provider_attempts (
                    event_id INTEGER PRIMARY KEY AUTOINCREMENT,
                    run_id TEXT NOT NULL,
                    query_id TEXT,
                    provider_id TEXT NOT NULL,
                    outcome TEXT NOT NULL,
                    error_code TEXT,
                    policy_snapshot_id TEXT,
                    detail_json TEXT NOT NULL,
                    recorded_at TEXT NOT NULL
                );
                CREATE INDEX IF NOT EXISTS idx_ufdis_run_provider_attempts
                    ON ufdis_run_provider_attempts(run_id, event_id);
                CREATE TABLE IF NOT EXISTS ufdis_run_candidate_links (
                    run_id TEXT NOT NULL,
                    candidate_id TEXT NOT NULL,
                    linked_at TEXT NOT NULL,
                    PRIMARY KEY(run_id, candidate_id)
                );
                CREATE TABLE IF NOT EXISTS ufdis_run_snapshot_links (
                    run_id TEXT NOT NULL,
                    snapshot_id TEXT NOT NULL,
                    source_id TEXT NOT NULL,
                    linked_at TEXT NOT NULL,
                    PRIMARY KEY(run_id, snapshot_id, source_id)
                );
                CREATE TRIGGER IF NOT EXISTS ufdis_run_provider_attempts_no_update
                    BEFORE UPDATE ON ufdis_run_provider_attempts
                    BEGIN SELECT RAISE(ABORT, 'run_provider_attempt_immutable'); END;
                CREATE TRIGGER IF NOT EXISTS ufdis_run_provider_attempts_no_delete
                    BEFORE DELETE ON ufdis_run_provider_attempts
                    BEGIN SELECT RAISE(ABORT, 'run_provider_attempt_immutable'); END;
                CREATE TRIGGER IF NOT EXISTS ufdis_run_candidate_links_no_update
                    BEFORE UPDATE ON ufdis_run_candidate_links
                    BEGIN SELECT RAISE(ABORT, 'run_candidate_link_immutable'); END;
                CREATE TRIGGER IF NOT EXISTS ufdis_run_candidate_links_no_delete
                    BEFORE DELETE ON ufdis_run_candidate_links
                    BEGIN SELECT RAISE(ABORT, 'run_candidate_link_immutable'); END;
                CREATE TRIGGER IF NOT EXISTS ufdis_run_snapshot_links_no_update
                    BEFORE UPDATE ON ufdis_run_snapshot_links
                    BEGIN SELECT RAISE(ABORT, 'run_snapshot_link_immutable'); END;
                CREATE TRIGGER IF NOT EXISTS ufdis_run_snapshot_links_no_delete
                    BEFORE DELETE ON ufdis_run_snapshot_links
                    BEGIN SELECT RAISE(ABORT, 'run_snapshot_link_immutable'); END;
            """)

    def _connect(self):
        db = sqlite3.connect(self.database_path, timeout=30)
        db.row_factory = sqlite3.Row
        db.execute("PRAGMA foreign_keys=ON")
        db.execute("PRAGMA busy_timeout=30000")
        return _Connection(db)

    def bind_run(self, run_id: str, snapshot_id: str | None = None) -> dict[str, str]:
        if self.configuration_store is None:
            raise RuntimeError("configuration_store_required_for_run_binding")
        return self.configuration_store.bind_run(run_id, snapshot_id)

    async def record_provider_attempt(self, run_id: str, provider_id: str, outcome: str,
                                      *, query_id: str | None = None,
                                      error_code: str | None = None,
                                      policy_snapshot_id: str | None = None,
                                      detail: dict[str, Any] | None = None) -> None:
        await asyncio.to_thread(self._record_provider_attempt, run_id, provider_id, outcome,
                                query_id, error_code, policy_snapshot_id, detail or {})

    def _record_provider_attempt(self, run_id, provider_id, outcome, query_id,
                                 error_code, policy_snapshot_id, detail):
        if not run_id.strip() or not provider_id.strip() or not outcome.strip():
            raise ValueError("run_provider_attempt_identity_required")
        with self._connect() as db:
            db.execute("""INSERT INTO ufdis_run_provider_attempts
                (run_id,query_id,provider_id,outcome,error_code,policy_snapshot_id,detail_json,recorded_at)
                VALUES (?,?,?,?,?,?,?,?)""",
                (run_id, query_id, provider_id, outcome, error_code, policy_snapshot_id,
                 json.dumps(detail, sort_keys=True), _now()))

    async def link_candidate(self, run_id: str, candidate_id: str) -> None:
        await asyncio.to_thread(self._link_candidate, run_id, candidate_id)

    def _link_candidate(self, run_id, candidate_id):
        if not run_id.strip() or not candidate_id.strip():
            raise ValueError("run_candidate_identity_required")
        with self._connect() as db:
            db.execute("""INSERT OR IGNORE INTO ufdis_run_candidate_links
                (run_id,candidate_id,linked_at) VALUES (?,?,?)""", (run_id, candidate_id, _now()))

    async def link_snapshot(self, run_id: str, snapshot_id: str, source_id: str) -> None:
        await asyncio.to_thread(self._link_snapshot, run_id, snapshot_id, source_id)

    def _link_snapshot(self, run_id, snapshot_id, source_id):
        if not all(value.strip() for value in (run_id, snapshot_id, source_id)):
            raise ValueError("run_snapshot_identity_required")
        with self._connect() as db:
            db.execute("""INSERT OR IGNORE INTO ufdis_run_snapshot_links
                (run_id,snapshot_id,source_id,linked_at) VALUES (?,?,?,?)""",
                (run_id, snapshot_id, source_id, _now()))

    async def get_run_provenance(self, run_id: str, *, run_ledger: Any | None = None,
                                 discovery_intake: Any | None = None) -> dict[str, Any]:
        return await asyncio.to_thread(self._get_index, run_id, run_ledger,
                                       discovery_intake)

    def _get_index(self, run_id, run_ledger, discovery_intake):
        with self._connect() as db:
            attempts = [dict(row) for row in db.execute(
                "SELECT * FROM ufdis_run_provider_attempts WHERE run_id=? ORDER BY event_id",
                (run_id,)).fetchall()]
            candidates = [row["candidate_id"] for row in db.execute(
                "SELECT candidate_id FROM ufdis_run_candidate_links WHERE run_id=? ORDER BY candidate_id",
                (run_id,)).fetchall()]
            snapshots = [dict(row) for row in db.execute(
                "SELECT * FROM ufdis_run_snapshot_links WHERE run_id=? ORDER BY linked_at",
                (run_id,)).fetchall()]
        binding = self.configuration_store.run_binding(run_id) if self.configuration_store else None
        result = {"runId": run_id, "configurationBinding": binding,
                  "providerAttempts": attempts, "candidateIds": candidates,
                  "sourceSnapshots": snapshots}
        if run_ledger is not None:
            result["acquisitionRun"] = run_ledger._get_run(run_id)
        if discovery_intake is not None:
            result["candidates"] = [discovery_intake._get_candidate(cid) for cid in candidates]
        return result


class _Connection:
    """Small context manager with explicit commit/rollback/close semantics."""
    def __init__(self, db):
        self.db = db
    def __enter__(self):
        return self.db
    def __exit__(self, exc_type, exc, tb):
        try:
            self.db.commit() if exc_type is None else self.db.rollback()
        finally:
            self.db.close()
        return False
