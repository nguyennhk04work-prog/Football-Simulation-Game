# UFDIS Search Provider Integration v1

## Implemented provider

`tools/ufdis/search_providers.py` provides a Brave Search API adapter implementing the existing `SearchProvider` protocol.

- Provider ID: `brave.search`.
- Endpoint is fixed to the Brave Web Search API HTTPS endpoint.
- Credential: `BRAVE_SEARCH_API_KEY` environment variable, or explicit constructor injection for controlled tests.
- Search request includes query text, bounded result count and supported two-letter search language.
- Result mapping preserves title, URL, snippet, publisher hint and provider publication-age field as an observation.
- Result URLs are not fetched by this adapter.
- Provider transport classifies HTTP 429 and 5xx as retryable; other HTTP errors are not retryable.
- No API key is written to logs or persisted in candidate observations.

## Integration

The provider can be injected into `SourceDiscoveryEngine` alongside other implementations. Provider concurrency is bounded by the engine. Search results are passed to candidate intake, where URL policy and candidate-only governance remain in force.

## Operational prerequisites

1. Obtain a valid Brave Search API subscription and key independently.
2. Store the key in the runtime secret manager or `BRAVE_SEARCH_API_KEY`; never commit it.
3. Review provider terms, pricing, quotas and permitted use before enabling scheduled/bulk discovery.
4. Configure bounded query batches and provider concurrency.
5. Monitor provider failures and quota responses.

## Limitations

- This implementation has not been run against a live Brave account.
- No credentials are included in the repository.
- No live search or real football data collection is claimed.
- Provider retry scheduling, quota accounting, cross-provider fallback and durable discovery run ledger remain future work.
- Brave's result age field is preserved as provider metadata; it is not treated as an independently verified publication timestamp.
- Provider results remain source leads, not claim evidence or source approval.
