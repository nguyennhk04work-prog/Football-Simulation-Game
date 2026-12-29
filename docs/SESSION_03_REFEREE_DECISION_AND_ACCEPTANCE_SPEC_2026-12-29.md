# Session 03 — Referee Decision & Acceptance Specification

- Date: 2026-12-29
- Workstream: AI Perception & Match Rules Specification
- Version: Draft v0.1
- Status: PROPOSED — NOT APPROVED
- Owner: Session 03
- Baseline branch: `docs/project-control-master-handoff-20261226`
- Draft branch: `docs/session-03-referee-specification-draft-20261229`

> This document records specialist design work only. It does not change canonical Project Control, approve implementation contracts, or authorize runtime changes.

## 1. Purpose and authority model

Specify how authoritative gameplay evidence becomes a rules decision, sanction/restart, Match State transition, and published domain event.

Logical pipeline:

`Authoritative Gameplay Evidence → Situation Detection → Rule Applicability → Evidence Evaluation → Referee Decision → Sanction/Restart Determination → Match State Transition → Authoritative Event Publication → Presentation/Statistics/Replay`

| Layer | Responsibility | Must not |
|---|---|---|
| Evidence Collection | Collect authoritative gameplay facts and provenance | Decide an infringement |
| Situation Detection | Identify a candidate incident | Mutate Match State |
| Rule Evaluation | Apply the selected law and competition ruleset | Use unavailable or unproven facts |
| Referee Decision | Produce a traceable decision | Ignore competition rules |
| State Resolution | Apply the authorized decision | Delegate authoritative outcomes to Presentation |

Do not collapse the pipeline into one opaque, untraceable AI decision.

Simulation remains authoritative. Presentation, camera, audio, statistics and replay are consumers; they do not independently award goals, fouls, offside or match outcomes.

## 2. Offside decision specification

### 2.1 Decision steps

1. Establish the teammate's relevant play/touch reference moment.
2. Resolve the candidate attacker's position at that moment.
3. Evaluate the applicable offside-position conditions, including relevant body parts.
4. Evaluate active involvement: interfering with play, interfering with an opponent, or gaining an advantage.
5. Evaluate applicable exceptions and the origin/context of the ball.
6. Produce a decision and, if an offence is confirmed, determine the restart.

Being in an offside position is not by itself an offence.

### 2.2 Evidence requirements

| Evidence | Purpose | Proposed source |
|---|---|---|
| Ball play/touch moment | Reference moment | Ball Simulation |
| Attacker position | Position at reference moment | Simulation |
| Relevant opponent position | Position comparison | Simulation |
| Relevant body-part data | Legal position evaluation | Player/Physics Simulation |
| Involvement evidence | Active involvement assessment | Match Rules using gameplay evidence |
| Ball source context | Exception/context evaluation | Gameplay Event History |

These are evidence requirements, not an approved physical schema.

### 2.3 Logical flow

`Teammate plays/touches ball → capture reference moment → evaluate candidate position → offside position?`

- No: no offside offence from that reference moment.
- Yes: evaluate active involvement.
- No active involvement: no offence.
- Active involvement: evaluate applicable exceptions and context.
- If an offence is confirmed: award the appropriate indirect free kick and resolve Match State.

### 2.4 Scenarios

| ID | Setup | Expected result |
|---|---|---|
| OFF-001 | Attacker is onside at reference moment | No offside |
| OFF-002 | Attacker is in offside position but not actively involved | No automatic offence |
| OFF-003 | Attacker interferes with an opponent | Evaluate interference |
| OFF-004 | Attacker gains an advantage from a rebound/deflection | Apply relevant law conditions |
| OFF-005 | Opponent deliberately plays the ball | Evaluate deliberate-play context; do not mechanically reuse the earlier position conclusion |
| OFF-006 | Multiple candidate attackers | Evaluate each player individually |
| OFF-007 | Reference moment cannot be reliably established | Do not invent a decision from uncertain timing |
| OFF-008 | Position evidence is not time-aligned | Fail acceptance if treated as synchronized |
| OFF-009 | Ball comes from a restart with an applicable offside exception | Apply the exception |

Acceptance: a correct-looking outcome based on the wrong reference moment still FAILS.

Open dependencies: reference-moment synchronization, relevant body-part evaluation, spatial tolerance and temporal alignment — Session 02. Do not set numeric tolerances in this draft.

## 3. Foul and advantage decision specification

### 3.1 Foul evaluation

1. Detect a player interaction candidate.
2. Identify the actions and context of the involved players.
3. Collect evidence about contact, movement, challenge and match context.
4. Evaluate the applicable law and offence category.
5. Decide whether an offence occurred.
6. Determine disciplinary sanction and restart, including whether advantage applies.

Physical collision is evidence, not a foul decision. Contact is not required for every offence category, and not every contact is an offence.

### 3.2 Evaluation categories

- Physical contact and challenge context.
- Careless, reckless or excessive-force conduct.
- Holding.
- Handball.
- Impeding.
- Goalkeeper-related offences.
- Other law-defined offences and misconduct.

Different categories require different evidence and evaluation; do not force them through one generic collision classifier.

### 3.3 Advantage lifecycle

| State | Meaning |
|---|---|
| NoAdvantage | No advantage consideration active |
| AdvantageCandidate | An offence may permit advantage |
| AdvantageApplied | Referee permits play to continue |
| AdvantageMaterialized | The team actually obtains the relevant benefit |
| AdvantageNotMaterialized | The anticipated benefit does not materialize |
| AdvantageResolved | The advantage situation is closed |

Retaining possession alone does not prove advantage materialized. The benefit must be evaluated in context under the applicable law. The original foul history must remain available even when play continues.

### 3.4 Scenarios

| ID | Setup | Expected result |
|---|---|---|
| FOU-001 | Fair physical challenge | No automatic foul |
| FOU-002 | Careless conduct | Evaluate the applicable offence |
| FOU-003 | Reckless conduct | Evaluate offence and disciplinary sanction |
| FOU-004 | Excessive force | Evaluate serious disciplinary outcome |
| FOU-005 | Foul followed by a promising attacking opportunity | Advantage may be applied |
| FOU-006 | Advantage does not materialize | Return to the original offence when permitted |
| FOU-007 | Multiple successive offences | Identify each offence and relevant decision |
| FOU-008 | Insufficient evidence | Do not infer a foul |
| FOU-009 | Duplicate delivery of the same foul incident | No duplicate sanction or restart |
| FOU-010 | Advantage has materialized | Do not return to the offence without a lawful basis |
| FOU-011 | Offence in an area where a penalty may apply | Evaluate penalty conditions |
| FOU-012 | Multiple offences by a player | Evaluate each act under the applicable laws |

Required logical events: `FoulCandidateIdentified`, `FoulCommitted`, `AdvantagePlayed`, `AdvantageEnded`, `CardAwarded`, `RestartAwarded`, `RefereeDecisionConfirmed`.

Acceptance:
- Collision never automatically becomes foul.
- Advantage never erases the original offence.
- Duplicate event delivery does not duplicate disciplinary action.
- Restart matches the offence and law.
- Decision is traceable to evidence and rule version.

## 4. Goal validation specification

### 4.1 Pipeline

1. Detect a goal-line crossing candidate.
2. Establish whether the whole ball crossed the goal line between the goalposts and under the crossbar.
3. Evaluate relevant prior or concurrent infringements and match context.
4. Confirm or disallow the goal.
5. Apply the score change exactly once when confirmed.
6. Determine the appropriate restart.

A ball entering the goal area is not itself a confirmed goal.

### 4.2 Requirements

| ID | Requirement |
|---|---|
| GOAL-REQ-001 | Establish that the whole ball crossed the goal line |
| GOAL-REQ-002 | Resolve whether the ball was in play at the relevant time |
| GOAL-REQ-003 | Evaluate infringements that may invalidate the goal |
| GOAL-REQ-004 | Evaluate relevant offside incidents |
| GOAL-REQ-005 | Evaluate relevant attacking offences |
| GOAL-REQ-006 | Apply score update exactly once |
| GOAL-REQ-007 | Preserve event provenance and replay trace |

### 4.3 Scenarios

| ID | Setup | Expected result |
|---|---|---|
| GOAL-001 | Whole ball crosses line; no disqualifying offence | Goal confirmed |
| GOAL-002 | Ball touches/crosses only partway over line | No goal |
| GOAL-003 | Relevant offside incident precedes goal | Evaluate goal validity |
| GOAL-004 | Attacking offence precedes goal | Apply relevant law |
| GOAL-005 | Ball rebounds from goalkeeper and enters goal | Evaluate complete sequence |
| GOAL-006 | Duplicate goal event delivery | Score changes once |
| GOAL-007 | Valid review changes goal decision | Reconcile score while retaining history |
| GOAL-008 | Ball enters goal from an invalid restart situation | Apply restart-specific law |
| GOAL-009 | Ball crosses after play has already been stopped | Do not automatically award goal |
| GOAL-010 | Multiple consumers receive GoalConfirmed | Score mutation remains idempotent |

Logical state effects:
- `GoalCandidate`: no score update.
- `GoalConfirmed`: authoritative score update.
- `GoalDisallowed`: no score update.
- `RestartAwarded`: resolve restart.
- `MatchResultFinalized`: not implied merely by a goal.

## 5. Penalty decision specification

### 5.1 Decision steps

1. Identify the alleged offence.
2. Determine the location and relevant timing of the offence.
3. Evaluate whether the offence and location meet penalty conditions.
4. Award penalty or determine another restart.
5. Establish eligible taker and penalty setup.
6. Evaluate goalkeeper conduct, encroachment and other applicable requirements.
7. Record the kick outcome and determine whether play continues, a goal is awarded, a retake or another restart is required.

Penalty during a match and penalty shootout must retain distinct contexts and applicable rules.

### 5.2 Requirements

| ID | Requirement |
|---|---|
| PEN-REQ-001 | Identify offence type |
| PEN-REQ-002 | Determine offence location |
| PEN-REQ-003 | Evaluate penalty eligibility |
| PEN-REQ-004 | Identify eligible taker |
| PEN-REQ-005 | Validate execution conditions |
| PEN-REQ-006 | Evaluate goalkeeper conduct |
| PEN-REQ-007 | Evaluate encroachment |
| PEN-REQ-008 | Record kick outcome |
| PEN-REQ-009 | Evaluate retake conditions |
| PEN-REQ-010 | Publish one authoritative outcome per execution |

### 5.3 Scenarios

| ID | Setup | Expected result |
|---|---|---|
| PEN-001 | Offence meeting penalty conditions in the penalty area | Penalty awarded |
| PEN-002 | Offence outside penalty area | Do not award penalty solely because player falls near area |
| PEN-003 | Goalkeeper offence during penalty | Apply relevant law |
| PEN-004 | Attacking-player encroachment | Evaluate impact and law |
| PEN-005 | Defending-player encroachment | Evaluate impact and law |
| PEN-006 | Both teams encroach | Apply applicable combined conditions |
| PEN-007 | Kick taken before required signal | Handle invalid execution |
| PEN-008 | Ball rebounds after kick | Apply the relevant continuation/restart law |
| PEN-009 | Goal follows an infringement | Determine goal, retake or other outcome under law |
| PEN-010 | Penalty shootout kick | Apply shootout-specific context |
| PEN-011 | Taker is not eligible | Do not silently accept invalid taker |
| PEN-012 | Penalty is retaken | Do not count multiple outcomes for one execution |

Logical events: `PenaltyAwarded`, `PenaltySetupStarted`, `PenaltyExecuted`, `PenaltyOutcomeRecorded`, `PenaltyRetakeAwarded`, `GoalConfirmed`, `RestartAwarded`.

## 6. VAR decision and correction specification

### 6.1 Principles

- VAR operates only when enabled by the applicable competition ruleset.
- Review eligibility and review scope are ruleset-dependent.
- A review does not automatically overturn the original decision.
- The final decision is confirmed by the authorized decision-maker/process.
- Original and corrected decisions remain traceable.
- VAR does not independently mutate authoritative Match State outside the approved decision-resolution path.

### 6.2 Review lifecycle

`Potential incident → Check eligibility → Review requested → Collect permitted evidence → VAR assessment → Referee review/applicable process → Confirm or overturn → Record correction relationship → Reconcile Match State`

Review categories to configure, not assume universally enabled:
- Goal/no goal.
- Penalty/no penalty.
- Direct red card.
- Mistaken identity.

### 6.3 Correction record

| Component | Meaning |
|---|---|
| Original Decision | Initial decision |
| Review Reference | Review process identity |
| Review Evidence | Permitted evidence considered |
| Final Decision | Decision after review |
| Correction Relationship | Link between original and final decisions |
| State Reconciliation | Authorized Match State update |
| Audit Trail | Complete decision history |

Never delete the original event or decision.

### 6.4 Scenarios

| ID | Setup | Expected result |
|---|---|---|
| VAR-001 | Eligible review; original decision correct | Confirm |
| VAR-002 | Eligible review; original decision wrong | Overturn through authorized process |
| VAR-003 | Incident outside review scope | No unauthorized review |
| VAR-004 | Incident already reviewed | No uncontrolled review loop |
| VAR-005 | Mistaken identity | Correct the affected player |
| VAR-006 | Goal decision overturned | Reconcile score exactly once |
| VAR-007 | Penalty decision overturned | Reconcile restart and Match State |
| VAR-008 | Review ends without valid new decision | Do not invent an outcome |
| VAR-009 | Duplicate correction delivery | Apply correction once |
| VAR-010 | Replay after correction | Reconstruct original and final decision history |

## 7. Match Rules coverage matrix

Proposed scenario coverage; scenario IDs are planning references, not implemented tests.

| Rule ID | Rule group | Proposed coverage | Main concern |
|---|---|---|---|
| RULE-001 | Match Clock | CLK-001–006 | Period, stoppage time, transition |
| RULE-002 | Ball In/Out | BAL-001–006 | Whole-ball boundary conditions |
| RULE-003 | Goal | GOAL-001–010 | Validity and score integrity |
| RULE-004 | Offside | OFF-001–009 | Reference moment and involvement |
| RULE-005 | Fouls | FOU-001–012 | Evidence and classification |
| RULE-006 | Advantage | ADV-001–006 | Materialization and return to offence |
| RULE-007 | Cards | CARD-001–008 | Caution, sending-off, duplicate |
| RULE-008 | Penalty | PEN-001–012 | Location, infringement, outcome |
| RULE-009 | Free Kick | FK-001–006 | Type, location, execution |
| RULE-010 | Throw-in | TI-001–006 | Team, position, execution |
| RULE-011 | Corner/Goal Kick | CG-001–008 | Last touch and entitlement |
| RULE-012 | Kick-off | KO-001–005 | Match/period start and restart |
| RULE-013 | Substitution | SUB-001–009 | Eligibility, procedure, limits, off-field treatment protocol |
| RULE-014 | Abandonment | ABN-001–006 | Suspension, abandonment, result |
| RULE-015 | VAR | VAR-001–013 | Eligibility, correction, replay; 011–013 are supplemental competition-option / IFAB-change cases |
| RULE-016 | Referee Positioning | REF-POS-001–006 | Observation and evidence access |

Range reconciliation: SUB-009 is defined in the Detailed Match Rules Acceptance substitution section. VAR-001..010 are the base VAR family; VAR-011..013 are supplemental cases defined in its VAR-specific acceptance supplement. The coverage ranges above include both base and supplemental cases and must not be interpreted as all cases applying to every competition.

Coverage levels:
- L1 Basic Rule Coverage: at least one scenario per rule group.
- L2 Boundary Coverage: valid/invalid boundary cases.
- L3 Interaction Coverage: multiple laws affecting one incident.
- L4 Integrity & Replay Coverage: duplicate, correction, replay and state consistency.

Reaching L1 alone is not sufficient to claim Match Rules acceptance.

## 8. Cross-rule interaction scenarios

| ID | Combined situation | Systems |
|---|---|---|
| INT-001 | Offside leads to disallowed goal | Offside + Goal |
| INT-002 | Foul in penalty area | Foul + Penalty |
| INT-003 | Advantage after foul leads to goal | Foul + Advantage + Goal |
| INT-004 | VAR changes goal decision | Goal + VAR + Match State |
| INT-005 | VAR changes penalty decision | Penalty + VAR + Restart |
| INT-006 | Sending-off leaves insufficient players | Card + Match Rules + Abandonment |
| INT-007 | Ball out after collision with possible foul | Ball Out + Foul |
| INT-008 | Invalid restart followed by goal | Restart + Goal |
| INT-009 | Period ends during penalty sequence | Clock + Penalty |
| INT-010 | One incident causes multiple related decisions | Event causality + decision integrity |

Every interaction test must identify authoritative decision, dependencies and causal order. Presentation order is not a substitute for simulation/event ordering.

## 9. Referee telemetry and error classification

### 9.1 Telemetry layers

| Layer | Required information | Detects |
|---|---|---|
| Evidence | Source, timing, validity, provenance | Evidence error |
| Situation | Detected incident type | Detection error |
| Rule Applicability | Applied law and ruleset version | Applicability error |
| Evaluation | Conditions evaluated and outcome | Evaluation error |
| Decision | Referee conclusion and decision reference | Decision error |
| Resolution | Sanction, restart, state transition | Resolution error |
| Integrity | Duplicate, correction, replay relationship | Integrity error |

### 9.2 Error taxonomy

| Error ID | Type | Example |
|---|---|---|
| REF-ERR-001 | Evidence Error | Unsynchronized player positions |
| REF-ERR-002 | Detection Error | Failure to detect candidate incident |
| REF-ERR-003 | Rule Applicability Error | Wrong law/ruleset selected |
| REF-ERR-004 | Rule Evaluation Error | Incorrect evaluation of law conditions |
| REF-ERR-005 | Decision Error | Wrong conclusion despite valid evidence/evaluation |
| REF-ERR-006 | Resolution Error | Incorrect sanction or restart |
| REF-ERR-007 | State Transition Error | Incorrect Match State update |
| REF-ERR-008 | Event Integrity Error | Duplicate or missing event |
| REF-ERR-009 | Correction Error | VAR correction not reconciled |
| REF-ERR-010 | Replay Error | Decision cannot be reproduced |

A single incident may contain multiple linked errors. Preserve causal attribution rather than forcing one aggregate label.

### 9.3 Logical decision trace

`INCIDENT_DETECTED → EVIDENCE_COLLECTED → SITUATION_CLASSIFIED → RULESET_RESOLVED → RULE_EVALUATED → REFEREE_DECISION → SANCTION_RESOLVED → RESTART_RESOLVED → MATCH_STATE_UPDATED → DOMAIN_EVENT_PUBLISHED → OUTCOME_VERIFIED`

This is a conceptual trace, not a frozen event schema.

Telemetry acceptance:
- Trace every decision to evidence.
- Identify the rule source/version.
- Distinguish evidence, evaluation and decision errors.
- Identify the authorized Match State owner.
- Detect duplicate decisions and state mutations.
- Compare pre/post-correction state.
- Support replay under Session 02's approved contract.

## 10. Global acceptance gates

| Gate | Condition | Priority |
|---|---|---|
| GATE-01 | Scenarios cover all 16 rule groups | Critical |
| GATE-02 | Boundary cases are covered | Critical |
| GATE-03 | Cross-rule interactions are covered | High |
| GATE-04 | Evidence provenance is traceable | Critical |
| GATE-05 | Decision and Match State are consistent | Critical |
| GATE-06 | Duplicate state mutation is prevented | Critical |
| GATE-07 | Corrections preserve history | High |
| GATE-08 | Replay can be verified | High |
| GATE-09 | Competition ruleset is identified | Critical |
| GATE-10 | Decisions do not depend on Presentation | Critical |

No gate is PASS based on documentation alone. PASS requires test evidence.

## 11. Open decisions and dependencies

| ID | Open issue | Dependency | Status |
|---|---|---|---|
| REF-OD-001 | Offside reference moment and position synchronization | Session 02 | BLOCKED |
| REF-OD-002 | Body-part evaluation and spatial tolerance | Session 02 | BLOCKED |
| REF-OD-003 | Foul evidence and physics interaction | Session 02 | PROPOSED |
| REF-OD-004 | Advantage lifecycle and Match State | Session 02 | BLOCKED |
| REF-OD-005 | Goal validation and score ownership | Session 02 | BLOCKED |
| REF-OD-006 | Penalty/shootout ruleset | Session 04 | BLOCKED |
| REF-OD-007 | VAR eligibility and competition policy | Session 01 | BLOCKED |
| REF-OD-008 | Decision correction and replay | Session 02 | BLOCKED |
| REF-OD-009 | Rule provenance/versioning | Session 04 | BLOCKED |
| REF-OD-010 | Referee perception limitations | Session 02 | PROPOSED |
| REF-OD-011 | Event consumption and presentation | Session 07 | PROPOSED |
| REF-OD-012 | Player DNA influence on challenges/fouls | Session 05 | BLOCKED |

Do not prematurely lock:
- Offside spatial tolerance.
- Quantitative advantage-materialization thresholds.
- Foul classification algorithms.
- Default VAR policy.
- Rollback/state reconciliation implementation.
- Simulation-clock behavior for incidents near period end.

## 12. Status and governance

| Deliverable | Status |
|---|---|
| AI Perception Gap Register | PROVISIONAL |
| AI Perception Scenario Matrix | PROVISIONAL |
| Team AI Scenario Matrix | PROVISIONAL |
| Gameplay Event Specification | PROPOSED |
| Gameplay Event Catalog v0.2 | PROPOSED |
| Match Rules Requirements Matrix | PROVISIONAL |
| Referee Decision Specification v0.1 | PROPOSED |
| Referee Scenario Acceptance v0.1 | PROPOSED |
| Match Rules Coverage Matrix v0.1 | PROPOSED |
| Referee Telemetry Specification | PROVISIONAL |
| Cross-session review | OPEN |
| Session 01 final handoff | PENDING |

Canonical Project Control updates remain centralized through Session 01. This specialist draft branch is not an approval, implementation, CI, Unreal build, runtime or acceptance claim.
