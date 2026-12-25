"""Immutable provider configuration snapshots and append-only audit history."""
from __future__ import annotations

import hashlib
import json
import sqlite3
from dataclasses import asdict, is_dataclass
from pathlib import Path
from typing import Any, Mapping

from .provider_registry import ProviderRegistry
from .sqlite_store import utc_now


def _canonical_json(value: Any) -> str:
    return json.dumps(value, ensure_ascii=False, sort_keys=True, separators=(",", ":"))


def _profile_payload(profile: Any) -> dict[str, Any]:
    if not is_dataclass(profile):
        raise TypeError("provider_policy_profile_must_be_dataclass")
    return asdict(profile)


class SQLiteProviderConfigurationStore:
    """Content-addressed immutable snapshots, append-only audit events and run bindings."""
    def __init__(self, database_path: str | Path):
        self.database_path = str(database_path)
        Path(self.database_path).parent.mkdir(parents=True, exist_ok=True)
        with self._session() as db:
            db.executescript("""
                CREATE TABLE IF NOT EXISTS ufdis_provider_config_snapshots (
                    snapshot_id TEXT PRIMARY KEY,
                    payload_json TEXT NOT NULL,
                    payload_sha256 TEXT NOT NULL UNIQUE,
                    created_at TEXT NOT NULL
                );
                CREATE TRIGGER IF NOT EXISTS ufdis_config_snapshots_no_update
                    BEFORE UPDATE ON ufdis_provider_config_snapshots
                    BEGIN SELECT RAISE(ABORT, 'provider_config_snapshot_immutable'); END;
                CREATE TRIGGER IF NOT EXISTS ufdis_config_snapshots_no_delete
                    BEFORE DELETE ON ufdis_provider_config_snapshots
                    BEGIN SELECT RAISE(ABORT, 'provider_config_snapshot_immutable'); END;
                CREATE TABLE IF NOT EXISTS ufdis_provider_config_state (
                    singleton_id INTEGER PRIMARY KEY CHECK(singleton_id = 1),
                    current_snapshot_id TEXT,
                    revision INTEGER NOT NULL,
                    updated_at TEXT NOT NULL,
                    FOREIGN KEY(current_snapshot_id)
                        REFERENCES ufdis_provider_config_snapshots(snapshot_id)
                );
                INSERT OR IGNORE INTO ufdis_provider_config_state
                    (singleton_id, current_snapshot_id, revision, updated_at)
                    VALUES (1, NULL, 0, '');
                CREATE TABLE IF NOT EXISTS ufdis_provider_config_events (
                    event_id INTEGER PRIMARY KEY AUTOINCREMENT,
                    action TEXT NOT NULL,
                    actor TEXT NOT NULL,
                    reason TEXT NOT NULL,
                    from_snapshot_id TEXT,
                    to_snapshot_id TEXT NOT NULL,
                    revision INTEGER NOT NULL,
                    recorded_at TEXT NOT NULL
                );
                CREATE TABLE IF NOT EXISTS ufdis_provider_run_configs (
                    run_id TEXT PRIMARY KEY,
                    snapshot_id TEXT NOT NULL,
                    bound_at TEXT NOT NULL,
                    FOREIGN KEY(snapshot_id)
                        REFERENCES ufdis_provider_config_snapshots(snapshot_id)
                );
            """)

    def _connect(self):
        db = sqlite3.connect(self.database_path, timeout=30, isolation_level=None)
        db.row_factory = sqlite3.Row
        db.execute("PRAGMA foreign_keys = ON")
        db.execute("PRAGMA busy_timeout = 30000")
        return db

    from contextlib import contextmanager
    @contextmanager
    def _session(self):
        db = self._connect()
        try:
            yield db
        finally:
            db.close()

    @staticmethod
    def build_payload(registry: ProviderRegistry,
                      quota_profiles: Mapping[str, Any],
                      circuit_profiles: Mapping[str, Any]) -> dict[str, Any]:
        return {
            "schemaVersion": "1.0.0",
            "registry": registry.export(),
            "quotaProfiles": {key: _profile_payload(value)
                              for key, value in sorted(quota_profiles.items())},
            "circuitProfiles": {key: _profile_payload(value)
                                for key, value in sorted(circuit_profiles.items())},
        }

    def publish(self, payload: dict[str, Any], *, actor: str, reason: str,
                expected_revision: int | None = None) -> dict[str, Any]:
        if not actor.strip() or not reason.strip():
            raise ValueError("actor_and_reason_required")
        canonical = _canonical_json(payload)
        digest = hashlib.sha256(canonical.encode("utf-8")).hexdigest()
        snapshot_id = "ufdis-config-sha256-" + digest
        now = utc_now()
        db = self._connect()
        try:
            db.execute("BEGIN IMMEDIATE")
            state = db.execute("SELECT * FROM ufdis_provider_config_state WHERE singleton_id=1").fetchone()
            revision = int(state["revision"])
            if expected_revision is not None and revision != expected_revision:
                raise ValueError(f"configuration_revision_conflict:expected={expected_revision}:actual={revision}")
            previous = state["current_snapshot_id"]
            db.execute(
                "INSERT OR IGNORE INTO ufdis_provider_config_snapshots "
                "(snapshot_id,payload_json,payload_sha256,created_at) VALUES (?,?,?,?)",
                (snapshot_id, canonical, digest, now),
            )
            next_revision = revision + 1
            db.execute(
                "UPDATE ufdis_provider_config_state SET current_snapshot_id=?,revision=?,updated_at=? "
                "WHERE singleton_id=1", (snapshot_id, next_revision, now),
            )
            db.execute(
                "INSERT INTO ufdis_provider_config_events "
                "(action,actor,reason,from_snapshot_id,to_snapshot_id,revision,recorded_at) "
                "VALUES ('publish',?,?,?,?,?,?)",
                (actor, reason, previous, snapshot_id, next_revision, now),
            )
            db.commit()
            return {"snapshotId": snapshot_id, "revision": next_revision,
                    "previousSnapshotId": previous, "payloadSha256": digest}
        except Exception:
            db.rollback()
            raise
        finally:
            db.close()

    def publish_runtime(self, registry: ProviderRegistry, quota_profiles: Mapping[str, Any],
                        circuit_profiles: Mapping[str, Any], *, actor: str, reason: str,
                        expected_revision: int | None = None) -> dict[str, Any]:
        return self.publish(self.build_payload(registry, quota_profiles, circuit_profiles),
                            actor=actor, reason=reason, expected_revision=expected_revision)

    def bind_run(self, run_id: str, snapshot_id: str | None = None) -> dict[str, str]:
        if not run_id.strip():
            raise ValueError("run_id_required")
        now = utc_now()
        with self._session() as db:
            db.execute("BEGIN IMMEDIATE")
            state = db.execute("SELECT current_snapshot_id FROM ufdis_provider_config_state WHERE singleton_id=1").fetchone()
            selected = snapshot_id or state["current_snapshot_id"]
            if not selected:
                raise ValueError("no_published_provider_configuration")
            if not db.execute("SELECT 1 FROM ufdis_provider_config_snapshots WHERE snapshot_id=?", (selected,)).fetchone():
                raise KeyError(f"unknown_configuration_snapshot:{selected}")
            try:
                db.execute("INSERT INTO ufdis_provider_run_configs(run_id,snapshot_id,bound_at) VALUES (?,?,?)",
                           (run_id, selected, now))
            except sqlite3.IntegrityError as exc:
                existing = db.execute("SELECT snapshot_id FROM ufdis_provider_run_configs WHERE run_id=?", (run_id,)).fetchone()
                if existing and existing["snapshot_id"] == selected:
                    db.commit()
                    return {"runId": run_id, "snapshotId": selected}
                raise ValueError(f"run_configuration_already_bound:{run_id}") from exc
            db.commit()
        return {"runId": run_id, "snapshotId": selected}

    def rollback(self, target_snapshot_id: str, *, actor: str, reason: str,
                 expected_revision: int | None = None) -> dict[str, Any]:
        if not actor.strip() or not reason.strip():
            raise ValueError("actor_and_reason_required")
        now = utc_now()
        db = self._connect()
        try:
            db.execute("BEGIN IMMEDIATE")
            state = db.execute("SELECT * FROM ufdis_provider_config_state WHERE singleton_id=1").fetchone()
            revision = int(state["revision"])
            if expected_revision is not None and revision != expected_revision:
                raise ValueError(f"configuration_revision_conflict:expected={expected_revision}:actual={revision}")
            if not db.execute("SELECT 1 FROM ufdis_provider_config_snapshots WHERE snapshot_id=?", (target_snapshot_id,)).fetchone():
                raise KeyError(f"unknown_configuration_snapshot:{target_snapshot_id}")
            previous = state["current_snapshot_id"]
            next_revision = revision + 1
            db.execute("UPDATE ufdis_provider_config_state SET current_snapshot_id=?,revision=?,updated_at=? WHERE singleton_id=1",
                       (target_snapshot_id, next_revision, now))
            db.execute("INSERT INTO ufdis_provider_config_events "
                       "(action,actor,reason,from_snapshot_id,to_snapshot_id,revision,recorded_at) "
                       "VALUES ('rollback',?,?,?,?,?,?)",
                       (actor, reason, previous, target_snapshot_id, next_revision, now))
            db.commit()
            return {"snapshotId": target_snapshot_id, "revision": next_revision,
                    "previousSnapshotId": previous}
        except Exception:
            db.rollback()
            raise
        finally:
            db.close()

    def current(self) -> dict[str, Any] | None:
        with self._session() as db:
            row = db.execute("""SELECT s.snapshot_id,s.payload_json,s.payload_sha256,
                st.revision FROM ufdis_provider_config_state st
                JOIN ufdis_provider_config_snapshots s ON s.snapshot_id=st.current_snapshot_id
                WHERE st.singleton_id=1""").fetchone()
            if row is None:
                return None
            return {"snapshotId": row["snapshot_id"], "payload": json.loads(row["payload_json"]),
                    "payloadSha256": row["payload_sha256"], "revision": row["revision"]}

    def get_snapshot(self, snapshot_id: str) -> dict[str, Any] | None:
        with self._session() as db:
            row = db.execute("SELECT * FROM ufdis_provider_config_snapshots WHERE snapshot_id=?",
                             (snapshot_id,)).fetchone()
            if row is None:
                return None
            return {"snapshotId": row["snapshot_id"], "payload": json.loads(row["payload_json"]),
                    "payloadSha256": row["payload_sha256"], "createdAt": row["created_at"]}

    def history(self) -> list[dict[str, Any]]:
        with self._session() as db:
            return [dict(row) for row in db.execute(
                "SELECT * FROM ufdis_provider_config_events ORDER BY event_id").fetchall()]

    def run_binding(self, run_id: str) -> dict[str, str] | None:
        with self._session() as db:
            row = db.execute("SELECT run_id,snapshot_id FROM ufdis_provider_run_configs WHERE run_id=?",
                             (run_id,)).fetchone()
            return None if row is None else dict(row)
