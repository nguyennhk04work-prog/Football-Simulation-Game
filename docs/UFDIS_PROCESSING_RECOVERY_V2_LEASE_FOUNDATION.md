# UFDIS Processing Recovery V2 — Durable Lease & Fencing Foundation

## Scope
This change introduces a durable, single-host SQLite lease authority for processing workers. It is a prerequisite for safe recovery of a process that may still be running after its lease expires. It does not yet wire the lease into `RunLifecycleProcessingManager` or make parsing automatically recoverable.

## Lease protocol
- A worker claims a lease for one run using a non-empty run ID and worker ID.
- An unexpired lease rejects competing workers.
- Expired leases may be reclaimed. Reclaim increments a monotonically increasing generation.
- A random per-acquisition token and generation identify the current owner.
- Renew, assert-owner and release operations require the exact worker, token and generation, and reject expired leases.
- Release preserves a tombstone row (expiry set to zero), so a later acquisition cannot reset the generation.
- SQLite `BEGIN IMMEDIATE` serializes competing claims on the same database.

## Fencing contract
Lease expiry is not proof that the old process stopped. A reclaimed lease fences the old worker because its token/generation no longer matches. Any worker that performs a protected state transition or publication must assert the current lease in the same transaction as that protected write, or pass the generation into an equivalent compare-and-swap guard. Calling `assert_owner` separately before an unrelated write is not an atomic fence and is insufficient for a production integration.

## Validation
Synthetic tests cover:
- active lease blocks a second worker;
- current owner renews without changing generation;
- expired lease can be reclaimed by a new worker with a higher generation;
- stale owner cannot assert, renew or release;
- release preserves the generation tombstone.

## Explicit limitations
- Local SQLite / single-host coordination only; no multi-host lease authority.
- The lease store is not yet integrated with parsing lifecycle transitions, artifact publication, review completion or background heartbeat.
- No proof of process death is inferred from expiry.
- No automatic retry/reacquisition is enabled.
- Existing PR78 review artifact integrity checks remain unchanged.
- No live source acquisition, source approval, claim/entity approval, canonicalization or PSCIS export.
