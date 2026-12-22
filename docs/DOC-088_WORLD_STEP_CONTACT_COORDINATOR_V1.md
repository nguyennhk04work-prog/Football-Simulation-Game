# DOC-088 — World-Step Contact Coordinator V1

- **Version:** 0.1.0
- **Date:** 2026-12-22
- **Status:** IMPLEMENTED CANDIDATE — CI #73–#78 SUCCESS
- **Related:** DOC-087

## 1. Scope

V1 implements an engine-independent deterministic coordinator for one ball sphere and a caller-supplied collection of translating player capsules. It schedules the earliest swept ball/capsule impact, advances all participating bodies to impact, applies the existing normal/friction response, records an ordered contact event, and recomputes the remaining interval.

## 2. API and ownership

- WorldStepInput carries interval duration, ball geometry/body and stable ball ID, player records, collision filters, restitution, friction and a required maximum contact-iteration budget.
- WorldPlayerBody carries a stable opaque numeric ID, world-space capsule, velocity/inverse mass and collision filter.
- stepWorld() validates the complete input before constructing and changing its local result state. It does not mutate caller input.
- WorldStepResult returns final/partial states, elapsed and remaining time, status and contact events.
- Equal-time candidate contacts are ordered by ascending player ID using exact TOI equality. Input player ordering therefore does not decide exact ties.
- Contact events preserve the caller-supplied ball ID and selected player ID.
- Collision filters are evaluated symmetrically through the existing shouldCollide() primitive.

## 3. Time and repeated-contact policy

All bodies are linearly advanced using their current velocity over the remaining duration. After a contact, the impacted ball/player velocities are updated and the remaining interval is re-predicted. A zero-time contact that produces no normal or friction response is suppressed for the current instant to avoid repeatedly processing an already-separating/tangential pair.

If a further impact exists after the caller-supplied contact budget is consumed, the function returns ContactIterationLimitReached and preserves the unconsumed time. It does not silently advance or discard that time.

## 4. Explicit limitations

- One ball sphere versus N player capsules only; no ball/ball, player/player, pitch, goal, post or crossbar collision scheduling.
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
