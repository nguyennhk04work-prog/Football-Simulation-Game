# UFDIS Human Review Idempotency V1

## Contract

Lease-managed human review writes require a caller-supplied, non-empty idempotency key. The key is scoped to the review queue item and reviewer identity.

Within the same lease-fenced SQLite transaction, the repository:
- validates the current run lease and review-pending lifecycle state;
- verifies the queue item belongs to the run and its artifact is published;
- returns the original event ID when the same key and identical disposition/note are retried;
- allows an exact retry to return the original event ID even if the review stage completed after the original commit; new review events remain rejected after completion;
- rejects reuse of the same key with a different disposition or note;
- inserts a new append-only review event for a new key.

A partial unique index on (queue_item_id, reviewer_id, idempotency_key) is the final concurrency guard. Existing databases receive a forward-only nullable-column migration; old rows remain intact and retain NULL keys. Existing append-only update/delete triggers remain in force.

## Scope and limits

- This applies to the lease-managed manager/repository path.
- The legacy SQLiteParseArtifactStore.record_review_event API remains a lower-level non-idempotent compatibility path and is not a substitute for the lease-managed API.
- Idempotency does not mean that two different keys represent the same human decision; distinct keys intentionally create distinct append-only events.
- SQLite coordination remains single-host. This does not provide multi-host or distributed transaction guarantees.
- Review dispositions remain triage-only: needs_more_evidence, conflict_escalated, not_actionable. No approval, canonicalization, merge, or PSCIS export is introduced.

## Crash/restart validation

A separate OS child process commits a lease-fenced review event and then exits
immediately after the SQLite transaction returns internally, before the manager
can acknowledge the result. A replacement lease generation retries the same
operation key after the first lease expires. The test verifies that the retry
returns the original event ID and that exactly one event row exists.

The repository-level test also starts from the legacy review-event schema
without an idempotency column, exercising the in-transaction forward migration.
