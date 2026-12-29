# UFDIS Run Provenance Index V1

## Purpose
Provide a run-centric provenance index that links configuration bindings, provider attempts, discovery candidate IDs and immutable acquisition snapshot IDs.

## Components
- `tools/ufdis/provenance.py`: `SQLiteRunProvenance`.
- Provider attempt events retain provider ID, query ID, outcome, error, policy snapshot reference, detail JSON and timestamp.
- Candidate links connect discovery candidate IDs to a run.
- Snapshot links connect immutable acquisition snapshot IDs and source IDs to a run.
- `get_run_provenance` returns the index and can optionally enrich it from the existing acquisition run ledger and discovery intake.

## Safety and integrity
- This is an append-only event/link index; inserts are idempotent for candidate/snapshot links.
- Provider attempt rows are never updated or deleted by this API.
- Candidate links do not approve sources or authorize acquisition.
- Snapshot links reference existing immutable snapshot identifiers; they do not copy or mutate source content.
- Configuration binding delegates to the existing configuration store and fails closed if it is absent.
- Provider policy snapshot IDs are references, not proof that a policy was active unless the caller supplies the actual bound configuration snapshot ID.

## Runtime integration
- AcquisitionRunner optionally binds the run to the active configuration snapshot before starting acquisition; when a run ledger is supplied, it writes the snapshot ID into the run manifest.
- Every adapter fetch attempt, including retries and preflight failures, is recorded with adapter/provider identity and source/publisher context.
- Each immutable snapshot is linked to the run after content-addressed publication and before checkpoint advancement.
- SourceDiscoveryEngine requires run_id when provenance is enabled, binds the same configuration snapshot, records provider attempts and fallback failures, and links candidate IDs returned by intake.
- When a run ledger is supplied, discovery and acquisition both persist configurationSnapshotId and provenanceEnabled into the run manifest.
- Provenance persistence failures are fail-closed at the integrated orchestration boundaries; discovery does not silently downgrade them to ordinary provider failures.
- These integrations remain opt-in: callers must supply provenance_store and a published configuration snapshot. Without those arguments, legacy behavior is retained.

## Verification boundary
A synthetic cross-engine test exercises discovery, candidate linking, acquisition retry, immutable snapshot linking, run manifest binding and a reconstructed run-level query. CI for the latest branch HEAD must still be confirmed before declaring this increment complete.

## Storage limitation
SQLite is durable on one host/shared file. It is not a distributed transaction coordinator or multi-host production provenance service.
