# DOC-087 — World-Step Contact Scheduling Proposal

- **Version:** 0.1.0
- **Date:** 2026-12-22
- **Status:** PROPOSAL — NOT APPROVED; NO RUNTIME IMPLEMENTATION.
- **Purpose:** Define the boundary between existing motion/collision primitives and a future deterministic world-step coordinator.

## 1. Problem statement

The C++ core currently exposes independent player-motion, ball-motion, collision-query, impulse-response, ball-foot action and swept ball-player response primitives. The caller owns the simulation timestep and must manually keep displacement, velocity and collision intervals consistent. There is no world object that owns entity state, schedules multiple contacts, advances the remainder of a step or emits an ordered match-event stream.

Adding more pairwise formulas before defining this boundary risks duplicate integration, stale predicted positions, double-applied impulses and nondeterministic contact order.

## 2. Proposed responsibilities

A future world-step coordinator should:
1. Accept one caller-owned simulation interval and a snapshot of participating body states.
2. Validate finite state, positive interval, collision shape and caller-supplied physical parameters before mutating world state.
3. Ask motion providers for predicted trajectories over the remaining interval. Motion providers remain separate from collision scheduling.
4. Generate candidate collision pairs using explicit collision filters; a simple all-pairs pass is acceptable for the first small prototype, with broad-phase acceleration deferred.
5. Find the earliest time of impact across candidates.
6. Advance participating bodies to that time, resolve the contact using the existing response primitives, record a contact event and recompute trajectories for the remaining interval.
7. Continue until the interval is consumed or an explicit caller-supplied safety budget is reached.
8. Return a deterministic ordered event list and final states. The coordinator must not silently invent restitution, friction, inverse mass, collider dimensions or timestep values.

## 3. Determinism and safety rules proposed

- Stable entity identifiers define pair ordering and tie-breaking when contact times are equal within the selected comparison policy.
- Each contact event records normalized/absolute time, ordered entity IDs, contact point, normal, and the response applied.
- Inputs are validated before world mutation; failed steps should not leave a partially updated world.
- Zero-time repeated contacts must be detected and bounded by an explicit policy; no infinite loop is allowed.
- The first implementation should remain single-threaded and deterministic. Parallel broad phase is deferred.
- The coordinator owns sequencing only; player/ball motion models remain independently testable.

## 4. Suggested implementation boundary

Introduce a small engine-independent `SimulationWorld` or `WorldStepCoordinator` only after the contracts below are agreed. Keep:
- body identity and collision filter data in world-owned records;
- motion prediction behind explicit provider/input data;
- collision shape construction outside the response solver;
- contact scheduling and event ordering in the coordinator;
- physical response in the existing single-contact functions.

Do not bind the current 2D player-motion state directly to a 3D foot capsule until the project's coordinate convention, player root/foot transform and vertical model are specified.

## 5. Decisions still required before implementation

| Topic | Recommended candidate | Must be confirmed/defined before production use |
|---|---|---|
| Timestep ownership | One fixed interval supplied by the world caller | Fixed-step policy and units |
| Entity identity/order | Stable opaque IDs; deterministic pair sorting | ID type and tie policy |
| Motion prediction | Predict over remaining interval, re-predict after each impact | Ball/player provider contract |
| Contact processing | Earliest TOI first; stable ordering for simultaneous candidates | Simultaneous-contact policy |
| Safety budget | Caller-supplied maximum contact iterations per step | Budget and fallback behavior |
| Player capsule | Explicit world-space segment + radius per step | Mapping from 2D player root/rig to 3D capsule |
| Events | Ordered contact records returned to gameplay layer | Event schema and persistence needs |
| Physical coefficients | Caller supplied per body/material/context | Material and gameplay calibration |

## 6. Non-goals

This proposal does not approve or implement a timestep value, solver iteration count, physical coefficients, broad-phase algorithm, 3D player rig, goalkeeper model, animation system, Unreal integration, rollback/network determinism or empirical calibration. It is an architecture boundary proposal only.
