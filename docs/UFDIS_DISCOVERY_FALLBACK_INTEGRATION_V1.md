# UFDIS Discovery Engine – Governed Fallback Integration V1

## Purpose
This increment wires the fallback router into SourceDiscoveryEngine without weakening per-provider quota, circuit, retry, or source-approval boundaries.

## Integration contract
- SourceDiscoveryEngine accepts ordinary SearchProvider implementations and FallbackSearchProvider.
- If a provider exposes `search_with_provenance`, the engine consumes hits, selected provider ID and attempted provider IDs.
- Ordinary providers retain the existing `search` contract.
- Actual attempts are counted for successful and failed fallback chains.
- Observations are ingested under the actual selected provider ID, never the logical router ID.
- AllProvidersFailed exposes provider/error pairs; the engine records per-provider failure metrics while isolating the failed query task.
- Per-provider observations and failures are included in the discovery summary.
- SourceCandidateIntake remains responsible for normalized URL deduplication while retaining distinct provider observations.
- SQLiteFallbackEventLedger remains the detailed routing audit.

## Boundaries
- Discovery does not fetch candidate URLs or approve sources.
- SourceRegistry remains the source approval authority.
- Provider order remains explicit configuration.
- No live network requests or credentials are used by integration tests.

## Metrics
Summary includes query count, actual provider attempts, observations, invalid results, failed/successful logical tasks, failures grouped by provider ID and observations grouped by selected provider ID.
