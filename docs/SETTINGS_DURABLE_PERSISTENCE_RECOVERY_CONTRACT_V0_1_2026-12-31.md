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

For a filesystem implementation, the required sequence is:

1. Serialize and validate the complete snapshot in memory before touching the destination.
2. Create a uniquely named temporary file in the **same directory** as the destination, using exclusive creation and restrictive permissions.
3. Write all bytes; handle short writes and interruption; then flush file contents and metadata using the platform's strongest supported durability primitive.
4. Preserve the previous known-good generation as a backup using a documented replace/rotation protocol that never first destroys the only known-good copy.
5. Atomically replace the destination with the completed temporary file; flush the containing directory where supported.
6. Re-open and validate the committed generation (or verify an equivalent durable commit record) before returning Saved.
7. Clean up abandoned temporary files only after candidate discovery has established that they are not the only recoverable generation.

Platform implementations must document where atomic rename/replace, file flush and directory flush semantics differ. If a platform cannot meet the durability contract, return UnsupportedDurability or a weaker explicitly named result; do not silently label it atomic.

## 5. Generation and concurrent-writer contract

Each committed envelope carries:
- format/schema version;
- scope and profile namespace (for Profile only);
- monotonically increasing generation within that namespace;
- payload byte length;
- cryptographic digest of the exact payload bytes;
- payload bytes (the existing PLSETTINGS snapshot is initially retained as the payload).

A save request includes the generation last observed by the caller. The store performs compare-and-swap semantics: commit only if the currently selected generation still equals the expected generation. A mismatch returns Conflict and preserves both the existing committed generation and the caller's unsaved in-memory state. No implicit last-writer-wins behavior.

Generation overflow is a hard error; never wrap. Digest algorithm and envelope canonicalization must be specified in an implementation RFC before coding. A digest detects accidental corruption; it is not authentication or tamper-proofing.

## 6. Recovery policy

Recovery enumerates the primary committed envelope and the bounded backup generations. Each candidate is independently checked for:
- complete envelope framing and supported version;
- namespace and scope match;
- payload length and digest;
- successful migration (if needed);
- successful full SettingsRegistry import validation.

Selection is deterministic: choose the valid candidate with the highest committed generation. If two candidates claim the same generation but differ in digest or bytes, return RecoveryAmbiguous and require an explicit recovery decision; do not pick by filename or timestamp.

If the primary is corrupt but a backup is valid, restore the complete backup as a new committed generation and emit a recovery event. Never merge records from different generations. If no candidate validates, preserve all source bytes for diagnostics/export and return NoRecoverableSnapshot; do not silently reset to defaults. The caller may separately offer an explicit user-authorized reset.

Recovery result must include the selected generation, source (primary/backup), migration steps applied, and any rejected-candidate reason codes. Do not log settings values or raw profile identifiers.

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
