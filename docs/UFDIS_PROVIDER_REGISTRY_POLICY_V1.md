# UFDIS Provider Registry & Policy V1

## Purpose
Provider-neutral, immutable configuration contract for provider identity, eligibility, capability coverage, priority, concurrency and result limits.

## Policy model
Each ProviderPolicy declares stable provider ID, enabled state, integer priority (lower first), capability allow-lists for countries, competitions, seasons, entity types, claim types and languages, concurrency/result limits, and optional references to separately governed quota and circuit profiles.

An empty capability set means unrestricted for that dimension. A non-empty set is an allow-list. Missing query dimensions do not disqualify a provider.

## Registry behavior
- Duplicate provider IDs are rejected.
- Invalid limits and blank policy references are rejected.
- Runtime provider IDs must have registry entries.
- Eligible providers are returned in deterministic priority/provider-ID order.
- Export is deterministic JSON-compatible data, schemaVersion 1.0.0.

## Governance boundaries
The registry is configuration only. It does not create adapters or credentials, infer API coverage, verify claims, approve publishers or collection, change SourceRegistry lifecycle, or override quota/circuit enforcement. Quota and circuit references are identifiers only; runtime wrappers remain explicitly constructed and governed.

## Rollout
Populate capabilities only from provider documentation and reviewed evidence. Empty capability sets must not be interpreted as proof of broad real-world coverage. Keep unverified real providers disabled.
