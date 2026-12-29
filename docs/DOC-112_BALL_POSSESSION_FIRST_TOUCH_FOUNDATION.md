# DOC-112 — Ball Possession and First-Touch Foundation

- **Version:** 1.0.0
- **Status:** IMPLEMENTED PROTOTYPE FOUNDATION — C++ CI VERIFIED; GAMEPLAY CALIBRATION OPEN
- **Scope:** Deterministic possession state transitions and first-touch velocity response.

## Purpose

Record the engine-independent possession layer integrated with MatchRuntime. It models explicit ownership, nearest-player acquisition, retention/release checks, a relative-speed eligibility gate and a one-time first-touch response.

## Public contract

- `BallPossessionState`: optional stable player ID for the current owner.
- `BallControlPlayer`: stable ID plus world-space position and velocity.
- `BallPossessionConfig`: acquisition and retention radii, maximum relative speed, first-touch velocity retention and configured ball mass.
- `updateBallPossession`: deterministic transition function returning new possession state, ball velocity and transition metadata.

## Transition rules

1. Validate finite ball/player state, unique nonzero player IDs and configuration ranges.
2. If an owner exists, reject an owner ID not present in the supplied player set.
3. Retain the current owner while within the retention radius.
4. Otherwise release the current owner and search for a new eligible player.
5. A candidate must be within acquisition radius and below the configured relative-speed threshold.
6. Choose the nearest eligible player; exact distance ties resolve to the lower stable player ID.
7. On acquisition, apply the existing velocity-relative Trap primitive once as the first-touch response.
8. Emit transition metadata when ownership changes; unchanged ownership emits no transition.

## MatchRuntime integration

- MatchState carries possession ownership.
- MatchRuntimeConfig carries possession parameters.
- Each completed fixed substep evaluates possession after world physics.
- First-touch velocity is written back to the match ball state.
- Transition records are returned in MatchAdvanceResult.
- Persisted owner IDs are validated against the active roster even when no fixed substep executes.

## Validation and integration record

- PR #163 integrated the possession foundation. Exact-head C++ Simulation Core run **52500907003 SUCCESS** (GCC, Clang and MSVC).
- PR #165 integrated MatchRuntime ownership/event integration. Exact-head run **52501749953 SUCCESS** (GCC, Clang and MSVC).

## Explicit limitations

- This is an ownership/first-touch foundation, not full dribbling or a playable action system.
- It does not attach the ball to a moving player's dribble anchor or implement pass, shot, tackle, animation or tactical intent.
- Prototype acquisition/retention radii, relative-speed gates, first-touch retention and mass are not approved gameplay calibration.
- It does not establish football realism, balance, gameplay acceptance or Unreal runtime behavior.

## Acceptance boundary

CI validates deterministic code and fixtures on the exact commits; it does not validate gameplay tuning or full match acceptance. Any change to event semantics or calibration requires separate contract review. Unreal technical HOLD remains in force; Career remains DEFERRED.
