"""Provider-neutral discovery planning and source-candidate intake.

Search observations are leads only. This module never approves a source or fetches
candidate URLs; access review and the governed acquisition adapter remain separate.
"""
from __future__ import annotations

import asyncio
import hashlib
import json
import re
import sqlite3
from contextlib import contextmanager
from dataclasses import asdict, dataclass
from datetime import datetime, timezone
from typing import Protocol, Sequence
from urllib.parse import parse_qsl, urlencode, urlsplit, urlunsplit


def utc_now() -> str:
    return datetime.now(timezone.utc).isoformat(timespec="seconds").replace("+00:00", "Z")


def _stable_id(prefix: str, value: str, length: int = 20) -> str:
    return f"{prefix}-{hashlib.sha256(value.encode('utf-8')).hexdigest()[:length]}"


@dataclass(frozen=True)
class DiscoveryScope:
    countries: tuple[str, ...] = ()
    competitions: tuple[str, ...] = ()
    seasons: tuple[str, ...] = ()
    entity_types: tuple[str, ...] = ("player", "club", "manager")
    claim_types: tuple[str, ...] = ("competition_participation", "squad_list_membership")
    source_preferences: tuple[str, ...] = ("official league", "federation", "club", "statistics provider")
    language: str = "en"


@dataclass(frozen=True)
class DiscoveryQuery:
    query_id: str
    text: str
    country: str | None
    competition: str | None
    season: str | None
    entity_type: str
    claim_type: str
    language: str


@dataclass(frozen=True)
class SearchHit:
    title: str
    url: str
    snippet: str = ""
    publisher_hint: str | None = None
    published_at: str | None = None


class SearchProvider(Protocol):
    provider_id: str

    async def search(self, query: DiscoveryQuery, *, limit: int = 10) -> Sequence[SearchHit]:
        """Return search observations; do not fetch or crawl hit URLs."""


class DiscoveryQueryPlanner:
    """Build deterministic, bounded query batches from an explicit football scope."""

    def __init__(self, *, max_queries: int = 500) -> None:
        if max_queries < 1:
            raise ValueError("max_queries_must_be_positive")
        self.max_queries = max_queries

    def plan(self, scope: DiscoveryScope) -> list[DiscoveryQuery]:
        dimensions = [
            scope.countries or (None,),
            scope.competitions or (None,),
            scope.seasons or (None,),
            scope.entity_types,
            scope.claim_types,
        ]
        queries: list[DiscoveryQuery] = []
        for country in dimensions[0]:
            for competition in dimensions[1]:
                for season in dimensions[2]:
                    for entity_type in dimensions[3]:
                        for claim_type in dimensions[4]:
                            context = " ".join(x for x in (country, competition, season) if x)
                            preferences = " OR ".join(scope.source_preferences)
                            text = " ".join(x for x in (
                                context, entity_type, claim_type.replace("_", " "),
                                "official source", preferences,
                            ) if x).strip()
                            identity = json.dumps({
                                "text": text, "country": country, "competition": competition,
                                "season": season, "entityType": entity_type,
                                "claimType": claim_type, "language": scope.language,
                            }, sort_keys=True)
                            queries.append(DiscoveryQuery(
                                query_id=_stable_id("DQ", identity), text=text,
                                country=country, competition=competition, season=season,
                                entity_type=entity_type, claim_type=claim_type,
                                language=scope.language,
                            ))
                            if len(queries) > self.max_queries:
                                raise ValueError("discovery_query_limit_exceeded")
        return queries


def normalize_candidate_url(url: str) -> str:
    """Conservative URL normalization; only HTTPS URLs with a public hostname are accepted."""
    parsed = urlsplit(url.strip())
    if parsed.scheme.lower() != "https" or not parsed.hostname:
        raise ValueError("candidate_url_must_be_https")
    if parsed.username or parsed.password:
        raise ValueError("candidate_url_must_not_contain_credentials")
    host = parsed.hostname.lower().rstrip(".")
    if host in {"localhost"} or host.endswith(".localhost") or host.endswith(".local"):
        raise ValueError("candidate_url_host_not_public")
    try:
        import ipaddress
        address = ipaddress.ip_address(host)
        if not address.is_global:
            raise ValueError("candidate_url_host_not_public")
    except ValueError as exc:
        if str(exc) == "candidate_url_host_not_public":
            raise
        # Non-IP hostnames are allowed; DNS resolution is deliberately not performed.
    query = [(k, v) for k, v in parse_qsl(parsed.query, keep_blank_values=True)
             if not k.lower().startswith("utm_") and k.lower() not in {"fbclid", "gclid"}]
    return urlunsplit(("https", host + (f":{parsed.port}" if parsed.port else ""),
                       parsed.path or "/", urlencode(query, doseq=True), ""))


class SourceCandidateIntake:
    """Durable intake for search observations; candidate records never enter SourceRegistry."""

    def __init__(self, database_path: str) -> None:
        self.database_path = database_path
        with self._connect() as db:
            db.executescript("""
                CREATE TABLE IF NOT EXISTS ufdis_source_candidates (
                    candidate_id TEXT PRIMARY KEY,
                    normalized_url TEXT NOT NULL UNIQUE,
                    title TEXT NOT NULL,
                    publisher_hint TEXT,
                    status TEXT NOT NULL,
                    first_seen_at TEXT NOT NULL,
                    last_seen_at TEXT NOT NULL,
                    evaluation_json TEXT NOT NULL
                );
                CREATE TABLE IF NOT EXISTS ufdis_discovery_observations (
                    observation_id TEXT PRIMARY KEY,
                    candidate_id TEXT NOT NULL,
                    provider_id TEXT NOT NULL,
                    query_id TEXT NOT NULL,
                    query_text TEXT NOT NULL,
                    snippet TEXT NOT NULL,
                    published_at TEXT,
                    observed_at TEXT NOT NULL,
                    UNIQUE(candidate_id, provider_id, query_id),
                    FOREIGN KEY(candidate_id) REFERENCES ufdis_source_candidates(candidate_id)
                );
                CREATE INDEX IF NOT EXISTS idx_ufdis_candidates_status
                    ON ufdis_source_candidates(status);
                CREATE INDEX IF NOT EXISTS idx_ufdis_observations_provider
                    ON ufdis_discovery_observations(provider_id, observed_at);
            """)

    @contextmanager
    def _connect(self):
        db = sqlite3.connect(self.database_path, timeout=30)
        db.row_factory = sqlite3.Row
        db.execute("PRAGMA foreign_keys = ON")
        db.execute("PRAGMA busy_timeout = 30000")
        try:
            yield db
            db.commit()
        except Exception:
            db.rollback()
            raise
        finally:
            db.close()

    async def ingest(self, provider_id: str, query: DiscoveryQuery,
                     hits: Sequence[SearchHit]) -> list[str]:
        return await asyncio.to_thread(self._ingest, provider_id, query, hits)

    def _ingest(self, provider_id: str, query: DiscoveryQuery,
                hits: Sequence[SearchHit]) -> list[str]:
        now = utc_now()
        candidate_ids: list[str] = []
        with self._connect() as db:
            for hit in hits:
                url = normalize_candidate_url(hit.url)
                candidate_id = _stable_id("SC", url)
                evaluation = evaluate_candidate(url, hit.title, hit.publisher_hint)
                db.execute("""
                    INSERT INTO ufdis_source_candidates
                    (candidate_id, normalized_url, title, publisher_hint, status,
                     first_seen_at, last_seen_at, evaluation_json)
                    VALUES (?, ?, ?, ?, 'discovered', ?, ?, ?)
                    ON CONFLICT(normalized_url) DO UPDATE SET
                        last_seen_at = excluded.last_seen_at,
                        title = CASE WHEN ufdis_source_candidates.title = ''
                                     THEN excluded.title ELSE ufdis_source_candidates.title END
                """, (candidate_id, url, hit.title.strip(), hit.publisher_hint,
                      now, now, json.dumps(evaluation, sort_keys=True)))
                row = db.execute("SELECT candidate_id FROM ufdis_source_candidates WHERE normalized_url = ?",
                                 (url,)).fetchone()
                actual_id = str(row["candidate_id"])
                observation_id = _stable_id("OBS", "|".join((actual_id, provider_id, query.query_id)))
                db.execute("""
                    INSERT OR IGNORE INTO ufdis_discovery_observations
                    (observation_id, candidate_id, provider_id, query_id, query_text,
                     snippet, published_at, observed_at)
                    VALUES (?, ?, ?, ?, ?, ?, ?, ?)
                """, (observation_id, actual_id, provider_id, query.query_id,
                      query.text, hit.snippet, hit.published_at, now))
                candidate_ids.append(actual_id)
        return candidate_ids

    async def get_candidate(self, candidate_id: str) -> dict | None:
        return await asyncio.to_thread(self._get_candidate, candidate_id)

    def _get_candidate(self, candidate_id: str) -> dict | None:
        with self._connect() as db:
            row = db.execute("SELECT * FROM ufdis_source_candidates WHERE candidate_id = ?",
                             (candidate_id,)).fetchone()
            if row is None:
                return None
            observations = db.execute(
                "SELECT * FROM ufdis_discovery_observations WHERE candidate_id = ? ORDER BY observed_at",
                (candidate_id,)).fetchall()
        result = dict(row)
        result["evaluation"] = json.loads(result.pop("evaluation_json"))
        result["observations"] = [dict(item) for item in observations]
        return result


def evaluate_candidate(url: str, title: str, publisher_hint: str | None = None) -> dict:
    """Technical triage only; deliberately does not infer authority or approve collection."""
    parsed = urlsplit(url)
    checks = {
        "https": parsed.scheme == "https",
        "title_present": bool(title.strip()),
        "publisher_hint_present": bool(publisher_hint and publisher_hint.strip()),
        "stable_hostname": bool(parsed.hostname and "." in parsed.hostname),
        "terms_reviewed": False,
        "robots_reviewed": False,
        "publisher_identity_verified": False,
        "claim_coverage_verified": False,
    }
    missing = [name for name, passed in checks.items() if not passed]
    return {
        "outcome": "requires_human_access_and_authority_review",
        "checks": checks,
        "missing_or_unverified": missing,
        "authorityClass": "unknown",
        "supportedClaimTypes": [],
        "collectionApproved": False,
    }


class SourceDiscoveryEngine:
    """Run governed search providers with provenance-aware intake and failure isolation."""

    def __init__(self, providers: Sequence[SearchProvider], intake: SourceCandidateIntake,
                 *, per_provider_concurrency: int = 2, result_limit: int = 10,
                 provider_registry=None, provenance_store=None, run_ledger=None) -> None:
        if per_provider_concurrency < 1 or result_limit < 1:
            raise ValueError("discovery_limits_must_be_positive")
        provider_ids = [provider.provider_id for provider in providers]
        if len(set(provider_ids)) != len(provider_ids):
            raise ValueError("discovery_provider_ids_must_be_unique")
        self.providers = tuple(providers)
        self.intake = intake
        self.per_provider_concurrency = per_provider_concurrency
        self.result_limit = result_limit
        self.provider_registry = provider_registry
        self.provenance_store = provenance_store
        self.run_ledger = run_ledger
        if provider_registry is not None:
            runtime_ids = []
            for provider in self.providers:
                children = getattr(provider, "providers", None)
                if children is None:
                    runtime_ids.append(provider.provider_id)
                else:
                    runtime_ids.extend(child.provider_id for child in children)
            provider_registry.validate_runtime_providers(runtime_ids)

    async def discover(self, queries: Sequence[DiscoveryQuery], *, run_id: str | None = None) -> dict:
        if self.provenance_store is not None and not (run_id and run_id.strip()):
            raise ValueError("run_id_required_for_discovery_provenance")
        if self.provenance_store is not None:
            binding = await asyncio.to_thread(self.provenance_store.bind_run, run_id)
            if self.run_ledger is not None and hasattr(self.run_ledger, "update_run_manifest"):
                await self.run_ledger.update_run_manifest(run_id, {
                    "configurationSnapshotId": binding["snapshotId"],
                    "provenanceEnabled": True,
                })
        semaphores = {provider.provider_id: asyncio.Semaphore(self.per_provider_concurrency)
                      for provider in self.providers}
        counts = {
            "queries": len(queries),
            "provider_query_attempts": 0,
            "observations": 0,
            "invalid_results": 0,
            "provider_failures": 0,
            "provider_successes": 0,
            "provider_skips": 0,
            "provider_failures_by_id": {},
            "provider_observations_by_id": {},
        }
        count_lock = asyncio.Lock()

        async def add_metric(key: str, provider_id: str, amount: int = 1) -> None:
            async with count_lock:
                bucket = counts[key]
                bucket[provider_id] = bucket.get(provider_id, 0) + amount

        async def run_one(provider: SearchProvider, query: DiscoveryQuery) -> None:
            async with semaphores[provider.provider_id]:
                provenance_search = getattr(provider, "search_with_provenance", None)
                if callable(provenance_search):
                    result = await provenance_search(query, limit=self.result_limit)
                    hits = result.hits
                    selected_provider_id = result.selected_provider_id
                    attempted_provider_ids = result.attempted_provider_ids
                    failed_provider_attempts = getattr(result, "failed_provider_attempts", ())
                else:
                    hits = await provider.search(query, limit=self.result_limit)
                    selected_provider_id = provider.provider_id
                    attempted_provider_ids = (provider.provider_id,)
                    failed_provider_attempts = ()

            if self.provenance_store is not None:
                failed_by_id = dict(failed_provider_attempts)
                for attempted_id in attempted_provider_ids:
                    is_failed = attempted_id in failed_by_id
                    await self.provenance_store.record_provider_attempt(
                        run_id, attempted_id,
                        "failed" if is_failed else (
                            "succeeded" if attempted_id == selected_provider_id else "attempted"
                        ),
                        query_id=query.query_id,
                        error_code=failed_by_id.get(attempted_id),
                        detail={"selectedProviderId": selected_provider_id,
                                "logicalProviderId": provider.provider_id},
                    )
            async with count_lock:
                counts["provider_query_attempts"] += len(attempted_provider_ids)
                counts["provider_successes"] += 1
            await add_metric("provider_observations_by_id", selected_provider_id, 0)

            accepted = []
            for hit in hits:
                try:
                    normalize_candidate_url(hit.url)
                except (AttributeError, TypeError, ValueError):
                    async with count_lock:
                        counts["invalid_results"] += 1
                    continue
                accepted.append(hit)

            if accepted:
                ids = await self.intake.ingest(selected_provider_id, query, accepted)
                if self.provenance_store is not None:
                    for candidate_id in ids:
                        await self.provenance_store.link_candidate(run_id, candidate_id)
                async with count_lock:
                    counts["observations"] += len(ids)
                await add_metric("provider_observations_by_id", selected_provider_id, len(ids))

        async def isolated(provider: SearchProvider, query: DiscoveryQuery) -> None:
            selected_provider = provider
            if self.provider_registry is not None:
                eligible = self.provider_registry.eligible_provider_ids(query)
                children = getattr(provider, "providers", None)
                if children is not None:
                    selected_children = [child for child in children if child.provider_id in eligible]
                    if not selected_children:
                        async with count_lock:
                            counts["provider_skips"] += 1
                        return
                    if len(selected_children) != len(children):
                        selected_provider = type(provider)(
                            selected_children, provider.ledger, provider_id=provider.provider_id
                        )
                elif provider.provider_id not in eligible:
                    async with count_lock:
                        counts["provider_skips"] += 1
                    return
            try:
                await run_one(selected_provider, query)
            except Exception as exc:
                failures = getattr(exc, "failures", None)
                if self.provenance_store is not None:
                    try:
                        if failures:
                            for failed_provider_id, error_type in failures:
                                await self.provenance_store.record_provider_attempt(
                                    run_id, failed_provider_id, "failed",
                                    query_id=query.query_id, error_code=error_type,
                                    detail={"logicalProviderId": provider.provider_id},
                                )
                        else:
                            await self.provenance_store.record_provider_attempt(
                                run_id, provider.provider_id, "failed",
                                query_id=query.query_id, error_code=type(exc).__name__,
                                detail={"logicalProviderId": provider.provider_id},
                            )
                    except Exception as provenance_error:
                        raise RuntimeError("provenance_persistence_failed") from provenance_error
                async with count_lock:
                    counts["provider_failures"] += 1
                    counts["provider_query_attempts"] += len(failures) if failures else 1
                if failures:
                    for failed_provider_id, _error_type in failures:
                        await add_metric("provider_failures_by_id", failed_provider_id)
                else:
                    await add_metric("provider_failures_by_id", provider.provider_id)

        await asyncio.gather(*(isolated(provider, query)
                               for provider in self.providers for query in queries))
        return counts
