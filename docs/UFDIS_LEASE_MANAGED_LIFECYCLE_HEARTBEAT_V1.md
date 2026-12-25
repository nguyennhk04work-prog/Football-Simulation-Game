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
lease. If a worker is cancelled while synchronous parsing runs in a thread, the
manager waits for that thread to exit before releasing its lease. This prevents an
in-flight thread from continuing after a replacement worker acquires ownership.

A replacement lease generation may take over a durable `parsing_running` state.
The takeover is performed in the same `BEGIN IMMEDIATE` transaction that validates
the new lease generation. A stale worker cannot transition lifecycle state or publish
artifacts after takeover. If a crash happens after `review_pending` is committed but
before lease release, a subsequent call returns the durable completed processing
state rather than replaying parsing.

## Database requirement

The base lifecycle store, processing lifecycle store, artifact store and lease store
must all use the same SQLite database file. The constructor rejects mismatched paths.
This remains a single-host SQLite coordination design.

## Explicit boundaries

- Existing `RunLifecycleProcessingManager` remains available for compatibility;
  callers must explicitly construct this lease-managed variant to enable fencing.
- Human review remains a separate human action, but the lease-managed entry
  points acquire a short-lived run-scoped reviewer lease.
- Review disposition inserts validate `review_pending`, run membership and published
  artifact state in the same fenced transaction as the append-only event insert.
- Review completion validates all artifacts and queue dispositions, then changes
  `review_pending` to `review_completed` in one fenced transaction. New dispositions
  are rejected after completion.
- Callers using this lease-managed manager must submit dispositions through
  `record_human_review_event`; direct writes through lower-level legacy storage APIs
  are outside this fencing boundary.
- This does not fence unrelated run-ledger/provenance writes or the base lifecycle
  finalization operation.
- No live source acquisition, source approval, claim/entity approval,
  canonicalization or PSCIS export is performed.
- Filesystem publication remains immutable-file plus fenced SQLite visibility; an
  interrupted worker may leave an unreferenced immutable file for reconciliation.

## Tests

Synthetic tests cover heartbeat renewal during a slow parse, lease release after
successful completion, failure-state recording followed by a higher-generation
replacement lease, cancellation while a worker thread is blocked, a new
lease generation taking over an interrupted `parsing_running` stage while rejecting
the old worker, and reviewer-lease fencing for disposition inserts and completion.
