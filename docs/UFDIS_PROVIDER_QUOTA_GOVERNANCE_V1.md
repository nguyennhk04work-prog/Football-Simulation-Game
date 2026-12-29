# UFDIS Provider Quota and Rate-Limit Governance v1

## Purpose

Add a persistent, provider-isolated budget and cooldown gate around search-provider calls. This is a request-governance layer; it does not discover sources, fetch result URLs, verify claims, or approve collection.

## Components

- `tools/ufdis/provider_quota.py`
  - `ProviderQuotaPolicy`: optional per-minute, per-UTC-day and per-UTC-month request budgets.
  - `SQLiteProviderQuotaLedger`: durable attempt ledger and provider cooldown state.
  - `QuotaGovernedSearchProvider`: decorator that reserves quota before delegating to a provider.
  - `QuotaLimitExceeded`: explicit local policy block, not a provider HTTP failure.
- `tools/ufdis/tests/test_provider_quota.py`: synthetic tests only.

## Enforcement semantics

1. Every outbound provider call must first obtain a quota reservation.
2. SQLite `BEGIN IMMEDIATE` serializes reservation decisions across concurrent callers sharing the same database.
3. Reservations count attempts, including failed provider requests; retries consume additional budget because each retry is a separate outbound request.
4. Budgets are isolated by provider ID. UTC day/month boundaries are deterministic; minute limits use a rolling 60-second window.
5. Provider 429 responses persist a shared cooldown. A positive Retry-After also persists a cooldown for other retryable statuses.
6. Cooldown state survives process/ledger reconstruction when the same database is used.
7. A quota block or accounting/database error prevents the underlying provider call. The gate is fail-closed.
8. No quota policy is silently assumed. Callers must explicitly configure budgets; omitted limits mean unlimited for that window, while cooldown and durable attempt recording remain active.

## Integration

Wrap the provider at injection time, then optionally apply bounded retry around the quota gate so each retry is charged:

```python
from tools.ufdis.provider_quota import (
    ProviderQuotaPolicy, QuotaGovernedSearchProvider, SQLiteProviderQuotaLedger,
)
from tools.ufdis.search_providers import BraveSearchProvider, RetryPolicySearchProvider

ledger = SQLiteProviderQuotaLedger("state/ufdis-provider-quotas.sqlite3")
governed = QuotaGovernedSearchProvider(
    BraveSearchProvider(),
    ledger,
    ProviderQuotaPolicy(requests_per_minute=10, requests_per_day=500,
                        requests_per_month=10000),
)
provider = RetryPolicySearchProvider(governed, max_retries=2)
```

The retry wrapper must be outside the quota wrapper. This ensures each real retry is separately reserved and accounted. Do not put quota governance outside the retry wrapper, which would charge only once for multiple network requests.

## Storage and deployment limits

- SQLite is appropriate for a single-host/local runtime and serializes writers; it is not a distributed multi-host quota authority.
- All workers that share a provider credential must share one transactional ledger. Separate local databases can overspend the same upstream quota.
- The schema retains individual attempts for auditability and currently does not prune history automatically.
- Quota window policies are configured in application code; this increment does not create a remote policy control plane.
- This increment does not provide provider-specific plan discovery or infer Brave subscription quotas.
- No live API key, live provider request, or external search spend is used by its tests.

## Operational safety

- Store API credentials outside source control.
- Configure conservative limits only after reviewing the provider's current plan, terms and rate-limit rules.
- Monitor quota blocks and 429 cooldowns before enabling scheduled/bulk discovery.
- Source discovery results remain candidate leads; source authority/access approval remains a separate human-governed workflow.
