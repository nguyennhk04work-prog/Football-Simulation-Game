# DOC-088 — World-Step Contact Coordinator V1

- **Version:** 0.1.0
- **Date:** 2026-12-22
- **Status:** IMPLEMENTED CANDIDATE — CI #73–#87 SUCCESS
- **Related:** DOC-087

## 1. Scope

V1 implements an engine-independent deterministic coordinator for one ball sphere, a caller-supplied collection of translating player capsules, and an optional static infinite plane. It schedules the earliest swept ball/capsule or ball/plane impact, advances participating bodies to impact, applies the existing normal/friction response, records a typed contact event, and recomputes the remaining interval.

## 2. API and ownership

- WorldStepInput carries interval duration, ball geometry/body and stable ball ID, player records, collision filters, restitution, friction and a required maximum contact-iteration budget. An optional static plane can be supplied; it uses the same caller-supplied restitution/friction coefficients.
- WorldPlayerBody carries a stable opaque numeric ID, world-space capsule, velocity/inverse mass and collision filter.
- stepWorld() validates the complete input before constructing and changing its local result state. It does not mutate caller input.
- WorldStepResult returns final/partial states, elapsed and remaining time, status and contact events.
- Equal-time player contacts are ordered by ascending player ID using exact TOI equality. If a plane and a player have exactly equal TOI, the static plane wins; player input ordering therefore does not decide player/player ties.
- WorldContactEvent identifies whether its target is a player or the static plane. For a plane event, playerId is the documented sentinel 0 and must not be interpreted as a player identity.
- Contact events preserve the caller-supplied ball ID and selected player ID.
- Collision filters are evaluated symmetrically through the existing shouldCollide() primitive.

## 3. Time and repeated-contact policy

All bodies are linearly advanced using their current velocity over the remaining duration. After a contact, the impacted ball/player velocities are updated and the remaining interval is re-predicted. A zero-time contact that produces no normal or friction response is suppressed for the current instant to avoid repeatedly processing an already-separating/tangential pair.

If a further impact exists after the caller-supplied contact budget is consumed, the function returns ContactIterationLimitReached and preserves the unconsumed time. It does not silently advance or discard that time.

## 4. Explicit limitations

- One ball sphere versus N player capsules and at most one caller-supplied static infinite plane; no ball/ball, player/player, finite pitch bounds, goal, post or crossbar collision scheduling.
- Capsule translation is linear and does not rotate or deform.
- No gravity/force integration, acceleration, spin, angular impulse, positional correction, broad phase, simultaneous multi-contact manifold or animation/rig mapping.
- The caller must supply consistent world units and velocity/time units.
- This is a deterministic engineering slice, not evidence of calibrated football realism or a complete gameplay loop.

## 5. Verification

Five initial scenario tests cover earliest contact and remainder advancement, stable player-ID tie-breaking, collision filtering, explicit iteration-budget exhaustion and duplicate-ID rejection. GitHub Actions #73 SUCCESS on the corrected two-impact budget fixture; #74 and #75 SUCCESS after adding stable ball identity to the event contract. A dedicated ball-ID assertion also passes in #76. Configure, warning-as-error Build and all 7 CTest suites passed.


## 6. Extended regression verification — CI #77 and #78

- CI #77 added player-order permutation and free-flight capsule advancement/time-conservation checks.
- CI #78 added static-player response, caller-input immutability and elapsed/remaining time conservation checks for completed and iteration-limited steps.
- [GitHub Actions run #78](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51053994416) completed SUCCESS on commit `642a55d82cb5faf9071feb040c96c7e014792e4e`. Configure, warning-as-error Build and all seven CTest suites passed.
- These tests increase confidence in the existing V1 contract; they do not add gravity, pitch geometry, angular response, multi-contact manifolds or empirical calibration.


## 7. Static-plane scheduling extension — CI #84–#87

- WorldStepInput accepts an optional `PlaneCollider`. Plane geometry is validated before stepping.
- The coordinator compares the plane TOI with all player-capsule TOIs and resolves the earliest candidate. Exact plane/player TOI ties deterministically select the plane; exact player/player ties continue to use ascending player ID.
- Plane response treats the plane as a static body (inverse mass 0) and uses the caller-supplied world restitution and friction. It does not invent ground-specific coefficients.
- Contact events now carry a target kind. Static-plane events use playerId 0 as a sentinel; consumers must inspect target before interpreting playerId.
- Regression scenarios cover plane bounce and remainder advancement, mixed plane/player exact-time ordering, and invalid plane normal rejection. CI #84 and #85 SUCCESS; #86 exposed a test fixture whose player contact was earlier than the plane (test expectation corrected); #87 SUCCESS after correction. Configure, warning-as-error Build and all seven CTest suites passed.
- This extension still models an infinite static plane only. It does not add gravity, rolling friction over time, finite pitch boundaries or a playable ground-contact loop.

## 8. Guarded constant-acceleration ball stepping — CI #98–#99

- WorldStepInput now accepts ballAcceleration, interpreted as constant world-space acceleration in caller-consistent units.
- When acceleration is non-zero, the coordinator advances the ball with exact constant-acceleration kinematics and schedules static-plane TOI with sweepAcceleratedSphereAgainstPlane. Plane response uses the ball velocity evaluated at the exact contact time, not the start-of-step velocity.
- After rebound, the coordinator recomputes the next accelerated TOI over the remaining interval. The accelerated plane query distinguishes an initially touching sphere moving away from a later return impact, allowing repeated bounce detection in one world step.
- Safety guard: non-zero acceleration with any player capsules is rejected because curved ball/player CCD is not implemented. An initially resting/touching ball under acceleration directed into the plane is also rejected; a sustained unilateral resting-contact solver is not part of this slice.
- Regression tests cover two gravity-driven plane impacts in one step, remainder/time conservation, correct contact-time velocity response, and both unsupported-input guards.
- CI #98 exposed a final-position regression in the initial test pass; the contact-velocity handling was corrected. CI #99 SUCCESS on the corrected test suite: Configure, warning-as-error Build and all 7/7 CTest suites passed.
- This is a guarded vertical slice, not full gravity-aware match simulation. No curved ball-player collision, rolling resistance, finite pitch or goal geometry, rotation/spin, or calibrated gravity value is introduced.
