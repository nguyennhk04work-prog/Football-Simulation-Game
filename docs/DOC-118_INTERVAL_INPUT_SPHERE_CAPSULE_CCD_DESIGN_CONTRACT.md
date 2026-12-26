# DOC-118 – Interval-Input Sphere-Capsule CCD Design Contract

Status: DESIGN CONTRACT – NOT AN IMPLEMENTATION
Architecture: Option A – interval-authoritative state end-to-end
Target branch: work/ccd-interval-world-state-slice-a-20261225

## 1. Purpose and scope

This document specifies the proof obligations for a new interval-input query for an accelerated sphere against a translating capsule. It is deliberately separate from the existing scalar-input `queryCertifiedAcceleratedSphereAgainstTranslatingCapsule` query. The existing query must not be adapted by selecting a midpoint or by treating its scalar contact geometry as authoritative.

The first implementation is restricted to a capsule whose segment translates rigidly with one common velocity during the query interval. Its orientation and segment vector therefore remain constant. Rotating/deforming capsules, uncertain per-endpoint velocities, and time-varying radii are unsupported and must return `Uncertain` until separately specified.

No legacy `WorldStep` behavior is changed by this work.

## 2. Required interval inputs and outputs

The future API must receive:

- An `IntervalAuthoritativeBodyState` for the sphere, including interval position, velocity, acceleration, inverse mass, and radius.
- Interval capsule start and end positions at the beginning of the query.
- One interval capsule translation velocity shared by both endpoints.
- An interval capsule radius.
- A nonnegative interval duration.

Every field must be validated before arithmetic. The query must preserve interval enclosures through TOI, impact-state propagation, capsule endpoint propagation, contact geometry, and the result. It must not emit a scalar representative as authoritative state.

The result must distinguish `Hit`, `NoHit`, `Uncertain`, and `InvalidInput`. A hit must carry a normalized TOI bracket, physical-time enclosure, interval sphere impact state, interval capsule endpoints at impact, and interval contact geometry. An unresolved proof obligation is `Uncertain`, never `NoHit`.

## 3. Relative trajectory and feature functions

Let the initial capsule segment be d = B - A. Let q(t) be the sphere center relative to endpoint A after subtracting the common capsule translation. Let R be the sum of sphere and capsule radii. Since both capsule endpoints share one translation, d is constant.

For physical time t in [0,D]:

q(t) = (P0 - A0) + (V0 - Vcapsule)t + (1/2)Asphere t^2.

All quantities above are interval vectors/scalars. The implementation must use outward-rounded interval operations only.

For a nondegenerate segment, L2 = d dot d must be proven strictly positive. Define u(t) = q(t) dot d. The three closed feature regions are:

- Cap A: u(t) <= 0.
- Cylindrical body: 0 <= u(t) <= L2.
- Cap B: u(t) >= L2.

The feature clearance functions are:

- Cap A: F_A(t) = q(t) dot q(t) - R^2.
- Body: F_body(t) = L2 * (q(t) dot q(t) - R^2) - u(t)^2.
- Cap B: F_B(t) = (q(t) - d) dot (q(t) - d) - R^2.

Each is a polynomial of degree at most four. Coefficients must be built with interval arithmetic; no coefficient midpoint or scalar fitting is permitted. The body function avoids interval division by L2. A degenerate capsule is a separate point-sphere case and may only be recognized from exact point endpoint equality or an explicit independently established shared-endpoint proof. Equal non-point interval boxes are not proof of coincidence.

## 4. Root isolation and earliest-impact proof

Run the certified polynomial root isolator independently for each feature polynomial over the normalized closed time domain [0,1], using interval coefficients and the configured interval-coefficient probe path only when its monotonicity and endpoint-sign conditions are satisfied.

The isolator's left-first search must establish the earliest certifiable sign-changing root for that feature. Tangencies, unresolved endpoint roots, coefficient uncertainty, arithmetic failure, and exhausted subdivision budgets remain `Uncertain`.

For every candidate feature root bracket I:

1. Propagate q(I) with an outward-rounded enclosure.
2. Enclose u(I) and prove the entire bracket belongs to the candidate feature:
   - Cap A requires upper(u(I)) <= 0.
   - Body requires lower(u(I)) >= 0 and upper(u(I)) <= lower(L2) only when this proves the full interval relation; otherwise return `Uncertain`.
   - Cap B requires lower(u(I)) >= upper(L2) only when this proves the full interval relation; otherwise return `Uncertain`.
3. Do not accept a root bracket that straddles a cap/body boundary. Return `Uncertain`.
4. Compare the accepted brackets from all features. A unique earliest bracket must be provable. If two candidate brackets overlap and their order cannot be established, return `Uncertain`.

A feature polynomial root outside its own feature region is not a collision. The first implementation must not skip such a root and silently search for a later root in the same feature unless a separately reviewed algorithm proves that doing so cannot miss an earlier valid contact. Conservative `Uncertain` is acceptable.

If any feature's search returns `Uncertain`, the combined query must not claim `NoHit`. `NoHit` is allowed only when all feature searches prove root-free over the complete interval and the initial state is proven separated.

## 5. Initial-state classification

The initial configuration must be classified before root search.

- Prove exactly one closest-feature region for the entire input enclosure, or prove a degenerate point capsule.
- Prove initial clearance strictly positive to proceed with future-impact search.
- A proven strict initial overlap may be reported as an initial hit only if interval contact geometry is also constructible and its normal is proven nonzero.
- Initial tangency, a clearance interval containing zero, overlapping feature classifications, or a feature boundary in the input enclosure returns `Uncertain`.

This prevents a root at normalized time zero from being confused with an already-overlapping state or an unresolved initial contact.

## 6. Impact geometry and state propagation

After a unique earliest feature bracket is certified:

- Convert normalized TOI to physical time using interval multiplication with D.
- Propagate the sphere state with `advanceIntervalAuthoritativeBody`.
- Propagate both capsule endpoints using the shared interval translation velocity.
- Construct the closest capsule-axis point using the already-certified feature:
  - Cap A: A(t).
  - Body: A(t) + d * u/L2, with interval division permitted only after L2 is proven positive and the projection is proven in [0,1].
  - Cap B: B(t).
- Construct the normal from capsule axis point to sphere center and prove its norm strictly positive before normalization.
- Construct the capsule surface point using the capsule radius enclosure.
- Any interval operation that cannot establish a valid enclosure, a nonzero normal, or the selected feature's geometry returns `Uncertain`.

No midpoint, scalar `Vec3`, or legacy scalar contact result may be used as the authoritative impact geometry.

## 7. Required tests before acceptance

The implementation is not acceptable until tests cover:

1. Analytic cap A impact with a known root enclosed by the returned bracket.
2. Analytic cylindrical-body impact with a known root enclosed.
3. Analytic cap B impact with a known root enclosed.
4. Each of the three feature cases with non-point input enclosures that still prove feature membership.
5. Cap A/body and body/cap B boundary ambiguity returning `Uncertain`.
6. Tangency returning `Uncertain`, not false `NoHit`.
7. Initial strict overlap, initial tangency, and initial separation.
8. Degenerate point capsule with exact endpoint proof.
9. Equal non-point endpoint boxes without shared-trajectory proof returning `Uncertain`.
10. Wide position, velocity, acceleration, duration, and radius intervals.
11. Two candidate feature brackets whose ordering is not provable returning `Uncertain`.
12. Subdivision-budget exhaustion returning `Uncertain`.
13. Independent analytic containment checks for the full trajectory and impact-state enclosures.

Tests must assert enclosure containment, not approximate equality to a selected midpoint.

## 8. Explicit non-goals

This design does not implement or claim:

- Rotating or deforming capsules.
- Per-endpoint independent motion.
- Interval-authoritative repeated-contact scheduling.
- Interval-authoritative `WorldStep`.
- MatchRuntime integration.
- Save/replay/network serialization of interval state.
- Unreal Engine 5.9 build/runtime validation.

Those remain separate milestones. This document changes no runtime behavior and does not authorize merging PR #99 or PR #100.
