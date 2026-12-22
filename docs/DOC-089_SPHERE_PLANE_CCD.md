# DOC-089 — Generic Sphere-Plane Continuous Collision Detection

- Version: 0.1.0
- Date: 2026-12-22
- Status: IMPLEMENTED PRIMITIVE — CI #79–#81 SUCCESS; hardening CI #82–#83 pending at record creation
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
- GitHub Actions #79, #80 and #81 SUCCESS for the initial implementation and regression tests.
- CI #82 and #83 were triggered by numeric-overflow hardening and deep-initial-penetration coverage; their final status must be checked before claiming the full CHG-165 sequence passed.

## 5. Explicit limitations

- Infinite static plane only; no finite pitch rectangle, boundary edge, goal frame, post, crossbar or net.
- No acceleration/gravity trajectory, curved sweep, rotating plane or moving plane.
- No impulse/friction/positional response.
- Not integrated into World-Step; ball-ground scheduling and remainder-of-step integration remain future work.
- No physical calibration or gameplay tuning is implied.

## 6. Next gate

Before integrating this primitive into World-Step, define deterministic ordering between player and plane contacts, time advancement and response ownership, repeated zero-time contact policy, and the interaction between force integration and contact iteration budgets. Keep all coefficients caller-supplied until scenario evidence supports calibration.
