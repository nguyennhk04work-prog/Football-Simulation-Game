# DOC-114 — MatchRuntime Moving Foot Proxy and Piecewise Ball TOI

- **Version:** 0.1.0
- **Status:** IMPLEMENTED PROTOTYPE — EXACT-HEAD CI VERIFIED; GAMEPLAY CALIBRATION OPEN
- **Scope:** Optional caller-authored moving capsule proxy for a single MatchRuntime Kick/Pass/Trap request.

## Purpose

Connect the existing swept ball-foot action primitive to MatchRuntime's authoritative, collision-split ball trajectory. A foot proxy may move because its owner translates or changes heading during a fixed step. Contact is evaluated against each uninterrupted WorldStep trajectory segment, including segments after ball/player/ground collision responses.

## Contract

- `MatchRuntimeConfig::ballFootProxy` is opt-in. When absent, the existing caller-supplied world-space `BallFootActionInput::foot` path is unchanged.
- `BallFootProxyConfig::localOffset`, `centerHeight`, `halfSegmentLength` and `radius` are all caller-supplied. No production foot dimensions, animation timing or player-specific calibration is inferred.
- The proxy is a vertical capsule. Yaw rotates its local XY center offset; the vertical segment itself is yaw-invariant. The center follows a deterministic linear sweep from the current player-local pose to the pose implied by the proposed fixed-step velocity and heading.
- `SweptBallFootActionInput` retains its original linear mode when `durationSeconds == 0`. When duration is positive, it uses exact constant-acceleration sphere-vs-translating-capsule CCD and computes both impact position and impact velocity.
- MatchRuntime first runs a no-action WorldStep to obtain the piecewise authoritative ball trajectory. It searches each positive-duration segment in time order and selects the earliest foot TOI.
- The runtime replays the prefix WorldStep to the selected TOI, applies the action to the prefix's actual impact ball/player state, then runs a suffix WorldStep for the remaining fixed-step duration. Prefix and suffix contact events and trajectory segments are reassembled on the original fixed-step time axis.
- A successful Kick/Pass releases possession through the existing possession transition path. A missed sweep does not apply the action or release possession.
- If the action player's capsule collides with the ball before the candidate foot TOI, the linear proxy path is no longer authoritative for the rest of that step; the action is conservatively deferred (reported as no contact) rather than using stale player motion. A collision at the exact TOI is processed by WorldStep first, then the foot action uses the prefix's post-contact velocity.

## Determinism and event ordering

- All TOIs are normalized by the physical duration of their individual trajectory segment and converted to fixed-step-relative seconds.
- Ball acceleration is constant within each WorldStep segment; collision impulses split segments and are already reflected in each segment's start state.
- Tie ordering is deterministic: WorldStep collision responses at the same timestamp are included in the prefix before the foot action is applied.
- The post-impact suffix is re-simulated from the exact prefix state with the action velocity change. The preflight trajectory after the selected TOI is discarded.
- No strike is applied on a sweep miss or before the selected contact time.

## Verification coverage

The MatchRuntime regression test covers:
- A yaw-driven local-offset sweep that reaches a stationary ball after the beginning of the fixed step.
- A miss that leaves ball velocity and possession unchanged.
- A ball that first collides with a static opponent capsule, then contacts the moving foot proxy on a later WorldStep trajectory segment; the test checks the collision event and the post-collision/pre-foot and post-action segments.
- Prefix/suffix trajectory assembly and Kick possession release.

## Explicit limitations

- This is a kinematic lower-foot/ankle capsule proxy, not a skeletal foot animation, limb rig, sole deformation, repeated dribble taps or a calibrated football strike model.
- The proxy shape is vertical and translates linearly over one fixed step. It does not model arbitrary rotating capsule geometry or nonlinear limb trajectories.
- If the action player's ball collision changes its motion before the candidate foot TOI, the current implementation defers the action for that step rather than reconstructing a post-collision player/foot path.
- BallAction impulse, mass, trap retention, pass aim and shot power remain caller-supplied.
- The implementation does not prove gameplay realism, AI quality, full-match acceptance, browser rendering or Unreal readiness.
