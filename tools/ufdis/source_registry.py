"""Versioned source registry with explicit access-policy state transitions."""
from __future__ import annotations

import asyncio
import json
from pathlib import Path
from typing import Any

from jsonschema import Draft202012Validator, FormatChecker

from .sqlite_store import SQLiteDatabase, utc_now


ALLOWED_TRANSITIONS = {
    "discovered": {"access_review", "rejected"},
    "access_review": {"approved_for_collection", "restricted", "rejected"},
    "approved_for_collection": {"degraded", "unavailable", "restricted"},
    "degraded": {"access_review", "unavailable", "restricted"},
    "unavailable": {"access_review", "restricted"},
    "restricted": {"access_review", "rejected"},
    "rejected": set(),
}


class SourceRegistry:
    def __init__(self, database: SQLiteDatabase, schema_path: str | Path) -> None:
        self.database = database
        self.schema = json.loads(Path(schema_path).read_text(encoding="utf-8"))
        self.validator = Draft202012Validator(self.schema, format_checker=FormatChecker())
        with self.database.connect() as db:
            db.executescript("""
                CREATE TABLE IF NOT EXISTS ufdis_sources (
                    source_id TEXT PRIMARY KEY,
                    publisher_id TEXT NOT NULL,
                    status TEXT NOT NULL,
                    manifest_json TEXT NOT NULL,
                    version INTEGER NOT NULL,
                    created_at TEXT NOT NULL,
                    updated_at TEXT NOT NULL
                );
                CREATE TABLE IF NOT EXISTS ufdis_source_versions (
                    source_id TEXT NOT NULL,
                    version INTEGER NOT NULL,
                    manifest_json TEXT NOT NULL,
                    recorded_at TEXT NOT NULL,
                    PRIMARY KEY (source_id, version)
                );
                CREATE TABLE IF NOT EXISTS ufdis_source_events (
                    event_id INTEGER PRIMARY KEY AUTOINCREMENT,
                    source_id TEXT NOT NULL,
                    from_status TEXT,
                    to_status TEXT NOT NULL,
                    actor TEXT NOT NULL,
                    reason TEXT NOT NULL,
                    recorded_at TEXT NOT NULL
                );
            """)

    def _validate(self, manifest: dict[str, Any]) -> None:
        errors = sorted(self.validator.iter_errors(manifest), key=lambda e: tuple(str(part) for part in e.path))
        if errors:
            raise ValueError("invalid_source_manifest:" + "; ".join(e.message for e in errors))

    async def register_candidate(self, manifest: dict[str, Any], *, actor: str) -> dict[str, Any]:
        return await asyncio.to_thread(self._register_candidate, manifest, actor)

    def _register_candidate(self, manifest: dict[str, Any], actor: str) -> dict[str, Any]:
        self._validate(manifest)
        if manifest["status"] not in {"discovered", "access_review"}:
            raise ValueError("new_source_must_start_as_discovered_or_access_review")
        source_id = manifest["sourceId"]
        publisher_id = manifest["publisher"]["publisherId"]
        now = utc_now()
        payload = json.dumps(manifest, ensure_ascii=False, sort_keys=True)
        with self.database.connect() as db:
            db.execute("BEGIN IMMEDIATE")
            if db.execute("SELECT 1 FROM ufdis_sources WHERE source_id = ?", (source_id,)).fetchone():
                raise ValueError(f"source_already_registered:{source_id}")
            db.execute("""
                INSERT INTO ufdis_sources(source_id, publisher_id, status, manifest_json, version, created_at, updated_at)
                VALUES (?, ?, ?, ?, 1, ?, ?)
            """, (source_id, publisher_id, manifest["status"], payload, now, now))
            db.execute("INSERT INTO ufdis_source_versions VALUES (?, 1, ?, ?)", (source_id, payload, now))
            db.execute("INSERT INTO ufdis_source_events(source_id, from_status, to_status, actor, reason, recorded_at) VALUES (?, NULL, ?, ?, ?, ?)",
                       (source_id, manifest["status"], actor, "source_candidate_registered", now))
        return {"sourceId": source_id, "status": manifest["status"], "version": 1}

    async def transition(self, source_id: str, new_status: str, *, actor: str, reason: str,
                         access_policy_update: dict[str, Any] | None = None) -> dict[str, Any]:
        return await asyncio.to_thread(self._transition, source_id, new_status, actor, reason,
                                       access_policy_update or {})

    def _transition(self, source_id: str, new_status: str, actor: str, reason: str,
                    policy_update: dict[str, Any]) -> dict[str, Any]:
        if not actor.strip() or not reason.strip():
            raise ValueError("actor_and_reason_required")
        now = utc_now()
        with self.database.connect() as db:
            db.execute("BEGIN IMMEDIATE")
            row = db.execute("SELECT * FROM ufdis_sources WHERE source_id = ?", (source_id,)).fetchone()
            if row is None:
                raise KeyError(f"unknown_source:{source_id}")
            old_status = row["status"]
            if new_status not in ALLOWED_TRANSITIONS.get(old_status, set()):
                raise ValueError(f"invalid_source_transition:{old_status}->{new_status}")
            manifest = json.loads(row["manifest_json"])
            if policy_update:
                manifest["accessPolicy"].update(policy_update)
            manifest["status"] = new_status
            if new_status == "approved_for_collection":
                policy = manifest["accessPolicy"]
                required = [policy.get("reviewStatus") == "approved", policy.get("termsReviewed") is True,
                            policy.get("robotsReviewed") is True, bool(policy.get("reviewedAt")),
                            bool(policy.get("reviewedBy")), bool(policy.get("policyReference"))]
                if not all(required):
                    raise ValueError("source_access_policy_not_fully_approved")
            self._validate(manifest)
            version = int(row["version"]) + 1
            payload = json.dumps(manifest, ensure_ascii=False, sort_keys=True)
            db.execute("UPDATE ufdis_sources SET status = ?, manifest_json = ?, version = ?, updated_at = ? WHERE source_id = ?",
                       (new_status, payload, version, now, source_id))
            db.execute("INSERT INTO ufdis_source_versions VALUES (?, ?, ?, ?)", (source_id, version, payload, now))
            db.execute("INSERT INTO ufdis_source_events(source_id, from_status, to_status, actor, reason, recorded_at) VALUES (?, ?, ?, ?, ?, ?)",
                       (source_id, old_status, new_status, actor, reason, now))
        return {"sourceId": source_id, "fromStatus": old_status, "status": new_status, "version": version}

    async def get(self, source_id: str) -> dict[str, Any] | None:
        return await asyncio.to_thread(self._get, source_id)

    def _get(self, source_id: str) -> dict[str, Any] | None:
        with self.database.connect() as db:
            row = db.execute("SELECT manifest_json, version, created_at, updated_at FROM ufdis_sources WHERE source_id = ?", (source_id,)).fetchone()
            if row is None:
                return None
            return {"manifest": json.loads(row["manifest_json"]), "version": row["version"],
                    "createdAt": row["created_at"], "updatedAt": row["updated_at"]}

    async def list_sources(self, *, status: str | None = None, publisher_id: str | None = None) -> list[dict[str, Any]]:
        return await asyncio.to_thread(self._list_sources, status, publisher_id)

    def _list_sources(self, status: str | None, publisher_id: str | None) -> list[dict[str, Any]]:
        clauses, params = [], []
        if status:
            clauses.append("status = ?"); params.append(status)
        if publisher_id:
            clauses.append("publisher_id = ?"); params.append(publisher_id)
        query = "SELECT source_id, publisher_id, status, version, updated_at FROM ufdis_sources"
        if clauses:
            query += " WHERE " + " AND ".join(clauses)
        query += " ORDER BY source_id"
        with self.database.connect() as db:
            return [dict(row) for row in db.execute(query, params).fetchall()]

    async def history(self, source_id: str) -> list[dict[str, Any]]:
        return await asyncio.to_thread(self._history, source_id)

    def _history(self, source_id: str) -> list[dict[str, Any]]:
        with self.database.connect() as db:
            versions = db.execute("SELECT version, manifest_json, recorded_at FROM ufdis_source_versions WHERE source_id = ? ORDER BY version", (source_id,)).fetchall()
            events = db.execute("SELECT from_status, to_status, actor, reason, recorded_at FROM ufdis_source_events WHERE source_id = ? ORDER BY event_id", (source_id,)).fetchall()
        return {"versions": [{"version": r["version"], "manifest": json.loads(r["manifest_json"]), "recordedAt": r["recorded_at"]} for r in versions],
                "events": [dict(r) for r in events]}
