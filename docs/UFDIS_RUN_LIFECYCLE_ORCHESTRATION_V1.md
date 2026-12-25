# UFDIS Run Lifecycle Orchestration & Recovery V1

## Purpose
Coordinate one durable run across discovery and acquisition while keeping lifecycle state, task attempts, provider provenance and immutable source snapshots as separate records.

## State machine
`planned → configuration_bound → discovery_running → discovery_completed → acquisition_running → acquisition_completed → finalized`

Failure states preserve the stage:
- `discovery_failed` may be retried by an explicit transition to `discovery_running`.
- `acquisition_failed` may be retried by an explicit transition to `acquisition_running`.
- `failed` is used when configuration binding fails.
- `interrupted` records process loss while a stage was running. Its `resume_state` records the interrupted stage.

All transitions require an expected current state, actor and reason. SQLite `BEGIN IMMEDIATE` provides compare-and-swap serialization. Event history is append-only and protected by UPDATE/DELETE triggers.

## Runtime contract
- `RunLifecycleManager.create_run` creates the run manifest before work, binds the immutable provider configuration through the provenance store, and records `configuration_bound`.
- The orchestrator explicitly transitions into and out of discovery/acquisition. Existing engines remain independently callable; lifecycle integration is opt-in and does not silently start collection.
- Discovery/acquisition task attempts and provenance links remain in their existing ledgers.
- `recover_interrupted_runs` marks in-progress runs as interrupted after restart. It does not automatically replay external requests. An operator/orchestrator must resume from the recorded stage, using existing idempotency keys, checkpoints and immutable snapshots.
- Finalization updates the run ledger to completed only after an explicit `finalized` transition. Failed stages are never silently marked successful.

## Storage and limitations
The lifecycle store is SQLite, suitable for local/single-host coordination. Multiple workers must share the same database file. This is not distributed lease coordination. Recovery identifies resumable work; it does not yet provide a distributed worker scheduler or automatic retry of all discovery queries.

## Verification
Synthetic tests cover full lifecycle, process-facade reconstruction/recovery, stale-state rejection and invalid transition rejection. No live provider calls or real football data are used.
