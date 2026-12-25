# UFDIS Multi-Provider Fallback V1

## Components

- `tools/ufdis/fallback.py`
  - `FallbackSearchProvider`: deterministic sequential fallback router.
  - `SQLiteFallbackEventLedger`: durable per-query provider attempt/fallback audit.
  - `AllProvidersFailed`: aggregate terminal failure.
- `tools/ufdis/tests/test_fallback.py`: synthetic routing tests.

## Safety contract

1. Provider order is explicit and deterministic; no ungrounded ranking is inferred.
2. Every configured provider chain must contain both `QuotaGovernedSearchProvider` and `CircuitBreakerSearchProvider`. Construction fails if either guard is absent.
3. Fallback is permitted for local quota exhaustion, open circuits, missing provider configuration, and retryable transport/upstream errors.
4. Permanent provider errors are surfaced immediately; they do not fan out across other providers.
5. Each provider enforces its own quota and circuit state. Fallback does not bypass either.
6. Every provider attempt, failure, fallback selection and success is written to a durable event ledger.
7. The router returns the first successful provider result; it does not merge result sets across providers.
8. Provider failures are isolated to the query; no source approval or candidate canonicalization is performed here.

## Recommended wrapper order

For each provider, construct:

`RetryPolicySearchProvider(CircuitBreakerSearchProvider(QuotaGovernedSearchProvider(raw_provider, ...), ...), ...)`

Then pass those guarded chains in priority order to `FallbackSearchProvider`.

A retry re-enters the circuit and quota gates. An open circuit terminates retries and allows the outer fallback router to proceed to the next provider.

## Limits

- Sequential fallback adds latency when earlier providers fail.
- SQLite ledgers are single-host/shared-file coordination, not distributed infrastructure.
- Provider ordering and policy remain application configuration.
- No live provider calls, credentials or API spend are used by tests.
