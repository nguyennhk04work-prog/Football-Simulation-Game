# DOC-120 – Interval-Authoritative Repeated-Contact WorldStep Integration Contract

**Status: DESIGN CONTRACT – NOT AN IMPLEMENTATION**  
**Architecture: Option A – interval-authoritative end-to-end**  
**Date: 2026-12-26**

## 1. Purpose

Define the integration boundary that turns the existing interval CCD queries, candidate aggregation, strict event scheduler, world advancement, contact transactions, and interval time ledger into one repeated-contact WorldStep.

This document does not claim that repeated-contact WorldStep or MatchRuntime integration is implemented.

## 2. Existing building blocks

The current draft stack provides these independently tested components:

- Interval-input accelerated sphere/capsule TOI query and impact enclosure.
- Sphere/capsule candidate adapter.
- Interval-input sphere/plane query and candidate adapter.
- Complete per-collider candidate aggregation with explicit eligible-ID coverage.
- Strict earliest-event scheduler; overlapping/touching TOI brackets remain Uncertain.
- Transactional advancement of all dynamic body states over one physical-time enclosure.
- Transactional dynamic player/player normal-plus-friction response.
- Transactional ball/static-plane normal-plus-friction response.
- Interval elapsed/remaining-time accounting.

These are components, not yet one integrated WorldStep. In particular, adapters currently operate on one ball/collider query at a time; a coordinator must own the authoritative collider inventory and call every eligible adapter on every free-flight segment.

## 3. Authoritative WorldStep input

A WorldStep invocation must receive:

- The interval-authoritative dynamic body collection, with unique stable IDs.
- The ball ID, resolving to exactly one dynamic body.
- The interval duration for this simulation step.
- The interval elapsed/remaining-time ledger initialized for that duration.
- The complete set of eligible dynamic capsule colliders, each with a unique ID, interval capsule endpoints, shared interval translation velocity, radius, restitution and friction.
- The complete set of eligible static planes, each with a unique ID, interval plane state, restitution and friction.
- A finite maximum contact-iteration budget.
- A defined event output collection, initially empty or supplied transactionally by the caller.

Unsupported collider motion (including rotating/deforming capsules or independently moving capsule endpoints) must not be approximated. Its query result is Uncertain or the collider must be rejected as unsupported before the step begins.

## 4. Free-flight query and completeness

For each free-flight segment:

1. Build the eligible collider ID set independently from the authoritative world/collider inventory.
2. Query the ball against every eligible dynamic capsule using its current interval state and the current guaranteed remaining-time enclosure.
3. Query the ball against every eligible static plane over the same horizon.
4. Produce exactly one result per eligible collider ID. Missing, duplicate, unexpected, or identity-mismatched results invalidate completeness.
5. Any InvalidInput aborts the step. Any Uncertain query makes the candidate set Uncertain. A collider may produce NoHit only when its entire requested horizon is certified root-free.
6. Pass the complete query set to the common aggregator and strict scheduler.

No query may be skipped because another collider already returned a candidate. No cached candidate may be reused after a contact response.

## 5. Event selection

- A selected event is valid only if its complete time enclosure is strictly earlier than every other candidate enclosure.
- Overlapping or touching candidate brackets are Uncertain. Do not break ties using midpoint, collider ID, array order, priority, epsilon, or a scalar representative.
- The event bracket must fit within the guaranteed remaining-time horizon.
- An empty complete candidate set means NoEvent. An empty incomplete set is Uncertain.
- Exhausting the contact-iteration budget returns ContactIterationLimitReached and does not publish a partial step as successful.

## 6. Atomic event processing

For a selected event, the coordinator must stage the following operations without publishing partial state:

1. Advance every dynamic body over the selected physical-time enclosure using the same interval time.
2. Advance every moving capsule's two endpoints over that same enclosure. The supported capsule model uses one common translation velocity for both endpoints.
3. Retain static planes as static geometry; never insert them into the dynamic body collection.
4. Use the event's certified impact enclosure to obtain the contact frame. The normal must be valid and proven nonzero where normalization is required.
5. Apply exactly one matching contact transaction:
   - Player target: dynamic ball/player transaction.
   - StaticPlane target: static-plane transaction; only the ball changes.
6. Advance the elapsed/remaining-time ledger by the selected event-time bracket.
7. Construct the event record from the selected candidate, impact/contact enclosure, and successful response result.
8. Publish the new body collection, moving-collider states, time ledger, and event record together only after every operation succeeds.

If any operation returns Uncertain, InvalidInput, unsupported, or arithmetic failure, discard all staged changes for that event. Do not append the event and do not expose partially advanced bodies or time.

The coordinator must verify that the contact transaction's ball and collider identities match the selected candidate and the authoritative collider inventory.

## 7. Re-query after every committed event

After a successful event commit:

- Increment the completed contact-iteration count exactly once.
- Rebuild the entire eligible collider set from the updated authoritative state.
- Re-query every eligible collider over the new remaining-time enclosure.
- Do not reuse any pre-impact candidate, even for colliders that were not involved in the prior event.
- Repeat selection and atomic processing until NoEvent, failure, or iteration-budget exhaustion.

This is necessary because a response can create, remove, or reorder future contacts.

## 8. NoEvent completion

When and only when every eligible collider has certified NoHit over the remaining horizon:

- Advance all dynamic bodies through the remaining-time enclosure.
- Advance every supported translating capsule through the same enclosure.
- Advance the time ledger to the end of the step.
- Publish the final world state only if all advances succeed.
- Return a completed step with the already committed event list.

A failed final free-flight advance makes the entire uncommitted tail uncertain; it must not be silently treated as successful completion.

## 9. Zero-time and repeated-contact policy

A zero-time event bracket is not automatically invalid, but it does not authorize an arbitrary time nudge. After response, all colliders must be queried again from the resulting enclosure. If the next event cannot be strictly ordered, its response cannot be certified, or the iteration budget is exhausted, fail closed. No epsilon push-out, minimum timestep, midpoint time, or ID-based tie-break is permitted under Option A.

## 10. Required integration tests

The implementation is not complete until tests cover at least:

- One dynamic capsule hit and one static-plane hit in the same candidate set.
- A certified NoHit from every collider and full remaining-horizon completion.
- Missing, duplicate, unexpected, and mismatched collider query identities.
- One collider returning Uncertain poisoning the whole candidate set.
- Strictly ordered events and overlapping/touching event brackets.
- A first response creating a second collision with a previously non-hit collider.
- A first response changing the next query result for every collider, proving full re-query.
- Correct advancement of all dynamic bodies and both endpoints of every translating capsule.
- Player/player response and ball/static-plane response through the same event loop.
- Event log, body state, moving collider state, and time ledger rollback on every failure point.
- Repeated zero-time events without epsilon nudges.
- Contact iteration budget exhaustion.
- Static planes never appearing in the dynamic body collection.
- NoEvent completion only when every eligible collider has a certified NoHit.
- Independent analytic containment checks for position, velocity, TOI, contact normal, impulse and remaining time.

## 11. Explicit non-goals and acceptance boundary

This contract does not implement or certify:

- The repeated-contact WorldStep coordinator.
- The collider inventory/query fan-out.
- Atomic event publication and event recording.
- MatchRuntime integration, match event/replay/network persistence.
- Unreal Engine 5.9 compilation, runtime, or gameplay behavior.

Acceptance requires implementation, C++ core CI on the exact final HEAD, review of all stacked PR dependencies, and separate Unreal integration evidence. Passing standalone C++ tests alone is not game-level acceptance.
