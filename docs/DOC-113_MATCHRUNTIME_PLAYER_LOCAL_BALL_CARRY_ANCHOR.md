# DOC-113 — MatchRuntime Player-Local Ball Carry Anchor

- **Version:** 0.1.0
- **Status:** IMPLEMENTED PROTOTYPE — EXACT-HEAD CI PENDING; GAMEPLAY CALIBRATION OPEN
- **Scope:** Optional kinematic ball-follow behavior for an existing MatchRuntime possession owner.

## Purpose

Close the gap between possession ownership and visible ball control. When explicitly enabled, MatchRuntime keeps the ball at a caller-authored offset in the owning player's local XY frame and advances that offset with the player's fixed-step translation and heading change.

This is an opt-in prototype control constraint. It is not a physical dribble solver, foot animation, or approved gameplay tuning.

## Contract

- `MatchRuntimeConfig::ballCarryAnchor` is absent by default; existing behavior is unchanged when it is not configured.
- `BallCarryAnchorConfig::localOffset` is authored in player-heading space. Positive local X is forward; local Y is lateral. It is rotated by the player's current heading.
- Ball center height is set to `groundHeight + ballRadius`.
- For each fixed step, the runtime derives the start anchor from current player motion and the end anchor from proposed player motion. The ball begins at the start anchor and receives the displacement-over-step velocity needed to follow the end anchor through the normal WorldStep scheduler.
- A successful contact-gated Kick or Pass overrides the carry velocity and releases possession through the existing possession transition path. A rejected action does not release possession.
- The existing possession retention gate remains authoritative after WorldStep. A collision can displace the ball far enough to end possession.
- The anchor is deterministic and uses only caller-supplied offset, player state, ball radius, ground height and fixed-step duration.

## Geometry validation

When an owner exists and the feature is enabled:
- The radial offset must exceed the sum of the owner's capsule radius and ball radius. This conservative clearance prevents the anchored ball from starting inside/touching the owner capsule.
- The 3D distance from the player's ground-plane origin to the anchored ball center must remain within the configured possession retention radius.
- Non-finite offsets, overflowed anchor positions/velocities and invalid geometry are rejected.

These checks are geometric safety constraints, not calibrated football dimensions or player attributes.

## Verification plan

The MatchRuntime regression suite covers:
- Ball follows owner translation while preserving configured relative offset.
- Ball follows owner heading rotation.
- A successful foot-contact Kick overrides the anchor and releases possession.
- An anchor overlapping the owner capsule or outside retention is rejected.
- Existing behavior remains unchanged when the optional config is absent.

Exact-head C++ Simulation Core and Artwork Validation CI results are recorded in the implementing PR after completion. No local build or browser test is claimed by the GitHub-only workflow.

## Explicit limitations

- The anchor is kinematic: it snaps to the configured player-relative control point each step. It does not model repeated foot taps, ball deformation, spin, ankle/foot animation, limb rigging, or a measured dribble trajectory.
- The offset is supplied by the scenario/host; no default or production value is introduced.
- Ball-foot action geometry remains caller-supplied in world space. This change does not yet derive a moving foot proxy from a player animation or split a fixed step at swept foot-contact time of impact.
- Pass/Kick strike payloads, aim, power, spin and contact timing remain caller-supplied.
- No gameplay calibration, football realism, full-match acceptance or Unreal Engine readiness is claimed.

## Next integration boundary

The next engineering slice should connect a time-varying foot proxy to the existing swept BallFootAction API and integrate its time of impact with WorldStep's piecewise ball trajectory. That work must preserve the existing fixed-step determinism and avoid applying a strike before verified contact.
