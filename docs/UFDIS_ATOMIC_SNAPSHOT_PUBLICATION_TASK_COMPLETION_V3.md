# UFDIS Atomic Snapshot Publication & Task Completion V3

## Durable publication intent
- SQLite table `ufdis_snapshot_publications` records run/task/source, lease generation, snapshot ID, expected storage path, state, and timestamps.
- Runner creates a lease-validated `pending` intent before writing the content-addressed snapshot.
- After filesystem publication, runner marks the intent `published` only if the same lease owner/generation is still valid.
- `list_pending_snapshot_publications` exposes crash-interrupted intents for recovery/reconciliation.

## Atomic task completion
- `finish_task_and_release_lease` uses one `BEGIN IMMEDIATE` transaction.
- It validates current lease owner/generation/expiry, updates terminal task status/result, and deletes that exact lease in the same transaction.
- Runner uses this operation when a durable lease is active.
- A stale worker cannot mark task complete or release a replacement worker's lease.

## Crash semantics and limitations
- Crash before filesystem publication leaves a durable pending intent with no object; reconciliation must classify it as absent and safely retry.
- Crash after filesystem publication but before marking published leaves a pending intent with a possible content-addressed object; reconciliation can inspect the recorded path and verify its digest before resolving the intent.
- This milestone exposes pending intents but does not yet implement automated filesystem reconciliation/deletion.
- Filesystem publication and SQLite intent transition are not one cross-resource transaction. The intent makes the gap durable and recoverable; it does not eliminate it.
- Checkpoint commit remains atomically fenced by SQLiteCheckpointStore. Checkpoint and snapshot-intent state are not yet committed in one transaction.
- SQLite remains single-host/shared-file coordination. External requests remain at-least-once.

## Tests
- Pending intent survives simulated process interruption.
- Published transition is recorded.
- Stale generation cannot mark publication.
- Task completion and lease release are atomic.
- Stale worker cannot complete task or release replacement lease.
- Synthetic local fixtures only; no live source collection.
