"""Tests for the Brave Search provider adapter using a synthetic transport."""
from __future__ import annotations

import unittest
from urllib.parse import parse_qs, urlsplit

from tools.ufdis.discovery import DiscoveryQueryPlanner, DiscoveryScope
from tools.ufdis.search_providers import (
    BraveSearchProvider, RetryPolicySearchProvider, SearchProviderConfigurationError, SearchProviderRequestError,
)


class FakeJsonTransport:
    def __init__(self, payload=None, error=None):
        self.payload = payload or {"web": {"results": []}}
        self.error = error
        self.calls = []

    async def get_json(self, url, *, headers, timeout):
        self.calls.append((url, headers, timeout))
        if self.error:
            raise self.error
        return self.payload


class BraveSearchProviderTests(unittest.IsolatedAsyncioTestCase):
    async def test_maps_search_results_without_fetching_result_urls(self):
        transport = FakeJsonTransport({"web": {"results": [{
            "title": "Official league squad",
            "url": "https://league.example/squad",
            "description": "Synthetic result snippet",
            "profile": {"long_name": "Example League"},
            "page_age": "2026-08-01",
        }]}})
        provider = BraveSearchProvider("test-secret", transport=transport)
        query = DiscoveryQueryPlanner().plan(DiscoveryScope(
            countries=("ENG",), competitions=("Example League",), seasons=("SS26",),
            entity_types=("player",), claim_types=("squad_list_membership",)
        ))[0]
        hits = await provider.search(query, limit=5)
        self.assertEqual(len(hits), 1)
        self.assertEqual(hits[0].url, "https://league.example/squad")
        self.assertEqual(hits[0].publisher_hint, "Example League")
        self.assertEqual(len(transport.calls), 1)
        url, headers, _ = transport.calls[0]
        self.assertEqual(urlsplit(url).hostname, "api.search.brave.com")
        self.assertEqual(parse_qs(urlsplit(url).query)["count"], ["5"])
        self.assertEqual(headers["X-Subscription-Token"], "test-secret")

    async def test_missing_api_key_fails_closed(self):
        provider = BraveSearchProvider(api_key="", transport=FakeJsonTransport())
        query = DiscoveryQueryPlanner().plan(DiscoveryScope())[0]
        with self.assertRaises(SearchProviderConfigurationError):
            await provider.search(query)

    async def test_provider_transport_errors_preserve_retryability(self):
        error = SearchProviderRequestError("rate_limited", retryable=True, status_code=429)
        provider = BraveSearchProvider("test-secret", transport=FakeJsonTransport(error=error))
        query = DiscoveryQueryPlanner().plan(DiscoveryScope())[0]
        with self.assertRaises(SearchProviderRequestError) as raised:
            await provider.search(query)
        self.assertTrue(raised.exception.retryable)
        self.assertEqual(raised.exception.status_code, 429)

    async def test_result_limit_is_bounded_by_provider_cap(self):
        transport = FakeJsonTransport({"web": {"results": []}})
        provider = BraveSearchProvider("test-secret", transport=transport, result_limit=50)
        query = DiscoveryQueryPlanner().plan(DiscoveryScope())[0]
        await provider.search(query, limit=100)
        self.assertEqual(parse_qs(urlsplit(transport.calls[0][0]).query)["count"], ["20"])


if __name__ == "__main__":
    unittest.main()


class FlakyProvider:
    provider_id = "synthetic.flaky"

    def __init__(self, outcomes):
        self.outcomes = list(outcomes)
        self.calls = 0

    async def search(self, query, *, limit=10):
        self.calls += 1
        outcome = self.outcomes.pop(0)
        if isinstance(outcome, Exception):
            raise outcome
        return outcome


class RetryPolicyTests(unittest.IsolatedAsyncioTestCase):
    async def test_retries_transient_failure_and_honors_retry_after_with_cap(self):
        provider = FlakyProvider([
            SearchProviderRequestError("rate_limited", retryable=True, status_code=429,
                                       retry_after_seconds=99),
            [],
        ])
        delays = []

        async def fake_sleep(delay):
            delays.append(delay)

        query = DiscoveryQueryPlanner().plan(DiscoveryScope())[0]
        wrapped = RetryPolicySearchProvider(provider, max_retries=2,
            backoff_base_seconds=1, max_retry_delay_seconds=4, sleep=fake_sleep)
        result = await wrapped.search(query)
        self.assertEqual(result, [])
        self.assertEqual(provider.calls, 2)
        self.assertEqual(delays, [4])

    async def test_does_not_retry_permanent_or_configuration_failure(self):
        provider = FlakyProvider([
            SearchProviderRequestError("bad_request", retryable=False, status_code=400),
        ])
        delays = []

        async def fake_sleep(delay):
            delays.append(delay)

        query = DiscoveryQueryPlanner().plan(DiscoveryScope())[0]
        wrapped = RetryPolicySearchProvider(provider, max_retries=3, sleep=fake_sleep)
        with self.assertRaises(SearchProviderRequestError):
            await wrapped.search(query)
        self.assertEqual(provider.calls, 1)
        self.assertEqual(delays, [])

    async def test_exhausts_retry_budget(self):
        provider = FlakyProvider([
            SearchProviderRequestError("temporary", retryable=True),
            SearchProviderRequestError("temporary", retryable=True),
            SearchProviderRequestError("temporary", retryable=True),
        ])
        delays = []

        async def fake_sleep(delay):
            delays.append(delay)

        query = DiscoveryQueryPlanner().plan(DiscoveryScope())[0]
        wrapped = RetryPolicySearchProvider(provider, max_retries=2,
            backoff_base_seconds=0.25, max_retry_delay_seconds=2, sleep=fake_sleep)
        with self.assertRaises(SearchProviderRequestError):
            await wrapped.search(query)
        self.assertEqual(provider.calls, 3)
        self.assertEqual(delays, [0.25, 0.5])
