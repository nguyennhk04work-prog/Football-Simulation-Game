# UFDIS Processing Recovery V4 — Fenced Repository Integration

## Scope
This milestone introduces `FencedProcessingRepository`, a narrow SQL transaction
boundary for processing lifecycle mutations and the final database publication
state of parse artifacts.

## Shared database requirement
The repository rejects construction unless the lifecycle database path, artifact
database path and processing lease database path resolve to the same SQLite file.
This is mandatory: lease validation and protected writes must execute under the
same `BEGIN IMMEDIATE` transaction using the connection supplied by
`SQLiteProcessingLeaseStore.run_fenced_transaction`.

## Protected operations
- Create or retry a `parsing_running` lifecycle row and append its event.
- Transition lifecycle state and persist artifact IDs/metadata with an append-only event.
- Mark a verified parse artifact as `published` under the current lease generation.

A stale worker whose lease has expired or been reclaimed cannot commit these
protected SQL mutations. The regression test acquires a higher generation and
proves that the old generation is rejected while the new owner can transition.

## Filesystem boundary
Filesystem writes cannot be part of a SQLite transaction. The caller must:
1. persist an artifact publication intent while holding a valid lease;
2. publish immutable content-addressed bytes and fsync the file/directory;
3. verify the exact digest and byte length;
4. call `publish_artifact_state` with the current lease to make the database state visible.

A crash between steps 2 and 4 leaves an immutable orphan or prepared intent that
must be reconciled. It must not make the artifact visible as published. This PR
does not yet implement a complete background reconciliation worker.

## Integration boundary
This is a repository integration layer, not yet a replacement for every existing
call path in `RunLifecycleProcessingManager` or `SQLiteParseArtifactStore.publish`.
The existing manager/runner must be wired to acquire a lease, run a heartbeat,
pass the latest lease generation to every protected repository call, and stop
when heartbeat ownership is lost. Until that wiring and full end-to-end tests are
complete, the overall UFDIS workflow must not be described as fully fenced or
automatically crash-recoverable.

## Validation and safety
Synthetic tests cover shared-database enforcement and stale-generation lifecycle
write rejection. CI must validate the exact PR head before this milestone is
accepted.

No live acquisition, source approval, claim/entity approval, canonicalization,
PSCIS export, or automatic merge is performed. PR remains Draft pending owner
approval. SQLite coordination is single-host only.
