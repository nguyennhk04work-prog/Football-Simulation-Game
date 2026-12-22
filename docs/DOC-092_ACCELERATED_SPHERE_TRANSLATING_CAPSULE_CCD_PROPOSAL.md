# DOC-092 — Accelerated Sphere vs Translating Capsule CCD

- **Version:** 0.1.0
- **Date:** 2026-12-22
- **Status:** IMPLEMENTED CANDIDATE — QUERY AND WORLD-STEP CI PASS; NUMERICAL/RESTING-CONTACT VALIDATION OPEN
- **Related:** DOC-085, DOC-086, DOC-088, DOC-089, DOC-090, DOC-091

## 1. Purpose

Specify the missing continuous-collision query needed before World-Step can safely allow a ball with non-zero constant acceleration to interact with linearly translating player capsules.

The query must not approximate a curved ball trajectory as one straight segment without a proven error bound. A missed contact is unacceptable for a continuous-collision guarantee.

## 2. Supported motion model

Over a caller-supplied physical interval t in [0, T]:

- Ball center: p(t) = p0 + v0 t + 1/2 a t^2.
- Capsule translation: c(t) = c0 + vp t.
- Capsule segment direction and length remain constant; no rotation or deformation.
- Combined contact radius: R = ballRadius + capsuleRadius.

All vectors use caller-defined, mutually consistent world units. The player velocity is constant over the query interval. The ball velocity at contact is v0 + a t.

This proposal does not add player acceleration, capsule rotation, limb animation, spin, drag or Magnus force.

## 3. Relative-motion reduction

Move into the translating capsule frame:

q(t) = p(t) - c(t)
     = (p0 - c0) + (v0 - vp)t + 1/2 a t^2.

Let d be the capsule segment vector at t=0 and L2 = dot(d,d).

For L2 > 0, the unclamped closest-point parameter is:

s(t) = dot(q(t), d) / L2.

The actual closest-point parameter is clamp(s(t), 0, 1). Therefore the distance function has three regimes:

1. Start cap: s(t) <= 0; closest point is the segment start.
2. Cylinder body: 0 < s(t) < 1; closest point is the orthogonal projection onto the segment.
3. End cap: s(t) >= 1; closest point is the segment end.

The segment-degenerate case L2 = 0 reduces to accelerated sphere-versus-sphere CCD.

## 4. Piecewise-quartic time-of-impact method

Because q(t) is quadratic and d is constant:

- s(t) is quadratic.
- Regime boundaries s(t)=0 and s(t)=1 have at most two roots each.
- Partition [0,T] at all valid regime-boundary roots. On each open partition interval, the closest-point regime is constant.
- In either cap regime, squared separation minus R^2 is a quartic polynomial.
- In the cylinder regime, squared perpendicular separation minus R^2 is also a quartic polynomial.

Find the earliest t in [0,T] at which the applicable polynomial is zero, while validating that t belongs to its regime. Initial overlap/touching is handled at t=0 under an explicitly documented approach/separation policy.

A numerical implementation isolates derivative roots recursively, partitions each quartic into monotonic intervals, evaluates critical points for tangencies, and refines sign-changing intervals by bisection. This is a floating-point root estimate, not a formal interval-arithmetic proof; its limits and current tolerance are recorded in Section 10.

## 5. Contact geometry and response contract

At the selected TOI:

- Evaluate the ball center on the accelerated trajectory.
- Evaluate the capsule translation at the same physical time.
- Compute the clamped closest point on the translated segment.
- Contact normal points from the capsule toward the ball.
- Contact point lies on the capsule surface.
- Penetration is zero for a newly detected non-overlapping sweep impact.
- Ball incoming velocity is v0 + a t; player incoming velocity is vp.

The existing normal/friction response primitives may be reused only after tests confirm that their velocity convention matches the TOI state. World-Step must use the returned physical TOI consistently when advancing all bodies and recomputing the remaining interval.

## 6. Numerical and behavioral requirements

Verified in current regression tests:

- Curved-path cylinder-body impact and endpoint-cap impact.
- Tangential/double-root contact.
- Zero-acceleration agreement with the linear stationary-capsule sweep.
- Zero capsule velocity and non-zero capsule translation.
- Degenerate capsule segment and a separated miss.
- Invalid negative duration and non-finite acceleration/capsule-velocity rejection.
- Initial touch while approaching, initial touch while separating with no return, and initial separating touch followed by later re-contact.
- Very small non-zero acceleration and translated world coordinates around 1e9.
- World-Step stable player-ID ordering, mutual collision filtering and mixed plane/player earliest-event selection.

Still requiring dedicated regression coverage or stronger guarantees:

- Initial touch while separating followed by a later re-contact; initial overlap/separating semantics across all feature regions.
- All projection-regime transition boundaries and near-degenerate segment lengths.
- Very small non-zero acceleration, extreme-but-valid coordinates, non-finite components and arithmetic overflow.
- Formal scale-aware time/distance error bounds and cross-platform reproducibility.
- Explicit numerical-uncertainty result rather than treating a near-zero critical value as a hit estimate.

No claim of a proven no-false-negative guarantee is made. The current implementation is an engineering candidate and must not be treated as a validated production physics solver.

## 7. World-Step integration status

The accelerated query is now connected to World-Step. The coordinator compares accelerated player-capsule TOIs with the accelerated static-plane TOI, resolves the selected impact using the ball velocity evaluated at the physical TOI, and advances the remainder using the post-impact velocity plus the same constant acceleration. The former blanket guard for any non-empty player list has been removed.

Verified in CI #114, #115, #117 and #118: warning-as-error build and all 7/7 CTest suites pass. CI #117 adds initial-touch/re-contact semantics, tiny-acceleration, large-coordinate and non-finite-input regression coverage. CI #118 verifies fail-fast for unresolved inward-acceleration resting player contact and safe acceleration away from a touching player. Regression coverage includes curved-path ball/player impact, mixed plane/player earliest-event ordering, collision filtering, stable player-ID tie-breaking, exact TOI response, and elapsed/remaining time conservation.

A narrower safety guard remains: if an accelerated contact has no impulse response while acceleration points into the contact normal, World-Step throws instead of silently skipping an unresolved resting contact. The existing initial resting-ball/plane guard also remains.

This is an implementation candidate, not a production-ready contact solver. Before expanding gameplay use, add certified/interval-aware numerical error bounds, broader regime-boundary and adversarial scale tests, explicit uncertainty reporting, and a resting-contact policy.

## 8. Explicit non-goals

This proposal does not implement or approve:

- Finite pitch, touchlines, goal line, goal frame, posts or crossbar.
- Player-player or ball-ball collision scheduling.
- Capsule rotation/deformation or animated limb colliders.
- Player acceleration.
- Angular impulse, spin, drag, lift or Magnus effect.
- Resting-contact/manifold solver or positional correction in World-Step.
- Physical parameter calibration or claims of football realism.
- Unreal Engine integration or runtime gameplay binding.

## 9. Approval record

The project owner approved the DOC-092 technical direction on 2026-12-22. The approved scope is constant-acceleration ball motion against a capsule translating at constant velocity, using piecewise closest-point regions and quartic root isolation. This approval authorizes implementation and testing; it does not certify numerical robustness, approve physical calibration, or declare gameplay realism.


## 10. Implementation record — 2026-12-22

- Added `sweepAcceleratedSphereAgainstTranslatingCapsule()` in `AcceleratedCapsuleCCD.cpp`, declared through `Collision.h` and compiled by the root CMake target.
- Relative motion uses the ball's quadratic trajectory against a stationary segment in the capsule frame. Projection-boundary roots split the interval into start-cap, cylinder and end-cap regimes. Each regime uses a degree-at-most-four squared-distance polynomial.
- Real roots are isolated by recursively finding derivative roots, partitioning into monotonic intervals, detecting near-zero critical values (including tangencies), and refining sign-changing intervals by bisection. Coefficients/evaluation use `long double`; near-zero tests use 128 machine epsilons scaled by the polynomial evaluation magnitude; refinement is capped at 160 iterations.
- Initial penetration returns TOI 0. Initial touch while approaching or with zero radial approach returns TOI 0; initial touch while separating is skipped so a later re-contact may still be found. Duration 0 reports only initial contact.
- World-Step now compares accelerated player-capsule and plane TOIs and resolves player response using the accelerated ball velocity at TOI. It preserves remainder advancement and the existing contact iteration budget.
- CI #111 SUCCESS: independent CCD query tests, 7/7 CTest suites.
- CI #114 SUCCESS: first World-Step accelerated player-contact integration, 7/7 CTest suites.
- CI #115 SUCCESS: additional mixed plane/player ordering, collision-filter and stable-ID regression tests, 7/7 CTest suites.
- Known gap: long-double root isolation with scaled epsilon is not a formal interval-arithmetic proof. The current API cannot return an explicit uncertain-TOI status or a bounded TOI interval. Numerical robustness across extreme scales and platform differences remains open. Resting-contact/manifold response under inward acceleration is not implemented; World-Step fails explicitly for unresolved inward-acceleration contacts rather than silently dropping them.


## 11. DOC-093 typed interval query foundation — 2026-12-23

- Added shared typed result declarations `CCDQueryStatus`, `CertifiedSweptSphereHit` and `CertifiedCCDResult` in `Collision.h`.
- Added a separate `queryCertifiedAcceleratedSphereAgainstPlane` implementation using interval coefficient construction and conservative polynomial root isolation.
- Plane-query tests cover a curved-path impact with a bounded normalized TOI, certified separating miss, definite initial overlap, tangent uncertainty, initial-touch uncertainty, invalid plane normal and zero-duration separation.
- GitHub Actions run #367 SUCCESS: Configure, Build and Test PASS on ubuntu-latest.
- This is a parallel typed API; existing `sweepAcceleratedSphereAgainstPlane`, accelerated capsule CCD and World-Step are unchanged. It is not yet a production integration and does not close the capsule/World-Step numerical certification gap.
