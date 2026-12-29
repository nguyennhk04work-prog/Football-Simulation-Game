# UFDIS Snapshot Processing Orchestrator V1

- Date: 2026-12-25
- Status: implementation created; CI validation pending.
- Parent: PR #71, UFDIS Durable Parse Artifact & Review Queue Foundation V1.

## 1. Purpose

Connect the existing acquisition result (TaskResult.snapshots) to explicit source parser bindings, deterministic parsing, durable parse-artifact publication and the human review inbox.

## 2. Explicit parser binding

The orchestrator requires a non-empty mapping keyed by exact source_id. Each binding contains a SnapshotParserConfig with parser ID/version, adapter ID/version, retrieval timestamp and explicit JSON field mappings.

There is no parser auto-discovery, URL fetching, source approval or adapter selection. An unknown source fails closed. The caller must supply the expected run ID; a snapshot from another run is rejected before parsing.

## 3. Processing flow

TaskResult.snapshots
  -> exact source binding
  -> verify and parse immutable snapshot
  -> deterministic parser configuration document
  -> SQLiteParseArtifactStore.publish()
  -> durable review queue

The parser configuration document is serialized explicitly and participates in artifact identity. A change to parser version or field mapping creates a different artifact identity.

## 4. Retry behavior

Reprocessing a task result is safe: the artifact store enforces deterministic content for the same snapshot/parser/configuration identity and returns an idempotent result for an already-published artifact. If parsing fails before publication, the caller can retry the same snapshot. If publication crashed after the filesystem write, the artifact store recovery method reconciles the durable intent.

The orchestrator processes snapshots independently; it does not claim an all-or-nothing transaction across multiple snapshots in a task result.

## 5. Validation

Synthetic tests cover:
- TaskResult snapshot to artifact and review queue.
- Unknown source binding rejection.
- Wrong run ID rejection.
- Idempotent task-result reprocessing.
- Empty snapshot result as a no-op.

## 6. Safety

This is a local orchestration seam only. It does not approve source registry entries, perform acquisition, verify legal registration, approve claims, merge entities, mint canonical IDs or export to PSCIS. Production source mappings and captured provider-specific fixtures remain a separate approval-gated milestone.
