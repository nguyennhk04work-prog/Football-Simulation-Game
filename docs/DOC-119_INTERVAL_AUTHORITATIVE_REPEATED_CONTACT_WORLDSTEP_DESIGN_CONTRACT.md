# DOC-119 – Interval-Authoritative Repeated-Contact WorldStep Design Contract

**Status:** DESIGN CONTRACT – NOT AN IMPLEMENTATION  
**Architecture:** Option A – interval-authoritative state end-to-end  
**Depends on:** DOC-117, DOC-118, PR #100, PR #101, PR #102

## 1. Purpose

Define the correctness boundary for a repeated-contact WorldStep loop. The loop must process a ball's free flight, find the next certified collision, advance interval state to the impact enclosure, apply a certified contact transition, and continue over the remaining time without projecting the authoritative state to a scalar representative.

This document does not claim that the production WorldStep or MatchRuntime currently satisfies this contract.

## 2. Required state

The authoritative loop state contains:
- Interval-authoritative ball state.
- Interval-authoritative state for every dynamic collider participating in the step.
- An interval enclosure of elapsed physical time.
- An interval enclosure of remaining physical time.
- The completed contact-event sequence.
- A finite maximum contact-iteration budget.

All dynamic quantities remain interval enclosures. No midpoint, nominal time, scalar contact point, or legacy scalar body snapshot may be used to update authoritative state.

## 3. Required iteration protocol

For each free-flight segment:

1. Validate the current interval world state and remaining-time enclosure.
2. Query every eligible collider using the current interval state and the same remaining-time horizon.
3. Collect only certified candidate event-time enclosures. A query that cannot certify Hit or NoHit contributes Uncertain and prevents a complete candidate set.
4. Mark the candidate set complete only when every eligible collider query completed with a certified result.
5. Pass the complete candidate set to the PR #102 scheduler.
6. If scheduler returns NoEvent, advance every dynamic body over the full remaining-time enclosure and finish the step.
7. If scheduler returns Uncertain, InvalidInput, or ContactIterationLimitReached, stop without claiming a completed step. Preserve the last valid authoritative state and report the corresponding failure.
8. If scheduler returns Selected, advance all affected bodies to the selected physical impact-time enclosure using interval kinematics and impact-enclosure APIs. Do not choose a representative time from the bracket.
9. Construct and validate contact geometry from the impact enclosures. A zero/ambiguous normal or unsupported feature transition must fail closed.
10. Apply the complete normal-plus-friction contact transition transactionally. If either stage is Uncertain or InvalidInput, do not partially commit the event.
11. Append the event with its certified time/contact/impulse enclosures.
12. Update elapsed and remaining time using outward-rounded interval arithmetic. The next segment must account for the full uncertainty in the selected event time; no time may be silently discarded or double-counted.
13. Re-query all eligible colliders from the updated interval state. Never reuse stale candidates from the previous free-flight segment.
14. Increment the contact iteration count and repeat until no event remains or the configured budget is reached.

## 4. Event ordering

- A candidate is selectable only if its complete time bracket is strictly earlier than every competing bracket.
- Overlapping or touching candidate brackets are not ordered.
- No tie-break by midpoint, body ID, insertion order, collision priority, or arbitrary epsilon is permitted.
- If two events may occur in either order, the current single-event sequential model returns Uncertain. A future simultaneous-contact solver requires a separately reviewed mathematical contract.

## 5. Time accounting

Let current remaining time be enclosure T and selected event time be enclosure E, both relative to the current segment.

The implementation must prove:
- E is nonnegative.
- E is wholly within the guaranteed remaining horizon.
- The impact-state enclosure includes every possible event time in E.
- The post-event remaining-time enclosure conservatively encloses T − E.
- The resulting interval state covers all admissible correlations between impact time and remaining time, or conservatively widens when correlations cannot be retained.

If interval subtraction causes the remaining-time lower bound to become negative, if event-time uncertainty prevents a sound post-impact horizon, or if the accumulated elapsed-time enclosure cannot be reconciled with the original step duration, return Uncertain. Do not clamp to zero unless nonnegativity is mathematically proven.

## 6. Transactional state updates

An event is committed atomically:
- Propagate all required bodies to the impact enclosure.
- Construct all required contact geometry.
- Compute normal response.
- Compute friction response.
- Validate resulting body states and time accounting.
- Only then publish the new world state and append the event.

Any failure before commit leaves the last committed world state unchanged. A partially applied impulse or partially advanced set of bodies is forbidden.

## 7. No-event proof

NoEvent is valid only if:
- Every eligible collider was queried over the full guaranteed remaining horizon.
- Every query returned a certified NoHit, or a certified candidate set was formed and the scheduler selected a candidate instead.
- No unsupported collision shape, missing collider, invalid filter, or unresolved narrow-phase result was silently omitted.

The completeness assertion is owned by the world-query layer, not by the scheduler itself.

## 8. Initial overlap and zero-time events

- Initial overlap/tangency must follow the narrow-phase query's explicit contract.
- Repeated zero-time contacts may exhaust the iteration budget; the loop must then return ContactIterationLimitReached.
- No artificial time nudge, epsilon advance, or forced separation is permitted.
- A future anti-Zeno strategy must preserve a proved enclosure and be reviewed separately.

## 9. Required adversarial tests

Before implementation can be accepted, tests must cover:
- Two well-separated events in a known order.
- Overlapping event brackets.
- Three or more candidates with a unique strict earliest event.
- A newly created second collision after the first response.
- A collider that changes from NoHit to Hit after the first response.
- Complete versus incomplete candidate sets.
- Impact-time interval propagation and remaining-time accounting.
- Event bracket touching the remaining-time boundary.
- Zero-time repeated contacts and iteration exhaustion.
- Failure during geometry construction after successful propagation.
- Failure during friction after successful normal response, proving rollback.
- Static bodies, multiple dynamic bodies, collision filters, and stable body identity.
- A no-event segment advancing all dynamic bodies for the full remaining interval.
- Independent containment checks for every interval time/state transition.

## 10. Integration gates

The repeated-contact loop is not complete until:
- It owns the authoritative WorldStep state from input through result.
- Sphere-plane and interval-input sphere-capsule queries both feed the same candidate protocol.
- Every candidate is regenerated after each committed event.
- Contact response uses interval state only.
- Legacy scalar midpoint state cannot re-enter the authoritative path.
- MatchRuntime can consume the resulting interval-authoritative world result without silently converting it to a nominal physical state.
- Deterministic replay semantics and failure propagation are tested.
- Unreal Engine 5.9 build/runtime validation is separately recorded.

## 11. Current implementation boundary

As of this contract:
- PR #100 contains interval state, body propagation, interval CCD prototypes, and interval contact response prototypes.
- PR #101 contains interval-input sphere-capsule CCD and impact-enclosure prototypes.
- PR #102 contains strict event ordering and fail-closed candidate-set/iteration-budget checks.
- The end-to-end repeated-contact driver, complete collider-query aggregation, interval remaining-time accounting, WorldStep integration, and MatchRuntime integration are NOT IMPLEMENTED by these components.

**Acceptance rule:** This document is a design gate only. It must not be represented as implementation or runtime acceptance.
