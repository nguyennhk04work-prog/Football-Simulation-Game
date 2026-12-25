# UFDIS Independent-Process Lease Validation V5

## Purpose
V1/V4 lease tests used multiple SQLiteDatabase instances in one Python process. V5 adds tests that launch independent operating-system processes against one shared SQLite database file.

## Coverage
- Two spawned processes synchronize their lease claim attempt. Exactly one may own a task.
- A lease is released in one process and reclaimed in a newly spawned process.
- The replacement generation must be strictly greater than the prior generation.
- A stale heartbeat from the pre-restart owner must be rejected.

## Guarantees under test
SQLite `BEGIN IMMEDIATE` serializes the competing claim transactions. Lease owner and generation checks fence stale workers after ownership changes. Tombstoned lease rows preserve the generation counter across normal release and process restart.

## Scope and limitations
- This validates independent processes on one host and one shared SQLite file.
- It does not establish multi-host/distributed database safety.
- It does not test network filesystem locking semantics.
- Process tests are synthetic and do not call external providers.
- Publication reconciliation and filesystem operations remain separate from SQLite transactions.
