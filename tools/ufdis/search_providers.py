"""Brave Search API provider adapter for UFDIS discovery.

The adapter performs search only. It never opens result URLs or approves sources.
Credentials are supplied through BRAVE_SEARCH_API_KEY or explicit injection.
"""
from __future__ import annotations

import asyncio
import json
import os
from datetime import datetime, timezone
from email.utils import parsedate_to_datetime
from typing import Awaitable, Callable, Protocol, Sequence
from urllib.error import HTTPError, URLError
from urllib.parse import urlencode
from urllib.request import Request, urlopen

from tools.ufdis.discovery import DiscoveryQuery, SearchHit


class SearchProviderConfigurationError(RuntimeError):
    pass


class SearchProviderRequestError(RuntimeError):
    def __init__(self, message: str, *, retryable: bool = False, status_code: int | None = None,
                 retry_after_seconds: float | None = None):
        super().__init__(message)
        self.retryable = retryable
        self.status_code = status_code
        self.retry_after_seconds = retry_after_seconds


class JsonHttpTransport(Protocol):
    async def get_json(self, url: str, *, headers: dict[str, str], timeout: float) -> dict:
        ...


class UrllibJsonTransport:
    async def get_json(self, url: str, *, headers: dict[str, str], timeout: float) -> dict:
        return await asyncio.to_thread(self._get_json, url, headers, timeout)

    @staticmethod
    def _get_json(url: str, headers: dict[str, str], timeout: float) -> dict:
        request = Request(url, headers=headers, method="GET")
        try:
            with urlopen(request, timeout=timeout) as response:
                payload = response.read()
        except HTTPError as exc:
            retryable = exc.code == 429 or 500 <= exc.code < 600
            retry_after = None
            raw_retry_after = exc.headers.get("Retry-After") if exc.headers else None
            if raw_retry_after:
                try:
                    retry_after = max(0.0, float(raw_retry_after))
                except ValueError:
                    try:
                        retry_at = parsedate_to_datetime(raw_retry_after)
                        if retry_at.tzinfo is None:
                            retry_at = retry_at.replace(tzinfo=timezone.utc)
                        retry_after = max(0.0, (retry_at - datetime.now(timezone.utc)).total_seconds())
                    except (TypeError, ValueError, OverflowError):
                        retry_after = None
            raise SearchProviderRequestError(
                f"brave_search_http_{exc.code}", retryable=retryable,
                status_code=exc.code, retry_after_seconds=retry_after,
            ) from exc
        except (URLError, TimeoutError) as exc:
            raise SearchProviderRequestError("brave_search_transport_error", retryable=True) from exc
        try:
            decoded = json.loads(payload.decode("utf-8"))
        except (UnicodeDecodeError, json.JSONDecodeError) as exc:
            raise SearchProviderRequestError("brave_search_invalid_json") from exc
        if not isinstance(decoded, dict):
            raise SearchProviderRequestError("brave_search_unexpected_payload")
        return decoded


class BraveSearchProvider:
    provider_id = "brave.search"

    def __init__(self, api_key: str | None = None, *, transport: JsonHttpTransport | None = None,
                 timeout: float = 15.0, result_limit: int = 10) -> None:
        self.api_key = api_key or os.environ.get("BRAVE_SEARCH_API_KEY")
        self.transport = transport or UrllibJsonTransport()
        if timeout <= 0 or result_limit < 1:
            raise ValueError("provider_limits_must_be_positive")
        self.timeout = timeout
        self.result_limit = min(result_limit, 20)

    async def search(self, query: DiscoveryQuery, *, limit: int = 10) -> list[SearchHit]:
        if not self.api_key:
            raise SearchProviderConfigurationError("BRAVE_SEARCH_API_KEY_not_configured")
        count = min(max(1, limit), self.result_limit)
        params = {"q": query.text, "count": str(count)}
        if query.language and len(query.language) == 2 and query.language.isalpha():
            params["search_lang"] = query.language.lower()
        url = "https://api.search.brave.com/res/v1/web/search?" + urlencode(params)
        payload = await self.transport.get_json(
            url,
            headers={"Accept": "application/json", "X-Subscription-Token": self.api_key},
            timeout=self.timeout,
        )
        web = payload.get("web", {})
        results = web.get("results", []) if isinstance(web, dict) else []
        if not isinstance(results, list):
            raise SearchProviderRequestError("brave_search_results_not_a_list")
        hits: list[SearchHit] = []
        for item in results[:count]:
            if not isinstance(item, dict):
                continue
            title, result_url = item.get("title"), item.get("url")
            if not isinstance(title, str) or not isinstance(result_url, str):
                continue
            profile = item.get("profile", {})
            publisher = profile.get("long_name") if isinstance(profile, dict) else None
            published = item.get("page_age") or item.get("age")
            hits.append(SearchHit(
                title=title,
                url=result_url,
                snippet=item.get("description", "") if isinstance(item.get("description", ""), str) else "",
                publisher_hint=publisher if isinstance(publisher, str) else None,
                published_at=published if isinstance(published, str) else None,
            ))
        return hits


class RetryPolicySearchProvider:
    """Bounded retry decorator for transient provider failures; no retries for policy/config errors."""

    def __init__(self, provider, *, max_retries: int = 3, backoff_base_seconds: float = 0.5,
                 max_retry_delay_seconds: float = 15.0,
                 sleep: Callable[[float], Awaitable[None]] = asyncio.sleep) -> None:
        if max_retries < 0 or backoff_base_seconds < 0 or max_retry_delay_seconds < 0:
            raise ValueError("retry_configuration_invalid")
        self.provider = provider
        self.provider_id = provider.provider_id
        self.max_retries = max_retries
        self.backoff_base_seconds = backoff_base_seconds
        self.max_retry_delay_seconds = max_retry_delay_seconds
        self.sleep = sleep

    async def search(self, query: DiscoveryQuery, *, limit: int = 10) -> Sequence[SearchHit]:
        for retry_index in range(self.max_retries + 1):
            try:
                return await self.provider.search(query, limit=limit)
            except SearchProviderRequestError as exc:
                if not exc.retryable or retry_index >= self.max_retries:
                    raise
                delay = exc.retry_after_seconds
                if delay is None:
                    delay = self.backoff_base_seconds * (2 ** retry_index)
                await self.sleep(min(max(0.0, delay), self.max_retry_delay_seconds))
        raise AssertionError("unreachable_retry_state")
