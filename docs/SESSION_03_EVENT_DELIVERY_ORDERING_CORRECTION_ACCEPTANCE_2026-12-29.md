# SESSION 03 — Event Delivery, Ordering & Correction Integrity Acceptance v0.1

- Date: 2026-12-29
- Status: PROPOSED — LOGICAL TEST DESIGN / NOT RUN
- Owner: Session 03
- Scope: duplicate, delayed, reordered, stale, concurrent and corrected information across simulation, referee, event consumers and replay.
- Dependency: Session 02 must define authoritative event/state/clock/replay contracts before executable acceptance can be frozen.

## 1. Purpose and safety boundary

Specify failure-oriented acceptance cases without selecting a transport, queue, timestamp format, event ID, retry policy, ordering guarantee, transaction model or persistence mechanism. These are logical behaviors to reconcile with Session 02.

Distinguish:
- occurrence in the authoritative simulation;
- evidence/observation of that occurrence;
- logical event publication;
- delivery attempt and consumer receipt;
- consumer application/rejection;
- authoritative state commit;
- later correction or superseding decision.

Receipt is not authority. Arrival order is not automatically legal or causal order. A consumer must not promote an unverified message into authoritative gameplay state.

## 2. Common acceptance invariants

1. A committed gameplay mutation has one authoritative owner.
2. Duplicate delivery cannot duplicate score, sanction, possession transition or restart.
3. Delayed evidence retains its original relevant reference moment and provenance.
4. Reordered notifications cannot redefine the causal/legal order of underlying occurrences.
5. A consumer that detects a gap or stale version must not silently claim convergence.
6. Corrections preserve the original decision/event lineage and identify what is superseded.
7. Replay reconstructs the supported authoritative history; it does not infer truth from presentation messages.
8. Concurrent incidents are resolved under the authoritative clock, event and rule policy once approved.
9. Unknown delivery/ordering behavior is recorded as a dependency, not filled with an assumed guarantee.
10. The same fixture/build/config should be repeatable to the extent the implementation explicitly supports; no cross-platform bitwise lockstep is implied.

## 3. Acceptance scenarios

### EDI-001 — Duplicate observation
- **Stimulus:** the same observation/evidence is supplied more than once to an AI or referee evidence collector.
- **Expected:** repeated evidence is recognized or safely tolerated; it does not create multiple physical occurrences or duplicate incident commits.
- **Forbidden:** repeated observation increments score, repeats a foul, or creates a second player action.
- **Assertions:** KNOW-01, REF-02, EINT-01.

### EDI-002 — Duplicate authoritative notification
- **Stimulus:** a consumer receives the same committed logical event more than once.
- **Expected:** one effective state application; duplicate receipt is observable for diagnostics.
- **Forbidden:** duplicate goal, card, substitution, restart or possession mutation.
- **Assertions:** STATE-04/05/06, EINT-01.

### EDI-003 — Delayed evidence with historical reference moment
- **Stimulus:** relevant evidence arrives after subsequent play has occurred.
- **Expected:** rule evaluation uses the correct historical reference moment and applicable review policy; later arrival does not rewrite the original occurrence time.
- **Forbidden:** evaluate offside using the later player position or use receipt time as the legal reference moment without an approved rule basis.
- **Assertions:** REF-01, EINT-02, STATE-07.

### EDI-004 — Reordered consumer notifications
- **Stimulus:** consumer receives logically related notifications in a different order from their causal dependency.
- **Expected:** consumer buffers, rejects, reconciles or requests authoritative resynchronization according to its approved contract; it does not apply an invalid transition.
- **Forbidden:** stale state overwrites newer authoritative state or triggers a second restart.
- **Assertions:** STATE-01/05, EINT-02, PRES-01.

### EDI-005 — Missing predecessor / event gap
- **Stimulus:** a consumer observes a later item but cannot establish required predecessor/context.
- **Expected:** gap is explicit; consumer avoids asserting a complete state and follows the approved recovery/resync policy.
- **Forbidden:** fabricate missing events or infer a gameplay outcome from presentation state.
- **Assertions:** STATE-01, EINT-02, PRES-01.

### EDI-006 — Stale consumer snapshot
- **Stimulus:** a consumer attempts to apply an update against an outdated state snapshot.
- **Expected:** stale base is detected and reconciled using authoritative state/version semantics once defined.
- **Forbidden:** stale snapshot rolls back score, clock, sanctions or restart.
- **Assertions:** STATE-01/04/05/06.

### EDI-007 — Correction after downstream application
- **Stimulus:** a decision is corrected after one or more consumers applied the original notification.
- **Expected:** original lineage remains inspectable; effective state is reconciled once; consumers identify superseded content.
- **Forbidden:** destructive history deletion, duplicate inverse/forward mutations, or presentation-only correction without authoritative state reconciliation.
- **Assertions:** EINT-01/02, STATE-01/04/05, PRES-01.

### EDI-008 — Correction arrives before original notification
- **Stimulus:** due to delivery variation, a consumer sees a correction before it sees the original notification.
- **Expected:** consumer recognizes missing lineage/context and follows contract-defined defer/reconcile behavior; it must not invent an original state.
- **Forbidden:** apply correction as an unrelated new goal/restart or silently discard its provenance.
- **Assertions:** EINT-02, STATE-01, PRES-01.

### EDI-009 — Concurrent incidents at a period boundary
- **Stimulus:** period-end boundary coincides with candidate foul, goal-line event or restart-related occurrence.
- **Expected:** authoritative clock/reference moment and law-specific policy determine resolution; all candidate evidence is retained.
- **Forbidden:** whichever subsystem publishes first wins by accident; UI clock determines the ruling.
- **Assertions:** STATE-07, REF-01/02, EINT-02.

### EDI-010 — Concurrent incidents involving same actors/ball
- **Stimulus:** overlapping contact, control change and potential foul/offside/goal evidence concern the same actors or ball.
- **Expected:** causal evidence and applicable rule priority resolve the incident without double-committing incompatible outcomes.
- **Forbidden:** duplicate sanctions/restarts or mutually inconsistent score/possession states.
- **Assertions:** STATE-02/03/04/05/06, REF-01.

### EDI-011 — Replay after duplicate/delay/reorder
- **Stimulus:** replay/reconstruction consumes a trace containing duplicate, delayed or reordered delivery attempts.
- **Expected:** authoritative occurrence/decision lineage is reconstructed according to the declared replay guarantee; delivery noise does not become extra gameplay.
- **Forbidden:** replay creates additional actions, incidents, goals or restarts from duplicate messages.
- **Assertions:** EINT-01/02, REP-01, PRES-01.

### EDI-012 — Replay after correction and resynchronization
- **Stimulus:** replay starts before and after a corrected decision while consumers hold different historical snapshots.
- **Expected:** replay and consumers converge on the effective authoritative state while preserving original/corrected lineage.
- **Forbidden:** silent history rewrite, stale scoreboard, duplicate restart or consumer mutation of Match State.
- **Assertions:** STATE-01/04/05, EINT-02, REP-01, PRES-01.

## 4. Cross-reference to XSYS suite

| EDI case | Related XSYS | Primary concern |
|---|---|---|
| EDI-001/002 | XSYS-007, XSYS-009 | Duplicate evidence/commit |
| EDI-003 | XSYS-003, XSYS-010 | Historical reference moment and delayed evidence |
| EDI-004/005/006 | XSYS-010..012 | Ordering, gaps and stale consumers |
| EDI-007/008 | XSYS-010, XSYS-012 | Correction lineage and arrival variation |
| EDI-009/010 | XSYS-002..004, XSYS-011 | Concurrent incidents and legal resolution |
| EDI-011/012 | XSYS-010..012 | Replay and resynchronization |

## 5. Evidence required

Each EDI run must use the Fixture & Evidence Bundle Standard and capture:
- authoritative initial/final state;
- occurrence/reference moments distinct from delivery/receipt moments;
- logical causality and lineage;
- each delivery attempt and consumer application result;
- original and corrected decision references;
- duplicate guards and state mutation count;
- clock/ruleset provenance for concurrent incidents;
- replay checkpoint/config and declared replay scope;
- assertion results and defect references.

## 6. Acceptance status

EDI-001..012 are **PROPOSED / NOT RUN**. They do not define transport-level exactly-once delivery, global total ordering, retry timing, transaction boundaries or deterministic lockstep. Those are implementation/architecture decisions for owning sessions and prototype evidence.

## 7. Handoff

- Session 02: define the supported causal ordering, duplicate/idempotency, clock, state version, correction and replay contracts.
- Session 04: supply applicable ruleset/effective-date fixtures for incident-priority cases.
- Session 07: define consumer gap detection, correction and resynchronization behavior.
- Session 01: review whether these cases become shared integration gates.

**Status: PROPOSED — FOR CROSS-SESSION REVIEW.**



## 8A. Event delivery, ordering and correction assertion records (logical, proposed)

All 12 cases are normalized below into independent assertion records. Source scenario intent and references are retained. BLOCKED/INCONCLUSIVE are verdict states, not test outcomes. All remain PROPOSED / NOT RUN.

### EDI-001 — Duplicate observation
- **Fixture/setup:** Controlled consumer/evidence fixture for EDI-001; establish the duplicate, delay, reorder, gap, stale-state, correction, concurrency or replay condition described by the source stimulus.
- **Stimulus:** Not specified in the source case; owner clarification required.
- **PASS:** Not specified in the source case; owner clarification required.
- **FAIL:** Not specified in the source case; owner clarification required.
- **Evidence:** Original assertion references: Not specified in the source case; owner clarification required.; capture logical event identity/lineage, consumer observation/application, and authoritative before/after state as applicable.
- **BLOCKED:** Session 02 event/state/clock/replay contract, Session 04 ruleset provenance, or Session 07 consumer contract required by this case is unresolved; record the exact owner dependency.
- **INCONCLUSIVE:** identity/lineage, causal ordering, consumer application, pre/post authoritative state or required source evidence cannot be reconstructed.

### EDI-002 — Duplicate authoritative notification
- **Fixture/setup:** Controlled consumer/evidence fixture for EDI-002; establish the duplicate, delay, reorder, gap, stale-state, correction, concurrency or replay condition described by the source stimulus.
- **Stimulus:** Not specified in the source case; owner clarification required.
- **PASS:** Not specified in the source case; owner clarification required.
- **FAIL:** Not specified in the source case; owner clarification required.
- **Evidence:** Original assertion references: Not specified in the source case; owner clarification required.; capture logical event identity/lineage, consumer observation/application, and authoritative before/after state as applicable.
- **BLOCKED:** Session 02 event/state/clock/replay contract, Session 04 ruleset provenance, or Session 07 consumer contract required by this case is unresolved; record the exact owner dependency.
- **INCONCLUSIVE:** identity/lineage, causal ordering, consumer application, pre/post authoritative state or required source evidence cannot be reconstructed.

### EDI-003 — Delayed evidence with historical reference moment
- **Fixture/setup:** Controlled consumer/evidence fixture for EDI-003; establish the duplicate, delay, reorder, gap, stale-state, correction, concurrency or replay condition described by the source stimulus.
- **Stimulus:** Not specified in the source case; owner clarification required.
- **PASS:** Not specified in the source case; owner clarification required.
- **FAIL:** Not specified in the source case; owner clarification required.
- **Evidence:** Original assertion references: Not specified in the source case; owner clarification required.; capture logical event identity/lineage, consumer observation/application, and authoritative before/after state as applicable.
- **BLOCKED:** Session 02 event/state/clock/replay contract, Session 04 ruleset provenance, or Session 07 consumer contract required by this case is unresolved; record the exact owner dependency.
- **INCONCLUSIVE:** identity/lineage, causal ordering, consumer application, pre/post authoritative state or required source evidence cannot be reconstructed.

### EDI-004 — Reordered consumer notifications
- **Fixture/setup:** Controlled consumer/evidence fixture for EDI-004; establish the duplicate, delay, reorder, gap, stale-state, correction, concurrency or replay condition described by the source stimulus.
- **Stimulus:** Not specified in the source case; owner clarification required.
- **PASS:** Not specified in the source case; owner clarification required.
- **FAIL:** Not specified in the source case; owner clarification required.
- **Evidence:** Original assertion references: Not specified in the source case; owner clarification required.; capture logical event identity/lineage, consumer observation/application, and authoritative before/after state as applicable.
- **BLOCKED:** Session 02 event/state/clock/replay contract, Session 04 ruleset provenance, or Session 07 consumer contract required by this case is unresolved; record the exact owner dependency.
- **INCONCLUSIVE:** identity/lineage, causal ordering, consumer application, pre/post authoritative state or required source evidence cannot be reconstructed.

### EDI-005 — Missing predecessor / event gap
- **Fixture/setup:** Controlled consumer/evidence fixture for EDI-005; establish the duplicate, delay, reorder, gap, stale-state, correction, concurrency or replay condition described by the source stimulus.
- **Stimulus:** Not specified in the source case; owner clarification required.
- **PASS:** Not specified in the source case; owner clarification required.
- **FAIL:** Not specified in the source case; owner clarification required.
- **Evidence:** Original assertion references: Not specified in the source case; owner clarification required.; capture logical event identity/lineage, consumer observation/application, and authoritative before/after state as applicable.
- **BLOCKED:** Session 02 event/state/clock/replay contract, Session 04 ruleset provenance, or Session 07 consumer contract required by this case is unresolved; record the exact owner dependency.
- **INCONCLUSIVE:** identity/lineage, causal ordering, consumer application, pre/post authoritative state or required source evidence cannot be reconstructed.

### EDI-006 — Stale consumer snapshot
- **Fixture/setup:** Controlled consumer/evidence fixture for EDI-006; establish the duplicate, delay, reorder, gap, stale-state, correction, concurrency or replay condition described by the source stimulus.
- **Stimulus:** Not specified in the source case; owner clarification required.
- **PASS:** Not specified in the source case; owner clarification required.
- **FAIL:** Not specified in the source case; owner clarification required.
- **Evidence:** Original assertion references: Not specified in the source case; owner clarification required.; capture logical event identity/lineage, consumer observation/application, and authoritative before/after state as applicable.
- **BLOCKED:** Session 02 event/state/clock/replay contract, Session 04 ruleset provenance, or Session 07 consumer contract required by this case is unresolved; record the exact owner dependency.
- **INCONCLUSIVE:** identity/lineage, causal ordering, consumer application, pre/post authoritative state or required source evidence cannot be reconstructed.

### EDI-007 — Correction after downstream application
- **Fixture/setup:** Controlled consumer/evidence fixture for EDI-007; establish the duplicate, delay, reorder, gap, stale-state, correction, concurrency or replay condition described by the source stimulus.
- **Stimulus:** Not specified in the source case; owner clarification required.
- **PASS:** Not specified in the source case; owner clarification required.
- **FAIL:** Not specified in the source case; owner clarification required.
- **Evidence:** Original assertion references: Not specified in the source case; owner clarification required.; capture logical event identity/lineage, consumer observation/application, and authoritative before/after state as applicable.
- **BLOCKED:** Session 02 event/state/clock/replay contract, Session 04 ruleset provenance, or Session 07 consumer contract required by this case is unresolved; record the exact owner dependency.
- **INCONCLUSIVE:** identity/lineage, causal ordering, consumer application, pre/post authoritative state or required source evidence cannot be reconstructed.

### EDI-008 — Correction arrives before original notification
- **Fixture/setup:** Controlled consumer/evidence fixture for EDI-008; establish the duplicate, delay, reorder, gap, stale-state, correction, concurrency or replay condition described by the source stimulus.
- **Stimulus:** Not specified in the source case; owner clarification required.
- **PASS:** Not specified in the source case; owner clarification required.
- **FAIL:** Not specified in the source case; owner clarification required.
- **Evidence:** Original assertion references: Not specified in the source case; owner clarification required.; capture logical event identity/lineage, consumer observation/application, and authoritative before/after state as applicable.
- **BLOCKED:** Session 02 event/state/clock/replay contract, Session 04 ruleset provenance, or Session 07 consumer contract required by this case is unresolved; record the exact owner dependency.
- **INCONCLUSIVE:** identity/lineage, causal ordering, consumer application, pre/post authoritative state or required source evidence cannot be reconstructed.

### EDI-009 — Concurrent incidents at a period boundary
- **Fixture/setup:** Controlled consumer/evidence fixture for EDI-009; establish the duplicate, delay, reorder, gap, stale-state, correction, concurrency or replay condition described by the source stimulus.
- **Stimulus:** Not specified in the source case; owner clarification required.
- **PASS:** Not specified in the source case; owner clarification required.
- **FAIL:** Not specified in the source case; owner clarification required.
- **Evidence:** Original assertion references: Not specified in the source case; owner clarification required.; capture logical event identity/lineage, consumer observation/application, and authoritative before/after state as applicable.
- **BLOCKED:** Session 02 event/state/clock/replay contract, Session 04 ruleset provenance, or Session 07 consumer contract required by this case is unresolved; record the exact owner dependency.
- **INCONCLUSIVE:** identity/lineage, causal ordering, consumer application, pre/post authoritative state or required source evidence cannot be reconstructed.

### EDI-010 — Concurrent incidents involving same actors/ball
- **Fixture/setup:** Controlled consumer/evidence fixture for EDI-010; establish the duplicate, delay, reorder, gap, stale-state, correction, concurrency or replay condition described by the source stimulus.
- **Stimulus:** Not specified in the source case; owner clarification required.
- **PASS:** Not specified in the source case; owner clarification required.
- **FAIL:** Not specified in the source case; owner clarification required.
- **Evidence:** Original assertion references: Not specified in the source case; owner clarification required.; capture logical event identity/lineage, consumer observation/application, and authoritative before/after state as applicable.
- **BLOCKED:** Session 02 event/state/clock/replay contract, Session 04 ruleset provenance, or Session 07 consumer contract required by this case is unresolved; record the exact owner dependency.
- **INCONCLUSIVE:** identity/lineage, causal ordering, consumer application, pre/post authoritative state or required source evidence cannot be reconstructed.

### EDI-011 — Replay after duplicate/delay/reorder
- **Fixture/setup:** Controlled consumer/evidence fixture for EDI-011; establish the duplicate, delay, reorder, gap, stale-state, correction, concurrency or replay condition described by the source stimulus.
- **Stimulus:** Not specified in the source case; owner clarification required.
- **PASS:** Not specified in the source case; owner clarification required.
- **FAIL:** Not specified in the source case; owner clarification required.
- **Evidence:** Original assertion references: Not specified in the source case; owner clarification required.; capture logical event identity/lineage, consumer observation/application, and authoritative before/after state as applicable.
- **BLOCKED:** Session 02 event/state/clock/replay contract, Session 04 ruleset provenance, or Session 07 consumer contract required by this case is unresolved; record the exact owner dependency.
- **INCONCLUSIVE:** identity/lineage, causal ordering, consumer application, pre/post authoritative state or required source evidence cannot be reconstructed.

### EDI-012 — Replay after correction and resynchronization
- **Fixture/setup:** Controlled consumer/evidence fixture for EDI-012; establish the duplicate, delay, reorder, gap, stale-state, correction, concurrency or replay condition described by the source stimulus.
- **Stimulus:** Not specified in the source case; owner clarification required.
- **PASS:** Not specified in the source case; owner clarification required.
- **FAIL:** Not specified in the source case; owner clarification required.
- **Evidence:** Original assertion references: Not specified in the source case; owner clarification required.; capture logical event identity/lineage, consumer observation/application, and authoritative before/after state as applicable.
- **BLOCKED:** Session 02 event/state/clock/replay contract, Session 04 ruleset provenance, or Session 07 consumer contract required by this case is unresolved; record the exact owner dependency.
- **INCONCLUSIVE:** identity/lineage, causal ordering, consumer application, pre/post authoritative state or required source evidence cannot be reconstructed.

### EDI assertion verdict rules
- PASS requires the expected behavior, all applicable evidence and no forbidden effect. FAIL records any forbidden behavior or inconsistent authoritative state. BLOCKED and INCONCLUSIVE must remain distinct.
- One logical occurrence may be observed more than once; one logical committed effect must not be duplicated. Conversely, distinct incidents must not be collapsed merely because they share an actor, ball or time window.
- Corrections preserve original decisions and causal lineage. Replay/consumer convergence is judged only within the guarantee approved by Session 02; do not assume transport-level exactly-once delivery or global total ordering.
- No physical event schema, ID format, transport protocol, clock representation or runtime result is approved by these records.
