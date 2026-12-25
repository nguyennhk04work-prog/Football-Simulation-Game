# UFDIS Provider Configuration Snapshot & Audit History V1

## Snapshot model
The configuration store builds a canonical JSON payload from the ProviderRegistry export and the complete quota/circuit profile maps. JSON keys are sorted and separators normalized; SHA-256 of UTF-8 canonical JSON forms the immutable snapshot ID.

Snapshots are content-addressed and stored once. Existing snapshot rows are never updated. A current pointer and monotonic revision identify the active configuration.

## Audit model
Every publish and rollback requires nonblank actor and reason. Append-only events record action, actor, reason, prior snapshot, target snapshot, revision and timestamp. Optimistic expected_revision rejects stale writers.

Rollback never edits an old snapshot. It changes only the current pointer to a previously stored snapshot and emits a rollback event, preserving complete history.

## Run binding
A run ID may be bound once to the current or explicitly selected snapshot. Repeating the same binding is idempotent; attempting to bind that run to another snapshot is rejected. This preserves the exact effective provider configuration for later inspection.

## Payload
- Registry provider policies and capability declarations.
- Quota profile values.
- Circuit breaker profile values.
- Schema version.

Credentials and secret material are explicitly excluded. Snapshot only non-secret policy configuration.

## Operational requirements
Publish approved configuration before constructing production runtime. Bind each acquisition/discovery run to the snapshot ID in its run manifest. Actor identity must come from the authenticated caller; the library does not infer it. SQLite is local durable storage; multi-host deployment requires a shared transactional backend.

## Rollback
Rollback is a pointer operation to a known immutable snapshot, guarded by optimistic revision and recorded as an audit event. It does not automatically restart existing workers or rewrite prior run bindings.
