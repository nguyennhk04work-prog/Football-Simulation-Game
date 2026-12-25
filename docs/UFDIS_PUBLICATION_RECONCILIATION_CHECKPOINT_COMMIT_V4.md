# UFDIS Publication Reconciliation & Crash-Safe Checkpoint Commit V4

## Reconciliation
`ImmutableSnapshotStore.inspect_publication` validates snapshot ID syntax, digest-derived path containment, object existence/type, and SHA-256 content integrity.

`reconcile_pending_publications` classifies stale pending intents:
- valid object -> `recovered`;
- absent object -> `retry_required`;
- invalid path, invalid object, or digest mismatch -> `corrupt`.

The ledger performs a second transactional check and defers resolution if a non-expired task lease exists. Corrupt objects are not deleted or overwritten; they are flagged for operator review. Only pending rows transition, making reconciliation idempotent.

## Atomic snapshot/checkpoint commit
`SQLiteRunLedger.commit_snapshot_checkpoint` uses one `BEGIN IMMEDIATE` transaction to validate lease owner/generation/expiry, require the matching publication intent, write/delete the checkpoint, and transition the intent to published.

The runner uses this combined operation after filesystem publication. Pages without snapshot content retain lease-fenced checkpoint writes. Repeated content hashes can be committed against later checkpoints without requiring a duplicate physical object.

## Crash behavior
- Before file write: pending intent reconciles to `retry_required`.
- After file write but before SQLite commit: valid object reconciles to `recovered`; checkpoint remains unchanged and page replay remains at-least-once.
- During SQLite commit: publication state and checkpoint commit together or neither commits.
- Active lease: reconciliation defers.
- Stale generation: cannot commit checkpoint/publication state.

## Limits
- Filesystem and SQLite remain separate resources. Durable intent plus content hash provides recovery, not a distributed transaction.
- Recovered publication does not itself advance checkpoint; safe page replay remains at-least-once.
- Corrupt files are flagged, not automatically quarantined/deleted.
- SQLite remains single-host/shared-file.
- No live source collection.

## Tests
Synthetic tests cover valid orphan recovery, missing object, corrupt object, active-lease deferral, atomic publication/checkpoint commit, repeated content, and stale-generation rejection.


## Lease generation retention
Lease release and atomic task completion now tombstone the lease row by clearing its owner and expiring it, rather than deleting the row. The generation is retained so the next claim increments the fencing token monotonically. This prevents generation reuse after a normal release/completion cycle.
