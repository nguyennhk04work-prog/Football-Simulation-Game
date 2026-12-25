# UFDIS Season Snapshot Parsing & Claim Mapping V1

- Date: 2026-12-25
- Status: IMPLEMENTATION — synthetic JSON fixtures only; no live source adapter is approved.
- Parent: PR #69, UFDIS Season Data Integration Bridge V1.

## 1. Purpose and boundary

This milestone adds a deterministic, versioned parser for already-captured JSON snapshots and maps explicit source fields into UFDIS entity-candidate and claim/evidence records.

The parser is downstream of acquisition. It does not fetch URLs, approve a source, mutate raw snapshot bytes, decide canonical identity, approve factual claims, or export into PSCIS.

## 2. Snapshot integrity

Input is the existing `SnapshotDescriptor` emitted by `ImmutableSnapshotStore`. Before decoding, the parser:

1. Reads the exact stored bytes.
2. Recomputes SHA-256 and compares it with `content_sha256`.
3. Requires `snapshot_id == "sha256:" + digest`.
4. Checks the recorded byte length.
5. Requires run and source provenance.

A schema-valid `source_snapshot.schema.json` descriptor is then assembled with explicit parser configuration for adapter identity and retrieval time. The local content-addressed storage path is represented as a file URI. Raw bytes are never rewritten.

## 3. Source-specific parser configuration

V1 deliberately supports a constrained JSON mapping contract rather than guessing source formats:

- parser ID and semantic version;
- adapter ID and semantic version;
- explicit retrieval timestamp;
- record-array path;
- source record ID, display name and locator field paths;
- entity type;
- one or more explicit claim field mappings, each with claim type, value path and schema-compatible scope;
- optional unit and provider namespace.

Paths are dotted object-key paths. No implicit field-name matching, identity matching, legal-registration inference or missing-value fabrication is performed. A publisher with a different format requires a separately versioned parser implementation.

## 4. Candidate and claim mapping

- Candidate IDs are deterministic hashes of source ID + source record ID.
- Every entity candidate links the exact immutable `sourceSnapshotId`.
- Canonical IDs are omitted.
- Claim IDs are deterministic hashes of source identity, claim mapping, value, snapshot and locator.
- Every claim evidence item links snapshot ID, source ID, exact source locator and raw content hash.
- Candidate and claim output is validated against the existing JSON Schemas before return.

Repeated identical source records are deduplicated deterministically. The same source record ID with differing payloads fails closed. Different values mapped to the same candidate, claim type and scope are retained as separate claims and marked `conflict`, with contradiction evidence roles. No value is silently selected as correct.

## 5. Retry and idempotency

Parsing is a pure read/transform operation over immutable bytes. Re-running the same snapshot with the same parser configuration yields identical output. A parser crash does not advance acquisition checkpoints or alter the snapshot; the caller may retry the same parse. A parser-version change is explicit in output and should be treated as a new parse artifact.

This milestone does not yet add a durable parse-artifact ledger or transactional publication of parser outputs. That is a separate integration step before unattended production processing.

## 6. Validation

Synthetic tests cover:
- valid snapshot and schema-valid candidate/claim output;
- missing required source fields;
- conflicting duplicate source record IDs;
- conflicting claims;
- invalid content hash;
- missing source locator;
- injected parser crash followed by retry;
- deterministic idempotent reprocessing and exact duplicate collapse.

## 7. Explicit limitations

- Only JSON snapshots with explicitly configured field paths are supported.
- No production source parser, adapter, source mapping or live acquisition is included.
- Parser configuration does not approve the source; `RegistryGuardedAdapter` remains the runtime collection gate.
- Source snapshot metadata such as adapter identity and retrieval timestamp must be supplied from the acquisition context; it is not fabricated from the raw bytes.
- This output is a candidate/evidence layer only. Human review and separate canonical approval remain mandatory.

## 8. Acquisition request binding

PR69 emits a camelCase JSON wire envelope, while the current Python runner accepts the snake_case `AcquisitionRequest` dataclass. `tools/ufdis/season_request_binding.py` now performs an explicit, fail-closed shape conversion and binds the caller-supplied actual run ID. It rejects missing fields and blank run IDs. It does not select or instantiate an adapter; the caller must still use the registered adapter and `RegistryGuardedAdapter` runtime preflight.
