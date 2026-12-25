# UFDIS Snapshot Runner Lease Propagation V1

## Scope

The snapshot runner accepts an optional `ProcessingLease` on persisted snapshot,
persisted run, direct snapshot and task-result processing. When present, the lease
must belong to the exact expected run and is passed to the artifact store.

The runner fails closed if a lease was supplied but the configured artifact store
does not accept the lease argument. It never silently falls back to the legacy
unfenced publication path.

## Boundaries

- This is propagation plumbing, not automatic lease acquisition or renewal.
- The caller remains responsible for acquiring the lease and supervising heartbeat.
- The lifecycle manager is not yet wired to acquire/renew/release leases or use the
  fenced lifecycle repository.
- Snapshot processing still replays only persisted descriptors; it does not fetch
  network data or reacquire source snapshots.
- No source/claim/entity approval, canonicalization or PSCIS export is performed.

## Tests

Synthetic tests cover successful propagation to the fenced artifact store, mismatched
run rejection before publication, and refusal to drop a supplied lease when using an
unfenced artifact store.
