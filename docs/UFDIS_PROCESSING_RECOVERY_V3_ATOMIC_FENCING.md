# UFDIS Processing Recovery V3 — Atomic Fencing Primitives

## Scope
This milestone extends the V2 lease authority with two primitives required by the next integration stage:
- `run_fenced_transaction` checks the exact run, worker, token, generation and expiry while holding SQLite `BEGIN IMMEDIATE`, then executes the caller's protected database writes on that same connection.
- `ProcessingLeaseHeartbeat` renews a lease in the background and exposes renewal/ownership loss through `assert_healthy`.

## Atomicity contract
The protected callback must use only the supplied SQLite connection. It must not open a second connection or perform filesystem/network side effects. The lease check and protected SQL writes therefore serialize against lease reclamation in the same database transaction.

A separate call to `assert_owner` followed by a write on another connection is still not atomic and must not be treated as a protected write.

## Validation
Synthetic tests cover:
- a stale generation cannot insert into a protected table after a new worker reclaims the lease;
- the current generation can commit the protected write;
- the heartbeat renews without changing generation and can be stopped cleanly;
- all V2 contention, expiry, stale-owner and generation-tombstone tests remain.

## Integration boundary
This PR adds reusable atomic primitives; it does not yet retrofit `RunLifecycleProcessingManager` or `SQLiteParseArtifactStore.publish` to use them. Those stores must share the same SQLite database file and execute their protected state writes through the fenced transaction before the workflow can claim end-to-end lease fencing.

## Limitations and safety
- SQLite single-host coordination only.
- Filesystem publication cannot be included in a SQLite transaction; it requires a fenced intent protocol and reconciliation.
- Heartbeat loss is surfaced to the worker; callers must stop work and must not publish further effects.
- No live acquisition, source approval, claim/entity approval, canonicalization, PSCIS export or automatic PR merge.
