# Settings Durable Persistence, Profile Identity and Recovery Contract v0.1

**Status:** design proposal; not an implementation or product-policy approval.  
**Date:** 2026-12-31  
**Scope:** extend the typed in-memory SettingsRegistry and snapshot codec without moving filesystem, platform-save, cloud or account concerns into FootballSimCore.

## 1. Current verified boundary

The current SettingsRegistry provides typed Global, Profile and Match scopes, staged edits, explicit apply/cancel, deterministic version-1 text snapshots, full-payload validation before import, and rejection of imports while the target scope has staged edits.

It does **not** provide durable storage, profile identity, atomic replacement, crash recovery, concurrent-writer protection, schema migration, encryption, cloud sync or cross-device conflict resolution. The snapshot format explicitly leaves those responsibilities to a later boundary. This document defines that boundary as a reviewable contract; it does not claim any of it is implemented.

## 2. Layering and ownership

| Layer | Owns | Must not own |
|---|---|---|
| SettingsRegistry | Definitions, types, scopes, staged/applied values, deterministic codec | Paths, OS handles, user accounts, cloud APIs |
| SettingsProfileRepository | Resolve an already-authenticated local profile ID to a storage namespace; enumerate profile metadata | Authentication, identity proof, gameplay values |
| SettingsSnapshotStore | Read/write bytes, atomic replacement, durability result, backup rotation | Parsing settings semantics, selecting a profile |
| SettingsMigration | Pure version-to-version transformation with explicit source/target versions | File I/O, implicit defaults, network calls |
| SettingsRecoveryCoordinator | Validate candidates, select one complete generation, report recovery decision | Merging arbitrary partial snapshots or silently inventing values |

Core APIs should receive an explicit repository/store abstraction. Do not let SettingsRegistry infer a current user or derive a path from a display name.

## 3. Identity and namespace contract

- A Profile snapshot is keyed by an opaque, stable, locally generated profile identifier (UUID or equivalent fixed-format identifier), not display name, email, platform username or mutable label.
- Global settings have a device-install namespace. Profile settings have a profile namespace. Match settings remain session-scoped unless a separately approved product decision introduces durable match presets.
- The storage adapter must validate identifier syntax and canonicalize the namespace before path construction. Reject traversal, separators, reserved device names and malformed identifiers.
- Identity resolution is an input precondition. A profile rename must not move or orphan its settings. Deleting a profile must be an explicit lifecycle operation with a defined export/retention policy; it must not be inferred from a missing profile record.
- No cloud/account identity, encryption key management or personal data fields are introduced by this proposal.

## 4. Atomic save protocol

The storage adapter must expose a result that distinguishes Saved, Unchanged, InvalidSnapshot, Conflict, WriteFailed, FlushFailed, ReplaceFailed and UnsupportedDurability. Do not report success merely because serialization or a buffered write succeeded.

Use immutable generation records plus one atomic commit pointer/manifest; do not implement backup rotation by repeatedly overwriting the only previous file. For a filesystem implementation, the required sequence is:

1. Serialize and validate the complete snapshot in memory before touching storage.
2. Resolve and open the namespace directory through a platform-safe directory handle; reject symlink/path traversal and use exclusive creation.
3. Write a uniquely named immutable generation record in that directory. The record includes the complete envelope and generation; write all bytes, handle short writes/interruption, then flush file contents and required metadata.
4. Re-open and validate the generation record, including framing, namespace, payload length and digest.
5. Atomically replace the small commit manifest/pointer so it references the new immutable generation and records the prior committed generation as the recovery predecessor. The manifest replacement itself must use a same-directory temporary file, flush, atomic replace and directory flush where supported.
6. Re-open and validate the committed manifest and referenced generation before returning Saved.
7. Retain the configured bounded set of immutable generations. Garbage collection is a separate post-commit operation and may delete only generations that are not referenced by the current manifest, its recovery predecessors, or an in-progress recovery. A failed cleanup never rolls back a successful commit.

This ordering ensures a crash before manifest replacement leaves the old commit selected and the new record as an uncommitted orphan; a crash after replacement leaves a pointer to a fully written generation. The implementation must still verify the actual platform's atomic-replace and flush guarantees rather than assume them.

Platform implementations must document where atomic rename/replace, file flush and directory flush semantics differ. If a platform cannot meet the durability contract, return UnsupportedDurability or a weaker explicitly named result; do not silently label it atomic.

## 5. Generation and concurrent-writer contract

Each immutable committed envelope carries:
- format/schema version;
- scope and profile namespace (for Profile only);
- monotonically increasing generation within that namespace;
- payload byte length;
- cryptographic digest of the exact payload bytes;
- payload bytes (the existing PLSETTINGS snapshot is initially retained as the payload).

A save request includes the generation last observed by the caller. Compare-and-swap must be serialized across all writers for a namespace by a platform-appropriate inter-process lock or transactional primitive covering: read current manifest, compare expected generation, allocate next generation, publish the new immutable record, and atomically replace the manifest. An in-process mutex alone is insufficient when multiple processes or instances can write the same profile.

A mismatch returns Conflict and preserves both the existing committed generation and the caller's unsaved in-memory state. The lock must be released on every error path and after process termination; lock recovery/stale-owner handling must be specified per platform. No implicit last-writer-wins behavior.

Generation overflow is a hard error; never wrap. Digest algorithm and envelope canonicalization must be specified in an implementation RFC before coding. A digest detects accidental corruption; it is not authentication or tamper-proofing.

## 6. Recovery policy

Recovery enumerates the current commit manifest, its explicitly recorded predecessor generations, and any other retained immutable generation records. Orphan temporary files and unreferenced generation records are never promoted merely because they have a larger number or newer timestamp. Each candidate is independently checked for:
- complete envelope framing and supported version;
- namespace and scope match;
- payload length and digest;
- successful migration (if needed);
- successful full SettingsRegistry import validation.

Selection is deterministic: follow the manifest's committed generation first when valid; if it is invalid, select the highest valid generation in the manifest's recorded recovery chain. If two retained candidates claim the same generation but differ in digest or bytes, return RecoveryAmbiguous and require an explicit recovery decision; do not pick by filename or timestamp. A candidate outside the committed recovery chain may be surfaced for diagnostics, but must not be silently promoted.

If the selected committed generation is corrupt but a predecessor is valid, restore by publishing a new generation containing that complete predecessor payload, then atomically commit a new manifest and emit a recovery event. Never merge records from different generations. If no candidate validates, preserve all source bytes for diagnostics/export and return NoRecoverableSnapshot; do not silently reset to defaults. The caller may separately offer an explicit user-authorized reset.

Recovery result must include the selected generation, source (current/predecessor), migration steps applied, and any rejected-candidate reason codes. Do not log settings values or raw profile identifiers.

## 7. Migration contract

- Migrations are explicit, deterministic, one-version-at-a-time transformations: N -> N+1.
- Each migration declares accepted source version, target version, required/optional keys, rename rules, type conversions, and any lossy behavior.
- No implicit reinterpretation of units, booleans, numeric ranges or enum strings. Lossy or ambiguous migration returns a typed failure and preserves the original bytes.
- Migrations operate on parsed data structures, not files, and are idempotence-tested where applicable.
- Unknown future versions are rejected and preserved. Never downgrade by deleting unknown fields.
- Migration must not modify gameplay balance, AI difficulty, physics, tactical weights, or defaults.

## 8. Failure-injection acceptance matrix

A future implementation is not acceptable until tests inject each failure at the indicated boundary and prove the previous committed generation remains recoverable.

| Injected failure | Required observable result |
|---|---|
| Temp create denied / disk full | Save fails; old generation intact |
| Short write / interrupted write | Save fails; partial temp never selected |
| File flush failure | Save fails; no success status |
| Backup rotation failure | Old primary or backup remains recoverable; no destructive continuation |
| Atomic replace failure | Save fails; old committed generation remains selected |
| Directory flush unsupported/fails | Platform-specific durability result; never claim stronger guarantee |
| Process termination after each protocol step | Restart selects only a fully validated generation |
| Primary truncated / digest mismatch | Valid backup selected; recovery event emitted |
| All candidates corrupt | NoRecoverableSnapshot; bytes preserved; no default reset |
| Two writers use same expected generation | Exactly one commit succeeds; other gets Conflict |
| Profile renamed | Same opaque profile namespace resolves unchanged |
| Wrong profile or scope envelope | Candidate rejected; no cross-profile import |
| Old supported schema | Deterministic migration, provenance retained |
| Unknown future schema | Rejected and preserved; no downgrade |
| Duplicate generation with different bytes | RecoveryAmbiguous; no arbitrary winner |

Tests must include real process restart/crash tests on supported CI platforms in addition to unit-level fault injection. Unit tests alone do not establish filesystem crash consistency.

## 9. Security, privacy and observability

- Restrict file permissions to the current user where the platform supports it.
- Treat profile identifiers and settings paths as untrusted inputs at the storage boundary.
- Avoid symlink/path traversal and time-of-check/time-of-use hazards; use platform-specific safe directory-handle APIs where available.
- Do not store secrets, authentication tokens or credentials in SettingsRegistry.
- Do not claim encryption at rest. If product requirements later demand it, define key lifecycle, recovery and platform keystore integration in a separate security review.
- Telemetry may record status codes, platform, schema version and recovery source; it must not include setting values, file contents or raw profile IDs.

## 10. Implementation gates

**Gate P0 — contract review:** approve namespace model, generation envelope, backup retention count, platform durability matrix, and user-facing recovery behavior.

**Gate P1 — portable interfaces:** define store/repository/migration interfaces and typed error model; no platform file I/O yet. Unit-test compare-and-swap and migration logic.

**Gate P2 — platform store:** implement atomic save/read for each supported platform with documented durability guarantees and failure injection.

**Gate P3 — recovery:** implement bounded candidate validation, deterministic selection, recovery events and no-reset-on-corruption behavior.

**Gate P4 — lifecycle integration:** profile create/rename/delete, shutdown save, explicit save, settings UI error handling, and migration rollout.

**Gate P5 — release evidence:** process-crash matrix on each supported platform, profile isolation tests, concurrency tests, migration fixtures, security review and user-facing recovery review.

No gate is implicitly passed by this document. The current state remains **design-only**. The existing SettingsRegistry and snapshot codec remain unchanged.

## 11. Decisions deliberately left open

1. Whether backup retention is one previous generation or a bounded multi-generation ring.
2. Whether Global settings share the same envelope/store implementation as Profile settings (recommended: same protocol, separate namespace).
3. Which platform durability guarantees are mandatory for each supported target.
4. Whether recovery is automatic when exactly one valid candidate exists or requires user confirmation in selected product contexts.
5. Whether profile export/import is in scope for the first persistence release.

Until these decisions are reviewed, do not implement guessed product behavior or claim durable persistence is complete.


## 12. Project Control P0 decisions — 2027-01-02

**Status: OWNER-APPROVED BY STANDING DELEGATION.** These are reversible project defaults for the portable contract. They do not assert that any platform provides the required filesystem guarantees, and they do not pass P2–P5.

| Decision | Selected default | Rationale / trade-off |
|---|---|---|
| Retention | Keep exactly the current committed generation and its one committed predecessor. | Smallest useful recovery window; bounds storage and garbage collection. A longer history can be added later without changing the envelope. |
| Global/Profile store | Use the same envelope, digest, manifest and CAS protocol, with distinct typed namespaces. | Reduces duplicated persistence logic while preserving isolation. Match scope remains session-only. |
| Payload digest | SHA-256 over the exact serialized PLSETTINGS payload bytes. | Widely implemented and deterministic; detects accidental corruption but is not authentication. |
| Generation | Unsigned 64-bit monotonically increasing generation per namespace; overflow is a hard error. | Provides explicit CAS/recovery ordering without timestamp dependence. Never wrap or infer order from filenames. |
| Recovery | Automatically recover from the one recorded predecessor only when the current committed generation is invalid and the predecessor is fully valid. Preserve all bytes and return NoRecoverableSnapshot or RecoveryAmbiguous otherwise; never reset to defaults. | Deterministic and least-surprise for a single unambiguous recovery path. Ambiguity remains explicit. |
| Profile import/export | Out of scope for the first persistence slice. | Avoids introducing an unreviewed portability, identity-transfer or privacy contract. |
| Concurrency | Require namespace-scoped inter-process serialization around read-current / compare / allocate / publish / manifest replace. | In-process locking alone cannot protect concurrent game instances. |
| Unsupported durability | If a platform cannot demonstrate the required file flush, atomic replace and directory metadata durability, return UnsupportedDurability (or a separately named weaker status); do not report Saved. | Prevents overstating platform guarantees. |

### Validation and rollback

- **Assumptions:** the initial supported local-store implementation can expose a stable opaque namespace and an inter-process lock; no cloud/account identity is needed.
- **Confidence:** high for the portable protocol defaults; low/undetermined for platform-specific atomicity and crash guarantees until measured and documented per target.
- **Validation:** unit-test envelope framing, SHA-256, monotonic generation, CAS conflict preservation, recovery selection and error paths; then run process-crash/failure-injection tests on every supported platform before claiming durable acceptance.
- **Rollback:** these choices are isolated in the storage boundary. Before any persisted production data exists, changing retention or recovery UX requires only a contract/version update. After data exists, migration must preserve both committed generations and must never silently discard user settings.
- **Still not approved by evidence:** specific OS/API implementation, directory-flush guarantees, permission model, profile identity provisioning, user-facing recovery UI, and platform release acceptance. Those remain P2–P5 gates.

These defaults authorize the next platform-independent interface slice only. They do not authorize guessed filesystem code or a claim of durable persistence.
