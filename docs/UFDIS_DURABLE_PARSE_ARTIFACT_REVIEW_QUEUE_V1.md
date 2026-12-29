# UFDIS Durable Parse Artifact & Review Queue Foundation V1

- Date: 2026-12-25
- Status: implementation created; CI validation pending.
- Parent: PR #70, UFDIS Season Snapshot Parsing & Claim Mapping V1.

## 1. Purpose

Persist deterministic parser output as immutable, content-addressed artifacts and create a durable human-review inbox for entity candidates and claims. This layer is downstream of immutable source snapshots and the V1 parser.

## 2. Durable identity

An artifact identity is a SHA-256-derived ID over:
- exact source snapshot ID;
- parser ID;
- parser semantic version;
- canonical JSON hash of the explicit parser configuration.

The artifact content is canonical JSON and receives its own SHA-256 digest. Reprocessing the same snapshot/parser/configuration must produce identical content; a different output for the same identity fails closed as non-deterministic output.

## 3. Publication protocol

Publication uses a durable intent plus immutable filesystem object:

1. A SQLite transaction inserts or reuses a `prepared` artifact intent.
2. Canonical JSON bytes are written to a temporary file, flushed and fsynced.
3. An exclusive hard link publishes the content-addressed object without overwriting an existing object; the containing directory is fsynced.
4. A second SQLite transaction verifies the object and atomically changes the artifact state to `published` while inserting review queue rows.

The raw source snapshot is never modified. Artifact bytes are also immutable after publication.

## 4. Crash recovery

`SQLiteParseArtifactStore.recover()` scans `prepared` and `retry_required` intents:

- valid object: verify digest/length and snapshot/parser binding, mark published and enqueue review rows transactionally;
- absent object: mark `retry_required`, allowing the same deterministic parse to retry;
- corrupt object: mark `corrupt`, fail closed; no overwrite or silent repair.

The review queue is inserted in the same database transaction as the final publication state. Re-running recovery does not duplicate queue entries.

## 5. Human review inbox

Each candidate and claim gets a deterministic queue item ID. Initial states are:
- `pending_review`;
- `conflict_review` for claims already marked conflict by the parser.

Queue rows are unique by artifact, item type and item ID. Review events are append-only and require a reviewer identity. V1 dispositions are deliberately limited to:
- `needs_more_evidence`;
- `conflict_escalated`;
- `not_actionable`.

There is no `approve`, `canonicalize`, `merge` or `accept identity` operation in this module. Review events do not change candidate/claim schema status and do not mint canonical IDs.

## 6. Validation coverage

Synthetic tests cover:
- deterministic publication and idempotent repeat;
- candidate and claim queue creation;
- crash after immutable file publication but before DB finalization;
- recovery and exactly-once queue insertion;
- missing file intent and retry;
- corrupt published object rejection;
- append-only human review events;
- rejection of approval-like dispositions;
- snapshot binding mismatch.

## 7. Explicit limitations

- SQLite remains a single-host/shared-file backend; not a distributed database.
- Filesystem publication and SQLite cannot share a true distributed transaction; the intent/recovery protocol bridges crash windows.
- Parser output must be supplied to this store; this PR does not run acquisition or select a parser.
- This is a review inbox, not a full reviewer UI, adjudication policy engine, or canonical identity service.
- No production-source data is included; tests use synthetic snapshots only.
