# DOC-078 — Swept Sphere Continuous Collision Detection

- Code: DOC-078
- Version: 0.1.0
- Status: ENGINEERING SLICE — GITHUB ACTIONS #17 SPHERE / #21 CAPSULE SUCCESS
- Scope: linear swept-sphere versus stationary sphere and capsule time-of-impact queries.

## Purpose

Discrete overlap checks can miss a fast-moving ball when it crosses a small collider between two simulation samples. This slice adds a continuous query for a sphere moving linearly over one normalized interval against a stationary sphere.

## API

`sweepSphereAgainstSphere(startCenter, endCenter, movingRadius, target)`

- The moving sphere center follows a straight segment from startCenter to endCenter.
- The target sphere remains stationary during the query.
- Both radii must be finite and strictly positive; all centers must be finite.
- A hit returns `timeFraction` in [0, 1] and `ContactGeometry`.
- The time fraction is the earliest contact in the interval.
- Contact normal points from the target sphere toward the moving sphere.
- Contact point lies on the target sphere surface.
- First contact has zero penetration.
- If the moving sphere starts overlapped, the query returns time zero and current penetration.
- Exact tangency counts as a hit.
- A stationary, separated sphere and a sweep that misses or only reaches the target after the interval return no hit.

The quadratic time-of-impact calculation uses extended intermediate precision where available; the public API and result remain double precision. A deterministic +X normal is used only when the hit centers coincide.

## Capsule extension

A second query, `sweepSphereAgainstCapsule(startCenter, endCenter, movingRadius, target)`, sweeps the moving sphere against the capsule's cylindrical body and both spherical end caps. It first checks initial overlap, then selects the earliest candidate among the cylinder and endpoint caps. A zero-length capsule segment is handled by the endpoint-sphere queries. The target capsule remains stationary and the motion is linear.

## Tests

- Fast pass-through where neither endpoint overlaps.
- Correct earliest time fraction, normal, target-surface point and zero penetration.
- Initial overlap and stationary separated case.
- Miss and exact tangency.
- Fast sweep through the capsule cylinder and through an end cap.
- Initial sphere/capsule overlap and a separated miss.
- Invalid/non-finite input rejection.

## Limitations

- This is a query only; it does not rewind or advance a simulation state, resolve contact, apply impulse, or update a world.
- The target is stationary. Relative-motion sphere/sphere can be represented by moving one sphere in the other sphere's frame, but no multi-body orchestration is provided.
- Swept sphere versus stationary capsule is implemented and covered by CI #21. No swept sphere versus box/mesh, moving target orchestration or rotational sweep yet.
- No rotational sweep, acceleration-aware curved trajectory, adaptive substeps, broad phase, pair cache, collision event lifecycle or CCD fallback policy.
- It is not a guarantee against all tunneling in the game; caller integration and collider coverage remain necessary.
- No ball/player collider dimensions or physical parameters are calibrated here.

## CI verification

GitHub Actions [C++ Simulation Core run #17](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51040157251) completed **SUCCESS** on commit `0574d18ba9dc8dd955a82a78d33984d6800072cd`. CMake Configure, warning-as-error Build and all CTest suites passed, including swept-sphere CCD cases.

This verifies the linear swept-sphere versus stationary-sphere query and tests only. It does not validate full-world CCD coverage, collision response or empirical physics.
