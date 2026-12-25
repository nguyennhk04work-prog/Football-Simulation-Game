"""Persistent per-provider circuit breaker for UFDIS search providers."""
from __future__ import annotations

import asyncio
import sqlite3
import time
from contextlib import contextmanager
from dataclasses import dataclass
from pathlib import Path
from typing import Any, Callable, Sequence

from .discovery import DiscoveryQuery, SearchHit
from .provider_quota import QuotaLimitExceeded
from .search_providers import SearchProviderConfigurationError


@dataclass(frozen=True)
class CircuitBreakerPolicy:
    failure_threshold: int = 5
    recovery_timeout_seconds: float = 60.0

    def __post_init__(self) -> None:
        if self.failure_threshold < 1 or self.recovery_timeout_seconds <= 0:
            raise ValueError("circuit_breaker_policy_invalid")


class CircuitOpenError(RuntimeError):
    def __init__(self, provider_id: str, state: str, retry_at: float | None = None):
        super().__init__(f"provider_circuit_blocked:{provider_id}:{state}")
        self.provider_id = provider_id
        self.state = state
        self.retry_at = retry_at


class SQLiteCircuitBreakerLedger:
    """Transactional provider health state shared by all workers using this database."""

    def __init__(self, database_path: str | Path, *, clock: Callable[[], float] = time.time):
        self.database_path = str(database_path)
        self.clock = clock
        Path(self.database_path).parent.mkdir(parents=True, exist_ok=True)
        with self._session() as db:
            db.executescript("""
                CREATE TABLE IF NOT EXISTS ufdis_provider_circuits (
                    provider_id TEXT PRIMARY KEY,
                    state TEXT NOT NULL,
                    failure_count INTEGER NOT NULL,
                    opened_until REAL,
                    probe_in_flight INTEGER NOT NULL DEFAULT 0,
                    last_error TEXT,
                    updated_at REAL NOT NULL
                );
                CREATE TABLE IF NOT EXISTS ufdis_provider_circuit_events (
                    event_id INTEGER PRIMARY KEY AUTOINCREMENT,
                    provider_id TEXT NOT NULL,
                    event_at REAL NOT NULL,
                    event_type TEXT NOT NULL,
                    state TEXT NOT NULL,
                    failure_count INTEGER NOT NULL,
                    detail TEXT
                );
                CREATE INDEX IF NOT EXISTS idx_ufdis_circuit_events_provider
                    ON ufdis_provider_circuit_events(provider_id, event_id);
            """)

    def _connect(self):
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
    def _event(db, provider_id: str, now: float, event_type: str,
               state: str, failures: int, detail: str | None = None):
        db.execute(
            "INSERT INTO ufdis_provider_circuit_events "
            "(provider_id,event_at,event_type,state,failure_count,detail) VALUES (?,?,?,?,?,?)",
            (provider_id, now, event_type, state, failures, detail),
        )

    def acquire(self, provider_id: str) -> str:
        """Return CLOSED or HALF_OPEN when a call is allowed; otherwise raise."""
        now = self.clock()
        db = self._connect()
        try:
            db.execute("BEGIN IMMEDIATE")
            row = db.execute(
                "SELECT * FROM ufdis_provider_circuits WHERE provider_id=?", (provider_id,)
            ).fetchone()
            if row is None:
                db.execute(
                    "INSERT INTO ufdis_provider_circuits "
                    "(provider_id,state,failure_count,updated_at) VALUES (?,'CLOSED',0,?)",
                    (provider_id, now),
                )
                db.commit()
                return "CLOSED"
            state = str(row["state"])
            failures = int(row["failure_count"])
            if state == "OPEN":
                opened_until = float(row["opened_until"] or now)
                if now < opened_until:
                    raise CircuitOpenError(provider_id, "OPEN", opened_until)
                state = "HALF_OPEN"
                db.execute(
                    "UPDATE ufdis_provider_circuits SET state='HALF_OPEN',probe_in_flight=1,updated_at=? "
                    "WHERE provider_id=?", (now, provider_id),
                )
                self._event(db, provider_id, now, "recovery_probe_started", state, failures)
                db.commit()
                return state
            if state == "HALF_OPEN":
                if int(row["probe_in_flight"]):
                    raise CircuitOpenError(provider_id, "HALF_OPEN", row["opened_until"])
                db.execute(
                    "UPDATE ufdis_provider_circuits SET probe_in_flight=1,updated_at=? WHERE provider_id=?",
                    (now, provider_id),
                )
                self._event(db, provider_id, now, "recovery_probe_started", state, failures)
                db.commit()
                return state
            db.commit()
            return "CLOSED"
        except Exception:
            db.rollback()
            raise
        finally:
            db.close()

    def record_success(self, provider_id: str) -> None:
        now = self.clock()
        with self._session() as db:
            db.execute("BEGIN IMMEDIATE")
            row = db.execute(
                "SELECT failure_count,state FROM ufdis_provider_circuits WHERE provider_id=?",
                (provider_id,),
            ).fetchone()
            failures = int(row["failure_count"]) if row else 0
            db.execute(
                "INSERT INTO ufdis_provider_circuits "
                "(provider_id,state,failure_count,opened_until,probe_in_flight,last_error,updated_at) "
                "VALUES (?,'CLOSED',0,NULL,0,NULL,?) ON CONFLICT(provider_id) DO UPDATE SET "
                "state='CLOSED',failure_count=0,opened_until=NULL,probe_in_flight=0,last_error=NULL,updated_at=excluded.updated_at",
                (provider_id, now),
            )
            self._event(db, provider_id, now, "request_succeeded", "CLOSED", 0)
            db.commit()

    def record_failure(self, provider_id: str, *, threshold: int,
                       recovery_timeout_seconds: float, error: str) -> None:
        now = self.clock()
        with self._session() as db:
            db.execute("BEGIN IMMEDIATE")
            row = db.execute(
                "SELECT state,failure_count FROM ufdis_provider_circuits WHERE provider_id=?",
                (provider_id,),
            ).fetchone()
            state = str(row["state"]) if row else "CLOSED"
            failures = (int(row["failure_count"]) if row else 0) + 1
            opened = state == "HALF_OPEN" or failures >= threshold
            next_state = "OPEN" if opened else "CLOSED"
            opened_until = now + recovery_timeout_seconds if opened else None
            db.execute(
                "INSERT INTO ufdis_provider_circuits "
                "(provider_id,state,failure_count,opened_until,probe_in_flight,last_error,updated_at) "
                "VALUES (?,?,?,?,0,?,?) ON CONFLICT(provider_id) DO UPDATE SET "
                "state=excluded.state,failure_count=excluded.failure_count,opened_until=excluded.opened_until,"
                "probe_in_flight=0,last_error=excluded.last_error,updated_at=excluded.updated_at",
                (provider_id, next_state, failures, opened_until, error, now),
            )
            self._event(db, provider_id, now, "circuit_opened" if opened else "request_failed",
                        next_state, failures, error)
            db.commit()

    def release_cancelled_probe(self, provider_id: str) -> None:
        """Release a half-open probe slot when its coroutine is cancelled."""
        now = self.clock()
        with self._session() as db:
            db.execute("BEGIN IMMEDIATE")
            row = db.execute(
                "SELECT state,failure_count,probe_in_flight FROM ufdis_provider_circuits WHERE provider_id=?",
                (provider_id,),
            ).fetchone()
            if row and row["state"] == "HALF_OPEN" and int(row["probe_in_flight"]):
                db.execute(
                    "UPDATE ufdis_provider_circuits SET probe_in_flight=0,updated_at=? WHERE provider_id=?",
                    (now, provider_id),
                )
                self._event(db, provider_id, now, "recovery_probe_cancelled",
                            "HALF_OPEN", int(row["failure_count"]))
            db.commit()

    def list_events(self, provider_id: str) -> list[dict[str, Any]]:
        with self._session() as db:
            rows = db.execute(
                "SELECT * FROM ufdis_provider_circuit_events WHERE provider_id=? ORDER BY event_id",
                (provider_id,),
            ).fetchall()
            return [dict(row) for row in rows]

    def get_state(self, provider_id: str) -> dict[str, Any] | None:
        with self._session() as db:
            row = db.execute(
                "SELECT * FROM ufdis_provider_circuits WHERE provider_id=?", (provider_id,)
            ).fetchone()
            return None if row is None else dict(row)


class CircuitBreakerSearchProvider:
    """Circuit-breaker decorator; quota/configuration blocks do not count as provider faults."""

    def __init__(self, provider: Any, ledger: SQLiteCircuitBreakerLedger,
                 policy: CircuitBreakerPolicy):
        self.provider = provider
        self.provider_id = provider.provider_id
        self.ledger = ledger
        self.policy = policy

    async def search(self, query: DiscoveryQuery, *, limit: int = 10) -> Sequence[SearchHit]:
        await asyncio.to_thread(self.ledger.acquire, self.provider_id)
        try:
            result = await self.provider.search(query, limit=limit)
        except asyncio.CancelledError:
            await asyncio.to_thread(self.ledger.release_cancelled_probe, self.provider_id)
            raise
        except (QuotaLimitExceeded, SearchProviderConfigurationError):
            raise
        except Exception as exc:
            await asyncio.to_thread(
                self.ledger.record_failure, self.provider_id,
                threshold=self.policy.failure_threshold,
                recovery_timeout_seconds=self.policy.recovery_timeout_seconds,
                error=type(exc).__name__,
            )
            raise
        await asyncio.to_thread(self.ledger.record_success, self.provider_id)
        return result
