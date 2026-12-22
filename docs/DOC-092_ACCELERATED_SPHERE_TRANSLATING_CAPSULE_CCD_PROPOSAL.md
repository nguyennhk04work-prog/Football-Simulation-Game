# DOC-092 — Accelerated Sphere vs Translating Capsule CCD

- **Version:** 0.1.0
- **Date:** 2026-12-22
- **Status:** PROPOSAL — NOT APPROVED; NO RUNTIME CHANGE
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

## 4. Candidate exact time-of-impact method

Because q(t) is quadratic and d is constant:

- s(t) is quadratic.
- Regime boundaries s(t)=0 and s(t)=1 have at most two roots each.
- Partition [0,T] at all valid regime-boundary roots. On each open partition interval, the closest-point regime is constant.
- In either cap regime, squared separation minus R^2 is a quartic polynomial.
- In the cylinder regime, squared perpendicular separation minus R^2 is also a quartic polynomial.

Find the earliest t in [0,T] at which the applicable polynomial is zero, while validating that t belongs to its regime. Initial overlap/touching is handled at t=0 under an explicitly documented approach/separation policy.

A robust implementation should isolate all real roots in each bounded interval rather than relying on an unguarded closed-form quartic formula. A proposed strategy is to isolate the real roots of the cubic derivative, partition the quartic into monotonic intervals, and use bracketed root refinement; evaluate derivative critical points explicitly to detect tangential/double-root contact that has no sign change. Use extended precision for coefficient construction and interval decisions where supported, with finite/overflow checks before returning double-valued geometry.

No root solver, tolerance, or fallback policy is approved by this proposal.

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

Required behavior before integration:

- Earliest valid TOI only; no hit outside [0,T].
- Initial overlap, initial touch while approaching, and initial touch while separating have distinct, tested semantics.
- Endpoint-cap, cylinder-body and regime-transition contacts.
- Tangential/double-root contact.
- Zero-acceleration equivalence with the existing translating-capsule linear sweep within a declared tolerance.
- Zero player displacement equivalence with stationary-capsule query.
- Degenerate capsule segment.
- Very small non-zero acceleration and large-but-valid coordinates.
- Non-finite inputs, invalid radii, invalid duration and overflow rejection.
- Deterministic result independent of player input ordering.
- No false negative in the declared supported model; numerical uncertainty must fail explicitly rather than silently return no hit.

The implementation must define scale-aware tolerances and document their effect on time and distance error. A fixed arbitrary substep count is not an acceptable substitute for the root-isolation contract.

## 7. World-Step integration gate

Do not remove the existing guard that rejects accelerated ball motion when player capsules are present until all of the following are true:

1. The accelerated sphere/translating-capsule query is implemented and independently tested.
2. TOI response uses the exact accelerated incoming ball velocity.
3. Mixed accelerated plane/player contacts select the globally earliest event.
4. Remaining-time advancement preserves elapsed + remaining = requested duration within the established numeric tolerance.
5. Repeated impacts obey the existing contact-iteration budget and deterministic tie-break policy.
6. Regression tests cover input immutability, collision filters, stable IDs, contact ordering and zero-time contact suppression.
7. Configure, warning-as-error build and all CTest suites pass in GitHub Actions.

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

## 9. Decision required before implementation

Review and approve or reject:

- The exact piecewise-quartic root-isolation approach.
- The supported motion assumptions and initial-contact semantics.
- Numerical uncertainty behavior and tolerances.
- Whether the first implementation should expose a query result with a bounded TOI interval in addition to a best-estimate time.

Until explicit approval is recorded, DOC-092 remains a technical proposal and the accelerated-ball/player guard in World-Step must remain unchanged.
