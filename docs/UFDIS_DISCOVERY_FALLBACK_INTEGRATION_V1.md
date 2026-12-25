# UFDIS Discovery Engine – Governed Fallback Integration V1

## Purpose

This increment wires the previously separate fallback router into the provider-neutral SourceDiscoveryEngine without weakening per-provider quota, circuit, retry, or source-approval boundaries.

## Integration contract

- SourceDiscoveryEngine accepts ordinary SearchProvider implementations and FallbackSearchProvider through the same provider interface.
- When a provider exposes `search_with_provenance`, the engine consumes its structured result:
  - returned hits;
  - actual selected provider ID;
  - actual attempted provider IDs.
- Ordinary providers retain the existing `search` contract.
- The engine increments actual provider attempt counts for fallback chains, rather than counting only the logical router call.
- Search observations are ingested under the actual selected provider ID, never the logical fallback router ID.
- Failed fallback chains expose their provider/error pairs through AllProvidersFailed; the engine records per-provider failure metrics while isolating the query failure.
- Per-provider observations and failure counts are included in the returned discovery summary.
- Candidate URL deduplication remains centralized in SourceCandidateIntake. Multiple providers observing the same normalized URL retain separate observation provenance under one candidate.
- The fallback event ledger remains the detailed event-level audit for attempt order and routing decisions.

## Example

```python
primary = RetryPolicySearchProvider(
    CircuitBreakerSearchProvider(
        QuotaGovernedSearchProvider(primary_adapter, quota_ledger, primary_quota),
        circuit_ledger, primary_circuit_policy,
    ),
    max_retries=2,
)
secondary = RetryPolicySearchProvider(
    CircuitBreakerSearchProvider(
        QuotaGovernedSearchProvider(secondary_adapter, quota_ledger, secondary_quota),
        circuit_ledger, secondary_circuit_policy,
    ),
    max_retries=2,
)
router = FallbackSearchProvider([primary, secondary], fallback_event_ledger)
engine = SourceDiscoveryEngine([router], candidate_intake)
summary = await engine.discover(query_batch)
```

## Boundaries

- Discovery still does not fetch candidate URLs.
- Discovery still does not approve publishers, claims or collection.
- SourceRegistry remains the authority for source approval.
- Provider order remains explicit configuration.
- The engine isolates failure per provider/query task.
- No live network requests or credentials are required by integration tests.

## Metrics

Summary includes:
- query count;
- actual provider query attempts;
- accepted observation count;
- invalid result count;
- failed logical provider/query task count;
- successful logical provider/query task count;
- provider failures grouped by actual provider ID;
- observations grouped by actual selected provider ID.
