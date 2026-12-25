# DOC-116 — Certified Collision Response Runtime Boundary

- **Code:** DOC-116
- **Version:** 0.1.0
- **Date:** 2026-12-25
- **Status:** ENGINEERING DESIGN NOTE — IMPLEMENTATION GATE
- **Related:** DOC-079, DOC-080, DOC-086, DOC-088, DOC-093, PR #95

## 1. Purpose

Define the safe boundary between the interval-enclosed collision-response primitives in `CertifiedCollisionResponse.h` and the current `WorldStep` runtime, whose authoritative body state is stored as binary64 `double` values.

This document does not claim certified response is integrated into gameplay. It records why a direct midpoint conversion is not acceptable and the conditions required before runtime adoption.

## 2. Current verified state

- `resolveCertifiedNormalImpulse` returns interval-enclosed first/second velocities and impulse magnitude, with `Applied`, `NoImpulse`, `Uncertain`, and `InvalidInput` statuses.
- `resolveCertifiedFrictionImpulse` similarly encloses friction response and rejects ambiguous Coulomb clamp branches.
- The response primitives use outward-expanded interval arithmetic and accept non-unit normal enclosures through the general (n \cdot n) denominator.
- Standalone tests cover static and dynamic pairs, normal and friction branches, ambiguous signs/clamp branches, invalid inputs, and momentum enclosure.
- `WorldStep.cpp` still uses `resolveNormalImpulse` and `resolveFrictionImpulse` from the legacy binary64 API.
- The accelerated CCD path currently advances to a representative TOI fraction for the operational state. The certified CCD result also retains a TOI bracket, but the authoritative WorldStep state is not an interval state.
- CI #1113 passed Build and all 32/32 tests on commit `d653418153e1240673b60232df029ca48c2595b0`.

## 3. Why midpoint conversion is rejected

An interval ([v_{lo}, v_{hi}]) is a set enclosure, not a single exact runtime value. Selecting its midpoint and storing that value as a `double` discards the enclosure width and any rounding uncertainty. The resulting runtime state can no longer claim to contain every state admitted by the certified calculation.

Likewise, converting only the lower or upper endpoint to `double` does not solve the problem: a rounded endpoint may move inward unless the conversion is explicitly directed outward, and a single endpoint is not a representative physical state.

A tolerance-based midpoint conversion is also not acceptable until a gameplay error budget is explicitly specified, justified, propagated through later integration/collision queries, and tested. No such budget is currently approved.

## 4. Required architecture options

### Option A — Interval-authoritative state (preferred for a certification claim)

1. Introduce an explicit runtime state representation for interval position and velocity of every body participating in certified interactions.
2. Propagate these enclosures through free flight, acceleration, contact-time advancement, normal response, friction response, and subsequent CCD queries.
3. Compare TOI brackets and geometric predicates using enclosures only; any unresolved branch returns an explicit uncertain step status.
4. Keep a nominal binary64 view only for rendering/telemetry. It must never feed back into authoritative simulation unless a separately specified enclosure-preserving conversion is used.
5. Define deterministic outward conversion and serialization rules before save/replay/network use.

This is the only option that can preserve a meaningful end-to-end interval enclosure without introducing a separate physical error budget. It is a larger WorldStep API and data-model change.

### Option B — Bounded-error binary64 runtime (requires owner-approved error budget)

1. Define a documented absolute/relative error budget for position, velocity, impulse and contact time, with units and scale assumptions.
2. Convert interval outputs to a binary64 nominal value while also retaining a conservative error radius.
3. Propagate error radii through every subsequent kinematic update and collision predicate; widen all geometric and TOI comparisons accordingly.
4. Fail closed whenever the propagated bound exceeds the budget or a branch cannot be certified.
5. Validate the bound with analytic tests, adversarial scale tests and long multi-contact scenarios.

This option is smaller at the API boundary but is not valid until the error budget and propagation model are explicitly approved. No tolerance is invented by this document.

## 5. Immediate implementation sequence

1. Preserve the certified response utilities as standalone tested primitives.
2. Add tests for interval-to-binary64 outward conversion only if a precise conversion contract is defined; do not add a midpoint helper.
3. Prototype Option A in an isolated type/header and test propagation/serialization without changing authoritative WorldStep behavior.
4. Audit every WorldStep consumer that assumes a scalar `Vec3`: TOI advancement, contact geometry, event data, free flight, player movement, and result publication.
5. Integrate only after the state enclosure is carried through the complete contact loop; a partial interval response followed by scalar re-entry is not certified.
6. Keep the legacy response path available until the new path passes the complete regression suite and comparative scenario tests.
7. Do not claim Unreal runtime certification until the engine-side build and runtime tests are run.

## 6. Acceptance gates

- No interval midpoint is silently treated as an exact binary64 state.
- Every conversion either preserves an enclosure (outward bounds plus retained uncertainty) or is explicitly classified as a non-certified presentation-only value.
- Normal and friction response enclosures remain valid after repeated contacts.
- Momentum and energy-related invariants are checked with interval-aware assertions where applicable.
- TOI ordering, contact iteration exhaustion, and unresolved contact branches remain fail-closed.
- Full CTest suite passes on the exact candidate commit.
- Supported compiler/platform floating-point assumptions are documented and verified.
- Unreal Editor build/runtime remains a separate acceptance gate.

## 7. Current decision

**Do not integrate certified response into the authoritative `WorldStep` yet.** Keep PR #95 Draft. The next implementation slice should prototype interval-authoritative state (Option A) in isolation and report the API/complexity impact before changing WorldStep.

This is a deliberate safety boundary, not a blocker for continuing other independent game systems.
