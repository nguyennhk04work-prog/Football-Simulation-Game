# SESSION 03 — Integrated Test Fixture & Event Integrity Acceptance v0.1

- Date: 2026-12-29
- Status: PROPOSED — TEST DESIGN ONLY / NOT RUN
- Owner: Session 03
- Branch: `docs/session-03-referee-specification-draft-20261229`
- Dependencies: Session 02 authoritative state/event/clock/replay contracts; Session 04 ruleset identity and effective applicability; Session 05 player identity/availability semantics; Session 07 presentation consumer/correction contract.
- Authority: Simulation remains authoritative. This document defines logical test records and acceptance behavior only; it does not define physical schemas, APIs, clocks, delivery guarantees, retry policy or implementation.

## 1. Purpose and boundary

Provide a repeatable fixture and evidence structure for XSYS-001..012 and define additional logical acceptance cases for duplicate, delayed, reordered, corrected and concurrent event/evidence conditions. The test harness may inspect full World State for assertions; runtime agents and non-authoritative consumers may not gain access to information outside their permitted boundary.

All cases remain PROPOSED / NOT RUN until executable harnesses, owning-session contracts and evidence exist. Documentation completeness is not a PASS.

## 2. Standard fixture record

Every integrated fixture must capture the following logical sections. Implementations may map them to their own approved structures.

| Section | Required content | Integrity condition |
|---|---|---|
| Fixture identity | Fixture ID, scenario ID, revision, requirement refs | Stable identity; revision changes are traceable |
| Rules context | Competition, ruleset identity/version, effective date, enabled options | No implicit default or untraceable rule selection |
| Initial match context | Match phase, period, clock reference, score, restart context | Harness snapshot is authoritative and reproducible |
| World State | Ball/player positions and relevant physical facts | Harness-only unless separately observed |
| Agent Knowledge | Per-agent observations, memory, communication, provenance, freshness | Must not be substituted with World State |
| AI lifecycle | Assessment, candidate set, selected action, request, execution result | Each stage independently evidenced |
| Physical outcome | Ball movement, contact, control/possession evidence | Physical outcome is not inferred from intent |
| Referee lifecycle | Evidence, incident candidate, rule evaluation, decision, resolution | Candidate, decision and state mutation remain distinct |
| Event lineage | Logical event identity, causal parentage, producer/authority, correction relation | No duplicate committed effect; correction preserves history |
| Consumer state | Consumer identity/class, last applied logical state, notification status | Consumer cannot become an authority |
| Replay context | Initial fixture revision, seed/input references where supported, build/schema/ruleset identity | Claims limited to the supported replay contract |
| Result | Expected state, forbidden state, assertions, verdict and evidence links | Verdict includes explicit reason and evidence |

## 3. Required before/after state assertions

For each state-changing step, capture a before-state and after-state assertion set. At minimum:

1. **Authority:** identify the sole authoritative owner allowed to commit the transition.
2. **Preconditions:** state facts and evidence required before the transition.
3. **Mutation scope:** enumerate the state dimensions permitted to change.
4. **Invariants:** enumerate dimensions that must remain unchanged.
5. **Causality:** link the transition to the action/evidence/decision that justifies it.
6. **Idempotency:** repeating the same logical delivery must not repeat the committed effect.
7. **Observability:** record what each agent/consumer was allowed to know at that point.
8. **Correction:** if superseded, preserve prior value, correction reason, authority and lineage.
9. **Temporal context:** retain the relevant logical event time and processing/decision context without assuming a physical clock representation.
10. **Replay:** state whether the assertion is expected to reproduce under the declared replay support.

A transition is invalid if its final value appears correct but its causal chain, authority, preconditions or forbidden side effects are not.

## 4. Standard evidence bundle

A test result is eligible for review only when its evidence bundle contains:

- fixture manifest and revision;
- scenario ID and requirement mapping;
- active ruleset identity and applicability evidence;
- initial authoritative Match State and harness-only World State snapshot;
- per-agent Agent Knowledge snapshots with source/provenance/freshness;
- ordered logical trace of observations, communications, assessments, candidate actions, requests and execution outcomes;
- physical interaction and possession/control evidence where relevant;
- referee evidence, candidate, evaluation, decision and resolution records where relevant;
- state before/after assertions and invariant results;
- consumer notification/application observations;
- correction/supersession lineage if applicable;
- replay inputs/configuration and replay comparison report where supported;
- build, schema and test-harness identity;
- verdict, failure classification, logs and reviewer notes.

Sensitive or irrelevant player/global state must not be copied into an agent's evidence view merely because the harness can inspect it.

## 5. Event and evidence integrity acceptance suite

These are logical test cases, not commitments to an event transport implementation.

### EVT-001 — Duplicate authoritative event delivery
- Setup: a valid state-changing logical event is delivered more than once to the same consumer or processing boundary.
- Expected: one committed state effect; duplicate observation is detectable or safely idempotent.
- Forbidden: score, sanction, possession, restart or period state is mutated twice.
- Evidence: event identity/lineage, application history, before/after state.

### EVT-002 — Delayed evidence after provisional incident
- Setup: an incident candidate is raised; relevant evidence becomes available later but remains valid for the applicable decision window.
- Expected: decision uses evidence admissible under the active ruleset and preserves the distinction between event time and decision time.
- Forbidden: silently treating late-arriving evidence as if it had been observed earlier by an agent; retroactively rewriting unrelated state.
- Evidence: evidence provenance, temporal context, candidate/decision history.

### EVT-003 — Reordered notifications
- Setup: two causally related notifications are observed by a non-authoritative consumer in a different order from their authoritative causal relationship.
- Expected: consumer does not apply an impossible state regression; it waits, reconciles or requests authoritative state according to the future approved contract.
- Forbidden: consumer independently invents a missing transition or overwrites newer authoritative state with stale data.
- Evidence: causal links, consumer snapshots, reconciliation result.

### EVT-004 — Stale consumer state
- Setup: Presentation or another consumer has not yet applied the latest authoritative state.
- Expected: consumer remains visibly/semantically a stale projection until reconciled; simulation outcome remains unchanged.
- Forbidden: stale UI state feeds back into match decisions, referee rulings or score authority.
- Evidence: authoritative state reference, consumer applied-state reference, resynchronization trace.

### EVT-005 — Corrected decision with preserved lineage
- Setup: an authorized review/correction supersedes a previously published decision or state projection.
- Expected: correction references the superseded decision, records authority/reason, and produces one coherent current state.
- Forbidden: deleting the original decision, creating duplicate sanctions/score effects, or allowing Presentation to originate the correction.
- Evidence: original and corrected decision, lineage, state delta, consumer correction.

### EVT-006 — Replay of corrected incident
- Setup: a fixture contains an original decision and a later authorized correction.
- Expected: replay reproduces the supported authoritative history and correction relationship within the declared replay contract.
- Forbidden: claiming cross-platform bitwise identity or deterministic lockstep without an approved guarantee.
- Evidence: replay manifest, input/build/ruleset identity, event lineage comparison.

### EVT-007 — Duplicate correction request
- Setup: the same authorized correction request is submitted or delivered more than once.
- Expected: one effective correction; subsequent duplicates do not create additional state changes.
- Forbidden: repeated score reversal, repeated card removal, duplicate restart or duplicate consumer animation interpreted as gameplay.
- Evidence: request identity, correction lineage, state assertions.

### EVT-008 — Late correction after consumer publication
- Setup: a consumer has already displayed a decision before an authorized correction arrives.
- Expected: consumer reconciles to the new authoritative state while retaining an auditable correction relationship.
- Forbidden: consumer hides the correction, presents both outcomes as simultaneously authoritative, or changes simulation state.
- Evidence: consumer before/after projection, authoritative correction, resync trace.

### EVT-009 — Concurrent independent incidents
- Setup: two incidents occur within an overlapping logical interval but affect different players or rule domains.
- Expected: both are evaluated against valid evidence and authoritative state; resolution order follows the owning contract and does not erase either incident.
- Forbidden: arbitrary ordering changes a rule outcome, one incident consumes the other's evidence, or a global lock is assumed without authority.
- Evidence: incident identities, causal relations, state deltas and decision rationale.

### EVT-010 — Competing incidents over shared state
- Setup: two candidate decisions may affect the same ball, player, restart or match phase.
- Expected: one authoritative resolution path prevents incompatible committed states; the losing/superseded candidate remains traceable.
- Forbidden: simultaneous incompatible restarts, double possession, contradictory match phases or duplicate sanctions.
- Evidence: shared-state ownership, preconditions, resolution lineage.

### EVT-011 — Period-end boundary with active incident
- Setup: period-end boundary coincides with a shot, penalty, goal-line incident, review or restart.
- Expected: the applicable ruleset and authoritative clock/incident contract determine continuation or period transition; no generic ordering assumption is embedded in Session 03.
- Forbidden: dropping a valid incident because a consumer reached zero, or allowing Presentation timing to decide the period.
- Evidence: clock authority reference, incident evidence, ruleset, period-state transition.

### EVT-012 — Replay and consumer resynchronization after boundary correction
- Setup: a period-boundary or restart decision is corrected after one or more consumers have advanced.
- Expected: authoritative state and consumers converge to one current projection with correction lineage.
- Forbidden: replay timeline, scoreboard or UI animation becomes the authority for match phase or restart.
- Evidence: original/corrected state, consumer checkpoints, replay comparison.

## 6. Concurrency and boundary coverage matrix

| Boundary | Required pairings | Failure to detect |
|---|---|---|
| AI and possession | selected/requested/executed action vs authoritative control | Intent treated as possession |
| Possession and referee | control/contact evidence vs offence decision | Possession change treated as foul |
| Offside and delayed involvement | reference moment vs later involvement evidence | Position alone treated as offence |
| Advantage and restart | advantage state vs foul/restart lineage | Foul history lost |
| Goal and VAR | goal candidate/confirmation vs review correction | Provisional score treated as irreversible |
| Clock and incident | authoritative period boundary vs active incident | UI clock decides match phase |
| Match state and consumer | authoritative state vs consumer applied state | Presentation feeds back into simulation |
| Replay and correction | original/corrected lineage vs supported replay | Correction history erased |

## 7. Verdict rules

Use only:
- **PASS:** executable test ran under a declared supported configuration and all required assertions passed with attached evidence.
- **FAIL:** executable test ran and at least one required assertion failed.
- **BLOCKED:** required owner contract, fixture input or test capability is missing.
- **NOT RUN:** test has not been executed.
- **INCONCLUSIVE:** execution occurred but evidence is insufficient to decide.

Static review may report **DOCUMENTATION CHECKED** but must not convert a scenario to PASS.

## 8. Dependencies and explicit non-decisions

| Topic | Owner | Session 03 position |
|---|---|---|
| Authoritative state ownership and event boundaries | Session 02 | Consume approved contract; do not define implementation |
| Clock, ordering, delivery and replay guarantees | Session 02 | All timing/order cases remain logical |
| Ruleset identity, effective date and competition options | Session 04 | Require explicit fixture provenance |
| Player identity, availability and DNA semantics | Session 05 | Consume approved semantics only |
| Presentation correction and resynchronization | Session 07 | Consumer-only; no gameplay authority |
| Product policy and cross-workstream acceptance | Session 01 | Escalate decisions through Project Control |

This document does not set event names, payload fields, physical timestamps, retry/timeout values, ordering guarantees, state ownership, player attributes, numerical AI parameters or production acceptance thresholds.

## 9. Exit criteria for owner review

Before this suite can be used as an integration gate:
1. Session 02 identifies the authoritative state/event/clock/replay contracts and their evidence.
2. Session 04 identifies the active ruleset selection/provenance contract.
3. Session 05 confirms the player identity/availability semantics needed by fixtures.
4. Session 07 confirms consumer correction/resynchronization expectations.
5. Session 01 reviews cross-session scope and records any required decision.
6. Test harness owners map logical fixture sections to approved implementation structures.
7. Executable evidence is attached per scenario; no blanket PASS is inferred from documentation.

## 10. Status

**PROPOSED / NOT RUN.** This is a Session 03 test-design deliverable only. It does not alter canonical Project Control, approved decisions, runtime implementation or Session 07 HOLD.



## 11A. Integrated event integrity assertion records (logical, proposed)

All 12 cases are normalized below into independent assertion records. Source scenario intent and references are retained. BLOCKED/INCONCLUSIVE are verdict states, not test outcomes. All remain PROPOSED / NOT RUN.

### EVT-001 — Duplicate authoritative event delivery
- **Fixture/setup:** a valid state-changing logical event is delivered more than once to the same consumer or processing boundary.
- **Stimulus:** Apply the event delivery, delay, correction or replay condition described in EVT-001.
- **PASS:** one committed state effect; duplicate observation is detectable or safely idempotent.
- **FAIL:** score, sanction, possession, restart or period state is mutated twice.
- **Evidence:** event identity/lineage, application history, before/after state.
- **BLOCKED:** Session 02 event/state/clock/replay contract, Session 04 ruleset provenance, or Session 07 consumer contract required by this case is unresolved; record the exact owner dependency.
- **INCONCLUSIVE:** identity/lineage, causal ordering, consumer application, pre/post authoritative state or required source evidence cannot be reconstructed.

### EVT-002 — Delayed evidence after provisional incident
- **Fixture/setup:** an incident candidate is raised; relevant evidence becomes available later but remains valid for the applicable decision window.
- **Stimulus:** Apply the event delivery, delay, correction or replay condition described in EVT-002.
- **PASS:** decision uses evidence admissible under the active ruleset and preserves the distinction between event time and decision time.
- **FAIL:** silently treating late-arriving evidence as if it had been observed earlier by an agent; retroactively rewriting unrelated state.
- **Evidence:** evidence provenance, temporal context, candidate/decision history.
- **BLOCKED:** Session 02 event/state/clock/replay contract, Session 04 ruleset provenance, or Session 07 consumer contract required by this case is unresolved; record the exact owner dependency.
- **INCONCLUSIVE:** identity/lineage, causal ordering, consumer application, pre/post authoritative state or required source evidence cannot be reconstructed.

### EVT-003 — Reordered notifications
- **Fixture/setup:** two causally related notifications are observed by a non-authoritative consumer in a different order from their authoritative causal relationship.
- **Stimulus:** Apply the event delivery, delay, correction or replay condition described in EVT-003.
- **PASS:** consumer does not apply an impossible state regression; it waits, reconciles or requests authoritative state according to the future approved contract.
- **FAIL:** consumer independently invents a missing transition or overwrites newer authoritative state with stale data.
- **Evidence:** causal links, consumer snapshots, reconciliation result.
- **BLOCKED:** Session 02 event/state/clock/replay contract, Session 04 ruleset provenance, or Session 07 consumer contract required by this case is unresolved; record the exact owner dependency.
- **INCONCLUSIVE:** identity/lineage, causal ordering, consumer application, pre/post authoritative state or required source evidence cannot be reconstructed.

### EVT-004 — Stale consumer state
- **Fixture/setup:** Presentation or another consumer has not yet applied the latest authoritative state.
- **Stimulus:** Apply the event delivery, delay, correction or replay condition described in EVT-004.
- **PASS:** consumer remains visibly/semantically a stale projection until reconciled; simulation outcome remains unchanged.
- **FAIL:** stale UI state feeds back into match decisions, referee rulings or score authority.
- **Evidence:** authoritative state reference, consumer applied-state reference, resynchronization trace.
- **BLOCKED:** Session 02 event/state/clock/replay contract, Session 04 ruleset provenance, or Session 07 consumer contract required by this case is unresolved; record the exact owner dependency.
- **INCONCLUSIVE:** identity/lineage, causal ordering, consumer application, pre/post authoritative state or required source evidence cannot be reconstructed.

### EVT-005 — Corrected decision with preserved lineage
- **Fixture/setup:** an authorized review/correction supersedes a previously published decision or state projection.
- **Stimulus:** Apply the event delivery, delay, correction or replay condition described in EVT-005.
- **PASS:** correction references the superseded decision, records authority/reason, and produces one coherent current state.
- **FAIL:** deleting the original decision, creating duplicate sanctions/score effects, or allowing Presentation to originate the correction.
- **Evidence:** original and corrected decision, lineage, state delta, consumer correction.
- **BLOCKED:** Session 02 event/state/clock/replay contract, Session 04 ruleset provenance, or Session 07 consumer contract required by this case is unresolved; record the exact owner dependency.
- **INCONCLUSIVE:** identity/lineage, causal ordering, consumer application, pre/post authoritative state or required source evidence cannot be reconstructed.

### EVT-006 — Replay of corrected incident
- **Fixture/setup:** a fixture contains an original decision and a later authorized correction.
- **Stimulus:** Apply the event delivery, delay, correction or replay condition described in EVT-006.
- **PASS:** replay reproduces the supported authoritative history and correction relationship within the declared replay contract.
- **FAIL:** claiming cross-platform bitwise identity or deterministic lockstep without an approved guarantee.
- **Evidence:** replay manifest, input/build/ruleset identity, event lineage comparison.
- **BLOCKED:** Session 02 event/state/clock/replay contract, Session 04 ruleset provenance, or Session 07 consumer contract required by this case is unresolved; record the exact owner dependency.
- **INCONCLUSIVE:** identity/lineage, causal ordering, consumer application, pre/post authoritative state or required source evidence cannot be reconstructed.

### EVT-007 — Duplicate correction request
- **Fixture/setup:** the same authorized correction request is submitted or delivered more than once.
- **Stimulus:** Apply the event delivery, delay, correction or replay condition described in EVT-007.
- **PASS:** one effective correction; subsequent duplicates do not create additional state changes.
- **FAIL:** repeated score reversal, repeated card removal, duplicate restart or duplicate consumer animation interpreted as gameplay.
- **Evidence:** request identity, correction lineage, state assertions.
- **BLOCKED:** Session 02 event/state/clock/replay contract, Session 04 ruleset provenance, or Session 07 consumer contract required by this case is unresolved; record the exact owner dependency.
- **INCONCLUSIVE:** identity/lineage, causal ordering, consumer application, pre/post authoritative state or required source evidence cannot be reconstructed.

### EVT-008 — Late correction after consumer publication
- **Fixture/setup:** a consumer has already displayed a decision before an authorized correction arrives.
- **Stimulus:** Apply the event delivery, delay, correction or replay condition described in EVT-008.
- **PASS:** consumer reconciles to the new authoritative state while retaining an auditable correction relationship.
- **FAIL:** consumer hides the correction, presents both outcomes as simultaneously authoritative, or changes simulation state.
- **Evidence:** consumer before/after projection, authoritative correction, resync trace.
- **BLOCKED:** Session 02 event/state/clock/replay contract, Session 04 ruleset provenance, or Session 07 consumer contract required by this case is unresolved; record the exact owner dependency.
- **INCONCLUSIVE:** identity/lineage, causal ordering, consumer application, pre/post authoritative state or required source evidence cannot be reconstructed.

### EVT-009 — Concurrent independent incidents
- **Fixture/setup:** two incidents occur within an overlapping logical interval but affect different players or rule domains.
- **Stimulus:** Apply the event delivery, delay, correction or replay condition described in EVT-009.
- **PASS:** both are evaluated against valid evidence and authoritative state; resolution order follows the owning contract and does not erase either incident.
- **FAIL:** arbitrary ordering changes a rule outcome, one incident consumes the other's evidence, or a global lock is assumed without authority.
- **Evidence:** incident identities, causal relations, state deltas and decision rationale.
- **BLOCKED:** Session 02 event/state/clock/replay contract, Session 04 ruleset provenance, or Session 07 consumer contract required by this case is unresolved; record the exact owner dependency.
- **INCONCLUSIVE:** identity/lineage, causal ordering, consumer application, pre/post authoritative state or required source evidence cannot be reconstructed.

### EVT-010 — Competing incidents over shared state
- **Fixture/setup:** two candidate decisions may affect the same ball, player, restart or match phase.
- **Stimulus:** Apply the event delivery, delay, correction or replay condition described in EVT-010.
- **PASS:** one authoritative resolution path prevents incompatible committed states; the losing/superseded candidate remains traceable.
- **FAIL:** simultaneous incompatible restarts, double possession, contradictory match phases or duplicate sanctions.
- **Evidence:** shared-state ownership, preconditions, resolution lineage.
- **BLOCKED:** Session 02 event/state/clock/replay contract, Session 04 ruleset provenance, or Session 07 consumer contract required by this case is unresolved; record the exact owner dependency.
- **INCONCLUSIVE:** identity/lineage, causal ordering, consumer application, pre/post authoritative state or required source evidence cannot be reconstructed.

### EVT-011 — Period-end boundary with active incident
- **Fixture/setup:** period-end boundary coincides with a shot, penalty, goal-line incident, review or restart.
- **Stimulus:** Apply the event delivery, delay, correction or replay condition described in EVT-011.
- **PASS:** the applicable ruleset and authoritative clock/incident contract determine continuation or period transition; no generic ordering assumption is embedded in Session 03.
- **FAIL:** dropping a valid incident because a consumer reached zero, or allowing Presentation timing to decide the period.
- **Evidence:** clock authority reference, incident evidence, ruleset, period-state transition.
- **BLOCKED:** Session 02 event/state/clock/replay contract, Session 04 ruleset provenance, or Session 07 consumer contract required by this case is unresolved; record the exact owner dependency.
- **INCONCLUSIVE:** identity/lineage, causal ordering, consumer application, pre/post authoritative state or required source evidence cannot be reconstructed.

### EVT-012 — Replay and consumer resynchronization after boundary correction
- **Fixture/setup:** a period-boundary or restart decision is corrected after one or more consumers have advanced.
- **Stimulus:** Apply the event delivery, delay, correction or replay condition described in EVT-012.
- **PASS:** authoritative state and consumers converge to one current projection with correction lineage.
- **FAIL:** replay timeline, scoreboard or UI animation becomes the authority for match phase or restart.
- **Evidence:** original/corrected state, consumer checkpoints, replay comparison.
- **BLOCKED:** Session 02 event/state/clock/replay contract, Session 04 ruleset provenance, or Session 07 consumer contract required by this case is unresolved; record the exact owner dependency.
- **INCONCLUSIVE:** identity/lineage, causal ordering, consumer application, pre/post authoritative state or required source evidence cannot be reconstructed.

### EVT assertion verdict rules
- PASS requires the expected behavior, all applicable evidence and no forbidden effect. FAIL records any forbidden behavior or inconsistent authoritative state. BLOCKED and INCONCLUSIVE must remain distinct.
- One logical occurrence may be observed more than once; one logical committed effect must not be duplicated. Conversely, distinct incidents must not be collapsed merely because they share an actor, ball or time window.
- Corrections preserve original decisions and causal lineage. Replay/consumer convergence is judged only within the guarantee approved by Session 02; do not assume transport-level exactly-once delivery or global total ordering.
- No physical event schema, ID format, transport protocol, clock representation or runtime result is approved by these records.
