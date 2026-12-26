# DOC-117 — Interval-Authoritative WorldStep Integration Contract

- **Code:** DOC-117
- **Version:** 0.1.0
- **Date:** 2026-12-25
- **Status:** TECHNICAL AUDIT / IMPLEMENTATION IN PROGRESS — SLICES A AND PARTIAL B/C PROTOTYPED
- **Parent:** DOC-116
- **Target:** PR #95, branch `integration/ccd-match-runtime-v1-20261225`
- **Decision:** Continue with Option A. Do not introduce a midpoint or an unapproved bounded-error conversion.

## 1. Audit conclusion

The current PR contains useful interval primitives, but the authoritative simulation loop remains scalar. The interval prototype is not yet an alternate WorldStep implementation and must not be described as one.

The first scalar re-entry is in `WorldStep.cpp`: on a certified hit, the code computes a representative fraction as

```cpp
lower + (upper - lower) * 0.5
```

That fraction is stored in the legacy `SweptSphereHit`, used to calculate a scalar contact advance, and then passed through `integrateConstantAcceleration`. The resulting scalar velocity is passed to `resolveNormalImpulse` and `resolveFrictionImpulse`; the scalar outputs are written back to `WorldStepResult` and become inputs to the next loop iteration.

The capsule path has a second loss of enclosure: `CertifiedSweptSphereHit` carries optional interval contact geometry, but `WorldStep` currently reads the legacy scalar `contact` member for response and event publication. The plane path also has interval geometry available from CCD, but WorldStep consumes the scalar contact representation.

This is a semantic integration gap, not a CI/build failure.

## 2. Existing building blocks and their actual limits

### 2.1 Available

- `IntervalAuthoritativeBodyState` encloses position, velocity, acceleration, inverse mass and radius.
- `advanceIntervalAuthoritativeBody` propagates free-flight position and velocity while preserving the interval state.
- `IntervalAuthoritativeCollisionTransition` applies an interval-enclosed normal impulse and now has a prototype Coulomb-friction transition for two interval body states. Static/dynamic clamp selection is fail-closed when branch enclosures overlap.
- `CertifiedCollisionResponse` contains interval normal and friction response utilities.
- Certified sphere-plane CCD can return TOI brackets and interval impact state. A separate `queryCertifiedAcceleratedSphereAgainstTranslatingCapsule` query also exists, but it accepts scalar initial body/capsule state and returns a legacy scalar contact representation alongside an interval TOI bracket and optional interval geometry. It is therefore a scalar-input / interval-hybrid query, **not** an interval-authoritative capsule CCD boundary. The newer `encloseSphereCapsuleContactGeometry` helper encloses contact geometry only for proven cap/body feature regions; it does not itself find TOI.
- Existing tests validate these pieces in isolation.

### 2.2 Not yet provided

1. **No interval-authoritative WorldStep state.** `WorldStepInput/Result` and `WorldPlayerBody` still expose scalar `Vec3`, scalar velocities and scalar capsule endpoints.
2. **No interval CCD input boundary.** The current certified sphere-plane and sphere-capsule query entry points accept scalar initial state and scalar acceleration/velocity. The capsule query can produce a TOI bracket, but it also computes a representative scalar contact geometry; a prior interval state cannot be fed into the next query without an enclosure-aware query API.
3. **No interval contact scheduler.** Event ordering currently uses TOI bounds for conservative ordering, but the selected operational contact time is still a scalar representative.
4. **No complete interval contact transition.** The isolated body transition covers normal impulse only. It does not perform friction, positional correction, capsule/player state transition, or chained contact propagation.
5. **No interval event/result contract.** `WorldContactEvent` and `WorldStepResult` publish scalar times, contact geometry and body state. A nominal view may be useful for presentation, but cannot be fed back into authoritative simulation.
6. **No complete interval player/capsule state.** Player translation and capsule endpoints remain scalar; player response can change velocity and therefore subsequent capsule motion.
7. **No integrated repeated-contact proof.** Standalone primitive tests do not prove enclosure preservation across multiple contacts, mixed plane/player contacts, or contact-budget exhaustion.

## 3. Required target model

Introduce a distinct interval-authoritative stepping API rather than silently changing the meaning of the legacy scalar API.

The authoritative state must carry, at minimum:

- Ball interval position and velocity, acceleration, inverse mass and radius.
- Each player’s interval velocity and inverse mass, plus interval capsule segment endpoints and radius.
- Stable body identifiers, collision filters and all deterministic scheduling metadata.
- Remaining physical time as an interval or a separately proven exact scalar duration.
- Explicit status for completed, no-hit, uncertain ordering, uncertain geometry, uncertain response, invalid input and contact-budget exhaustion.

A scalar snapshot may be generated for rendering/debugging only. It must be marked nominal/non-authoritative and must never be used as the input to a later certified step.

## 4. Required transition sequence

For every contact iteration:

1. Run enclosure-aware CCD from the complete current interval state.
2. Retain each complete TOI bracket and its physical-time enclosure.
3. Advance all participating bodies over that physical-time interval using interval kinematics. Do not select the bracket midpoint.
4. Obtain interval contact geometry valid over the complete time/state enclosure. If the capsule feature region, normal, or contact point cannot be enclosed, return an explicit uncertain status.
5. Resolve normal and friction response using interval velocities, inverse masses, restitution, friction coefficient and contact geometry. Every branch (approach/separation, friction clamp, static/dynamic body) must be proven for the complete input enclosure.
6. Apply the resulting interval velocities to the authoritative state.
7. Re-query all potentially affected contacts from the updated interval state. If contact order, simultaneous-contact handling, or chained propagation cannot be proven, fail closed without advancing through the unresolved contact.
8. Publish interval state and interval events. Any scalar projection is presentation-only.

The interval scheduler must also prove when two TOI brackets are ordered, disjoint, or exactly simultaneous. Overlapping non-identical brackets cannot be ordered by midpoint.

## 5. Implementation slices and gates

### Slice A — API contract and state model

- [x] Add interval-authoritative body, player/capsule, world input, event and result types.
- [x] Keep the legacy scalar WorldStep API unchanged.
- [x] Add tests proving no scalar nominal projection is accepted as authoritative input.
- [x] Gate: types compile and invalid/unbounded intervals fail closed.

### Slice B — enclosure-aware CCD

- [x] Prototype sphere-plane query accepting interval initial positions/velocities/accelerations and returning interval TOI plus impact-state enclosure.
- [ ] Add interval moving-capsule time-of-impact query accepting interval-authoritative sphere and capsule state. The existing scalar-input certified capsule query is not sufficient: it retains a scalar contact projection/normal/point, and its interval geometry helper is not a replacement for interval-input TOI.
- Gate: analytic containment tests for plane, capsule body and end caps; ambiguous feature transitions fail closed.

### Slice C — one-contact interval transition

- [x] Prototype interval two-body normal impulse response.
- [x] Add interval Coulomb friction prototype with certified static/dynamic clamp selection and fail-closed ambiguity.
- [ ] Integrate interval time advancement and interval contact geometry with the response.
- [ ] Define and test contact-normal orientation for both body orderings.
- Gate: momentum enclosure, response branch proof, static/dynamic mass cases, ambiguous approach and friction clamp tests.

### Slice D — repeated contacts and scheduling

- Integrate the one-contact transition into a separate interval WorldStep loop.
- Re-query contacts after every response and preserve all player/capsule enclosures.
- Gate: mixed plane/player contacts, simultaneous contacts, repeated impacts, contact-budget exhaustion and adversarial scale/overflow tests.

### Slice E — MatchRuntime boundary

- Add an explicit runtime selection/configuration boundary; do not silently route scalar MatchRuntime state into the certified API.
- Decide how save/replay/network serialization preserves interval bounds.
- Gate: end-to-end MatchRuntime tests demonstrate that no nominal scalar state feeds back into certified simulation.

### Slice F — promotion and engine validation

- Run the full C++ test suite on the exact candidate commit.
- Separately validate Unreal Engine 5.9 build and runtime integration in an engine-equipped environment.
- Keep PR #95 Draft until all applicable gates pass and the owner explicitly approves promotion.

## 6. Immediate safe action

Do not wire the current isolated prototypes into scalar WorldStep. Do not replace the midpoint with the lower endpoint, upper endpoint, or an arbitrary tolerance. Do not claim certification based on the current scalar loop.

Slice A now exists; sphere-plane interval-input CCD, a scalar-input certified capsule TOI query with interval TOI bracketing, sphere-capsule interval contact geometry, and isolated normal/friction response prototypes have also been added. The next code change should develop interval-input sphere-capsule TOI for provable feature regions, then connect a proven interval TOI to interval advancement and one-contact response without adding a repeated-contact scheduler prematurely. If a slice cannot prove its enclosure contract, it must return uncertainty and leave authoritative state unchanged.

## 7. Acceptance checklist

- [ ] No TOI midpoint enters authoritative position, velocity, event scheduling or response.
- [ ] No scalar contact normal/point enters certified response.
- [ ] Interval body and capsule state remain authoritative across every iteration.
- [ ] Friction and normal response both preserve enclosures.
- [ ] Every ambiguous branch and unsupported arithmetic fails closed.
- [ ] Repeated and chained contacts are enclosed or explicitly unresolved.
- [ ] No nominal presentation value feeds back into the certified state.
- [ ] Full C++ CI passes on the exact candidate SHA.
- [ ] Unreal Engine 5.9 build/runtime validation is completed separately.
- [ ] PR remains Draft until explicit acceptance and merge authorization.

