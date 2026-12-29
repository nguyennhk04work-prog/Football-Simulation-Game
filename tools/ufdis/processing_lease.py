"""Durable single-host processing leases with monotonically increasing fencing generations.

A lease expiry permits a new owner to claim a higher generation; it does not prove
that the old process stopped. Every protected write must therefore call assert_owner
(or use the generation in its own compare-and-swap) immediately before committing.
"""
from __future__ import annotations

import asyncio
import sqlite3
import time
import uuid
from dataclasses import dataclass
from pathlib import Path


class ProcessingLeaseError(RuntimeError):
    pass


@dataclass(frozen=True)
class ProcessingLease:
    run_id: str
    worker_id: str
    token: str
    generation: int
    expires_at: float


class SQLiteProcessingLeaseStore:
    """SQLite-backed lease authority. Intended for workers sharing one local DB."""

    def __init__(self, database_path: str | Path, *, clock=time.time) -> None:
        self.path = str(Path(database_path).resolve())
        self.clock = clock
        Path(self.path).parent.mkdir(parents=True, exist_ok=True)
        with self._connect() as db:
            db.execute("""
                CREATE TABLE IF NOT EXISTS ufdis_processing_leases (
                    run_id TEXT PRIMARY KEY,
                    worker_id TEXT NOT NULL,
                    token TEXT NOT NULL,
                    generation INTEGER NOT NULL CHECK(generation > 0),
                    expires_at REAL NOT NULL,
                    updated_at REAL NOT NULL
                )
            """)

    def _connect(self):
        db = sqlite3.connect(self.path, timeout=30, isolation_level=None)
        db.row_factory = sqlite3.Row
        db.execute("PRAGMA busy_timeout=30000")
        return db

    async def acquire(self, run_id: str, worker_id: str, *, ttl_seconds: float = 60) -> ProcessingLease:
        return await asyncio.to_thread(self._acquire, run_id, worker_id, ttl_seconds)

    def _acquire(self, run_id, worker_id, ttl_seconds):
        if not run_id.strip() or not worker_id.strip() or ttl_seconds <= 0:
            raise ValueError("processing_lease_arguments_invalid")
        now = self.clock()
        token = uuid.uuid4().hex
        with self._connect() as db:
            db.execute("BEGIN IMMEDIATE")
            try:
                row = db.execute(
                    "SELECT * FROM ufdis_processing_leases WHERE run_id=?", (run_id,)
                ).fetchone()
                if row is not None and row["expires_at"] > now:
                    raise ProcessingLeaseError("processing_lease_already_held")
                generation = 1 if row is None else row["generation"] + 1
                expires = now + ttl_seconds
                db.execute("""
                    INSERT INTO ufdis_processing_leases
                      (run_id,worker_id,token,generation,expires_at,updated_at)
                    VALUES(?,?,?,?,?,?)
                    ON CONFLICT(run_id) DO UPDATE SET
                      worker_id=excluded.worker_id, token=excluded.token,
                      generation=excluded.generation, expires_at=excluded.expires_at,
                      updated_at=excluded.updated_at
                """, (run_id, worker_id, token, generation, expires, now))
                db.commit()
                return ProcessingLease(run_id, worker_id, token, generation, expires)
            except Exception:
                db.rollback()
                raise

    async def renew(self, lease: ProcessingLease, *, ttl_seconds: float = 60) -> ProcessingLease:
        return await asyncio.to_thread(self._renew, lease, ttl_seconds)

    def _renew(self, lease, ttl_seconds):
        if ttl_seconds <= 0:
            raise ValueError("processing_lease_ttl_invalid")
        now = self.clock()
        expires = now + ttl_seconds
        with self._connect() as db:
            db.execute("BEGIN IMMEDIATE")
            try:
                cur = db.execute("""
                    UPDATE ufdis_processing_leases
                    SET expires_at=?, updated_at=?
                    WHERE run_id=? AND worker_id=? AND token=? AND generation=?
                      AND expires_at>?
                """, (expires, now, lease.run_id, lease.worker_id, lease.token,
                      lease.generation, now))
                if cur.rowcount != 1:
                    raise ProcessingLeaseError("processing_lease_lost_or_expired")
                db.commit()
                return ProcessingLease(lease.run_id, lease.worker_id, lease.token,
                                        lease.generation, expires)
            except Exception:
                db.rollback()
                raise

    async def assert_owner(self, lease: ProcessingLease) -> None:
        await asyncio.to_thread(self._assert_owner, lease)

    def _assert_owner(self, lease):
        now = self.clock()
        with self._connect() as db:
            row = db.execute("""
                SELECT 1 FROM ufdis_processing_leases
                WHERE run_id=? AND worker_id=? AND token=? AND generation=?
                  AND expires_at>?
            """, (lease.run_id, lease.worker_id, lease.token, lease.generation, now)).fetchone()
        if row is None:
            raise ProcessingLeaseError("processing_lease_fence_rejected")

    async def release(self, lease: ProcessingLease) -> None:
        await asyncio.to_thread(self._release, lease)

    def _release(self, lease):
        now = self.clock()
        with self._connect() as db:
            cur = db.execute("""
                UPDATE ufdis_processing_leases SET expires_at=0, updated_at=?
                WHERE run_id=? AND worker_id=? AND token=? AND generation=?
                  AND expires_at>?
            """, (now, lease.run_id, lease.worker_id, lease.token, lease.generation, now))
            if cur.rowcount != 1:
                raise ProcessingLeaseError("processing_lease_lost_or_expired")
