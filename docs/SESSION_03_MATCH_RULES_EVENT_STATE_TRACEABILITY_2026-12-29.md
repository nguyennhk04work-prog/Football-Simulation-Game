# SESSION 03 — Match Rules to Event & State Traceability Matrix v0.1

- Date: 2026-12-29
- Status: PROPOSED — LOGICAL TRACEABILITY
- Scope: RULE-001..016 mapped to evidence, decision stages, logical event families and expected state effects.
- Physical event IDs, schema, clock ordering and state ownership remain open to Session 02; ruleset provenance remains open to Session 04.

## 1. Purpose and constraints

This matrix makes each rule family traceable from incident evidence through legal evaluation to state resolution. Logical event names are illustrative semantic labels, not approved API/event identifiers.

Invariant: **an event is not a rule decision merely because it is emitted**. Evidence collection, candidate detection, law evaluation, referee decision and authoritative state resolution remain distinguishable.

## 2. Common decision lifecycle

`INCIDENT/EVIDENCE → CANDIDATE → SITUATION CLASSIFICATION → RULESET RESOLUTION → LAW EVALUATION → REFEREE DECISION → SANCTION/RESTART RESOLUTION → MATCH STATE UPDATE → DOMAIN EVENT → CONSUMER UPDATE → OUTCOME VERIFICATION`

Not every rule uses every stage. A candidate can be rejected; a decision can be corrected through an authorized review path.

## 3. Rule traceability matrix

| Rule | Trigger/evidence | Evaluation and decision boundary | Logical events (illustrative) | State effect / invariant |
|---|---|---|---|---|
| RULE-001 Match clock | Simulation clock, period state, stoppage/added-time authority | Clock progression and period-end authorization; wall-clock delivery is not legal time | PeriodStarted, PeriodEnded, MatchSuspended/Resumed | Period/match phase changes once; no event-time rewrite from late delivery |
| RULE-002 Ball in/out | Ball position/trajectory relative to boundary and complete crossing evidence | Candidate boundary crossing vs confirmed out-of-play; line contact remains in play | BallOutOfPlayCandidate, BallOutOfPlayConfirmed | Live play transitions to stoppage only on confirmed out |
| RULE-003 Goal | Ball fully crosses goal line between posts/beneath crossbar; prior infringement/restart validity | Goal candidate vs valid goal decision; check relevant offence and restart conditions | GoalCandidate, GoalConfirmed, GoalDisallowed | Score changes only once on authoritative confirmation |
| RULE-004 Offside | Teammate touch/play moment, player position, active involvement evidence | Position is not offence; evaluate involvement and applicable exceptions | OffsidePositionIdentified, OffsideInvolvementEvaluated, OffsideDetected | Restart/sanction only after offence confirmed |
| RULE-005 Fouls | Contact/action evidence, nature, timing, location, playing-distance/context | Collision is not automatically foul; evaluate careless/reckless/excessive force and applicable offence | FoulCandidateIdentified, FoulCommitted | Sanction/restart follows confirmed offence; one incident not double-sanctioned |
| RULE-006 Advantage | Confirmed offence, possession/opportunity and subsequent play | Applied vs not materialized vs ended; decision timing and benefit evaluation | AdvantagePlayed, AdvantageEnded | Do not erase offence history; apply delayed sanction when required |
| RULE-007 Cards | Offence classification, identity, disciplinary context | Caution/send-off grounds and identity; review scope is ruleset-dependent | CardAwarded, PlayerSentOff | Disciplinary state changes once; card and dismissal remain linked |
| RULE-008 Penalty | Offence type/location and whether direct-free-kick offence inside own penalty area | Eligibility, offence priority, setup, encroachment and retake rules | PenaltyAwarded, RestartSetupCompleted, RestartAuthorized, RestartExecuted | Penalty award does not equal goal; outcome follows execution |
| RULE-009 Free kick | Confirmed offence, restart type/location, wall/distance requirements | Direct/indirect classification and restart authorization | RestartAwarded, RestartPositionDetermined, RestartAuthorized, RestartExecuted | Ball becomes live only under valid restart execution |
| RULE-010 Throw-in | Ball wholly crossed touchline, last touch, restart side/position | Correct team, location, technique and applicable countdown protocol | BallOutOfPlayConfirmed, RestartAwarded, RestartExecuted | Incorrect throw/restart handled by applicable law; candidate alone cannot restart |
| RULE-011 Corner/goal kick | Ball wholly crossed goal line, last touch, goal/no-goal status | Correct restart type, side, location and any optional countdown/VAR protocol | RestartAwarded, RestartPositionDetermined, RestartAuthorized | Restart type must follow last touch and boundary outcome |
| RULE-012 Kick-off | Period start or goal restart; team and positioning state | Correct team, setup and authorization | MatchStarted, PeriodStarted, RestartSetupCompleted, RestartAuthorized, RestartExecuted | Match clock/live state transition follows valid kick-off execution |
| RULE-013 Substitution | Team request, referee signal, player exit/entry, competition limits | Eligibility, timing, player-exit protocol, exceptions and competition rules | SubstitutionRequested (command), Restart/clock lifecycle, SubstitutionCompleted | Request is not completed substitution; roster count/state changes once |
| RULE-014 Abandonment | Match official/competition authority instruction, minimum-player and safety conditions | Suspend/abandon decision and competition result policy | MatchSuspended, MatchAbandoned, MatchResultFinalized | Abandonment and result finalization are distinct; no inferred result |
| RULE-015 VAR | Eligible review category, clear evidence, review timing and restart lifecycle | Eligibility gate, evidence review, referee decision and correction reconciliation | VARReviewRequested, VARReviewCompleted, RefereeDecisionOverturned | Correction preserves original decision and reconciles state once |
| RULE-016 Referee positioning | Ball/player locations and play direction available to referee model | Positioning quality is operational; it does not itself decide law outcome | RefereePositionAdjusted (telemetry/proposal) | No match-state mutation from positioning telemetry |

## 4. State transition guard matrix

| Transition | Required guard | Forbidden shortcut |
|---|---|---|
| InPlay → Stoppage | Confirmed stoppage trigger under rules | Candidate event or presentation cue |
| Stoppage → RestartPending | Authoritative restart award and type/location | Unresolved incident candidate |
| RestartPending → InPlay | Required setup and restart authorization/execution | UI animation or unapproved command |
| GoalCandidate → GoalConfirmed | Full crossing and all required validity checks | Ball-near-goal or visual-only cue |
| FoulCandidate → FoulCommitted | Evidence and applicable-law evaluation | Any capsule collision |
| OffsidePositionIdentified → OffsideDetected | Active involvement and applicable exception checks | Position alone |
| CardAwarded → PlayerSentOff | Dismissal threshold/grounds and correct identity | Duplicate card delivery |
| VARReviewCompleted → Corrected effective decision | Authorized category, evidence and eligible review timing | Any late/unqualified request |
| MatchSuspended → MatchResumed | Authorized resumption condition | Presentation or player action |
| MatchAbandoned → MatchResultFinalized | Competition authority/result policy | Automatic default score/result |

## 5. Rule-specific evidence completeness checklist

Before a referee decision is accepted, record whether each applicable dimension is available, not applicable or unresolved:
- incident identity and actor identity;
- simulation-time/reference moment;
- spatial relation and location;
- ball/player interaction evidence;
- source, provenance and quality of each item;
- relevant match phase and restart lifecycle;
- competition ruleset/version/effective date;
- relevant exception/advantage/VAR eligibility;
- uncertainty or conflicting evidence;
- final decision authority and rationale category;
- state mutation and event lineage.

"Unknown" must remain distinguishable from "false". Missing evidence cannot silently be converted to evidence that an offence did not occur.

## 6. Decision and event integrity rules

1. One physical incident can have multiple evidence items but should not create duplicate sanctions.
2. Multiple distinct offences in one sequence must not be collapsed by broad deduplication.
3. Candidate events must not mutate score, card, possession or restart state.
4. Decision events must identify the authority/ruleset context.
5. A correction must reference the original decision and preserve both.
6. Consumers must be idempotent for state-changing notifications.
7. Presentation may render decisions but cannot resolve them.
8. Referee/global evidence must not become player Agent Knowledge by default.
9. Event time and delivery time are separate concepts; legal timing uses authoritative simulation time.
10. Exact clock/order/identity semantics await Session 02.

## 7. Cross-reference to acceptance scenario families

| Rule | Scenario family |
|---|---|
| RULE-001 | CLK-001..006; ADV-REF-009 |
| RULE-002 | BAL-001..006; ADV-REF-002 |
| RULE-003 | GOAL-001..010; ADV-REF-002/005 |
| RULE-004 | OFF-001..009; ADV-REF-001 |
| RULE-005 | FOU-001..012; ADV-REF-001/003/004 |
| RULE-006 | ADV-001..006; FOU advantage cases |
| RULE-007 | CARD-001..008; VAR-012/013; ADV-REF-007 |
| RULE-008 | PEN-001..012; VAR penalty cases |
| RULE-009 | FK-001..006; ADV-REF-008 |
| RULE-010 | TI-001..006 |
| RULE-011 | CG-001..008; VAR-011 |
| RULE-012 | KO-001..005 |
| RULE-013 | SUB-001..009; ADV-ACT-006 |
| RULE-014 | ABN-001..006; ADV-REF-010 |
| RULE-015 | VAR-001..013; ADV-REF-005/006 |
| RULE-016 | REF-POS-001..006 |

## 8. Open ownership and decisions

| Open item | Owner | Required input |
|---|---|---|
| Match State and transition authority | Session 02 | State owner, event/command boundary, transition ordering |
| Clock, event time and replay | Session 02 | Authoritative clock and causality contract |
| Physical evidence event sources | Session 02 | Approved producer/consumer ownership |
| Competition ruleset and effective date | Session 04 | Source, version, competition overrides and optional protocols |
| Player availability/substitution data | Session 05 | Roster lifecycle and status semantics |
| VAR scope and game policy | Session 01 | Product/competition policy decision |
| Presentation correction behavior | Session 07 | Consumer reconciliation and replay UX |

## 9. Status

PROPOSED — LOGICAL TRACEABILITY ONLY. No physical schema, API, numeric threshold, final competition ruleset, implementation or runtime acceptance is approved.
