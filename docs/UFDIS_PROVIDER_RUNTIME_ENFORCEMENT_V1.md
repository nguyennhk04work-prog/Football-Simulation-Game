# UFDIS Provider Runtime Enforcement V1

## Runtime construction
`ProviderRuntimeFactory` consumes a validated ProviderRegistry plus explicit SQLite quota/circuit/fallback ledgers and profile maps. Every enabled provider must resolve both its quotaProfileId and circuitPolicyId before any runtime stack can be constructed.

## Enforcement stack
Raw provider → QuotaGovernedSearchProvider → CircuitBreakerSearchProvider → ProviderConcurrencyLimit → FallbackSearchProvider.

- Quota policy is applied by the durable quota ledger before outbound search.
- Circuit policy is applied by the persistent breaker.
- maxConcurrency is enforced by a per-provider asyncio semaphore around the governed call.
- resultLimit clamps the requested limit before provider invocation and truncates returned hits defensively.
- Fallback provider order follows registry priority.
- Runtime construction requires an exact match between enabled registry providers and supplied raw providers. Missing, extra, disabled or duplicate providers fail closed.

## Policy binding
quotaProfileId and circuitPolicyId are references, not decorative metadata. Missing references, unresolved IDs and invalid profile objects prevent factory initialization or provider construction. No quota or circuit defaults are silently inferred from vendor plans.

## Limits
Concurrency is process-local asyncio state. Quota and circuit ledgers are durable SQLite state shared by workers using the same database file. SQLite is a single-host deployment foundation, not a distributed database. The factory does not make live calls or acquire credentials.

## Tests
Synthetic tests verify quota enforcement, per-provider concurrency, result-limit clamp/truncation, exact runtime provider set, unresolved profile fail-closed behavior and governed fallback construction.
