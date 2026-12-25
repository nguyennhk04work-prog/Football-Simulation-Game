# UFDIS Durable Task Lease & Multi-Worker Coordination V1

## Implemented contract
- SQLite table `ufdis_task_leases` stores one lease per (run_id, task_id), owner, expiry, heartbeat time and fencing generation.
- Claims execute under `BEGIN IMMEDIATE`; competing connections serialize and only one live owner can claim a task.
- Expired leases can be reclaimed. Every reclaim by a different owner increments the generation.
- Heartbeat, ownership checks and release are compare-and-swap scoped to owner and generation.
- AcquisitionRunner claims a durable lease before work, renews it before each fetch attempt, checks ownership before checkpoint writes, and releases it on normal or exceptional exit.
- A stale worker cannot renew or pass the runner's pre-checkpoint ownership check after a new generation takes ownership.
- Runner use without a run ledger remains supported for isolated development/tests, but has no cross-process lease protection.

## Concurrency and recovery boundary
- Tests use two independent SQLiteDatabase/SQLiteRunLedger instances pointing at the same database file and concurrent claims.
- SQLite WAL and transactional write locking provide single-host coordination only. This is not a distributed multi-host lease service.
- Heartbeat is currently renewed at fetch-attempt boundaries, not by an independent background heartbeat task. A fetch call longer than the lease duration may lose ownership; its result is rejected before checkpoint advancement.
- External source requests remain at-least-once. A lease cannot make remote HTTP execution exactly-once.
- Checkpoint storage remains keyed by source/task; the runner validates lease ownership immediately before checkpoint writes. For multi-host operation, shared transactional checkpoint and snapshot storage are still required.

## Validation
Synthetic concurrency, expiry, fencing and release tests only. No live source collection or external API calls.


## CI validation
- Push run #? (ID `51710800250`): SUCCESS on exact code HEAD `74807703104178ddc029cdb008b3cc5f18620df5`.
- Pull-request run #? (ID `51710808014`): SUCCESS on the same exact code HEAD.
- Schema validation and the complete UFDIS unit-test step passed.
- An earlier CI failure exposed a missing `run_ledger is not None` guard in the standalone runner compatibility path; fixed before the validated HEAD.
