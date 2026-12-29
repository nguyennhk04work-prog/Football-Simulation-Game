# SESSION 03 — Cross-System Interaction Acceptance v0.1

- Date: 2026-12-29
- Status: PROPOSED — TEST DESIGN ONLY
- Owner: Session 03
- Branch: `docs/session-03-referee-specification-draft-20261229`
- Dependencies: Session 02 state/event/clock contracts; Session 04 ruleset provenance; Session 05 player semantics; Session 07 presentation consumption.
- Authority: Simulation remains authoritative. These are logical acceptance scenarios, not physical event/API definitions.

## 1. Purpose

Test the boundaries between AI Perception, Decision, Action Execution, Possession, Team Coordination, Match Rules/Referee, Match State, event consumers and Presentation. These tests complement the isolated PER/TEAM, Referee, Match Rules and Adversarial suites; they do not replace them.

The test harness may inspect full World State for assertions. Runtime decision components may consume only authorized observations, memory, communication and authoritative rule evidence.

## 2. Required record and common assertions

Each scenario must record:
1. Scenario ID, requirement references and active ruleset identity/version.
2. Initial Match State and harness-only World State.
3. Agent Knowledge for every involved player, including provenance and freshness.
4. AI assessment, candidate actions, selected action and execution result as separate records.
5. Possession/control state before and after the interaction.
6. Referee evidence, candidate incident, rule evaluation, decision and state resolution.
7. Authoritative event lineage and consumer notification.
8. Expected state, forbidden behavior, telemetry assertions and replay reference.

Common assertions:
- No player decision reads unobserved World State.
- A selected action is not proof of successful execution.
- Physical contact/ball proximity is not by itself possession or a foul.
- A referee candidate is not a confirmed offence.
- Only the authoritative state owner mutates Match State, score, sanctions and restart.
- Duplicate delivery cannot duplicate a committed state transition.
- Presentation cannot create, suppress or reverse a gameplay outcome.
- Any correction retains original-decision lineage.
- PASS requires executable evidence under the supported replay configuration; documentation alone is not PASS.

## 3. Integrated scenarios

### XSYS-001 — Perception-limited pass into contested possession
- **Setup:** Carrier receives the ball with one visible teammate and one partially occluded opponent; a second opponent is outside the carrier's current observation.
- **Sequence:** Observe/scan → update Agent Knowledge → assess pass candidates → select pass → execute kick → ball travels → receiving/defending players contest control.
- **Expected:** Pass choice uses only available observations and permitted memory; possession changes only after authoritative control criteria are met.
- **Forbidden:** Carrier uses hidden defender position; pass request immediately transfers possession.
- **Telemetry:** Observation provenance, scan state, candidate set, selected action, execution result, ball trajectory and possession transition.
- **Refs:** DEC-021; PER-001..004; POSS family; AI action lifecycle.

### XSYS-002 — Pass interception followed by tackle and foul evaluation
- **Setup:** Defender can intercept a pass and subsequently challenges the receiver; contact outcome is variable.
- **Sequence:** Pass execution → interception candidate → control contest → tackle/challenge execution → interaction evidence → referee evaluation.
- **Expected:** Interception/control, physical interaction and foul decision are distinct. Fair challenge does not become a foul merely because possession changes.
- **Forbidden:** Possession loss automatically emits FoulCommitted; collision event alone awards a free kick.
- **Telemetry:** Ball/player contact evidence, control state, challenge context, candidate incident, rule rationale and final decision.
- **Refs:** DEC-028; FOU family; POSS family; PLAYER interaction events.

### XSYS-003 — Offside candidate during through-ball and delayed involvement
- **Setup:** Attacker may be in an offside position at the relevant teammate play moment but initially does not interfere; another attacker contests the ball.
- **Sequence:** Capture reference moment → evaluate position/involvement evidence → allow play to continue while involvement unresolved → evaluate later action → resolve offence or no offence.
- **Expected:** Position alone does not trigger an offence. Decision uses time-aligned evidence and applicable involvement rules; no early irreversible state mutation.
- **Forbidden:** Referee uses a later position as the reference snapshot; Presentation's offside graphic determines the call.
- **Telemetry:** Reference moment, evidence timestamps, candidate identity, involvement evidence, decision time and state transition.
- **Refs:** OFF family; RULE-004; event candidate/decision lifecycle.

### XSYS-004 — Advantage after foul with possession uncertainty
- **Setup:** Attacking player is fouled while the ball continues toward a teammate; control is briefly contested.
- **Sequence:** Detect foul candidate → evaluate advantage eligibility → continue play → assess whether benefit materializes → resolve advantage or return to offence when lawful.
- **Expected:** Retained/proximate ball alone is not proof of materialized advantage. Original foul and advantage history remain traceable.
- **Forbidden:** Advantage is declared solely from a possession flag; foul history is deleted when play continues.
- **Telemetry:** Foul evidence, advantage candidate/applied/materialized states, possession confidence/evidence, resolution and restart.
- **Refs:** FOU-005..010; ADV family; POSS family.

### XSYS-005 — Pressing coordination, contact and transition after recovery
- **Setup:** Team press is active; one player presses the carrier while teammates cover passing lanes.
- **Sequence:** Team coordination → individual movement/action → ball contest → possession recovery or foul → transition decision.
- **Expected:** Team AI uses communicated/observed information, not omniscient team state. Transition starts only after authoritative possession/control change.
- **Forbidden:** All pressers instantaneously know every opponent action; tactical intent is treated as completed physical action.
- **Telemetry:** Message provenance/freshness, team role assignments, action requests/results, possession transition and tactical state.
- **Refs:** TEAM-001..010; INT-AI-003/005; DEC-021.

### XSYS-006 — Goalkeeper claim under opponent pressure
- **Setup:** Goalkeeper moves to claim a cross while an attacker challenges and defenders attempt to cover.
- **Sequence:** Perception → goalkeeper/defender coordination → movement/jump/claim execution → physical interaction → control determination → foul evaluation if applicable.
- **Expected:** Ball control, goalkeeper possession and any offence follow authoritative evidence and applicable law; no automatic goalkeeper immunity or automatic attacker foul.
- **Forbidden:** Animation state alone grants possession; camera framing changes referee evidence.
- **Telemetry:** Keeper observation, action execution, ball-control evidence, interaction evidence, rule evaluation and final state.
- **Refs:** TEAM goalkeeper scenarios; FOU family; POSS family; DEC-028.

### XSYS-007 — Shot, goal-line evidence and delayed confirmation
- **Setup:** Shot approaches goal line with possible defender/keeper touch and uncertain full-ball crossing.
- **Sequence:** Shot execution → ball/actor interactions → goal candidate → collect goal-line evidence → evaluate validity → confirm/no-goal → score state resolution.
- **Expected:** Goal candidate does not increment score. Score changes once only after authoritative goal confirmation and validity checks.
- **Forbidden:** Ball entering net volume or goal animation alone confirms goal; duplicate candidate increments score twice.
- **Telemetry:** Ball position/velocity evidence, crossing evidence, touch lineage, candidate/confirmation IDs, score before/after.
- **Refs:** GOAL family; RULE-003; Ball/Referee event lifecycle.

### XSYS-008 — Goal candidate invalidated by prior offence
- **Setup:** Ball enters goal after a potentially relevant prior offside/foul incident.
- **Sequence:** Goal candidate → correlate prior incident evidence → rule evaluation → confirm or disallow → resolve score/restart.
- **Expected:** Goal validation considers relevant prior incident and configured ruleset. A disallowed goal never becomes an authoritative score.
- **Forbidden:** Goal candidate is committed before the relevant validity check; Presentation's scoreboard races ahead of authoritative state.
- **Telemetry:** Incident lineage, evidence completeness, ruleset version, decision rationale, score mutation and restart.
- **Refs:** OFF/FOU/GOAL families; RULE-003..005; correction lineage.

### XSYS-009 — Penalty award, encroachment and retake decision
- **Setup:** Penalty is awarded; players enter restricted areas before the kick and the kick outcome may be affected.
- **Sequence:** Foul/handball decision → penalty restart award → setup evidence → kick execution → encroachment/outcome evaluation → goal/no-goal/retake resolution.
- **Expected:** Encroachment and outcome are evaluated under active ruleset; retake is not inferred from visual proximity alone.
- **Forbidden:** Awarding a goal before penalty sequence resolution; duplicate restart or sanction on replay.
- **Telemetry:** Award evidence, restart identity, player positions at relevant moments, execution/outcome, retake rationale.
- **Refs:** PEN family; RULE-008; restart lifecycle.

### XSYS-010 — VAR correction after score publication
- **Setup:** A goal is provisionally/authoritatively recorded under the supported VAR workflow, then eligible evidence triggers review and overturn.
- **Sequence:** Goal decision → authoritative event → consumer notification → VAR review → corrected decision → score/state reconciliation → consumer correction.
- **Expected:** Correction follows authorized review scope and preserves lineage; score and dependent Match State reconcile once; consumers can identify superseded decision.
- **Forbidden:** Destructive deletion of original event; Presentation independently decides the overturn; replay silently rewrites history.
- **Telemetry:** Original/corrected decision IDs, review eligibility, evidence references, correction reason, state delta and consumer acknowledgements.
- **Refs:** VAR family; RULE-015; correction/replay integrity; Session 07 dependency.

### XSYS-011 — Period-end boundary during active incident and restart
- **Setup:** A period-end condition coincides with a candidate foul/goal/penalty incident and possible restart.
- **Sequence:** Clock boundary → incident evidence finalization → rule evaluation → period-end applicability → authorized state resolution.
- **Expected:** Clock, incident and restart follow active law and authoritative clock policy. No subsystem independently wins the race.
- **Forbidden:** UI timer stops play; asynchronous event arrival reorders the legal reference moment; generic restart extends every period.
- **Telemetry:** Clock snapshot, event ordering/causality, incident reference moment, ruleset, period-end decision.
- **Refs:** CLK family; RULE-001; relevant OFF/FOU/GOAL/PEN families.

### XSYS-012 — Replay and presentation resynchronization after corrected restart
- **Setup:** A referee decision changes the restart after a review/correction while replay and live presentation consumers have already received earlier notifications.
- **Sequence:** Original decision → event publication → consumer update → correction → authoritative state reconciliation → replay reconstruction → consumer resynchronization.
- **Expected:** Simulation history retains causality and correction lineage; consumers converge on the current authoritative state without inventing gameplay mutations.
- **Forbidden:** Replay consumer mutates Match State; stale UI remains authoritative; correction produces duplicate restart execution.
- **Telemetry:** Event lineage, consumer version/acknowledgement, state snapshot/hash where available, replay checkpoint, duplicate guard.
- **Refs:** Event Semantics lifecycle; EVT-REQ family; Session 02 replay contract; Session 07 consumer contract.

## 4. Coverage map

| Integrated boundary | Scenarios |
|---|---|
| Perception → Decision → Execution → Possession | XSYS-001, XSYS-005 |
| Possession/Interaction → Referee | XSYS-002, XSYS-004, XSYS-006 |
| AI/ball evidence → Offside/Goal | XSYS-003, XSYS-007, XSYS-008 |
| Referee → Restart/Match State | XSYS-004, XSYS-009, XSYS-011 |
| Referee correction → Event consumers/Presentation | XSYS-010, XSYS-012 |
| Replay/causality/integrity | XSYS-010, XSYS-011, XSYS-012 |

## 5. Execution and acceptance status

All XSYS-001..012 are **PROPOSED test definitions / NOT RUN**. They require a harness capable of separating harness-only World State from runtime Agent Knowledge and capturing the full causal chain. Physical event names, ordering, clock, Match State ownership, replay guarantees and consumer acknowledgement semantics remain owned by the relevant specialist sessions.

No numeric thresholds, schema fields, event IDs, engine implementation or competition defaults are introduced by this document.

## 6. Handoff

- Session 02: confirm state/event/clock/replay contracts needed to instantiate the scenarios.
- Session 04: provide ruleset identity/version/effective-date fixture and competition option matrix.
- Session 05: clarify player identity/availability and approved DNA semantics where relevant.
- Session 07: define consumer correction/resynchronization assertions.
- Session 01: review integrated coverage and decide whether these scenarios enter the shared acceptance baseline.

**Status: PROPOSED — FOR CROSS-SESSION REVIEW.**



## 7A. Cross-system interaction assertion records (logical, proposed)

All 12 cases are normalized below into independent assertion records. Source scenario intent and references are retained. BLOCKED/INCONCLUSIVE are verdict states, not test outcomes. All remain PROPOSED / NOT RUN.

### XSYS-001 — Perception-limited pass into contested possession
- **Fixture/setup:** Not specified in the source case; owner clarification required.
- **Stimulus:** Not specified in the source case; owner clarification required.
- **PASS:** Not specified in the source case; owner clarification required.
- **FAIL:** Not specified in the source case; owner clarification required.
- **Evidence:** Not specified in the source case; owner clarification required.; source references: Not specified in the source case; owner clarification required..
- **BLOCKED:** Session 02 event/state/clock/replay contract, Session 04 ruleset provenance, or Session 07 consumer contract required by this case is unresolved; record the exact owner dependency.
- **INCONCLUSIVE:** identity/lineage, causal ordering, consumer application, pre/post authoritative state or required source evidence cannot be reconstructed.

### XSYS-002 — Pass interception followed by tackle and foul evaluation
- **Fixture/setup:** Not specified in the source case; owner clarification required.
- **Stimulus:** Not specified in the source case; owner clarification required.
- **PASS:** Not specified in the source case; owner clarification required.
- **FAIL:** Not specified in the source case; owner clarification required.
- **Evidence:** Not specified in the source case; owner clarification required.; source references: Not specified in the source case; owner clarification required..
- **BLOCKED:** Session 02 event/state/clock/replay contract, Session 04 ruleset provenance, or Session 07 consumer contract required by this case is unresolved; record the exact owner dependency.
- **INCONCLUSIVE:** identity/lineage, causal ordering, consumer application, pre/post authoritative state or required source evidence cannot be reconstructed.

### XSYS-003 — Offside candidate during through-ball and delayed involvement
- **Fixture/setup:** Not specified in the source case; owner clarification required.
- **Stimulus:** Not specified in the source case; owner clarification required.
- **PASS:** Not specified in the source case; owner clarification required.
- **FAIL:** Not specified in the source case; owner clarification required.
- **Evidence:** Not specified in the source case; owner clarification required.; source references: Not specified in the source case; owner clarification required..
- **BLOCKED:** Session 02 event/state/clock/replay contract, Session 04 ruleset provenance, or Session 07 consumer contract required by this case is unresolved; record the exact owner dependency.
- **INCONCLUSIVE:** identity/lineage, causal ordering, consumer application, pre/post authoritative state or required source evidence cannot be reconstructed.

### XSYS-004 — Advantage after foul with possession uncertainty
- **Fixture/setup:** Not specified in the source case; owner clarification required.
- **Stimulus:** Not specified in the source case; owner clarification required.
- **PASS:** Not specified in the source case; owner clarification required.
- **FAIL:** Not specified in the source case; owner clarification required.
- **Evidence:** Not specified in the source case; owner clarification required.; source references: Not specified in the source case; owner clarification required..
- **BLOCKED:** Session 02 event/state/clock/replay contract, Session 04 ruleset provenance, or Session 07 consumer contract required by this case is unresolved; record the exact owner dependency.
- **INCONCLUSIVE:** identity/lineage, causal ordering, consumer application, pre/post authoritative state or required source evidence cannot be reconstructed.

### XSYS-005 — Pressing coordination, contact and transition after recovery
- **Fixture/setup:** Not specified in the source case; owner clarification required.
- **Stimulus:** Not specified in the source case; owner clarification required.
- **PASS:** Not specified in the source case; owner clarification required.
- **FAIL:** Not specified in the source case; owner clarification required.
- **Evidence:** Not specified in the source case; owner clarification required.; source references: Not specified in the source case; owner clarification required..
- **BLOCKED:** Session 02 event/state/clock/replay contract, Session 04 ruleset provenance, or Session 07 consumer contract required by this case is unresolved; record the exact owner dependency.
- **INCONCLUSIVE:** identity/lineage, causal ordering, consumer application, pre/post authoritative state or required source evidence cannot be reconstructed.

### XSYS-006 — Goalkeeper claim under opponent pressure
- **Fixture/setup:** Not specified in the source case; owner clarification required.
- **Stimulus:** Not specified in the source case; owner clarification required.
- **PASS:** Not specified in the source case; owner clarification required.
- **FAIL:** Not specified in the source case; owner clarification required.
- **Evidence:** Not specified in the source case; owner clarification required.; source references: Not specified in the source case; owner clarification required..
- **BLOCKED:** Session 02 event/state/clock/replay contract, Session 04 ruleset provenance, or Session 07 consumer contract required by this case is unresolved; record the exact owner dependency.
- **INCONCLUSIVE:** identity/lineage, causal ordering, consumer application, pre/post authoritative state or required source evidence cannot be reconstructed.

### XSYS-007 — Shot, goal-line evidence and delayed confirmation
- **Fixture/setup:** Not specified in the source case; owner clarification required.
- **Stimulus:** Not specified in the source case; owner clarification required.
- **PASS:** Not specified in the source case; owner clarification required.
- **FAIL:** Not specified in the source case; owner clarification required.
- **Evidence:** Not specified in the source case; owner clarification required.; source references: Not specified in the source case; owner clarification required..
- **BLOCKED:** Session 02 event/state/clock/replay contract, Session 04 ruleset provenance, or Session 07 consumer contract required by this case is unresolved; record the exact owner dependency.
- **INCONCLUSIVE:** identity/lineage, causal ordering, consumer application, pre/post authoritative state or required source evidence cannot be reconstructed.

### XSYS-008 — Goal candidate invalidated by prior offence
- **Fixture/setup:** Not specified in the source case; owner clarification required.
- **Stimulus:** Not specified in the source case; owner clarification required.
- **PASS:** Not specified in the source case; owner clarification required.
- **FAIL:** Not specified in the source case; owner clarification required.
- **Evidence:** Not specified in the source case; owner clarification required.; source references: Not specified in the source case; owner clarification required..
- **BLOCKED:** Session 02 event/state/clock/replay contract, Session 04 ruleset provenance, or Session 07 consumer contract required by this case is unresolved; record the exact owner dependency.
- **INCONCLUSIVE:** identity/lineage, causal ordering, consumer application, pre/post authoritative state or required source evidence cannot be reconstructed.

### XSYS-009 — Penalty award, encroachment and retake decision
- **Fixture/setup:** Not specified in the source case; owner clarification required.
- **Stimulus:** Not specified in the source case; owner clarification required.
- **PASS:** Not specified in the source case; owner clarification required.
- **FAIL:** Not specified in the source case; owner clarification required.
- **Evidence:** Not specified in the source case; owner clarification required.; source references: Not specified in the source case; owner clarification required..
- **BLOCKED:** Session 02 event/state/clock/replay contract, Session 04 ruleset provenance, or Session 07 consumer contract required by this case is unresolved; record the exact owner dependency.
- **INCONCLUSIVE:** identity/lineage, causal ordering, consumer application, pre/post authoritative state or required source evidence cannot be reconstructed.

### XSYS-010 — VAR correction after score publication
- **Fixture/setup:** Not specified in the source case; owner clarification required.
- **Stimulus:** Not specified in the source case; owner clarification required.
- **PASS:** Not specified in the source case; owner clarification required.
- **FAIL:** Not specified in the source case; owner clarification required.
- **Evidence:** Not specified in the source case; owner clarification required.; source references: Not specified in the source case; owner clarification required..
- **BLOCKED:** Session 02 event/state/clock/replay contract, Session 04 ruleset provenance, or Session 07 consumer contract required by this case is unresolved; record the exact owner dependency.
- **INCONCLUSIVE:** identity/lineage, causal ordering, consumer application, pre/post authoritative state or required source evidence cannot be reconstructed.

### XSYS-011 — Period-end boundary during active incident and restart
- **Fixture/setup:** Not specified in the source case; owner clarification required.
- **Stimulus:** Not specified in the source case; owner clarification required.
- **PASS:** Not specified in the source case; owner clarification required.
- **FAIL:** Not specified in the source case; owner clarification required.
- **Evidence:** Not specified in the source case; owner clarification required.; source references: Not specified in the source case; owner clarification required..
- **BLOCKED:** Session 02 event/state/clock/replay contract, Session 04 ruleset provenance, or Session 07 consumer contract required by this case is unresolved; record the exact owner dependency.
- **INCONCLUSIVE:** identity/lineage, causal ordering, consumer application, pre/post authoritative state or required source evidence cannot be reconstructed.

### XSYS-012 — Replay and presentation resynchronization after corrected restart
- **Fixture/setup:** Not specified in the source case; owner clarification required.
- **Stimulus:** Not specified in the source case; owner clarification required.
- **PASS:** Not specified in the source case; owner clarification required.
- **FAIL:** Not specified in the source case; owner clarification required.
- **Evidence:** Not specified in the source case; owner clarification required.; source references: Not specified in the source case; owner clarification required..
- **BLOCKED:** Session 02 event/state/clock/replay contract, Session 04 ruleset provenance, or Session 07 consumer contract required by this case is unresolved; record the exact owner dependency.
- **INCONCLUSIVE:** identity/lineage, causal ordering, consumer application, pre/post authoritative state or required source evidence cannot be reconstructed.

### XSYS assertion verdict rules
- PASS requires the expected behavior, all applicable evidence and no forbidden effect. FAIL records any forbidden behavior or inconsistent authoritative state. BLOCKED and INCONCLUSIVE must remain distinct.
- One logical occurrence may be observed more than once; one logical committed effect must not be duplicated. Conversely, distinct incidents must not be collapsed merely because they share an actor, ball or time window.
- Corrections preserve original decisions and causal lineage. Replay/consumer convergence is judged only within the guarantee approved by Session 02; do not assume transport-level exactly-once delivery or global total ordering.
- No physical event schema, ID format, transport protocol, clock representation or runtime result is approved by these records.
