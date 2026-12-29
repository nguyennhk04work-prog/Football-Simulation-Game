# UFDIS Stage Integration & Recovery Validation V1

## Objective
Connect the durable lifecycle coordinator to the existing discovery and acquisition engines without merging their responsibilities or bypassing their own provenance, quota, source-approval, checkpoint or snapshot gates.

## Orchestration API
`RunLifecycleManager` now provides:
- `create_run`: creates the run manifest, binds the immutable configuration snapshot and enters `configuration_bound` before any stage runs.
- `execute_discovery`: enters `discovery_running`, calls `SourceDiscoveryEngine.discover(..., run_id=...)`, and records completion metrics or `discovery_failed`.
- `execute_acquisition`: enters `acquisition_running`, calls `AcquisitionRunner.run_many`, and inspects every result. Exceptions and non-success/non-partial task outcomes produce `acquisition_failed`; partial results are retained as partial metadata.
- `finalize_run`: finalizes only from a state permitted by the state machine and records completed/partial outcome.
- `recover_interrupted_runs`: records interrupted state in both lifecycle storage and the nonterminal run-ledger projection. It does not replay provider requests.

## Run-ledger semantics
`SQLiteRunLedger.set_run_status` updates a nonterminal run without setting `finished_at`. `finish_run` remains reserved for explicit finalization. This permits a failed stage to be retried without falsely finalizing the overall run.

## Recovery and idempotency boundary
Recovery records the interrupted stage and constrains the resume transition to that stage. Existing acquisition checkpoint keys and immutable snapshots remain authoritative. The lifecycle manager does not itself deduplicate provider requests or invent new idempotency keys; adapters and request manifests must preserve their established idempotency contract.

## Validation
Synthetic integration tests execute the actual SourceDiscoveryEngine and AcquisitionRunner under one lifecycle-managed run, verify candidate and snapshot provenance, and verify final run-ledger state. A separate failure-path test proves a discovery exception leaves the run in `discovery_failed` with no `finished_at`.

## Limitations
- SQLite remains single-host/shared-file coordination.
- Provider-level discovery failures are exposed in discovery metrics; they are not automatically reclassified as a thrown stage exception.
- No distributed leases, automatic external-request replay, live football collection or production database are included.


## CI result
- Push run #161 (ID `51710310952`): SUCCESS on exact HEAD `314008cd91f0efa993de23ac82738d1f98f35529`.
- Pull-request run #162 (ID `51710315105`): SUCCESS on the same exact HEAD.
- Both schema/fixture validation and UFDIS unit-test steps passed.
