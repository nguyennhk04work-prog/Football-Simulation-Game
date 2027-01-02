# DOC-117 — Unified WorldStep and Moving-Foot Event Scheduler Contract

**Status:** DESIGN CONTRACT — IMPLEMENTATION NOT STARTED  
**Issue:** #385  
**Baseline:** PR #382, `65dd3cd31c623d41cc4f4d8f5d4a41bb3b6e3be3`  
**Scope:** Simulation Core only. This document does not claim implementation, test, Unreal, or gameplay acceptance.

## 1. Why a scheduler boundary is required

The current `MatchRuntime.cpp` calls `stepWorld()` for the entire fixed step, searches the completed ball trajectory for a moving-foot hit, then replays a prefix and suffix. This produces a useful prototype, but the foot candidate is not in the same candidate-selection loop as player-capsule and static-plane contacts. If a collision changes the owner trajectory before the foot candidate, the current code defers the action rather than recomputing against the changed owner path.

The next implementation must not add another independent simulation path. `WorldStep` remains the sole authority for ball/player/plane collision response; MatchRuntime supplies a moving-foot candidate source to the same event scheduler.

## 2. Proposed internal boundary

Introduce an internal candidate/event interface shared by WorldStep and MatchRuntime. Keep public high-level `stepWorld(input, result)` behavior source-compatible by implementing it as a loop over the lower-level scheduler primitive.

Conceptual data (names are illustrative until the code/API review):

- `WorldStepClock`: fixed-step elapsed time and remaining duration, both measured in seconds from the original fixed-step start.
- `WorldEventCandidate`: event kind (player capsule, static plane, moving-foot action), normalized TOI in the current remaining interval, stable target/player ID, and collision/action payload.
- `WorldStepContinuation`: current ball state, current player states, current owner motion state, clock, accumulated events and trajectory segments, contact count, and same-time ignored-contact bookkeeping.
- `findEarliestWorldCandidate(state, remaining)`: returns the earliest authoritative player/plane collision using the existing filters and CCD routines.
- `findMovingFootCandidate(state, ownerState, remaining)`: derives the player-local proxy from the current owner pose and proposed motion for this remaining interval, then sweeps against the current ball trajectory model.
- `advanceFreeFlight(state, dt)`: advances ball and player bodies once, records one trajectory segment on the original fixed-step time axis.
- `resolveWorldCandidate(...)` / `resolveFootCandidate(...)`: resolve exactly one selected event at its verified state; no stale precomputed suffix is accepted.

The candidate payload must be sufficient to avoid recalculating an impact from an unrelated pre-collision trajectory. Any candidate is invalidated after every event response.

## 3. Single-clock event loop

For each fixed step:

1. Initialize one continuation state at absolute step time 0 and remaining time `fixedStepSeconds`.
2. Query the earliest world collision and (if a valid action is pending) the earliest moving-foot TOI from that exact current state and remaining interval.
3. Convert both normalized TOIs to physical seconds in the remaining interval. Compare using a documented scale-aware tolerance based on the fixed-step duration and floating-point precision; do not compare unrelated local fractions.
4. If a world and foot event are within tolerance, resolve the world event first. Advance once to that event, append its event/trajectory record, update player and ball velocities, then recompute every candidate. Do not apply two incompatible impulses at a stale shared state.
5. Otherwise advance once to the earliest event. Resolve it, update the state and contact/action budget, and recompute all candidates.
6. If no candidate exists, advance the remaining interval once and finish.
7. Return explicit non-completion when the world contact budget is exhausted or CCD becomes uncertain. Never mark an incomplete interval as completed.

All recorded event and trajectory times are relative to the original fixed-step start. MatchRuntime adds the fixed-step match-start time exactly once when appending to match-level output.

## 4. Moving-foot owner trajectory

The proxy is player-local, with caller-authored dimensions and offsets. At every scheduler iteration:

- derive the proxy start pose from the current owner pose;
- derive its proposed end pose from the owner's current remaining-interval motion, using the same player motion convention as WorldStep;
- preserve the documented vertical capsule shape and current yaw-offset approximation;
- do not carry a proxy segment across a world collision that changes the owner velocity;
- after owner collision response, derive a new proxy path and sweep only over the remaining interval.

A proxy hit is actionable only if its TOI and contact geometry correspond to the current ball and owner state. No guessed foot animation, rig, anatomical offset, or production calibration is permitted.

## 5. Action and possession semantics

- A miss or rejected Kick/Pass/Trap is observational only: ball state, possession, release marker, and cooldown remain unchanged.
- Kick/Pass applies the existing `applyBallAction` contract once at the selected impact state.
- Successful Kick/Pass releases possession exactly once; Trap follows its existing retention semantics.
- A consumed command cannot be retried on later substeps unless a separate explicit command contract is approved.
- The kinematic carry anchor remains independent and must not silently override a successful action.

## 6. Deterministic ordering and budgets

- Stable player-ID order resolves simultaneous world contacts, preserving current WorldStep behavior.
- Near-equal world/foot TOIs use world-first ordering, followed by a complete candidate recomputation.
- Preserve collision filters, static-plane behavior, contact iteration budget, goal-crossing timestamps, and deterministic replay.
- Contact budget accounting must include world contacts only unless a separately documented shared budget is adopted; either choice must be explicit and regression-tested.
- No event timestamp may decrease; no segment may extend beyond the fixed-step duration; adjacent free-flight segments must join at the resolved state.

## 7. Required regression matrix

| Case | Required assertion |
|---|---|
| Moving owner + moving proxy vs stationary ball | Non-zero TOI; impact uses same fixed-step clock |
| Moving ball + moving proxy | Non-zero TOI; correct impact velocity |
| Miss / rejected action | Ball, possession, release and cooldown unchanged |
| World collision before foot | Recompute foot TOI on post-collision trajectory |
| Foot before later world collision | Apply at TOI; simulate remaining interval from impact |
| Owner collision before foot | Recompute proxy from changed owner path; no stale sweep/defer shortcut |
| Multiple world contacts before foot | Stable event order and monotonic timestamps |
| Near-equal / exact tie | World first, then fresh foot candidate |
| Kick/Pass success | Exactly one action and one possession release |
| Partition/replay | Same state, events, and timestamps |
| Contact budget exhaustion | Explicit incomplete status; no false completion |
| Existing suites | BallFootAction, WorldStep, MatchRuntime pass GCC, Clang, MSVC |

## 8. Implementation sequence and review gates

1. Extract WorldStep's current earliest-candidate search and single-event resolution without changing behavior; add parity tests against the existing `stepWorld` API.
2. Add a scheduler candidate hook for moving-foot CCD, initially behind the existing opt-in config.
3. Move MatchRuntime moving-foot action handling into the common event loop; remove full-step trajectory scan plus prefix/suffix replay.
4. Add the full regression matrix above, including owner-path-change and tie cases.
5. Run exact-head GCC, Clang, and MSVC CTest plus deterministic replay checks; inspect all event/trajectory timestamps.
6. Request independent code review. Do not merge on CI alone.

**Current truth:** this document only fixes the intended architecture and acceptance contract. PR #382 remains the implementation baseline; issue #385 is not complete until code and regression evidence satisfy the matrix.
