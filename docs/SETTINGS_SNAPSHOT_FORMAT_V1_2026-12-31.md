# Settings Snapshot Format v1

## Purpose

The Settings Registry owns typed values and separates Global, Profile and Match
scope. This document specifies its deterministic persistence payload. Storage
transport (filesystem, platform save slot, cloud sync) remains outside
FootballSimCore.

## Wire format

UTF-8 text, LF line endings:

```text
PLSETTINGS<TAB>1<TAB><scope-number><LF>
<type-tag><TAB><hex-encoded-key-bytes><TAB><encoded-value><LF>
...
```

Scope numbers are 0 = Global, 1 = Profile, 2 = Match. Records are emitted in
lexicographic key order. Keys and string values are encoded as lowercase
hexadecimal bytes, so tabs, newlines and arbitrary UTF-8 bytes cannot alter
record framing.

Type tags:
- `b`: boolean, exactly `0` or `1`.
- `i`: signed 64-bit decimal integer.
- `d`: finite decimal floating-point value encoded with
  `max_digits10` precision.
- `s`: hexadecimal string bytes.

## Import contract

Import is transactional: parse and validate every record before changing any
registry value. Import is rejected with `SnapshotPendingChanges` if the target
scope has staged edits; callers must explicitly apply or cancel those edits
before restoring a snapshot. This prevents a later `apply()` from silently
overwriting values that were just imported. A malformed, duplicate, unknown, wrong-scope, wrong-type or
non-finite value rejects the entire snapshot. Existing values remain unchanged
on failure. Keys omitted from a valid snapshot retain their current values;
this supports partial scoped snapshots without silently resetting unrelated
settings.

The version field is strict. Unsupported versions are rejected rather than
guessed or partially interpreted. A future migration layer must explicitly map
old schemas to the current registry definitions before calling import.

## Security and lifecycle boundaries

- The codec does not perform file I/O, encryption, cloud synchronization or
  profile authentication.
- Callers must associate Profile snapshots with a validated profile identity.
- Callers must write snapshots atomically at the storage boundary.
- Match-scoped settings remain session-local unless a product decision
  explicitly defines a durable match preset.
- No gameplay defaults are changed by this format.
