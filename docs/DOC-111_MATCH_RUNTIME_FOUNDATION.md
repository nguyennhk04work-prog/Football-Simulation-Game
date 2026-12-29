# DOC-111 — Match Runtime Foundation

- **Version:** 1.0.0
- **Status:** IMPLEMENTED FOUNDATION — C++ CI VERIFIED; GAMEPLAY AND PRODUCT ACCEPTANCE OPEN
- **Scope:** Engine-independent fixed-step match runtime foundation.

## Purpose

Record the current engine-independent runtime foundation that coordinates a validated 11-v-11 roster, player locomotion, ball free flight, world contact stepping and deterministic fixed-step time accounting.

## Implemented contract

- Requires exactly 22 players, split into two teams of 11, with unique stable player IDs and a distinct ball identity.
- Validates match state, commands and runtime configuration before advancing.
- Applies movement commands by stable player ID.
- Uses a fixed-step accumulator and bounded catch-up substeps; unconsumed time is retained when the per-call substep budget is reached.
- Coordinates player motion and WorldStep, updates ball/player state and returns contact events on the match timeline.
- Preserves input-state immutability by returning an advanced result rather than mutating the caller's input.
- Rejects fixed-step advancement when the next timestamp is non-finite or cannot be represented as strictly greater than the current timestamp.
- Preserves supported resting-ball contact at the configured ground plane across consecutive fixed steps; gravity resumes when the support condition is left.

## Integration record

- PR #165 integrated the MatchRuntime foundation. Exact-head C++ Simulation Core run **52501749953 SUCCESS** (GCC, Clang and MSVC).
- PR #167 added the narrow resting-ball support guard. Exact-head run **52502396930 SUCCESS** (GCC, Clang and MSVC).
- PR #170 added the non-advancing clock precision guard. Exact-head run **52503062163 SUCCESS** (GCC, Clang and MSVC).
- Later collision/CCD hardening was integrated separately by PR #172; it is not a claim that the complete match runtime is accepted.

## Explicit limitations

- This is a runtime foundation, not a playable football match.
- It does not implement tactical/decision AI, goalkeeper behavior, referee rules, offside, fouls, cards, substitutions, score, match phases or full match-result finalization.
- It does not provide full player-player collision/body separation, finite pitch boundaries, goals, nets or out-of-bounds handling.
- Player capsule orientation and animation are not coupled to a presentation rig.
- Movement and contact parameters are not approved gameplay calibration.
- No Unreal integration, build, Play session or runtime acceptance is covered by these C++ CI results.

## Acceptance boundary

C++ CI validates the tested engine-independent code on the exact commits identified above. It does not establish gameplay calibration, full simulation acceptance, Unreal build/runtime or product acceptance. Unreal technical HOLD remains in force; Career remains DEFERRED.
