# UFDIS Lease-Fenced Parse Artifact Publication V1

## Scope

This change adds an opt-in `LeaseFencedParseArtifactStore`. It does not replace the
existing `SQLiteParseArtifactStore` and does not silently change existing callers.
Callers must explicitly construct this store with the same `SQLiteDatabase` file
used by `SQLiteProcessingLeaseStore`, then pass the current `ProcessingLease` to
`publish`.

## Publication protocol

1. Validate the snapshot/parser identity and deterministically serialize the payload.
2. Run a `BEGIN IMMEDIATE` transaction through
   `SQLiteProcessingLeaseStore.run_fenced_transaction`. The exact run, worker,
   token, generation and unexpired lease are checked in that same transaction.
   Create or reset the durable `prepared` intent.
3. Publish immutable content-addressed bytes and fsync using the existing artifact
   store implementation. Verify digest and byte length.
4. Run a second fenced SQLite transaction. Re-check the lease generation, verify
   the intent still identifies the same content, mark it `published`, and insert
   review queue rows in the same transaction.

A stale worker can at most leave an immutable content-addressed file with no
published database reference. It cannot make the artifact visible or enqueue review
work after a newer worker has reclaimed the lease.

## Recovery and boundaries

- The existing artifact recovery routine can reconcile a durable `prepared` intent
  after a crash, but this adapter does not yet add lease-aware recovery orchestration.
- A caller must hold and renew the processing lease for the entire parse/publication
  operation. Heartbeat supervision and lifecycle manager integration are a separate
  follow-up.
- The artifact database and lease database must be the same SQLite file. This remains
  single-host SQLite coordination, not distributed locking.
- Filesystem and SQLite are not one distributed transaction. A crash after file
  publication and before the final fenced transaction leaves a prepared intent for
  later reconciliation.
- This adapter does not approve sources, candidates, claims, entities, or identities;
  it does not canonicalize records or export PSCIS data.
- Existing non-fenced callers are unchanged. The fenced guarantees apply only when
  this adapter is explicitly used and a current lease is supplied.

## Tests

Synthetic tests cover:
- stale worker rejected before creating an artifact intent;
- stale worker rejected after immutable file publication but before database
  visibility;
- replacement worker completing publication and exposing review queue rows.
