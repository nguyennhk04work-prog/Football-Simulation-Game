# UFDIS Multi-Provider Fallback and Circuit Breaker V1

## Scope

This increment implements a persistent provider circuit breaker. It is intentionally separate from provider selection/fallback orchestration, source discovery, source approval and acquisition. It does not fetch candidate URLs or alter SourceRegistry.

## Components

- `tools/ufdis/circuit_breaker.py`
  - `CircuitBreakerPolicy`: failure threshold and recovery timeout.
  - `SQLiteCircuitBreakerLedger`: durable provider state and append-only transition/request events.
  - `CircuitBreakerSearchProvider`: decorator enforcing circuit state.
  - `CircuitOpenError`: local gate rejection.
- `tools/ufdis/tests/test_circuit_breaker.py`: synthetic behavior tests.

## State machine

- CLOSED: calls are permitted. Success resets consecutive failures; failures increment the counter.
- OPEN: calls are rejected until the recovery timeout expires.
- HALF_OPEN: after timeout, exactly one concurrent probe is admitted. Other callers are rejected while the probe is in flight.
- A successful probe returns to CLOSED and resets the failure count.
- A failed probe returns to OPEN and starts a new recovery timeout.

State transitions use SQLite `BEGIN IMMEDIATE`, so callers sharing the same ledger serialize probe admission and failure updates.

## Failure classification

- Provider request/runtime failures count toward the circuit threshold.
- `QuotaLimitExceeded` and `SearchProviderConfigurationError` are local policy/configuration conditions and do not poison provider health.
- Circuit and quota storage failures fail closed: the underlying provider is not called unless the gate successfully grants admission.

## Required decorator order

```python
retrying = RetryPolicySearchProvider(
    CircuitBreakerSearchProvider(
        QuotaGovernedSearchProvider(provider, quota_ledger, quota_policy),
        circuit_ledger,
        CircuitBreakerPolicy(failure_threshold=5, recovery_timeout_seconds=60),
    ),
    max_retries=2,
)
```

Each retry re-enters the circuit gate and quota gate. Once the circuit opens, `CircuitOpenError` aborts further retries. Quota exhaustion does not count as an upstream provider failure.

## Limits

- SQLite is a single-host/shared-file coordination mechanism, not a distributed database service.
- All workers sharing a provider credential must share both quota and circuit ledgers.
- This increment supplies circuit state but not a multi-provider routing policy or automatic provider ranking.
- No live API keys, network requests or external API spend are used in tests.
