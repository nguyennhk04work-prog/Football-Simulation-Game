"""Durable SQLite persistence for UFDIS checkpoints and ingestion runs.

Each operation opens its own connection so async callers can safely delegate
blocking SQLite work to a thread. SQLite is the first local durable backend;
production multi-host deployments will need a shared transactional database.
"""
from __future__ import annotations

import asyncio
import json
import sqlite3
from contextlib import contextmanager
from datetime import datetime, timezone
from pathlib import Path
from typing import Any, Iterator


def utc_now() -> str:
    return datetime.now(timezone.utc).isoformat(timespec="seconds").replace("+00:00", "Z")


class SQLiteDatabase:
    def __init__(self, path: str | Path) -> None:
        self.path = str(Path(path).resolve())
        Path(self.path).parent.mkdir(parents=True, exist_ok=True)
        self._initialize()

    @contextmanager
    def connect(self) -> Iterator[sqlite3.Connection]:
        connection = sqlite3.connect(self.path, timeout=30, isolation_level="DEFERRED")
        connection.row_factory = sqlite3.Row
        connection.execute("PRAGMA foreign_keys = ON")
        connection.execute("PRAGMA busy_timeout = 30000")
        try:
            yield connection
            connection.commit()
        except Exception:
            connection.rollback()
            raise
        finally:
            connection.close()

    def _initialize(self) -> None:
        with self.connect() as db:
            db.execute("PRAGMA journal_mode = WAL")
            db.executescript("""
                CREATE TABLE IF NOT EXISTS ufdis_checkpoints (
                    checkpoint_key TEXT PRIMARY KEY,
                    checkpoint_value TEXT NOT NULL,
                    updated_at TEXT NOT NULL
                );
                CREATE TABLE IF NOT EXISTS ufdis_runs (
                    run_id TEXT PRIMARY KEY,
                    manifest_json TEXT NOT NULL,
                    status TEXT NOT NULL,
                    started_at TEXT NOT NULL,
                    finished_at TEXT,
                    updated_at TEXT NOT NULL
                );
                CREATE TABLE IF NOT EXISTS ufdis_tasks (
                    run_id TEXT NOT NULL,
                    task_id TEXT NOT NULL,
                    source_id TEXT NOT NULL,
                    status TEXT NOT NULL,
                    attempt_count INTEGER NOT NULL DEFAULT 0,
                    result_json TEXT,
                    updated_at TEXT NOT NULL,
                    PRIMARY KEY (run_id, task_id),
                    FOREIGN KEY (run_id) REFERENCES ufdis_runs(run_id)
                );
                CREATE TABLE IF NOT EXISTS ufdis_task_attempts (
                    attempt_id INTEGER PRIMARY KEY AUTOINCREMENT,
                    run_id TEXT NOT NULL,
                    task_id TEXT NOT NULL,
                    attempt_number INTEGER NOT NULL,
                    status TEXT NOT NULL,
                    error_code TEXT,
                    started_at TEXT NOT NULL,
                    finished_at TEXT NOT NULL,
                    detail_json TEXT NOT NULL,
                    FOREIGN KEY (run_id, task_id) REFERENCES ufdis_tasks(run_id, task_id)
                );
                CREATE INDEX IF NOT EXISTS idx_ufdis_tasks_status ON ufdis_tasks(status);
                CREATE INDEX IF NOT EXISTS idx_ufdis_attempts_task ON ufdis_task_attempts(run_id, task_id, attempt_number);
                CREATE TABLE IF NOT EXISTS ufdis_task_leases (
                    run_id TEXT NOT NULL, task_id TEXT NOT NULL, owner_id TEXT NOT NULL,
                    lease_expires_at REAL NOT NULL, heartbeat_at REAL NOT NULL,
                    generation INTEGER NOT NULL, PRIMARY KEY (run_id, task_id),
                    FOREIGN KEY (run_id, task_id) REFERENCES ufdis_tasks(run_id, task_id)
                );
                CREATE INDEX IF NOT EXISTS idx_ufdis_task_leases_expiry ON ufdis_task_leases(lease_expires_at);
                CREATE TABLE IF NOT EXISTS ufdis_snapshot_publications (
                    publication_id TEXT PRIMARY KEY,
                    run_id TEXT NOT NULL,
                    task_id TEXT NOT NULL,
                    source_id TEXT NOT NULL,
                    generation INTEGER NOT NULL,
                    snapshot_id TEXT NOT NULL,
                    storage_path TEXT NOT NULL,
                    state TEXT NOT NULL,
                    created_at TEXT NOT NULL,
                    updated_at TEXT NOT NULL,
                    UNIQUE(run_id, task_id, generation, snapshot_id),
                    FOREIGN KEY(run_id, task_id) REFERENCES ufdis_tasks(run_id, task_id)
                );
                CREATE INDEX IF NOT EXISTS idx_ufdis_snapshot_publications_state
                    ON ufdis_snapshot_publications(state, updated_at);
            """)


class SQLiteCheckpointStore:
    """Implements the acquisition runner CheckpointStore contract durably."""

    def __init__(self, database: SQLiteDatabase) -> None:
        self.database = database

    async def get(self, key: str) -> str | None:
        return await asyncio.to_thread(self._get, key)

    def _get(self, key: str) -> str | None:
        with self.database.connect() as db:
            row = db.execute(
                "SELECT checkpoint_value FROM ufdis_checkpoints WHERE checkpoint_key = ?", (key,)
            ).fetchone()
            return None if row is None else str(row["checkpoint_value"])

    async def set(self, key: str, value: str | None) -> None:
        await asyncio.to_thread(self._set, key, value)

    def _set(self, key: str, value: str | None) -> None:
        with self.database.connect() as db:
            if value is None:
                db.execute("DELETE FROM ufdis_checkpoints WHERE checkpoint_key = ?", (key,))
            else:
                db.execute("""
                    INSERT INTO ufdis_checkpoints(checkpoint_key, checkpoint_value, updated_at)
                    VALUES (?, ?, ?)
                    ON CONFLICT(checkpoint_key) DO UPDATE SET
                        checkpoint_value = excluded.checkpoint_value,
                        updated_at = excluded.updated_at
                """, (key, value, utc_now()))

    async def set_if_lease_owned(self, key: str, value: str | None, *,
                                 run_id: str, task_id: str, owner_id: str,
                                 generation: int) -> bool:
        return await asyncio.to_thread(
            self._set_if_lease_owned, key, value, run_id, task_id, owner_id, generation)

    def _set_if_lease_owned(self, key: str, value: str | None, run_id: str,
                            task_id: str, owner_id: str, generation: int) -> bool:
        import time
        with self.database.connect() as db:
            db.execute("BEGIN IMMEDIATE")
            lease = db.execute("""SELECT 1 FROM ufdis_task_leases
                WHERE run_id=? AND task_id=? AND owner_id=? AND generation=?
                  AND lease_expires_at>?""",
                (run_id, task_id, owner_id, generation, time.time())).fetchone()
            if lease is None:
                return False
            if value is None:
                db.execute("DELETE FROM ufdis_checkpoints WHERE checkpoint_key=?", (key,))
            else:
                db.execute("""INSERT INTO ufdis_checkpoints
                    (checkpoint_key,checkpoint_value,updated_at) VALUES(?,?,?)
                    ON CONFLICT(checkpoint_key) DO UPDATE SET
                    checkpoint_value=excluded.checkpoint_value,
                    updated_at=excluded.updated_at""", (key, value, utc_now()))
            return True


class SQLiteRunLedger:
    """Append-only run/attempt history plus a queryable current task projection."""

    def __init__(self, database: SQLiteDatabase) -> None:
        self.database = database

    async def create_run(self, manifest: dict[str, Any]) -> None:
        await asyncio.to_thread(self._create_run, manifest)

    def _create_run(self, manifest: dict[str, Any]) -> None:
        run_id = str(manifest["runId"])
        status = str(manifest.get("status", "planned"))
        now = utc_now()
        with self.database.connect() as db:
            db.execute("""
                INSERT INTO ufdis_runs(run_id, manifest_json, status, started_at, updated_at)
                VALUES (?, ?, ?, ?, ?)
            """, (run_id, json.dumps(manifest, sort_keys=True), status, now, now))

    async def update_run_manifest(self, run_id: str, updates: dict[str, Any]) -> None:
        """Merge provenance/configuration references into an existing run manifest."""
        await asyncio.to_thread(self._update_run_manifest, run_id, updates)

    def _update_run_manifest(self, run_id: str, updates: dict[str, Any]) -> None:
        with self.database.connect() as db:
            row = db.execute("SELECT manifest_json FROM ufdis_runs WHERE run_id = ?",
                             (run_id,)).fetchone()
            if row is None:
                raise KeyError(f"unknown_run:{run_id}")
            manifest = json.loads(row["manifest_json"])
            manifest.update(updates)
            db.execute("UPDATE ufdis_runs SET manifest_json = ?, updated_at = ? WHERE run_id = ?",
                       (json.dumps(manifest, sort_keys=True), utc_now(), run_id))


    async def claim_task_lease(self, run_id: str, task_id: str, source_id: str,
                               owner_id: str, lease_seconds: float) -> dict[str, Any] | None:
        if not owner_id.strip() or lease_seconds <= 0:
            raise ValueError("task_lease_configuration_invalid")
        return await asyncio.to_thread(self._claim_task_lease, run_id, task_id, source_id, owner_id, lease_seconds)

    def _claim_task_lease(self, run_id: str, task_id: str, source_id: str,
                          owner_id: str, lease_seconds: float) -> dict[str, Any] | None:
        import time
        now = time.time()
        with self.database.connect() as db:
            db.execute("BEGIN IMMEDIATE")
            task = db.execute("SELECT source_id FROM ufdis_tasks WHERE run_id=? AND task_id=?",
                              (run_id, task_id)).fetchone()
            if task is None:
                db.execute("INSERT INTO ufdis_tasks(run_id,task_id,source_id,status,updated_at) VALUES(?,?,?,'claimed',?)",
                           (run_id, task_id, source_id, utc_now()))
            elif task["source_id"] != source_id:
                raise ValueError("task_source_binding_conflict")
            row = db.execute("SELECT owner_id,lease_expires_at,generation FROM ufdis_task_leases WHERE run_id=? AND task_id=?",
                             (run_id, task_id)).fetchone()
            if row is not None and float(row["lease_expires_at"]) > now and row["owner_id"] != owner_id:
                return None
            generation = 1 if row is None else int(row["generation"]) + (
                1 if row["owner_id"] != owner_id or float(row["lease_expires_at"]) <= now else 0)
            expires = now + lease_seconds
            db.execute("""INSERT INTO ufdis_task_leases
                (run_id,task_id,owner_id,lease_expires_at,heartbeat_at,generation)
                VALUES(?,?,?,?,?,?) ON CONFLICT(run_id,task_id) DO UPDATE SET
                owner_id=excluded.owner_id, lease_expires_at=excluded.lease_expires_at,
                heartbeat_at=excluded.heartbeat_at, generation=excluded.generation""",
                (run_id, task_id, owner_id, expires, now, generation))
            db.execute("UPDATE ufdis_tasks SET status='claimed',updated_at=? WHERE run_id=? AND task_id=?",
                       (utc_now(), run_id, task_id))
            return {"ownerId": owner_id, "leaseExpiresAt": expires, "generation": generation}

    async def heartbeat_task_lease(self, run_id: str, task_id: str, owner_id: str,
                                   generation: int, lease_seconds: float) -> bool:
        if lease_seconds <= 0:
            raise ValueError("task_lease_duration_invalid")
        return await asyncio.to_thread(self._heartbeat_task_lease, run_id, task_id, owner_id, generation, lease_seconds)

    def _heartbeat_task_lease(self, run_id: str, task_id: str, owner_id: str,
                              generation: int, lease_seconds: float) -> bool:
        import time
        now = time.time()
        with self.database.connect() as db:
            cursor = db.execute("""UPDATE ufdis_task_leases SET lease_expires_at=?,heartbeat_at=?
                WHERE run_id=? AND task_id=? AND owner_id=? AND generation=? AND lease_expires_at>?""",
                (now + lease_seconds, now, run_id, task_id, owner_id, generation, now))
            return cursor.rowcount == 1

    async def owns_task_lease(self, run_id: str, task_id: str, owner_id: str,
                              generation: int) -> bool:
        return await asyncio.to_thread(self._owns_task_lease, run_id, task_id, owner_id, generation)

    def _owns_task_lease(self, run_id: str, task_id: str, owner_id: str, generation: int) -> bool:
        import time
        with self.database.connect() as db:
            row = db.execute("""SELECT 1 FROM ufdis_task_leases
                WHERE run_id=? AND task_id=? AND owner_id=? AND generation=? AND lease_expires_at>?""",
                (run_id, task_id, owner_id, generation, time.time())).fetchone()
            return row is not None

    async def release_task_lease(self, run_id: str, task_id: str, owner_id: str,
                                 generation: int) -> bool:
        return await asyncio.to_thread(self._release_task_lease, run_id, task_id, owner_id, generation)

    def _release_task_lease(self, run_id: str, task_id: str, owner_id: str, generation: int) -> bool:
        import time
        with self.database.connect() as db:
            cursor = db.execute("""UPDATE ufdis_task_leases
                SET owner_id='', lease_expires_at=0, heartbeat_at=?
                WHERE run_id=? AND task_id=? AND owner_id=? AND generation=?""",
                (time.time(), run_id, task_id, owner_id, generation))
            return cursor.rowcount == 1

    async def start_task(self, run_id: str, task_id: str, source_id: str) -> None:
        await asyncio.to_thread(self._start_task, run_id, task_id, source_id)

    def _start_task(self, run_id: str, task_id: str, source_id: str) -> None:
        with self.database.connect() as db:
            db.execute("""
                INSERT INTO ufdis_tasks(run_id, task_id, source_id, status, updated_at)
                VALUES (?, ?, ?, 'running', ?)
                ON CONFLICT(run_id, task_id) DO UPDATE SET
                    status = 'running', updated_at = excluded.updated_at
            """, (run_id, task_id, source_id, utc_now()))

    async def record_attempt(
        self, run_id: str, task_id: str, attempt_number: int, status: str,
        *, error_code: str | None = None, detail: dict[str, Any] | None = None,
    ) -> None:
        await asyncio.to_thread(
            self._record_attempt, run_id, task_id, attempt_number, status, error_code, detail or {}
        )

    def _record_attempt(self, run_id: str, task_id: str, attempt_number: int, status: str,
                        error_code: str | None, detail: dict[str, Any]) -> None:
        now = utc_now()
        with self.database.connect() as db:
            db.execute("""
                INSERT INTO ufdis_task_attempts(
                    run_id, task_id, attempt_number, status, error_code,
                    started_at, finished_at, detail_json
                ) VALUES (?, ?, ?, ?, ?, ?, ?, ?)
            """, (run_id, task_id, attempt_number, status, error_code, now, now,
                  json.dumps(detail, sort_keys=True)))
            db.execute("""
                UPDATE ufdis_tasks SET status = ?, attempt_count = MAX(attempt_count, ?), updated_at = ?
                WHERE run_id = ? AND task_id = ?
            """, (status, attempt_number, now, run_id, task_id))

    async def get_task_status(self, run_id: str, task_id: str) -> str | None:
        return await asyncio.to_thread(self._get_task_status, run_id, task_id)

    def _get_task_status(self, run_id: str, task_id: str) -> str | None:
        with self.database.connect() as db:
            row = db.execute("SELECT status FROM ufdis_tasks WHERE run_id = ? AND task_id = ?",
                             (run_id, task_id)).fetchone()
            return None if row is None else str(row["status"])

    async def finish_task(self, run_id: str, task_id: str, status: str,
                         *, result: dict[str, Any] | None = None) -> None:
        await asyncio.to_thread(self._finish_task, run_id, task_id, status, result or {})

    async def begin_snapshot_publication(
        self, run_id: str, task_id: str, source_id: str, owner_id: str,
        generation: int, snapshot_id: str, storage_path: str,
    ) -> bool:
        return await asyncio.to_thread(
            self._begin_snapshot_publication, run_id, task_id, source_id,
            owner_id, generation, snapshot_id, storage_path)

    def _begin_snapshot_publication(
        self, run_id: str, task_id: str, source_id: str, owner_id: str,
        generation: int, snapshot_id: str, storage_path: str,
    ) -> bool:
        import time
        with self.database.connect() as db:
            db.execute("BEGIN IMMEDIATE")
            lease = db.execute("""SELECT 1 FROM ufdis_task_leases
                WHERE run_id=? AND task_id=? AND owner_id=? AND generation=?
                  AND lease_expires_at>?""",
                (run_id, task_id, owner_id, generation, time.time())).fetchone()
            if lease is None:
                return False
            now = utc_now()
            publication_id = f"{run_id}:{task_id}:{generation}:{snapshot_id}"
            db.execute("""INSERT INTO ufdis_snapshot_publications
                (publication_id,run_id,task_id,source_id,generation,snapshot_id,
                 storage_path,state,created_at,updated_at)
                VALUES(?,?,?,?,?,?,?,'pending',?,?)
                ON CONFLICT(run_id,task_id,generation,snapshot_id) DO NOTHING""",
                (publication_id,run_id,task_id,source_id,generation,snapshot_id,
                 storage_path,now,now))
            return True

    async def mark_snapshot_published(
        self, run_id: str, task_id: str, owner_id: str, generation: int,
        snapshot_id: str,
    ) -> bool:
        return await asyncio.to_thread(
            self._mark_snapshot_published, run_id, task_id, owner_id,
            generation, snapshot_id)

    def _mark_snapshot_published(
        self, run_id: str, task_id: str, owner_id: str, generation: int,
        snapshot_id: str,
    ) -> bool:
        import time
        with self.database.connect() as db:
            db.execute("BEGIN IMMEDIATE")
            lease = db.execute("""SELECT 1 FROM ufdis_task_leases
                WHERE run_id=? AND task_id=? AND owner_id=? AND generation=?
                  AND lease_expires_at>?""",
                (run_id, task_id, owner_id, generation, time.time())).fetchone()
            if lease is None:
                return False
            cursor = db.execute("""UPDATE ufdis_snapshot_publications
                SET state='published', updated_at=?
                WHERE run_id=? AND task_id=? AND generation=? AND snapshot_id=?
                  AND state IN ('pending','published')""",
                (utc_now(),run_id,task_id,generation,snapshot_id))
            return cursor.rowcount == 1

    async def commit_snapshot_checkpoint(
        self, run_id: str, task_id: str, owner_id: str, generation: int,
        snapshot_id: str, checkpoint_key: str, checkpoint_value: str | None,
    ) -> bool:
        return await asyncio.to_thread(
            self._commit_snapshot_checkpoint, run_id, task_id, owner_id,
            generation, snapshot_id, checkpoint_key, checkpoint_value)

    def _commit_snapshot_checkpoint(
        self, run_id: str, task_id: str, owner_id: str, generation: int,
        snapshot_id: str, checkpoint_key: str, checkpoint_value: str | None,
    ) -> bool:
        import time
        with self.database.connect() as db:
            db.execute("BEGIN IMMEDIATE")
            lease = db.execute("""SELECT 1 FROM ufdis_task_leases
                WHERE run_id=? AND task_id=? AND owner_id=? AND generation=?
                  AND lease_expires_at>?""",
                (run_id, task_id, owner_id, generation, time.time())).fetchone()
            if lease is None:
                return False
            publication = db.execute("""SELECT 1 FROM ufdis_snapshot_publications
                WHERE run_id=? AND task_id=? AND generation=? AND snapshot_id=?
                  AND state IN ('pending','published')""",
                (run_id, task_id, generation, snapshot_id)).fetchone()
            if publication is None:
                return False
            now = utc_now()
            if checkpoint_value is None:
                db.execute("DELETE FROM ufdis_checkpoints WHERE checkpoint_key=?", (checkpoint_key,))
            else:
                db.execute("""INSERT INTO ufdis_checkpoints
                    (checkpoint_key,checkpoint_value,updated_at) VALUES(?,?,?)
                    ON CONFLICT(checkpoint_key) DO UPDATE SET
                    checkpoint_value=excluded.checkpoint_value,
                    updated_at=excluded.updated_at""", (checkpoint_key,checkpoint_value,now))
            db.execute("""UPDATE ufdis_snapshot_publications SET state='published', updated_at=?
                WHERE run_id=? AND task_id=? AND generation=? AND snapshot_id=?
                  AND state IN ('pending','published')""",
                (now,run_id,task_id,generation,snapshot_id))
            return True

    async def resolve_snapshot_publication(
        self, publication_id: str, resolution: str,
    ) -> bool:
        if resolution not in {"recovered", "retry_required", "corrupt"}:
            raise ValueError("snapshot_publication_resolution_invalid")
        return await asyncio.to_thread(
            self._resolve_snapshot_publication, publication_id, resolution)

    def _resolve_snapshot_publication(self, publication_id: str, resolution: str) -> bool:
        import time
        with self.database.connect() as db:
            db.execute("BEGIN IMMEDIATE")
            row = db.execute("""SELECT run_id, task_id, state FROM ufdis_snapshot_publications
                WHERE publication_id=?""", (publication_id,)).fetchone()
            if row is None or row["state"] != "pending":
                return False
            active = db.execute("""SELECT 1 FROM ufdis_task_leases
                WHERE run_id=? AND task_id=? AND lease_expires_at>?""",
                (row["run_id"], row["task_id"], time.time())).fetchone()
            if active is not None:
                return False
            cursor = db.execute("""UPDATE ufdis_snapshot_publications
                SET state=?, updated_at=? WHERE publication_id=? AND state='pending'""",
                (resolution, utc_now(), publication_id))
            return cursor.rowcount == 1

    async def list_pending_snapshot_publications(self, run_id: str | None = None) -> list[dict[str, Any]]:
        return await asyncio.to_thread(self._list_pending_snapshot_publications, run_id)

    def _list_pending_snapshot_publications(self, run_id: str | None) -> list[dict[str, Any]]:
        with self.database.connect() as db:
            if run_id is None:
                rows = db.execute("""SELECT * FROM ufdis_snapshot_publications
                    WHERE state='pending' ORDER BY created_at""").fetchall()
            else:
                rows = db.execute("""SELECT * FROM ufdis_snapshot_publications
                    WHERE state='pending' AND run_id=? ORDER BY created_at""",
                    (run_id,)).fetchall()
            return [dict(row) for row in rows]

    async def finish_task_and_release_lease(
        self, run_id: str, task_id: str, status: str, *,
        owner_id: str, generation: int, result: dict[str, Any] | None = None,
    ) -> bool:
        return await asyncio.to_thread(
            self._finish_task_and_release_lease, run_id, task_id, status,
            owner_id, generation, result or {})

    def _finish_task_and_release_lease(
        self, run_id: str, task_id: str, status: str,
        owner_id: str, generation: int, result: dict[str, Any],
    ) -> bool:
        import time
        with self.database.connect() as db:
            db.execute("BEGIN IMMEDIATE")
            now = time.time()
            lease = db.execute("""SELECT 1 FROM ufdis_task_leases
                WHERE run_id=? AND task_id=? AND owner_id=? AND generation=?
                  AND lease_expires_at>?""",
                (run_id, task_id, owner_id, generation, now)).fetchone()
            if lease is None:
                return False
            cursor = db.execute("""UPDATE ufdis_tasks SET status=?, result_json=?, updated_at=?
                WHERE run_id=? AND task_id=?""",
                (status, json.dumps(result, sort_keys=True), utc_now(), run_id, task_id))
            if cursor.rowcount != 1:
                raise KeyError(f"unknown_task:{run_id}:{task_id}")
            db.execute("""UPDATE ufdis_task_leases
                SET owner_id='', lease_expires_at=0, heartbeat_at=?
                WHERE run_id=? AND task_id=? AND owner_id=? AND generation=?""",
                (now, run_id, task_id, owner_id, generation))
            return True

    def _finish_task(self, run_id: str, task_id: str, status: str, result: dict[str, Any]) -> None:
        with self.database.connect() as db:
            cursor = db.execute(
                "UPDATE ufdis_tasks SET status = ?, result_json = ?, updated_at = ? WHERE run_id = ? AND task_id = ?",
                (status, json.dumps(result, sort_keys=True), utc_now(), run_id, task_id),
            )
            if cursor.rowcount != 1:
                raise KeyError(f"unknown_task:{run_id}:{task_id}")

    async def set_run_status(self, run_id: str, status: str, *,
                             manifest_updates: dict[str, Any] | None = None) -> None:
        """Update a nonterminal run status without setting finished_at."""
        await asyncio.to_thread(self._set_run_status, run_id, status, manifest_updates or {})

    def _set_run_status(self, run_id: str, status: str, updates: dict[str, Any]) -> None:
        with self.database.connect() as db:
            row = db.execute("SELECT manifest_json, finished_at FROM ufdis_runs WHERE run_id = ?",
                             (run_id,)).fetchone()
            if row is None:
                raise KeyError(f"unknown_run:{run_id}")
            if row["finished_at"] is not None:
                raise ValueError("run_already_finalized")
            manifest = json.loads(row["manifest_json"])
            manifest.update(updates)
            manifest["status"] = status
            db.execute("UPDATE ufdis_runs SET manifest_json = ?, status = ?, updated_at = ? WHERE run_id = ?",
                       (json.dumps(manifest, sort_keys=True), status, utc_now(), run_id))

    async def finish_run(self, run_id: str, status: str, *, manifest_updates: dict[str, Any] | None = None) -> None:
        await asyncio.to_thread(self._finish_run, run_id, status, manifest_updates or {})

    def _finish_run(self, run_id: str, status: str, updates: dict[str, Any]) -> None:
        with self.database.connect() as db:
            db.execute("BEGIN IMMEDIATE")
            row = db.execute(
                "SELECT manifest_json, status, finished_at FROM ufdis_runs WHERE run_id = ?",
                (run_id,),
            ).fetchone()
            if row is None:
                raise KeyError(f"unknown_run:{run_id}")

            manifest = json.loads(row["manifest_json"])
            finished_at = row["finished_at"]
            if finished_at is not None:
                # A completed ledger row is immutable. Only absent projection
                # fields may be repaired; conflicting values are corruption.
                expected = {"status": status, "finishedAt": finished_at, **updates}
                for key, value in expected.items():
                    if key in manifest and manifest[key] != value:
                        raise ValueError("run_finalization_projection_conflict")
                if row["status"] != status:
                    raise ValueError("run_finalization_projection_conflict")
                changed = False
                for key, value in expected.items():
                    if key not in manifest:
                        manifest[key] = value
                        changed = True
                if changed:
                    db.execute(
                        "UPDATE ufdis_runs SET manifest_json = ?, updated_at = ? WHERE run_id = ?",
                        (json.dumps(manifest, sort_keys=True), utc_now(), run_id),
                    )
                return

            now = utc_now()
            manifest.update(updates)
            manifest["status"] = status
            manifest["finishedAt"] = now
            db.execute("""
                UPDATE ufdis_runs SET manifest_json = ?, status = ?, finished_at = ?, updated_at = ?
                WHERE run_id = ? AND finished_at IS NULL
            """, (json.dumps(manifest, sort_keys=True), status, now, now, run_id))

    async def get_run(self, run_id: str) -> dict[str, Any] | None:
        return await asyncio.to_thread(self._get_run, run_id)

    def _get_run(self, run_id: str) -> dict[str, Any] | None:
        with self.database.connect() as db:
            row = db.execute("SELECT * FROM ufdis_runs WHERE run_id = ?", (run_id,)).fetchone()
            if row is None:
                return None
            result = dict(row)
            result["manifest"] = json.loads(result.pop("manifest_json"))
            return result

    async def list_attempts(self, run_id: str, task_id: str) -> list[dict[str, Any]]:
        return await asyncio.to_thread(self._list_attempts, run_id, task_id)

    def _list_attempts(self, run_id: str, task_id: str) -> list[dict[str, Any]]:
        with self.database.connect() as db:
            rows = db.execute("""
                SELECT * FROM ufdis_task_attempts
                WHERE run_id = ? AND task_id = ? ORDER BY attempt_number, attempt_id
            """, (run_id, task_id)).fetchall()
            return [dict(row) for row in rows]
