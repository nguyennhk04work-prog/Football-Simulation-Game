# DOC-091 — Accelerated Sphere-Plane Continuous Collision Detection

- Version: 0.4.0
- Date: 2026-12-22
- Status: IMPLEMENTED GEOMETRY PRIMITIVE + GUARDED WORLD-STEP INTEGRATION — CI #92 and #95–#99 SUCCESS
- Related: DOC-089, DOC-090, DOC-088

## 1. Purpose

Find the earliest contact between a sphere following constant-acceleration motion and an infinite static plane over a caller-supplied time interval.

## 2. Trajectory and time of impact

For initial center p₀, initial velocity v₀, constant acceleration a and physical time t:

p(t) = p₀ + v₀·t + ½·a·t²

The plane is dot(n, p) = offset, where n is unit length. The sphere first touches the plane when:

dot(n, p(t)) - offset - radius = 0

This is a quadratic equation in t. The query selects the earliest non-negative real root not exceeding durationSeconds. The result timeFraction is t / durationSeconds, matching the normalized time convention of existing sweep queries.

## 3. Behavior and validation

- Initial overlap or touching is reported at time fraction zero with non-negative penetration.
- No valid root in the interval returns no hit.
- A trajectory with two valid roots selects the earlier root.
- Sphere center is evaluated on the accelerated trajectory; contact point is the sphere's plane-facing surface point.
- Inputs must be finite; duration must be non-negative; radius must be positive; plane normal must be unit length.
- Non-finite computed geometry is rejected.

## 4. Regression coverage

- Gravity-driven impact from rest.
- A trajectory that crosses the plane twice; earliest root selected.
- Tangential double-root contact.
- Zero-acceleration equivalence with the linear plane sweep.
- Sphere moving away from plane.
- Initial overlap and penetration.
- Negative duration and non-unit plane normal rejection.
- CI #92 and #95–#97 SUCCESS: Configure, warning-as-error Build and all 7/7 CTest suites passed in each run.

## 5. Explicit limitations

- Infinite static plane only; no finite pitch, boundary, goal, posts or crossbar.
- Constant acceleration only; no drag, lift, Magnus effect or rotational state.
- Does not resolve impulses or update velocity after impact.
- Not integrated into World-Step. Player capsule sweeps still use linear motion; no accelerated sphere-capsule or accelerated moving-capsule TOI is provided.
- No gameplay or real-world calibration constants are introduced.

## 6. Next gate

Integrate acceleration-aware plane events into World-Step without violating elapsed/remaining time conservation, deterministic contact ordering, contact iteration limits or post-impact remainder advancement. Player-capsule interaction must either receive an exact supported curved-trajectory query or a separately specified deterministic bounded approximation with documented error behavior.

- Interval-end impact (`timeFraction = 1`) and zero-duration semantics are covered: a zero-duration query reports only initial contact and never predicts a future hit.
- CI #96 SUCCESS: Configure, warning-as-error Build and all 7/7 CTest suites passed.

- Near-linear quadratic regression: a very small non-zero acceleration must retain the finite earliest impact root instead of behaving like a missed/unstable root.
- CI #97 SUCCESS: Configure, warning-as-error Build and all 7/7 CTest suites passed.

## 7. World-Step integration boundary — CI #98–#99

- The primitive is now used by World-Step when ballAcceleration is non-zero and the player list is empty.
- Impact response is evaluated using the exact incoming velocity at TOI; the remainder is then advanced under the same constant acceleration. A later return impact can be scheduled in the same world step.
- Initial touching while separating is not treated as a new zero-time collision; the later positive root remains eligible.
- Guardrails explicitly reject accelerated ball steps with player capsules and unsupported initial resting contact under inward acceleration.
- CI #98 exposed a regression in the first integration test; corrected by resolving the impulse from the contact-time velocity. CI #99 SUCCESS: warning-as-error Build and 7/7 CTest suites PASS.
