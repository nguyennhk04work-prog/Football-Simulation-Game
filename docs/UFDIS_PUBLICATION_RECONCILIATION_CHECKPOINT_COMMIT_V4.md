# UFDIS Publication Reconciliation & Crash-Safe Checkpoint Commit V4

## Reconciliation
`ImmutableSnapshotStore.inspect_publication` validates:
- snapshot ID syntax and SHA-256 digest;
- recorded path exactly matches the digest-derived path under the configured store root;
- object exists and is a regular file;
- bytes hash to the recorded digest.

`reconcile_pending_publications` classifies stale pending intents:
- valid object -> `recovered`;
- absent object -> `retry_required`;
- invalid path, invalid object, or digest mismatch -> `corrupt`.

The ledger performs a second transactional check and defers resolution if a non-expired task lease exists. Corrupt objects are not deleted or overwritten; they are flagged for operator review. Reconciliation is idempotent because only pending rows can transition.

## Atomic snapshot/checkpoint commit
`SQLiteRunLedger.commit_snapshot_checkpoint` uses one `BEGIN IMMEDIATE` transaction to:
1. Validate task lease owner, generation, and expiry.
2. Require the matching publication intent in pending state.
3. Write/delete the checkpoint.
4. Transition the publication intent to published.

The runner now uses this combined operation after filesystem object publication. Pages without snapshot content retain lease-fenced checkpoint writes.

## Crash behavior
- Before file write: pending intent reconciles to retry_required.
- After file write but before SQLite commit: valid object reconciles to recovered; checkpoint remains unchanged and the page may be fetched again.
- During SQLite commit: transaction commits both publication state and checkpoint or neither.
- If lease is active, reconciliation defers.
- Stale generations cannot commit checkpoint/publication state.

## Limits
- Filesystem and SQLite are still separate resources. The durable intent plus content hash provides recovery, not a distributed transaction.
- Recovered publication does not itself advance checkpoint; safe page replay remains at-least-once.
- Corrupt files are flagged, not automatically quarantined/deleted.
- SQLite remains single-host/shared-file.
- No live source collection.

## Tests
Synthetic tests cover valid orphan recovery, missing object, corrupt object, active-lease deferral, atomic publication/checkpoint commit, and stale-generation rejection.
