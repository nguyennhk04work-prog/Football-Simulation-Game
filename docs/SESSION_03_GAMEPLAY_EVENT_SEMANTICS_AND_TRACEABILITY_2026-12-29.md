# SESSION 03 — Gameplay Event Semantics & Traceability Contract v0.1

- Date: 2026-12-29
- Status: PROPOSED — LOGICAL CONTRACT ONLY
- Authority: Session 03 domain proposal; Session 02 owns shared architecture/event infrastructure decisions.
- Canonical Project Control: unchanged.

## 1. Purpose

Define a stable conceptual distinction between simulation facts, requests, observations and diagnostics so AI, Team Coordination, Match Rules and Presentation do not mistake one another's messages for authoritative state changes.

This document does not define serialized schemas, APIs, transport, tick ordering, event IDs, storage, or engine bindings.

## 2. Non-negotiable invariants

1. Simulation is authoritative for match outcomes and state transitions.
2. Presentation consumes authoritative outcomes; it never confirms a goal, foul, possession or restart.
3. Agent Knowledge is private/limited per agent. Global World State may be available to test harnesses and authorized referee/rules systems, but must not be leaked to player AI.
4. A candidate/detection is not a confirmed domain fact.
5. A command/request is not proof that an action executed.
6. Telemetry is diagnostic and must not mutate gameplay state.
7. Corrections preserve decision lineage; they do not erase the original decision.
8. Replay must preserve causality and provenance; determinism guarantees remain subject to Session 02.

## 3. Four semantic message classes

| Class | Meaning | Authority | Example |
|---|---|---|---|
| Domain Event | A fact that the authoritative simulation has committed | Authoritative within its owning domain | GoalConfirmed, PossessionGained, RestartAwarded |
| Command / Request | A request to an owning subsystem to attempt work | No state authority by itself | ActionRequested, RestartAuthorizationRequested |
| Observation | Information available to a particular observer/agent | Observer-scoped; may be incomplete/stale | ObservationCaptured, TeammateInformationReceived |
| Telemetry | Diagnostic record of processing, quality, timing or outcome | No gameplay authority | DecisionSelected, PerceptionErrorClassified |

A domain event may carry evidence references, but must not turn raw untrusted evidence into a decision without its owning resolver.

## 4. Lifecycle vocabulary

Use distinct semantic stages:
- Candidate: condition appears possible; no authoritative conclusion.
- Detected: a subsystem has classified a candidate incident; still not necessarily a committed ruling.
- Evaluated: applicable rules/constraints have been checked.
- Decided: the responsible authority has selected an outcome.
- Confirmed / Committed: authoritative state mutation is accepted.
- Corrected / Overturned: later authorized process changes the effective outcome while preserving prior history.
- Rejected / Invalidated: candidate/request is not accepted; retain reason and provenance.

Do not use a generic "Success" event to collapse these stages.

## 5. Logical event families and ownership proposals

### 5.1 Ball and physical interaction
- BallKicked / BallDeflected / BallStopped: simulation physical-interaction facts.
- BallOutOfPlayCandidate: candidate only.
- BallOutOfPlayConfirmed: rules/simulation-confirmed boundary result.
- GoalCandidate: ball/goal-line evidence candidate.
- GoalConfirmed / GoalDisallowed: rules authority outcome.
- PlayerCollision: physical contact fact, not a foul ruling.
- PlayerTacklingAttempt / PlayerTacklingResolved: action lifecycle, not automatic foul classification.

### 5.2 Possession and control
- PossessionCandidate: estimated control candidate.
- PossessionGained / PossessionLost / PossessionTransferred: authoritative possession-domain transitions.
- BallContested / LooseBallDetected: distinct non-exclusive states; do not force possession owner when unresolved.
- BallControlEstablished: explicit control fact, not mere proximity.

### 5.3 Player AI
ObservationCaptured / ObservationRejected, MemoryUpdated / MemoryExpired, TeammateInformationReceived, SituationAssessed, ActionCandidatesGenerated, ActionSelected, ActionRequested, ActionExecuted / ActionFailed, DecisionOutcomeEvaluated.

These are not all Domain Events. Most are scoped observations or telemetry; only actual simulation state changes become domain events.

### 5.4 Team coordination
TacticalInstructionIssued / Received / Applied, TeamRoleAssigned, SupportRunRequested, DefensiveCoverRequested, PressingCoordinationStarted, DefensiveLineAdjusted.

A request or tactical intent is not proof that an agent performed it. Actual movement/action remains owned by the relevant simulation subsystem.

### 5.5 Referee and rules
OffsidePositionIdentified, OffsideInvolvementEvaluated, OffsideDetected, FoulCandidateIdentified, FoulCommitted, AdvantagePlayed / Ended, CardAwarded, PlayerSentOff, PenaltyAwarded, GoalDisallowed, RefereeDecisionConfirmed, VARReviewRequested / Completed, RefereeDecisionOverturned.

Physical evidence, rule evaluation and referee decision remain distinct.

### 5.6 Restart and match lifecycle
RestartAwarded, RestartPositionDetermined, RestartSetupStarted / Completed, RestartAuthorized, RestartExecuted, RestartInvalidated, MatchInitialized, MatchReady, MatchStarted, PeriodStarted / Ended, MatchSuspended / Resumed, MatchAbandoned, MatchCompleted, MatchResultFinalized.

Restart award, setup, authorization and execution are separate states.

## 6. Minimum logical envelope (conceptual, not a schema)

A traceable record should be able to identify:
- semantic class and event/request/observation type;
- subject and relevant actors;
- producer/owning subsystem;
- match/session context;
- simulation-time reference and ordering reference (exact contract pending Session 02);
- causal parent(s) and correlation group;
- provenance/evidence references;
- authority and lifecycle status;
- ruleset/version reference where rule interpretation is involved;
- validity, correction or supersession relationship;
- observer/recipient scope where information is not global.

No physical field names, types, serialization or identifier formats are frozen here.

## 7. Ownership boundary proposal

| Concern | Proposed owner | Other consumers must not do |
|---|---|---|
| Physical ball/player interactions | Simulation/physics domain | Infer referee ruling directly from collision |
| Possession/control | Possession/control domain | Claim control from proximity alone |
| Agent observation/memory | Per-agent Perception | Read hidden global state |
| Situation assessment/action choice | Agent AI | Mutate authoritative match state directly |
| Action execution | Movement/ball interaction subsystems | Treat request as execution |
| Team intent/coordination | Team Tactical AI | Assume requested run/cover was completed |
| Law applicability and ruling | Rules/Referee | Delegate ruling to Presentation |
| Restart state | Match Rules/Match State owner | Restart on a mere award/request without required setup/authorization |
| Match outcome | Match Simulation authority | Derive score from animation/UI |
| Diagnostics | Telemetry | Write authoritative gameplay state |

This table is PROPOSED pending Session 02's architecture ownership map.

## 8. Causality, duplicates and corrections

- One incident may generate several observations, evaluations, decisions and state events; correlation must not expose hidden facts to an individual agent.
- Consumers must distinguish at-least-once delivery/duplicate observation from a second real-world incident. Exact delivery semantics are Session 02-owned.
- Idempotency is required at the domain decision boundary for score, card, dismissal, substitution, restart and match completion mutations.
- A VAR correction references the original decision and produces a new effective decision/state reconciliation. It must not silently rewrite history.
- Rejected commands and invalidated candidates remain auditable with reasons.
- Replay inputs must include the state/config/ruleset and causal inputs needed to reproduce the same decision path; exact replay contract is pending Session 02.

## 9. Agent Knowledge safety

Agent-scoped observations/communications must preserve:
- observer identity;
- source identity/type;
- observation or communication time;
- freshness/age;
- confidence/quality or uncertainty state;
- whether information was directly observed, inferred, remembered or received;
- visibility/access restrictions.

A global event stream must not be passed wholesale into every agent's decision context. Referee/rules systems may use authorized evidence unavailable to player agents; this does not grant the agents access to that evidence.

## 10. Required integrity checks

- Candidate cannot mutate confirmed score/possession/restart state.
- Collision cannot directly imply foul.
- Player proximity cannot directly imply possession.
- ActionRequested cannot be reported as ActionExecuted.
- Teammate request cannot be reported as completed movement.
- Presentation event cannot become an authoritative rules input.
- Agent telemetry cannot include inaccessible World State as if it were Agent Knowledge.
- VAR correction cannot destroy the original decision lineage.
- RestartAwarded cannot be confused with RestartExecuted.
- Duplicate consumers cannot double-apply a domain mutation.

## 11. Dependencies and open items

| Item | Status | Owner |
|---|---|---|
| MatchState/WorldState ownership | BLOCKED for finalization | Session 02 |
| Event clock/order and replay | BLOCKED for finalization | Session 02 |
| Physical event schema and IDs | NOT IN SCOPE | Session 02 |
| Rule provenance/effective competition ruleset | PROPOSED; needs mapping | Session 04 |
| Player DNA semantics per AI stage | PROPOSED; needs mapping | Session 05 |
| Presentation consumption and correction UX | PROPOSED; needs mapping | Session 07 |
| AI parameters/scan frequency/visibility thresholds | NOT DECIDED | Prototype + owner |
| Logical semantic distinctions in §§2–4, 8–10 | PROPOSED for review | Session 03 / Session 01 |

## 12. Status

PROPOSED — LOGICAL CONTRACT ONLY. No schema/API/implementation/runtime acceptance is claimed. Session 02 review is required before shared event infrastructure or ordering is finalized.
