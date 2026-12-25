# UFDIS Durable Snapshot Descriptor Catalog & Replay V1

## Purpose

The immutable snapshot object store preserves source bytes, but a SHA-256 object alone is not enough to reconstruct the full SnapshotDescriptor after process restart. The descriptor also carries run/source identity, content type, locator and storage path. This change adds a durable SQLite catalog for that metadata and a replay seam for parsing without repeating network acquisition.

## Components

- SQLiteSnapshotDescriptorCatalog stores descriptor metadata keyed by (snapshot_id, run_id, source_id).
- Catalog rows are immutable: SQLite triggers reject UPDATE and DELETE.
- Registration verifies the referenced file bytes against the descriptor digest and byte length.
- Re-registering an identical descriptor is idempotent. Reusing the same identity with different metadata fails closed.
- ImmutableSnapshotStore accepts an optional descriptor_catalog; it registers the descriptor only after immutable bytes have been published.
- SnapshotProcessingRunner accepts an optional catalog and exposes process_persisted_snapshot(snapshot_id, run_id, source_id) and process_persisted_run(run_id, source_id=None).

## Recovery contract

After restart, the caller opens the same catalog database and snapshot object store, constructs the explicit parser bindings, and asks the processing runner to replay the catalogued descriptors. The parser re-reads and verifies each content-addressed object before creating or reusing the deterministic parse artifact. Repeated replay is idempotent at the parse-artifact and review-queue layers.

This path does not invoke an adapter, perform network acquisition, or infer source identity from a hash. A missing catalog row is an error; the system will not fabricate a descriptor from snapshot bytes alone.

## Integration requirement

Restart-safe replay is enabled only when the acquisition process constructs ImmutableSnapshotStore with a persistent SQLiteSnapshotDescriptorCatalog. Existing callers that omit the optional catalog retain their prior behavior and do not gain descriptor replay automatically.

## Failure behavior and limitations

- If catalog registration fails after object publication, the immutable object remains in storage and acquisition reports failure; a later retry can register the descriptor.
- The catalog is SQLite/local-host metadata, not distributed coordination.
- The catalog does not replace the existing snapshot publication ledger or run provenance links; it adds the metadata required to reconstruct descriptors.
- Parser bindings remain explicit and keyed by exact source ID.
- Per-snapshot processing remains independently durable, not all-or-nothing across an entire run.
- This PR does not add parsing/review states to the run lifecycle manager.
- No live source was contacted and no source was approved by this change.

## Verification

Synthetic tests cover catalog reopen, descriptor reconstruction, replay after restart, idempotent parse artifact publication, immutable metadata conflict rejection and missing descriptor behavior.
