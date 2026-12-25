"""Governed sequential multi-provider fallback for UFDIS discovery."""
from __future__ import annotations

import sqlite3
import time
from contextlib import contextmanager
from dataclasses import dataclass
from pathlib import Path
from typing import Any, Callable, Sequence

from .circuit_breaker import CircuitOpenError, CircuitBreakerSearchProvider
from .discovery import DiscoveryQuery, SearchHit
from .provider_quota import QuotaGovernedSearchProvider, QuotaLimitExceeded
from .search_providers import (
    RetryPolicySearchProvider, SearchProviderConfigurationError, SearchProviderRequestError,
)


class AllProvidersFailed(RuntimeError):
    def __init__(self, provider_id: str, failures: list[tuple[str, str]]):
        self.provider_id = provider_id
        self.failures = tuple(failures)
        super().__init__(f"all_fallback_providers_failed:{provider_id}:{len(failures)}")


class SQLiteFallbackEventLedger:
    """Append-only audit of provider selection, fallback and terminal outcomes."""

    def __init__(self, database_path: str | Path, *, clock: Callable[[], float] = time.time):
        self.database_path = str(database_path)
        self.clock = clock
        Path(self.database_path).parent.mkdir(parents=True, exist_ok=True)
        with self._session() as db:
            db.execute("""
                CREATE TABLE IF NOT EXISTS ufdis_provider_fallback_events (
                    event_id INTEGER PRIMARY KEY AUTOINCREMENT,
                    occurred_at REAL NOT NULL,
                    logical_provider_id TEXT NOT NULL,
                    provider_id TEXT NOT NULL,
                    query_id TEXT NOT NULL,
                    event_type TEXT NOT NULL,
                    detail TEXT
                )
            """)
            db.execute("CREATE INDEX IF NOT EXISTS idx_ufdis_fallback_query "
                       "ON ufdis_provider_fallback_events(logical_provider_id, query_id, event_id)")

    def _connect(self):
        db = sqlite3.connect(self.database_path, timeout=30, isolation_level=None)
        db.row_factory = sqlite3.Row
        db.execute("PRAGMA busy_timeout=30000")
        return db

    @contextmanager
    def _session(self):
        db = self._connect()
        try:
            yield db
        finally:
            db.close()

    def record(self, logical_provider_id: str, provider_id: str, query_id: str,
               event_type: str, detail: str | None = None) -> None:
        with self._session() as db:
            db.execute(
                "INSERT INTO ufdis_provider_fallback_events "
                "(occurred_at,logical_provider_id,provider_id,query_id,event_type,detail) "
                "VALUES (?,?,?,?,?,?)",
                (self.clock(), logical_provider_id, provider_id, query_id, event_type, detail),
            )

    def list_events(self, logical_provider_id: str, query_id: str | None = None) -> list[dict[str, Any]]:
        with self._session() as db:
            if query_id is None:
                rows = db.execute(
                    "SELECT * FROM ufdis_provider_fallback_events "
                    "WHERE logical_provider_id=? ORDER BY event_id", (logical_provider_id,),
                ).fetchall()
            else:
                rows = db.execute(
                    "SELECT * FROM ufdis_provider_fallback_events "
                    "WHERE logical_provider_id=? AND query_id=? ORDER BY event_id",
                    (logical_provider_id, query_id),
                ).fetchall()
            return [dict(row) for row in rows]


def _governance_layers(provider: Any) -> set[type]:
    layers: set[type] = set()
    current = provider
    visited: set[int] = set()
    while id(current) not in visited:
        visited.add(id(current))
        layers.add(type(current))
        nested = getattr(current, "provider", None)
        if nested is None:
            break
        current = nested
    return layers


def _fallback_eligible(error: Exception) -> bool:
    if isinstance(error, (QuotaLimitExceeded, CircuitOpenError, SearchProviderConfigurationError)):
        return True
    return isinstance(error, SearchProviderRequestError) and error.retryable


@dataclass(frozen=True)
class FallbackSearchResult:
    hits: Sequence[SearchHit]
    selected_provider_id: str
    attempted_provider_ids: tuple[str, ...]
    failed_provider_attempts: tuple[tuple[str, str], ...] = ()


class FallbackSearchProvider:
    """Try providers in explicit priority order; each must have quota and breaker guards."""

    provider_id = "ufdis.fallback"

    def __init__(self, providers: Sequence[Any], ledger: SQLiteFallbackEventLedger,
                 *, provider_id: str = "ufdis.fallback") -> None:
        if not providers:
            raise ValueError("fallback_provider_list_must_not_be_empty")
        ids = [provider.provider_id for provider in providers]
        if len(set(ids)) != len(ids):
            raise ValueError("fallback_provider_ids_must_be_unique")
        for provider in providers:
            layers = _governance_layers(provider)
            if QuotaGovernedSearchProvider not in layers:
                raise ValueError(f"fallback_provider_missing_quota_guard:{provider.provider_id}")
            if CircuitBreakerSearchProvider not in layers:
                raise ValueError(f"fallback_provider_missing_circuit_breaker:{provider.provider_id}")
        self.providers = tuple(providers)
        self.ledger = ledger
        self.provider_id = provider_id

    async def search_with_provenance(self, query: DiscoveryQuery, *,
                                     limit: int = 10) -> FallbackSearchResult:
        failures: list[tuple[str, str]] = []
        attempted: list[str] = []
        for index, provider in enumerate(self.providers):
            provider_id = provider.provider_id
            attempted.append(provider_id)
            self.ledger.record(self.provider_id, provider_id, query.query_id, "attempt_started")
            try:
                hits = await provider.search(query, limit=limit)
            except Exception as exc:
                self.ledger.record(
                    self.provider_id, provider_id, query.query_id, "attempt_failed",
                    type(exc).__name__,
                )
                failures.append((provider_id, type(exc).__name__))
                if not _fallback_eligible(exc):
                    raise
                if index + 1 < len(self.providers):
                    self.ledger.record(
                        self.provider_id, provider_id, query.query_id, "fallback_selected",
                        self.providers[index + 1].provider_id,
                    )
                    continue
                raise AllProvidersFailed(self.provider_id, failures) from exc
            self.ledger.record(self.provider_id, provider_id, query.query_id, "succeeded")
            return FallbackSearchResult(tuple(hits), provider_id, tuple(attempted), tuple(failures))
        raise AllProvidersFailed(self.provider_id, failures)

    async def search(self, query: DiscoveryQuery, *, limit: int = 10) -> Sequence[SearchHit]:
        result = await self.search_with_provenance(query, limit=limit)
        return list(result.hits)
