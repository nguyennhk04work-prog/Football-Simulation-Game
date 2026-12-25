"""Durable index of immutable snapshot descriptors for restart-safe replay."""
from __future__ import annotations

import hashlib
import sqlite3
from contextlib import contextmanager
from datetime import datetime, timezone
from pathlib import Path

from .models import SnapshotDescriptor


def _now() -> str:
    return datetime.now(timezone.utc).isoformat(timespec="seconds").replace("+00:00", "Z")


class SQLiteSnapshotDescriptorCatalog:
    """Persist descriptor metadata separately from content-addressed snapshot bytes.

    A descriptor is keyed by snapshot/run/source identity. Re-registering the
    same identity is idempotent only when every persisted descriptor field agrees.
    """

    def __init__(self, database_path: str | Path) -> None:
        self.database_path = str(Path(database_path).resolve())
        Path(self.database_path).parent.mkdir(parents=True, exist_ok=True)
        with self._connect() as db:
            db.executescript("""
                CREATE TABLE IF NOT EXISTS ufdis_snapshot_descriptors (
                    snapshot_id TEXT NOT NULL,
                    run_id TEXT NOT NULL,
                    source_id TEXT NOT NULL,
                    content_sha256 TEXT NOT NULL,
                    byte_length INTEGER NOT NULL CHECK(byte_length >= 0),
                    content_type TEXT NOT NULL,
                    locator TEXT,
                    storage_path TEXT NOT NULL,
                    created_at TEXT NOT NULL,
                    PRIMARY KEY(snapshot_id, run_id, source_id)
                );
                CREATE INDEX IF NOT EXISTS idx_ufdis_snapshot_descriptors_run
                    ON ufdis_snapshot_descriptors(run_id, source_id, created_at);
                CREATE TRIGGER IF NOT EXISTS ufdis_snapshot_descriptors_no_update
                    BEFORE UPDATE ON ufdis_snapshot_descriptors
                    BEGIN SELECT RAISE(ABORT, 'snapshot_descriptor_immutable'); END;
                CREATE TRIGGER IF NOT EXISTS ufdis_snapshot_descriptors_no_delete
                    BEFORE DELETE ON ufdis_snapshot_descriptors
                    BEGIN SELECT RAISE(ABORT, 'snapshot_descriptor_immutable'); END;
            """)

    @contextmanager
    def _connect(self):
        db = sqlite3.connect(self.database_path, timeout=30, isolation_level=None)
        db.row_factory = sqlite3.Row
        db.execute("PRAGMA busy_timeout=30000")
        try:
            yield db
        finally:
            db.close()

    @staticmethod
    def _validate(descriptor: SnapshotDescriptor) -> None:
        digest = hashlib.sha256(Path(descriptor.storage_path).read_bytes()).hexdigest()
        if descriptor.snapshot_id != f"sha256:{digest}":
            raise ValueError("snapshot_descriptor_content_hash_mismatch")
        if descriptor.content_sha256 != digest:
            raise ValueError("snapshot_descriptor_digest_mismatch")
        if descriptor.byte_length != Path(descriptor.storage_path).stat().st_size:
            raise ValueError("snapshot_descriptor_byte_length_mismatch")
        if not descriptor.run_id.strip() or not descriptor.source_id.strip():
            raise ValueError("snapshot_descriptor_provenance_required")
        if not descriptor.content_type.strip():
            raise ValueError("snapshot_descriptor_content_type_required")

    def register(self, descriptor: SnapshotDescriptor) -> None:
        self._validate(descriptor)
        values = (
            descriptor.snapshot_id, descriptor.run_id, descriptor.source_id,
            descriptor.content_sha256, descriptor.byte_length, descriptor.content_type,
            descriptor.locator, descriptor.storage_path,
        )
        with self._connect() as db:
            db.execute("BEGIN IMMEDIATE")
            row = db.execute("""
                SELECT content_sha256,byte_length,content_type,locator,storage_path
                FROM ufdis_snapshot_descriptors
                WHERE snapshot_id=? AND run_id=? AND source_id=?
            """, values[:3]).fetchone()
            if row is not None:
                existing = tuple(row[key] for key in (
                    "content_sha256", "byte_length", "content_type", "locator", "storage_path"))
                if existing != values[3:]:
                    db.rollback()
                    raise ValueError("snapshot_descriptor_identity_conflict")
                db.commit()
                return
            db.execute("""
                INSERT INTO ufdis_snapshot_descriptors
                (snapshot_id,run_id,source_id,content_sha256,byte_length,
                 content_type,locator,storage_path,created_at)
                VALUES(?,?,?,?,?,?,?,?,?)
            """, (*values, _now()))
            db.commit()

    @staticmethod
    def _descriptor(row: sqlite3.Row) -> SnapshotDescriptor:
        return SnapshotDescriptor(
            snapshot_id=row["snapshot_id"],
            source_id=row["source_id"],
            run_id=row["run_id"],
            content_sha256=row["content_sha256"],
            byte_length=row["byte_length"],
            content_type=row["content_type"],
            locator=row["locator"],
            storage_path=row["storage_path"],
        )

    def get(self, *, snapshot_id: str, run_id: str, source_id: str) -> SnapshotDescriptor | None:
        with self._connect() as db:
            row = db.execute("""
                SELECT * FROM ufdis_snapshot_descriptors
                WHERE snapshot_id=? AND run_id=? AND source_id=?
            """, (snapshot_id, run_id, source_id)).fetchone()
        return None if row is None else self._descriptor(row)

    def list_for_run(self, run_id: str, *, source_id: str | None = None) -> list[SnapshotDescriptor]:
        if not run_id.strip():
            raise ValueError("snapshot_catalog_run_id_required")
        query = "SELECT * FROM ufdis_snapshot_descriptors WHERE run_id=?"
        params: list[str] = [run_id]
        if source_id is not None:
            if not source_id.strip():
                raise ValueError("snapshot_catalog_source_id_invalid")
            query += " AND source_id=?"
            params.append(source_id)
        query += " ORDER BY created_at,snapshot_id,source_id"
        with self._connect() as db:
            rows = db.execute(query, params).fetchall()
        return [self._descriptor(row) for row in rows]
