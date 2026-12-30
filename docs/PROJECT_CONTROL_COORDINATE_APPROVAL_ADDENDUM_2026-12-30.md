# Project Control Addendum — Coordinate Convention Approval

- Date: 2026-12-30 (UTC+7)
- Authority: explicit Project Owner approval in the active Project Control conversation.
- PR: #289 — Core-to-Unreal coordinate convention.

## Decision

The Project Owner approves:
- Core linear unit = metre; Unreal linear unit = centimetre; scale = 100 cm per Core metre.
- Core +X = pitch length, +Y = pitch width, +Z = up.
- Identity Core X/Y/Z to Unreal X/Y/Z mapping, with no axis swap or reflection.
- Pitch centre as recommended Unreal world origin; adapter offset remains caller-supplied.
- Same-sign yaw as the provisional adapter rule, with radians-to-degrees conversion at the Unreal API boundary.

## Gate disposition

- Gate A IR-05: MET at owner-decision/design-contract level.
- Gate A overall: remains CLOSED pending Project Control review of the full evidence set.
- Gate B: NOT_RUN; actual Unreal basis, origin, scale, cardinal-yaw and round-trip behavior remain unverified.
- UE 5.9: HOLD. This approval is not permission to run builds, UBT/UHT, Editor, Play, packaged runtime, UE-specific tests, or modify Unreal project/source/config files.
- Portable Core/adapter contract work may proceed under the approved convention.

## Follow-up

Update the Master Handoff to point to this addendum and PR #289. When UE work is separately resumed, run only the narrow coordinate-verification experiment before any gameplay vertical slice.
