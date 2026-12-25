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

## Integration boundary
This increment establishes the provenance persistence/query primitive. It does not yet automatically instrument every SourceDiscoveryEngine or AcquisitionRunner call. Callers must explicitly record provider attempts and link returned candidate/snapshot IDs. The next integration increment must make those calls mandatory at run orchestration boundaries and add a full synthetic end-to-end test.

## Storage limitation
SQLite is durable on one host/shared file. It is not a distributed transaction coordinator or multi-host production provenance service.
