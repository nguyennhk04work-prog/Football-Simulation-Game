# UFDIS Failure Matrix, Idempotency & Recovery Hardening V1

## Scope
This increment adds deterministic failure-injection coverage around the existing acquisition ordering contract: publish immutable snapshot first, then advance the durable checkpoint.

## Failure-injection coverage
- Simulates a process interruption after snapshot publication but before checkpoint persistence.
- Reconstructs the AcquisitionRunner facade while retaining the SQLite checkpoint database and content-addressed snapshot directory.
- Verifies the same first page is safely re-fetched, content-addressed publication reuses the same SHA-256 object, and the subsequent page is acquired.
- Verifies a permanent adapter failure is terminal, recorded in the task ledger, and produces no snapshot.

## Idempotency boundary
The snapshot store deduplicates identical bytes by SHA-256 and verifies existing object integrity. Provenance links use stable run/snapshot/source identity and are idempotent. This does not imply exactly-once network requests: a crash before checkpoint commit can cause the source page to be fetched again. The acquisition contract is at-least-once fetch with content-addressed snapshot deduplication.

## Concurrency boundary
The current runner has per-instance semaphores, not cross-process task leases. Two independent processes can still attempt the same task concurrently. This milestone does not claim distributed single-flight execution. A durable task-claim/lease protocol remains a separate requirement before multi-worker production operation.

## Validation
Tests use synthetic adapters and temporary SQLite/filesystem stores only. No live source collection or external API calls.
