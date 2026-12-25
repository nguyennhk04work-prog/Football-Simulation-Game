# UFDIS Lease-Managed Lifecycle & Heartbeat V1

## Scope

`LeaseManagedRunLifecycleProcessingManager` is an opt-in manager for the parse/review
stage. It:

1. verifies that the base run reached `acquisition_completed`;
2. acquires a durable per-run processing lease;
3. starts `ProcessingLeaseHeartbeat` while snapshot parsing runs in a worker thread;
4. begins and completes lifecycle transitions through `FencedProcessingRepository`;
5. passes the same run-bound lease token/generation into `SnapshotProcessingRunner`;
6. releases the lease after durable transition to `review_pending`.

On parse failure, it records `failed` only if the heartbeat still reports a healthy
lease. A stale or expired worker cannot use the fenced repository or
`LeaseFencedParseArtifactStore` to publish state.

## Database requirement

The base lifecycle store, processing lifecycle store, artifact store and lease store
must all use the same SQLite database file. The constructor rejects mismatched paths.
This remains a single-host SQLite coordination design.

## Explicit boundaries

- Existing `RunLifecycleProcessingManager` remains available for compatibility;
  callers must explicitly construct this lease-managed variant to enable fencing.
- Human review remains a separate human action and is not performed under the worker
  lease.
- This does not fence unrelated run-ledger/provenance writes or the base lifecycle
  finalization operation.
- No live source acquisition, source approval, claim/entity approval,
  canonicalization or PSCIS export is performed.
- Filesystem publication remains immutable-file plus fenced SQLite visibility; an
  interrupted worker may leave an unreferenced immutable file for reconciliation.

## Tests

Synthetic tests cover heartbeat renewal during a slow parse, lease release after
successful completion, and failure-state recording followed by a higher-generation
replacement lease.
