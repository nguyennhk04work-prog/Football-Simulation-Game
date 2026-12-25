"""Persistent per-provider request quotas and cooldown governance for UFDIS.

Every outbound search attempt is reserved transactionally before the provider call.
SQLite is fail-closed: storage errors prevent the request from being sent.
"""
from __future__ import annotations

import asyncio
import sqlite3
from contextlib import contextmanager
import time
from dataclasses import dataclass
from datetime import datetime, timezone
from pathlib import Path
from typing import Any, Callable, Sequence

from .discovery import DiscoveryQuery, SearchHit
from .search_providers import SearchProviderRequestError


@dataclass(frozen=True)
class ProviderQuotaPolicy:
    requests_per_minute: int | None = None
    requests_per_day: int | None = None
    requests_per_month: int | None = None

    def __post_init__(self) -> None:
        for value in (self.requests_per_minute, self.requests_per_day, self.requests_per_month):
            if value is not None and value < 1:
                raise ValueError("quota_limits_must_be_positive_or_none")


class QuotaLimitExceeded(RuntimeError):
    def __init__(self, provider_id: str, reason: str, retry_at: float | None = None):
        super().__init__(f"provider_quota_blocked:{provider_id}:{reason}")
        self.provider_id = provider_id
        self.reason = reason
        self.retry_at = retry_at


class SQLiteProviderQuotaLedger:
    """Atomic quota reservations, attempt history and durable provider cooldowns."""

    def __init__(self, database_path: str | Path, *, clock: Callable[[], float] = time.time):
        self.database_path = str(database_path)
        self.clock = clock
        Path(self.database_path).parent.mkdir(parents=True, exist_ok=True)
        with self._session() as db:
            db.executescript("""
                CREATE TABLE IF NOT EXISTS ufdis_provider_request_attempts (
                    attempt_id INTEGER PRIMARY KEY AUTOINCREMENT,
                    provider_id TEXT NOT NULL,
                    reserved_at REAL NOT NULL,
                    finished_at REAL,
                    outcome TEXT NOT NULL,
                    status_code INTEGER,
                    error_code TEXT
                );
                CREATE INDEX IF NOT EXISTS idx_ufdis_provider_attempts_window
                    ON ufdis_provider_request_attempts(provider_id, reserved_at);
                CREATE TABLE IF NOT EXISTS ufdis_provider_cooldowns (
                    provider_id TEXT PRIMARY KEY,
                    cooldown_until REAL NOT NULL,
                    reason TEXT NOT NULL,
                    updated_at REAL NOT NULL
                );
            """)

    def _connect(self) -> sqlite3.Connection:
        db = sqlite3.connect(self.database_path, timeout=30, isolation_level=None)
        db.row_factory = sqlite3.Row
        db.execute("PRAGMA busy_timeout = 30000")
        return db

    @contextmanager
    def _session(self):
        db = self._connect()
        try:
            yield db
        finally:
            db.close()

    @staticmethod
    def _window_start(now: float, kind: str) -> float:
        current = datetime.fromtimestamp(now, timezone.utc)
        if kind == "minute":
            return now - 60.0
        if kind == "day":
            return datetime(current.year, current.month, current.day, tzinfo=timezone.utc).timestamp()
        if kind == "month":
            return datetime(current.year, current.month, 1, tzinfo=timezone.utc).timestamp()
        raise ValueError("unknown_quota_window")

    def reserve(self, provider_id: str, policy: ProviderQuotaPolicy) -> int:
        now = self.clock()
        db = self._connect()
        try:
            db.execute("BEGIN IMMEDIATE")
            cooldown = db.execute(
                "SELECT cooldown_until, reason FROM ufdis_provider_cooldowns WHERE provider_id = ?",
                (provider_id,),
            ).fetchone()
            if cooldown and float(cooldown["cooldown_until"]) > now:
                raise QuotaLimitExceeded(provider_id, f"cooldown:{cooldown['reason']}",
                                         float(cooldown["cooldown_until"]))
            current = datetime.fromtimestamp(now, timezone.utc)
            windows = (
                ("minute", policy.requests_per_minute),
                ("day", policy.requests_per_day),
                ("month", policy.requests_per_month),
            )
            for kind, limit in windows:
                if limit is None:
                    continue
                start = self._window_start(now, kind)
                count = db.execute(
                    "SELECT COUNT(*) AS n FROM ufdis_provider_request_attempts "
                    "WHERE provider_id = ? AND reserved_at >= ?",
                    (provider_id, start),
                ).fetchone()["n"]
                if int(count) >= limit:
                    if kind == "minute":
                        retry_at = now + 60.0
                    elif kind == "day":
                        retry_at = start + 86400.0
                    else:
                        next_year = current.year + (1 if current.month == 12 else 0)
                        next_month = 1 if current.month == 12 else current.month + 1
                        retry_at = datetime(next_year, next_month, 1, tzinfo=timezone.utc).timestamp()
                    raise QuotaLimitExceeded(provider_id, f"{kind}_budget_exhausted", retry_at)
            cursor = db.execute(
                "INSERT INTO ufdis_provider_request_attempts "
                "(provider_id, reserved_at, outcome) VALUES (?, ?, 'reserved')",
                (provider_id, now),
            )
            attempt_id = int(cursor.lastrowid)
            db.commit()
            return attempt_id
        except Exception:
            db.rollback()
            raise
        finally:
            db.close()

    def finish(self, attempt_id: int, *, outcome: str, status_code: int | None = None,
               error_code: str | None = None) -> None:
        db = self._connect()
        try:
            db.execute("BEGIN IMMEDIATE")
            cursor = db.execute(
                "UPDATE ufdis_provider_request_attempts SET finished_at = ?, outcome = ?, "
                "status_code = ?, error_code = ? WHERE attempt_id = ? AND outcome = 'reserved'",
                (self.clock(), outcome, status_code, error_code, attempt_id),
            )
            if cursor.rowcount != 1:
                raise KeyError(f"unknown_or_finished_provider_attempt:{attempt_id}")
            db.commit()
        except Exception:
            db.rollback()
            raise
        finally:
            db.close()

    def set_cooldown(self, provider_id: str, *, seconds: float, reason: str) -> float:
        if seconds < 0:
            raise ValueError("cooldown_seconds_must_not_be_negative")
        now = self.clock()
        until = now + seconds
        with self._session() as db:
            db.execute(
                "INSERT INTO ufdis_provider_cooldowns(provider_id, cooldown_until, reason, updated_at) "
                "VALUES (?, ?, ?, ?) ON CONFLICT(provider_id) DO UPDATE SET "
                "cooldown_until = MAX(ufdis_provider_cooldowns.cooldown_until, excluded.cooldown_until), "
                "reason = excluded.reason, updated_at = excluded.updated_at",
                (provider_id, until, reason, now),
            )
        return until

    def get_cooldown(self, provider_id: str) -> float | None:
        with self._session() as db:
            row = db.execute(
                "SELECT cooldown_until FROM ufdis_provider_cooldowns WHERE provider_id = ?",
                (provider_id,),
            ).fetchone()
            return None if row is None else float(row["cooldown_until"])

    def list_attempts(self, provider_id: str) -> list[dict[str, Any]]:
        with self._session() as db:
            rows = db.execute(
                "SELECT * FROM ufdis_provider_request_attempts WHERE provider_id = ? "
                "ORDER BY attempt_id", (provider_id,),
            ).fetchall()
            return [dict(row) for row in rows]


class QuotaGovernedSearchProvider:
    """SearchProvider decorator enforcing durable quota and shared cooldown state."""

    def __init__(self, provider: Any, ledger: SQLiteProviderQuotaLedger,
                 policy: ProviderQuotaPolicy):
        self.provider = provider
        self.provider_id = provider.provider_id
        self.ledger = ledger
        self.policy = policy

    async def search(self, query: DiscoveryQuery, *, limit: int = 10) -> Sequence[SearchHit]:
        # A failed reservation (including unavailable/corrupt storage) is fail-closed.
        attempt_id = await asyncio.to_thread(self.ledger.reserve, self.provider_id, self.policy)
        try:
            hits = await self.provider.search(query, limit=limit)
        except SearchProviderRequestError as exc:
            try:
                await asyncio.to_thread(
                    self.ledger.finish, attempt_id, outcome="failed",
                    status_code=exc.status_code, error_code=type(exc).__name__,
                )
                if exc.status_code == 429 or (exc.retry_after_seconds is not None and
                                               exc.retry_after_seconds > 0):
                    delay = exc.retry_after_seconds if exc.retry_after_seconds is not None else 60.0
                    await asyncio.to_thread(
                        self.ledger.set_cooldown, self.provider_id,
                        seconds=delay, reason=f"http_{exc.status_code or 'retry_after'}",
                    )
            except Exception:
                # Accounting failure must not trigger a retry or another provider request.
                raise
            raise
        except Exception as exc:
            await asyncio.to_thread(
                self.ledger.finish, attempt_id, outcome="failed", error_code=type(exc).__name__,
            )
            raise
        await asyncio.to_thread(self.ledger.finish, attempt_id, outcome="succeeded")
        return hits
