"""Durable single-host processing leases with atomic write fencing.

Lease expiry permits a new owner to claim a higher generation; it does not prove
that the old process stopped. Protected writes must use run_fenced_transaction so
the lease check and the protected SQLite writes share one BEGIN IMMEDIATE transaction.
"""
from __future__ import annotations

import asyncio
import sqlite3
import time
import uuid
from dataclasses import dataclass
from pathlib import Path
from typing import Callable, TypeVar, Any


class ProcessingLeaseError(RuntimeError):
    pass


@dataclass(frozen=True)
class ProcessingLease:
    run_id: str
    worker_id: str
    token: str
    generation: int
    expires_at: float


T = TypeVar("T")


class SQLiteProcessingLeaseStore:
    """SQLite-backed lease authority. Protected writes must share this DB file."""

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

    def _assert_owner_in_transaction(self, db: sqlite3.Connection,
                                     lease: ProcessingLease) -> None:
        """Check the lease while the caller holds BEGIN IMMEDIATE on this DB."""
        now = self.clock()
        row = db.execute("""
            SELECT 1 FROM ufdis_processing_leases
            WHERE run_id=? AND worker_id=? AND token=? AND generation=?
              AND expires_at>?
        """, (lease.run_id, lease.worker_id, lease.token, lease.generation, now)).fetchone()
        if row is None:
            raise ProcessingLeaseError("processing_lease_fence_rejected")

    def run_fenced_transaction(self, lease: ProcessingLease,
                               operation: Callable[[sqlite3.Connection], T]) -> T:
        """Run a protected write atomically with the current lease-generation check.

        The operation must use only the supplied connection. It must not open another
        connection or perform filesystem/network side effects.
        """
        with self._connect() as db:
            db.execute("BEGIN IMMEDIATE")
            try:
                self._assert_owner_in_transaction(db, lease)
                result = operation(db)
                db.commit()
                return result
            except Exception:
                db.rollback()
                raise

    async def run_fenced_transaction_async(
        self, lease: ProcessingLease,
        operation: Callable[[sqlite3.Connection], T],
    ) -> T:
        return await asyncio.to_thread(self.run_fenced_transaction, lease, operation)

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


class ProcessingLeaseHeartbeat:
    """Renews a lease in the background and exposes loss to the owning worker."""

    def __init__(self, store: SQLiteProcessingLeaseStore, lease: ProcessingLease,
                 *, ttl_seconds: float = 60, interval_seconds: float | None = None) -> None:
        if ttl_seconds <= 0:
            raise ValueError("processing_lease_ttl_invalid")
        self.store = store
        self.lease = lease
        self.ttl_seconds = ttl_seconds
        self.interval_seconds = interval_seconds or max(0.1, ttl_seconds / 3)
        if self.interval_seconds <= 0 or self.interval_seconds >= ttl_seconds:
            raise ValueError("processing_lease_heartbeat_interval_invalid")
        self._task: asyncio.Task | None = None
        self._stop = asyncio.Event()
        self._failure: BaseException | None = None

    async def start(self) -> "ProcessingLeaseHeartbeat":
        if self._task is not None:
            raise RuntimeError("processing_lease_heartbeat_already_started")
        self._task = asyncio.create_task(self._run())
        return self

    async def _run(self) -> None:
        try:
            while not self._stop.is_set():
                try:
                    await asyncio.wait_for(self._stop.wait(), timeout=self.interval_seconds)
                    break
                except asyncio.TimeoutError:
                    self.lease = await self.store.renew(
                        self.lease, ttl_seconds=self.ttl_seconds)
        except BaseException as exc:
            self._failure = exc
            if isinstance(exc, asyncio.CancelledError):
                raise

    async def assert_healthy(self) -> ProcessingLease:
        if self._failure is not None:
            raise ProcessingLeaseError("processing_lease_heartbeat_lost") from self._failure
        await self.store.assert_owner(self.lease)
        return self.lease

    async def stop(self) -> ProcessingLease:
        if self._task is None:
            return self.lease
        self._stop.set()
        await self._task
        self._task = None
        await self.assert_healthy()
        return self.lease
