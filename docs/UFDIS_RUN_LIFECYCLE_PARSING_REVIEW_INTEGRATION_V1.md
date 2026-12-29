# UFDIS Run Lifecycle Parsing & Review Integration V1

## Purpose
Add a durable parsing/review gate after acquisition. This layer composes with the existing RunLifecycleManager and PR76 snapshot descriptor catalog; it does not change discovery, acquisition, provider governance, or canonical identity rules.

## Required sequence
1. Run reaches `acquisition_completed` in the base lifecycle.
2. `RunLifecycleProcessingManager.process_acquired_run` records `parsing_running` and replays descriptors through `SnapshotProcessingRunner.process_persisted_run`.
3. Parse artifacts are durably published and their review queue rows exist before the processing stage becomes `review_pending`.
4. A human reviewer records an allowed disposition for every queue item using `SQLiteParseArtifactStore.record_review_event`.
5. `complete_human_review` verifies every queue item belonging to the run's parse artifacts has at least one append-only review event, then records `review_completed`.
6. `complete_human_review` first verifies that every recorded artifact ID exists in the parse-artifact database and is in `published` state; it then verifies every queue item has an allowed append-only disposition. Missing, unpublished or corrupt/mismatched artifact sets fail closed.
7. `finalize_run` refuses to finalize an acquisition-completed run unless its processing stage is `review_completed`.

## Review semantics
Review completion is an audit/workflow checkpoint, not approval. The only supported dispositions remain `needs_more_evidence`, `conflict_escalated`, and `not_actionable`. No candidate, claim, source, or entity is approved, merged, canonicalized, or exported to PSCIS.

## Recovery and retry
The durable stage row records parsing progress and exact artifact IDs. A failed parse is retained as `failed`; the operator may explicitly retry by reconciling the stage record and replaying persisted descriptors. The integration never invokes acquisition and never reconstructs missing descriptor metadata from hashes. The base run remains `acquisition_completed` until the processing gate is satisfied.

## Storage and limitations
The processing lifecycle store uses local SQLite. Review events live in the parse-artifact database. These stores are not a distributed transaction; each stage transition occurs only after the downstream durable operation returns. Multi-host coordination and a reviewer UI are out of scope. No live source data is contacted.
