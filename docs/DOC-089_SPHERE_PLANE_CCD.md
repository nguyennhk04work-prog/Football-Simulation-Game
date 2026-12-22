# DOC-089 — Generic Sphere-Plane Continuous Collision Detection

- Version: 0.2.0
- Date: 2026-12-22
- Status: IMPLEMENTED PRIMITIVES — CI #79–#83 and #92 SUCCESS
- Related: DOC-076, DOC-088

## 1. Purpose

Provide a geometry-only continuous collision query for a sphere moving linearly against a static infinite plane. This is an engine-independent primitive intended to be evaluated for later World-Step scheduling; it does not itself advance bodies or apply collision response.

## 2. Plane convention

`PlaneCollider` represents the plane equation:

`dot(normal, point) = offset`

- `normal` must be finite and unit length within the API tolerance.
- The supported non-penetrating half-space is where signed center distance `dot(center, normal) - offset` is at least the sphere radius.
- The returned contact normal points from the plane toward the sphere.
- The returned contact point is the sphere center at impact minus normal × sphere radius.

## 3. Sweep contract

- Input is a linear sphere-center segment over normalized time [0, 1].
- A crossing from positive clearance to zero/negative clearance returns the first plane time of impact.
- An initial overlap or touching state is reported at time zero. Penetration is max(0, radius − signed center distance), including when the center is behind the plane.
- A sweep that remains separated, or moves away from the plane while initially separated, returns no hit.
- Invalid radius, non-finite geometry/offset and non-unit normal are rejected. Numeric overflow in signed-distance and interval calculations is rejected rather than returned as a false hit.

## 4. Verification

- Regression tests cover high-speed crossing, initial overlap, deep initial penetration, miss, arbitrary plane orientation and invalid input.
- GitHub Actions #79, #80 and #81 SUCCESS for the initial implementation and regression tests. CI #82 SUCCESS for numeric-overflow hardening. CI #83 SUCCESS for deep-initial-penetration coverage. All five runs passed Configure, warning-as-error Build and all seven CTest suites.

## 5. Explicit limitations

- Infinite static plane only; no finite pitch rectangle, boundary edge, goal frame, post, crossbar or net.
- No moving or rotating plane.
- Added a separate exact constant-acceleration sphere-plane query in v0.2.0; this remains a geometry query and is not yet integrated into World-Step.
- No impulse/friction/positional response.
- Not integrated into World-Step; ball-ground scheduling and remainder-of-step integration remain future work.
- No physical calibration or gameplay tuning is implied.

## 6. Constant-acceleration plane sweep — v0.2.0

- Added `sweepAcceleratedSphereAgainstPlane(start, initialVelocity, acceleration, durationSeconds, radius, plane)`.
- Solves the signed plane-clearance equation as a quadratic in physical time and returns the earliest valid root in the requested interval.
- Uses the first non-negative root when a trajectory crosses the plane twice; reports initial penetration at time zero; returns no hit for a miss or a trajectory moving away.
- Contact point is evaluated on the accelerated trajectory and projected to the plane surface. Returned timeFraction is normalized to [0, 1].
- Tests cover gravity-driven impact, two-root first-impact selection, miss, initial overlap, invalid duration and invalid plane normal.
- CI #92 SUCCESS: Configure, warning-as-error Build and 7/7 CTest suites passed.

## 7. Explicit next gate

The accelerated plane query is not yet integrated into World-Step. Before doing so, define how the coordinator advances player capsules while the ball follows a curved trajectory, how velocity is updated at impact, and how the remaining interval is resumed after response. Keep all coefficients caller-supplied until scenario evidence supports calibration.
