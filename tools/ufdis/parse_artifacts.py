"""Durable, content-addressed parse artifacts and a human review inbox.

Publication is a two-phase SQLite/filesystem protocol:
1. persist a publication intent;
2. publish immutable bytes by digest;
3. atomically mark the artifact published and enqueue candidate/claim review items.

A recovery pass reconciles intents after process crashes. No item is approved or
canonicalized by this module.
"""
from __future__ import annotations

import hashlib
import json
import os
import tempfile
from pathlib import Path
from typing import Any

from .sqlite_store import SQLiteDatabase, utc_now


class ParseArtifactError(RuntimeError):
    pass


class ParseArtifactIntegrityError(ParseArtifactError):
    pass


def _canonical_bytes(value: Any) -> bytes:
    return json.dumps(
        value, ensure_ascii=False, sort_keys=True, separators=(",", ":")
    ).encode("utf-8")


def _digest(data: bytes) -> str:
    return hashlib.sha256(data).hexdigest()


def _artifact_identity(snapshot_id: str, parser_id: str, parser_version: str,
                       config: dict[str, Any]) -> tuple[str, str]:
    if not all(isinstance(x, str) and x.strip()
               for x in (snapshot_id, parser_id, parser_version)):
        raise ValueError("parse_artifact_identity_required")
    config_hash = _digest(_canonical_bytes(config))
    identity = {
        "snapshotId": snapshot_id,
        "parserId": parser_id,
        "parserVersion": parser_version,
        "configSha256": config_hash,
    }
    return "PARSE-" + _digest(_canonical_bytes(identity)).upper(), config_hash


class SQLiteParseArtifactStore:
    """Durable artifact publication and recovery using an existing UFDIS database."""

    def __init__(self, database: SQLiteDatabase, root: str | Path) -> None:
        self.database = database
        self.root = Path(root).resolve()
        self.root.mkdir(parents=True, exist_ok=True)
        with self.database.connect() as db:
            db.executescript("""
                CREATE TABLE IF NOT EXISTS ufdis_parse_artifacts (
                    artifact_id TEXT PRIMARY KEY,
                    snapshot_id TEXT NOT NULL,
                    parser_id TEXT NOT NULL,
                    parser_version TEXT NOT NULL,
                    config_sha256 TEXT NOT NULL,
                    content_sha256 TEXT NOT NULL,
                    byte_length INTEGER NOT NULL,
                    storage_path TEXT NOT NULL,
                    state TEXT NOT NULL CHECK(state IN
                        ('prepared','published','retry_required','corrupt')),
                    created_at TEXT NOT NULL,
                    updated_at TEXT NOT NULL,
                    UNIQUE(snapshot_id, parser_id, parser_version, config_sha256)
                );
                CREATE INDEX IF NOT EXISTS idx_ufdis_parse_artifacts_state
                    ON ufdis_parse_artifacts(state, updated_at);
                CREATE TABLE IF NOT EXISTS ufdis_review_queue (
                    queue_item_id TEXT PRIMARY KEY,
                    artifact_id TEXT NOT NULL,
                    item_type TEXT NOT NULL CHECK(item_type IN ('entity_candidate','claim')),
                    item_id TEXT NOT NULL,
                    initial_state TEXT NOT NULL CHECK(initial_state IN
                        ('pending_review','conflict_review')),
                    created_at TEXT NOT NULL,
                    UNIQUE(artifact_id, item_type, item_id),
                    FOREIGN KEY(artifact_id) REFERENCES ufdis_parse_artifacts(artifact_id)
                );
                CREATE INDEX IF NOT EXISTS idx_ufdis_review_queue_state
                    ON ufdis_review_queue(initial_state, created_at);
                CREATE TABLE IF NOT EXISTS ufdis_review_events (
                    event_id INTEGER PRIMARY KEY AUTOINCREMENT,
                    queue_item_id TEXT NOT NULL,
                    reviewer_id TEXT NOT NULL,
                    disposition TEXT NOT NULL CHECK(disposition IN
                        ('needs_more_evidence','conflict_escalated','not_actionable')),
                    note TEXT NOT NULL,
                    recorded_at TEXT NOT NULL,
                    FOREIGN KEY(queue_item_id) REFERENCES ufdis_review_queue(queue_item_id)
                );
                CREATE TRIGGER IF NOT EXISTS ufdis_review_events_no_update
                    BEFORE UPDATE ON ufdis_review_events
                    BEGIN SELECT RAISE(ABORT, 'review_event_immutable'); END;
                CREATE TRIGGER IF NOT EXISTS ufdis_review_events_no_delete
                    BEFORE DELETE ON ufdis_review_events
                    BEGIN SELECT RAISE(ABORT, 'review_event_immutable'); END;
            """)
            # Forward-only migration; preserve existing append-only triggers.
            columns = {row["name"] for row in db.execute(
                "PRAGMA table_info(ufdis_review_events)").fetchall()}
            if "idempotency_key" not in columns:
                db.execute("ALTER TABLE ufdis_review_events ADD COLUMN idempotency_key TEXT")
            db.execute("""CREATE UNIQUE INDEX IF NOT EXISTS
                idx_ufdis_review_events_idempotency
                ON ufdis_review_events(queue_item_id,reviewer_id,idempotency_key)
                WHERE idempotency_key IS NOT NULL""")

    def _path_for(self, digest: str) -> Path:
        if len(digest) != 64 or any(c not in "0123456789abcdef" for c in digest):
            raise ParseArtifactIntegrityError("invalid_artifact_digest")
        return self.root / digest[:2] / digest[2:]

    def _inspect(self, storage_path: str, digest: str, byte_length: int) -> str:
        expected = self._path_for(digest)
        supplied = Path(storage_path).resolve()
        if supplied != expected.resolve() or supplied.parent.parent != self.root:
            return "corrupt"
        if not supplied.exists():
            return "absent"
        if not supplied.is_file():
            return "corrupt"
        try:
            content = supplied.read_bytes()
        except OSError:
            return "corrupt"
        if len(content) != byte_length or _digest(content) != digest:
            return "corrupt"
        return "valid"

    def _publish_bytes(self, content: bytes) -> tuple[str, str]:
        digest = _digest(content)
        target = self._path_for(digest)
        target.parent.mkdir(parents=True, exist_ok=True)
        if target.exists():
            existing = target.read_bytes()
            if existing != content or _digest(existing) != digest:
                raise ParseArtifactIntegrityError("artifact_store_integrity_violation")
            return digest, str(target)
        fd, temp_name = tempfile.mkstemp(prefix="ufdis-parse-", suffix=".tmp",
                                         dir=target.parent)
        temporary = Path(temp_name)
        try:
            with os.fdopen(fd, "wb") as handle:
                handle.write(content)
                handle.flush()
                os.fsync(handle.fileno())
            try:
                os.link(temporary, target)
            except FileExistsError:
                existing = target.read_bytes()
                if existing != content or _digest(existing) != digest:
                    raise ParseArtifactIntegrityError("artifact_store_integrity_violation")
            directory_fd = os.open(target.parent, os.O_RDONLY)
            try:
                os.fsync(directory_fd)
            finally:
                os.close(directory_fd)
        finally:
            temporary.unlink(missing_ok=True)
        return digest, str(target)

    @staticmethod
    def _queue_rows(artifact_id: str, payload: dict[str, Any]) -> list[tuple[str, str, str, str]]:
        rows: list[tuple[str, str, str, str]] = []
        for item_type, key in (("entity_candidate", "entityCandidates"), ("claim", "claims")):
            items = payload.get(key)
            if not isinstance(items, list):
                raise ParseArtifactError(f"parse_artifact_{key}_must_be_array")
            for item in items:
                if not isinstance(item, dict) or not isinstance(item.get(
                    "candidateId" if item_type == "entity_candidate" else "claimId"), str):
                    raise ParseArtifactError("parse_artifact_review_item_identity_invalid")
                item_id = item["candidateId" if item_type == "entity_candidate" else "claimId"]
                state = "conflict_review" if item.get("status") == "conflict" else "pending_review"
                queue_id = "REVIEW-" + _digest(
                    f"{artifact_id}|{item_type}|{item_id}".encode()).upper()
                rows.append((queue_id, item_type, item_id, state))
        return rows

    def publish(self, *, snapshot_id: str, parser_id: str, parser_version: str,
                config: dict[str, Any], payload: dict[str, Any]) -> dict[str, Any]:
        if not isinstance(payload, dict):
            raise ValueError("parse_artifact_payload_must_be_object")
        if payload.get("snapshot", {}).get("snapshotId") != snapshot_id:
            raise ParseArtifactError("parse_artifact_snapshot_binding_mismatch")
        parser = payload.get("parser", {})
        if parser.get("parserId") != parser_id or parser.get("parserVersion") != parser_version:
            raise ParseArtifactError("parse_artifact_parser_binding_mismatch")
        artifact_id, config_hash = _artifact_identity(
            snapshot_id, parser_id, parser_version, config)
        content = _canonical_bytes(payload)
        digest = _digest(content)
        expected_path = str(self._path_for(digest))
        now = utc_now()

        # Phase 1: durable intent, before any filesystem publication.
        with self.database.connect() as db:
            db.execute("BEGIN IMMEDIATE")
            row = db.execute(
                "SELECT * FROM ufdis_parse_artifacts WHERE artifact_id=?", (artifact_id,)
            ).fetchone()
            if row is not None:
                if (row["snapshot_id"], row["parser_id"], row["parser_version"],
                    row["config_sha256"]) != (
                    snapshot_id, parser_id, parser_version, config_hash):
                    raise ParseArtifactIntegrityError("parse_artifact_identity_collision")
                if row["content_sha256"] != digest:
                    raise ParseArtifactIntegrityError("parse_artifact_non_deterministic_output")
                if row["state"] == "published" and self._inspect(
                    row["storage_path"], digest, len(content)) == "valid":
                    self._enqueue_in_transaction(db, artifact_id, payload, now)
                    return {"artifactId": artifact_id, "contentSha256": digest,
                            "state": "published", "idempotent": True}
                db.execute("""UPDATE ufdis_parse_artifacts SET state='prepared',
                    updated_at=? WHERE artifact_id=?""", (now, artifact_id))
            else:
                db.execute("""INSERT INTO ufdis_parse_artifacts
                    (artifact_id,snapshot_id,parser_id,parser_version,config_sha256,
                     content_sha256,byte_length,storage_path,state,created_at,updated_at)
                    VALUES(?,?,?,?,?,?,?,?, 'prepared',?,?)""",
                    (artifact_id, snapshot_id, parser_id, parser_version, config_hash,
                     digest, len(content), expected_path, now, now))

        # Phase 2: immutable content-addressed file publication.
        published_digest, storage_path = self._publish_bytes(content)
        if published_digest != digest:
            raise ParseArtifactIntegrityError("published_artifact_digest_mismatch")

        # Phase 3: atomically publish DB state and review inbox rows.
        with self.database.connect() as db:
            db.execute("BEGIN IMMEDIATE")
            row = db.execute(
                "SELECT state,content_sha256,storage_path FROM ufdis_parse_artifacts WHERE artifact_id=?",
                (artifact_id,),
            ).fetchone()
            if row is None or row["content_sha256"] != digest:
                raise ParseArtifactIntegrityError("parse_artifact_intent_missing_or_changed")
            if self._inspect(storage_path, digest, len(content)) != "valid":
                raise ParseArtifactIntegrityError("parse_artifact_file_not_verified")
            db.execute("""UPDATE ufdis_parse_artifacts SET state='published',
                storage_path=?,updated_at=? WHERE artifact_id=?""",
                (storage_path, utc_now(), artifact_id))
            self._enqueue_in_transaction(db, artifact_id, payload, utc_now())
        return {"artifactId": artifact_id, "contentSha256": digest,
                "state": "published", "idempotent": False}

    def _enqueue_in_transaction(self, db, artifact_id: str,
                                payload: dict[str, Any], now: str) -> int:
        rows = self._queue_rows(artifact_id, payload)
        for queue_id, item_type, item_id, state in rows:
            db.execute("""INSERT OR IGNORE INTO ufdis_review_queue
                (queue_item_id,artifact_id,item_type,item_id,initial_state,created_at)
                VALUES(?,?,?,?,?,?)""",
                (queue_id, artifact_id, item_type, item_id, state, now))
        return len(rows)

    def recover(self) -> dict[str, int]:
        with self.database.connect() as db:
            rows = [dict(row) for row in db.execute(
                "SELECT * FROM ufdis_parse_artifacts WHERE state IN ('prepared','retry_required') "
                "ORDER BY created_at,artifact_id"
            ).fetchall()]
        counts = {"recovered": 0, "retry_required": 0, "corrupt": 0}
        for row in rows:
            state = self._inspect(row["storage_path"], row["content_sha256"], row["byte_length"])
            if state == "absent":
                with self.database.connect() as db:
                    db.execute("UPDATE ufdis_parse_artifacts SET state='retry_required',updated_at=? "
                               "WHERE artifact_id=? AND state IN ('prepared','retry_required')",
                               (utc_now(), row["artifact_id"]))
                counts["retry_required"] += 1
                continue
            if state == "corrupt":
                with self.database.connect() as db:
                    db.execute("UPDATE ufdis_parse_artifacts SET state='corrupt',updated_at=? "
                               "WHERE artifact_id=? AND state IN ('prepared','retry_required')",
                               (utc_now(), row["artifact_id"]))
                counts["corrupt"] += 1
                continue
            try:
                payload = json.loads(Path(row["storage_path"]).read_bytes())
                if payload.get("snapshot", {}).get("snapshotId") != row["snapshot_id"]:
                    raise ParseArtifactIntegrityError("recovery_snapshot_binding_mismatch")
                parser = payload.get("parser", {})
                if parser.get("parserId") != row["parser_id"] or parser.get(
                    "parserVersion") != row["parser_version"]:
                    raise ParseArtifactIntegrityError("recovery_parser_binding_mismatch")
                with self.database.connect() as db:
                    db.execute("BEGIN IMMEDIATE")
                    db.execute("UPDATE ufdis_parse_artifacts SET state='published',updated_at=? "
                               "WHERE artifact_id=? AND state IN ('prepared','retry_required')",
                               (utc_now(), row["artifact_id"]))
                    self._enqueue_in_transaction(db, row["artifact_id"], payload, utc_now())
                counts["recovered"] += 1
            except (ValueError, OSError, ParseArtifactError, TypeError):
                with self.database.connect() as db:
                    db.execute("UPDATE ufdis_parse_artifacts SET state='corrupt',updated_at=? "
                               "WHERE artifact_id=?",
                               (utc_now(), row["artifact_id"]))
                counts["corrupt"] += 1
        return counts

    def get_artifact(self, artifact_id: str) -> dict[str, Any] | None:
        with self.database.connect() as db:
            row = db.execute("SELECT * FROM ufdis_parse_artifacts WHERE artifact_id=?",
                             (artifact_id,)).fetchone()
            return None if row is None else dict(row)

    def list_review_queue(self, *, state: str | None = None,
                          limit: int = 100) -> list[dict[str, Any]]:
        if limit < 1 or limit > 1000:
            raise ValueError("review_queue_limit_out_of_range")
        query = """SELECT q.*,a.snapshot_id,a.parser_id,a.parser_version,a.content_sha256
            FROM ufdis_review_queue q JOIN ufdis_parse_artifacts a
              ON a.artifact_id=q.artifact_id WHERE a.state='published'"""
        params: list[Any] = []
        if state is not None:
            if state not in {"pending_review", "conflict_review"}:
                raise ValueError("review_queue_state_invalid")
            query += " AND q.initial_state=?"
            params.append(state)
        query += " ORDER BY q.created_at,q.queue_item_id LIMIT ?"
        params.append(limit)
        with self.database.connect() as db:
            return [dict(row) for row in db.execute(query, params).fetchall()]

    def record_review_event(self, queue_item_id: str, reviewer_id: str,
                            disposition: str, note: str = "") -> int:
        if not reviewer_id.strip():
            raise ValueError("reviewer_identity_required")
        if disposition not in {"needs_more_evidence", "conflict_escalated", "not_actionable"}:
            raise ValueError("review_disposition_invalid")
        with self.database.connect() as db:
            cursor = db.execute("""INSERT INTO ufdis_review_events
                (queue_item_id,reviewer_id,disposition,note,recorded_at)
                VALUES(?,?,?,?,?)""",
                (queue_item_id, reviewer_id, disposition, note, utc_now()))
            return int(cursor.lastrowid)

    def list_review_events(self, queue_item_id: str) -> list[dict[str, Any]]:
        with self.database.connect() as db:
            return [dict(row) for row in db.execute(
                "SELECT * FROM ufdis_review_events WHERE queue_item_id=? ORDER BY event_id",
                (queue_item_id,),
            ).fetchall()]
