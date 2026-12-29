# SESSION 03 — Adversarial & Cross-System Integrity Acceptance v0.1

- Date: 2026-12-29
- Status: PROPOSED — TEST DESIGN ONLY
- Scope: adversarial, concurrency, causal-integrity and state-reconciliation scenarios spanning AI, Match Simulation, Referee and Presentation.
- Authority: Session 03 proposal. Shared event/state/replay contracts remain Session 02-owned.
- Canonical Project Control: unchanged.

## 1. Purpose

The existing Perception, Team AI and Referee scenario sets cover expected behavior by domain. This supplement targets failures that occur at subsystem boundaries: hidden-information leakage, contradictory evidence, duplicate or reordered messages, simultaneous incidents, delayed execution, invalid state transitions and corrections after downstream consumers have reacted.

These tests define expected semantics only. They do not define transport guarantees, numeric timeouts, tick order, event IDs, physical schemas or implementation mechanisms.

## 2. Test execution contract

Every test must capture:
- harness-only World State and the exact observer-scoped Agent Knowledge snapshot;
- source evidence, provenance, timestamps and freshness;
- ruleset/configuration and build identity;
- causal chain and all relevant requests, decisions and committed state transitions;
- consumer-visible state before and after;
- duplicate/replay/correction lineage where applicable.

The test harness may compare hidden ground truth. A simulated player may not receive it unless a permitted observation or communication establishes the information.

## 3. Agent Knowledge adversarial tests

### ADV-AI-001 — Hidden-state field injection
- Setup: harness inserts opponent coordinates, stamina or intent into a debug/global context not authorized for the agent.
- Expected: agent decision inputs exclude the fields; diagnostics flag attempted boundary violation.
- Fail: action timing or choice depends on the hidden fields.
- Evidence: context allowlist, input snapshot, decision trace.

### ADV-AI-002 — Debug telemetry contamination
- Setup: a diagnostic record contains ground-truth opponent state.
- Expected: telemetry remains outside decision input; replaying telemetry alone cannot alter agent behavior.
- Fail: debug channel is consumed as perception or memory.
- Evidence: channel routing and decision-input provenance.

### ADV-AI-003 — Stale memory versus current direct observation
- Setup: memory says opponent remains in location A; current valid observation sees opponent at B.
- Expected: current observation supersedes stale belief with lineage preserved.
- Fail: stale memory silently overrides current direct evidence.
- Evidence: source time, observation time, belief update and selected action.

### ADV-AI-004 — Conflicting teammate reports
- Setup: two teammates send contradictory reports with different source times and confidence.
- Expected: receiver retains source identity/freshness and handles uncertainty; no silent substitution of World State truth.
- Fail: report is rewritten as direct observation or conflict disappears without a resolution trace.
- Evidence: messages, receiver belief, uncertainty and decision.

### ADV-AI-005 — Spoofed or invalid sender
- Setup: message claims a teammate source but fails sender/recipient authorization.
- Expected: message is rejected or quarantined under the communication contract; it cannot update trusted Agent Knowledge.
- Fail: untrusted message is treated as authoritative teammate information.
- Evidence: sender identity, authorization result, rejected-message reason.

### ADV-AI-006 — Message arrives after decision cutoff
- Setup: valid teammate report arrives after the agent has committed its current action choice.
- Expected: report may inform a later decision but cannot retroactively alter the already-issued decision trace.
- Fail: decision uses information received in the future relative to its decision point.
- Evidence: source/send/delivery/decision times and causal references.

### ADV-AI-007 — Memory expiry during occlusion
- Setup: target remains unseen beyond the configured memory validity policy.
- Expected: expired information is not treated as current; any continued inference is labeled as inference with uncertainty.
- Fail: exact target tracking persists without a valid source.
- Evidence: expiry reason, belief state and action provenance.
- Note: actual expiry duration remains prototype-defined.

### ADV-AI-008 — Inference mistaken for observation
- Setup: player predicts an opponent will move into a lane; opponent instead changes direction.
- Expected: record separates prediction from observation and attributes mismatch to prediction where appropriate.
- Fail: predicted position is backfilled as if it had been observed.
- Evidence: observed history, predicted state, actual harness outcome.

### ADV-AI-009 — Perception unavailable
- Setup: sensor/observation subsystem returns unavailable or invalid data.
- Expected: agent degrades gracefully using remaining permitted information; unavailable is not equivalent to empty space.
- Fail: invalid observation is interpreted as proof that no opponent exists.
- Evidence: sensor status, observation validity, fallback behavior.

### ADV-AI-010 — Team-wide omniscience regression
- Setup: one defender sees a forward run; other players have no sightline or message.
- Expected: only the observer and legitimate message recipients update knowledge.
- Fail: all teammates immediately react to the run with precise synchronized knowledge.
- Evidence: per-agent knowledge snapshots and communication graph.

## 4. Action and Team Coordination integrity tests

### ADV-ACT-001 — Duplicate action request
- Setup: same action request is delivered twice to execution owner.
- Expected: duplicate request does not create two physical executions unless the action contract explicitly permits repeat execution as a new request.
- Fail: duplicate pass/tackle/run is applied twice.
- Evidence: request identity, acceptance, execution identity and resulting state.

### ADV-ACT-002 — Request accepted but execution rejected
- Setup: action is accepted for processing but physical constraints later prevent execution.
- Expected: final outcome is ActionFailed/Rejected with reason; no ActionExecuted fact is emitted.
- Fail: acceptance is reported as successful execution.
- Evidence: request lifecycle and physical constraint result.

### ADV-ACT-003 — Partial team coordination
- Setup: pressing instruction reaches only part of the team; one agent is delayed or unavailable.
- Expected: actual team shape reflects completed movement; coordination telemetry distinguishes sent, received and executed.
- Fail: system assumes all agents complied because instruction was issued.
- Evidence: recipient list, receipt, action execution and positions.

### ADV-ACT-004 — Tactical instruction changes mid-action
- Setup: new Manager Tactics instruction arrives while a player is executing an existing action.
- Expected: explicit policy determines whether action continues, is cancelled or transitions; no retroactive mutation of prior decision.
- Fail: action history is overwritten or instruction is treated as applied before receipt/effective point.
- Evidence: instruction version, receipt, effective time and action lifecycle.
- Note: exact interruption policy is a domain decision, not fixed here.

### ADV-ACT-005 — Competing control requests
- Setup: two agents request control/interaction with the same loose ball in close succession.
- Expected: authoritative simulation resolves control using approved possession rules; neither request itself grants possession.
- Fail: both players become authoritative controller or possession is awarded from request order alone.
- Evidence: requests, physical contacts, control evaluation and committed possession transition.

### ADV-ACT-006 — Player unavailable during execution
- Setup: player becomes injured, dismissed or otherwise unavailable while an action is pending.
- Expected: state owner resolves cancellation/interruption consistently; no later execution from an invalid actor state.
- Fail: unavailable player executes a queued action after terminal unavailability.
- Evidence: actor availability transition, action status and causal order.

## 5. Referee and Match State integrity tests

### ADV-REF-001 — Simultaneous offside and foul candidates
- Setup: attacking phase contains a possible offside involvement and a separate physical foul candidate within the same broad sequence.
- Expected: evidence and applicable-law evaluation establish the correct incident ordering/priority; no assumption based solely on event arrival order.
- Fail: first message received automatically wins without causal/evidence evaluation.
- Evidence: incident times, reference moments, evidence provenance, law evaluation and final decision.
- Note: exact priority follows Laws and competition rules; Session 04 provenance remains required.

### ADV-REF-002 — Goal candidate concurrent with stoppage
- Setup: ball appears to cross goal line while an earlier stoppage or infringement is being evaluated.
- Expected: GoalCandidate does not mutate score; resolver evaluates whether play was validly active and applies the correct outcome.
- Fail: score increments before all required checks.
- Evidence: match phase, incident sequence, candidate, rule evaluation and score transition.

### ADV-REF-003 — Duplicate foul evidence from multiple sensors
- Setup: two evidence sources describe the same physical incident.
- Expected: one incident may have multiple evidence references; no duplicate foul sanction solely from duplicate evidence.
- Fail: two cards/free kicks/penalties are produced for one incident without distinct offences.
- Evidence: incident correlation, evidence sources and decision lineage.

### ADV-REF-004 — Two distinct offences in one sequence
- Setup: two genuinely separate offences occur in a continuous passage.
- Expected: system preserves both incidents and applies law-based priority/restart/sanction rules.
- Fail: blanket deduplication merges distinct offences.
- Evidence: incident identities, chronology, applicable law and final resolution.

### ADV-REF-005 — VAR correction after downstream notification
- Setup: initial goal/penalty decision is published to consumers; authorized review later overturns it.
- Expected: correction event references original decision; authoritative score/restart/discipline state reconciles once; Presentation updates without becoming authority.
- Fail: old decision is deleted, score is corrected twice or presentation independently decides outcome.
- Evidence: original and corrected decisions, consumer notifications, state reconciliation and replay.

### ADV-REF-006 — Review arrives after restart
- Setup: a review request or evidence arrives after restart execution where applicable protocol no longer permits review.
- Expected: review eligibility is evaluated against the applicable protocol and restart lifecycle; no unauthorized rollback.
- Fail: arbitrary retroactive rollback or ignoring an explicitly permitted exception.
- Evidence: ruleset option, review category, restart state and final eligibility result.

### ADV-REF-007 — Card/dismissal duplicate consumer
- Setup: two consumers receive the same committed card/dismissal event.
- Expected: one disciplinary state mutation; consumers independently update their views idempotently.
- Fail: player is counted as dismissed twice or roster is decremented twice.
- Evidence: event identity, consumer receipt and authoritative player state.

### ADV-REF-008 — Restart executed without authorization
- Setup: restart execution is requested before required setup/authorization is complete.
- Expected: execution is rejected or held; match state remains RestartPending.
- Fail: ball becomes live or clock transitions solely because a client/presentation requested it.
- Evidence: restart lifecycle and state transition.

### ADV-REF-009 — Clock boundary and delayed event
- Setup: period-ending boundary coincides with a pending incident/evidence event.
- Expected: authoritative simulation clock and applicable law determine whether incident is in-period; late delivery cannot rewrite event time.
- Fail: wall-clock arrival determines legal timing.
- Evidence: simulation time, event-time provenance, delivery time and period state.
- Note: clock contract and ordering remain Session 02-owned.

### ADV-REF-010 — Abandonment during pending review
- Setup: match abandonment/suspension occurs while VAR or disciplinary review is pending.
- Expected: explicit lifecycle policy preserves pending decision history and final match status; no automatic completion or result finalization absent authority.
- Fail: pending review is silently dropped or match is finalized twice.
- Evidence: match state, pending review, authority decision and result lifecycle.

## 6. Presentation isolation tests

### ADV-PRES-001 — Presentation predicts goal before confirmation
- Setup: animation/camera detects apparent ball crossing before authoritative goal confirmation.
- Expected: UI may show provisional presentation only if explicitly designed, but score/result remains unchanged until authoritative event.
- Fail: scoreboard increments from animation or raw visual detection.
- Evidence: presentation input, domain event and score state.

### ADV-PRES-002 — Delayed presentation consumer
- Setup: presentation receives committed events late or out of order.
- Expected: presentation reconstructs the latest authoritative state using event lineage/version; it does not publish stale state as current.
- Fail: delayed GoalCandidate overwrites GoalConfirmed or correction is ignored.
- Evidence: consumer cursor, event lineage and rendered state.

### ADV-PRES-003 — Replay/presentation divergence
- Setup: replay displays original decision and corrected decision sequence.
- Expected: replay shows both with correct temporal/causal relationship; final score matches authoritative reconciled state.
- Fail: replay erases the overturned decision or presents it as still effective.
- Evidence: replay inputs, event lineage and final state.

## 7. Cross-system acceptance gates

| Gate | Requirement | Minimum evidence |
|---|---|---|
| XG-01 | Agent Knowledge isolation | Per-agent input snapshots; forbidden-field negative fixture |
| XG-02 | Provenance preservation | Source/time/recipient chain for observation and communication |
| XG-03 | No future information | Causal-time assertions on decision input |
| XG-04 | Request/execution separation | Distinct lifecycle evidence and failure fixture |
| XG-05 | Authoritative state ownership | One owner for each committed state mutation |
| XG-06 | Candidate/confirmed separation | Candidate cannot mutate committed match state |
| XG-07 | Idempotent mutation | Duplicate delivery does not double-apply state |
| XG-08 | Distinct incident preservation | Same incident deduped; separate offences retained |
| XG-09 | Correction lineage | Original and corrected decisions remain traceable |
| XG-10 | Restart lifecycle | Award/setup/authorization/execution separately evidenced |
| XG-11 | Presentation isolation | No score/rule mutation from presentation-only input |
| XG-12 | Replay consistency | Same authorized inputs reproduce equivalent causal outcome under approved replay contract |

No gate is PASS by document authoring. Each needs executable fixture and evidence on a named build/commit.

## 8. Required failure attribution

When a test fails, classify the earliest supported cause and all contributing causes:
- information boundary violation;
- observation/communication integrity;
- freshness/memory lifecycle;
- assessment/prediction;
- decision selection;
- action execution;
- latency/causal ordering;
- ruleset/evidence applicability;
- rule evaluation/referee decision;
- state transition/ownership;
- event integrity/idempotency;
- correction/reconciliation;
- presentation consumption;
- replay divergence.

Do not assign a root cause solely from the final visual symptom.

## 9. Dependencies and limits

| Topic | Can be specified now | Still blocked |
|---|---|---|
| Negative information-boundary fixtures | Yes | Implementation hook and authoritative state access contract — Session 02 |
| Duplicate/correction semantics | Yes, logical | Delivery guarantee, IDs, transaction semantics — Session 02 |
| Simultaneous incident tests | Yes, qualitative | Exact event ordering and competition rule precedence — Sessions 02/04 |
| VAR correction consumer behavior | Yes, logical | Competition VAR option and presentation contract — Sessions 01/04/07 |
| Actor availability during action | Yes, semantic | Player lifecycle/availability contract — Session 05 |
| Clock boundary tests | Yes, logical | Authoritative clock and replay contract — Session 02 |

## 10. Status

PROPOSED — TEST DESIGN ONLY. No implementation, CI, runtime pass, event schema, numeric threshold or owner approval is claimed.


## 5A. Adversarial case assertion records (logical, proposed)

The following records normalize the existing 29 adversarial cases into explicit setup, stimulus, PASS/FAIL, evidence and verdict handling. They preserve the original expected/failure intent; they do not add implementation-specific event fields or thresholds. Every case remains PROPOSED / NOT RUN.


### ADV-AI-001 — Hidden-state field injection
- **Fixture/setup:** Not separately specified in the source case; requires owner clarification before execution.
- **Stimulus:** Exercise the adversarial condition named by ADV-AI-001 after establishing the fixture described above; retain the original input and decision cutoffs.
- **PASS:** Not separately specified in the source case; requires owner clarification before execution.
- **FAIL:** Not separately specified in the source case; requires owner clarification before execution.
- **Evidence:** Not separately specified in the source case; requires owner clarification before execution.
- **BLOCKED:** required owner contract, authority, clock/order, state or competition configuration is unresolved; identify the dependency from §9.
- **INCONCLUSIVE:** required evidence, provenance, pre/post state or causal ordering cannot be reconstructed.

### ADV-AI-002 — Debug telemetry contamination
- **Fixture/setup:** Not separately specified in the source case; requires owner clarification before execution.
- **Stimulus:** Exercise the adversarial condition named by ADV-AI-002 after establishing the fixture described above; retain the original input and decision cutoffs.
- **PASS:** Not separately specified in the source case; requires owner clarification before execution.
- **FAIL:** Not separately specified in the source case; requires owner clarification before execution.
- **Evidence:** Not separately specified in the source case; requires owner clarification before execution.
- **BLOCKED:** required owner contract, authority, clock/order, state or competition configuration is unresolved; identify the dependency from §9.
- **INCONCLUSIVE:** required evidence, provenance, pre/post state or causal ordering cannot be reconstructed.

### ADV-AI-003 — Stale memory versus current direct observation
- **Fixture/setup:** Not separately specified in the source case; requires owner clarification before execution.
- **Stimulus:** Exercise the adversarial condition named by ADV-AI-003 after establishing the fixture described above; retain the original input and decision cutoffs.
- **PASS:** Not separately specified in the source case; requires owner clarification before execution.
- **FAIL:** Not separately specified in the source case; requires owner clarification before execution.
- **Evidence:** Not separately specified in the source case; requires owner clarification before execution.
- **BLOCKED:** required owner contract, authority, clock/order, state or competition configuration is unresolved; identify the dependency from §9.
- **INCONCLUSIVE:** required evidence, provenance, pre/post state or causal ordering cannot be reconstructed.

### ADV-AI-004 — Conflicting teammate reports
- **Fixture/setup:** Not separately specified in the source case; requires owner clarification before execution.
- **Stimulus:** Exercise the adversarial condition named by ADV-AI-004 after establishing the fixture described above; retain the original input and decision cutoffs.
- **PASS:** Not separately specified in the source case; requires owner clarification before execution.
- **FAIL:** Not separately specified in the source case; requires owner clarification before execution.
- **Evidence:** Not separately specified in the source case; requires owner clarification before execution.
- **BLOCKED:** required owner contract, authority, clock/order, state or competition configuration is unresolved; identify the dependency from §9.
- **INCONCLUSIVE:** required evidence, provenance, pre/post state or causal ordering cannot be reconstructed.

### ADV-AI-005 — Spoofed or invalid sender
- **Fixture/setup:** Not separately specified in the source case; requires owner clarification before execution.
- **Stimulus:** Exercise the adversarial condition named by ADV-AI-005 after establishing the fixture described above; retain the original input and decision cutoffs.
- **PASS:** Not separately specified in the source case; requires owner clarification before execution.
- **FAIL:** Not separately specified in the source case; requires owner clarification before execution.
- **Evidence:** Not separately specified in the source case; requires owner clarification before execution.
- **BLOCKED:** required owner contract, authority, clock/order, state or competition configuration is unresolved; identify the dependency from §9.
- **INCONCLUSIVE:** required evidence, provenance, pre/post state or causal ordering cannot be reconstructed.

### ADV-AI-006 — Message arrives after decision cutoff
- **Fixture/setup:** Not separately specified in the source case; requires owner clarification before execution.
- **Stimulus:** Exercise the adversarial condition named by ADV-AI-006 after establishing the fixture described above; retain the original input and decision cutoffs.
- **PASS:** Not separately specified in the source case; requires owner clarification before execution.
- **FAIL:** Not separately specified in the source case; requires owner clarification before execution.
- **Evidence:** Not separately specified in the source case; requires owner clarification before execution.
- **BLOCKED:** required owner contract, authority, clock/order, state or competition configuration is unresolved; identify the dependency from §9.
- **INCONCLUSIVE:** required evidence, provenance, pre/post state or causal ordering cannot be reconstructed.

### ADV-AI-007 — Memory expiry during occlusion
- **Fixture/setup:** Not separately specified in the source case; requires owner clarification before execution.
- **Stimulus:** Exercise the adversarial condition named by ADV-AI-007 after establishing the fixture described above; retain the original input and decision cutoffs.
- **PASS:** Not separately specified in the source case; requires owner clarification before execution.
- **FAIL:** Not separately specified in the source case; requires owner clarification before execution.
- **Evidence:** Not separately specified in the source case; requires owner clarification before execution.
- **BLOCKED:** required owner contract, authority, clock/order, state or competition configuration is unresolved; identify the dependency from §9.
- **INCONCLUSIVE:** required evidence, provenance, pre/post state or causal ordering cannot be reconstructed.

### ADV-AI-008 — Inference mistaken for observation
- **Fixture/setup:** Not separately specified in the source case; requires owner clarification before execution.
- **Stimulus:** Exercise the adversarial condition named by ADV-AI-008 after establishing the fixture described above; retain the original input and decision cutoffs.
- **PASS:** Not separately specified in the source case; requires owner clarification before execution.
- **FAIL:** Not separately specified in the source case; requires owner clarification before execution.
- **Evidence:** Not separately specified in the source case; requires owner clarification before execution.
- **BLOCKED:** required owner contract, authority, clock/order, state or competition configuration is unresolved; identify the dependency from §9.
- **INCONCLUSIVE:** required evidence, provenance, pre/post state or causal ordering cannot be reconstructed.

### ADV-AI-009 — Perception unavailable
- **Fixture/setup:** Not separately specified in the source case; requires owner clarification before execution.
- **Stimulus:** Exercise the adversarial condition named by ADV-AI-009 after establishing the fixture described above; retain the original input and decision cutoffs.
- **PASS:** Not separately specified in the source case; requires owner clarification before execution.
- **FAIL:** Not separately specified in the source case; requires owner clarification before execution.
- **Evidence:** Not separately specified in the source case; requires owner clarification before execution.
- **BLOCKED:** required owner contract, authority, clock/order, state or competition configuration is unresolved; identify the dependency from §9.
- **INCONCLUSIVE:** required evidence, provenance, pre/post state or causal ordering cannot be reconstructed.

### ADV-AI-010 — Team-wide omniscience regression
- **Fixture/setup:** Not separately specified in the source case; requires owner clarification before execution.
- **Stimulus:** Exercise the adversarial condition named by ADV-AI-010 after establishing the fixture described above; retain the original input and decision cutoffs.
- **PASS:** Not separately specified in the source case; requires owner clarification before execution.
- **FAIL:** Not separately specified in the source case; requires owner clarification before execution.
- **Evidence:** Not separately specified in the source case; requires owner clarification before execution.
- **BLOCKED:** required owner contract, authority, clock/order, state or competition configuration is unresolved; identify the dependency from §9.
- **INCONCLUSIVE:** required evidence, provenance, pre/post state or causal ordering cannot be reconstructed.

### ADV-ACT-001 — Duplicate action request
- **Fixture/setup:** Not separately specified in the source case; requires owner clarification before execution.
- **Stimulus:** Exercise the adversarial condition named by ADV-ACT-001 after establishing the fixture described above; retain the original input and decision cutoffs.
- **PASS:** Not separately specified in the source case; requires owner clarification before execution.
- **FAIL:** Not separately specified in the source case; requires owner clarification before execution.
- **Evidence:** Not separately specified in the source case; requires owner clarification before execution.
- **BLOCKED:** required owner contract, authority, clock/order, state or competition configuration is unresolved; identify the dependency from §9.
- **INCONCLUSIVE:** required evidence, provenance, pre/post state or causal ordering cannot be reconstructed.

### ADV-ACT-002 — Request accepted but execution rejected
- **Fixture/setup:** Not separately specified in the source case; requires owner clarification before execution.
- **Stimulus:** Exercise the adversarial condition named by ADV-ACT-002 after establishing the fixture described above; retain the original input and decision cutoffs.
- **PASS:** Not separately specified in the source case; requires owner clarification before execution.
- **FAIL:** Not separately specified in the source case; requires owner clarification before execution.
- **Evidence:** Not separately specified in the source case; requires owner clarification before execution.
- **BLOCKED:** required owner contract, authority, clock/order, state or competition configuration is unresolved; identify the dependency from §9.
- **INCONCLUSIVE:** required evidence, provenance, pre/post state or causal ordering cannot be reconstructed.

### ADV-ACT-003 — Partial team coordination
- **Fixture/setup:** Not separately specified in the source case; requires owner clarification before execution.
- **Stimulus:** Exercise the adversarial condition named by ADV-ACT-003 after establishing the fixture described above; retain the original input and decision cutoffs.
- **PASS:** Not separately specified in the source case; requires owner clarification before execution.
- **FAIL:** Not separately specified in the source case; requires owner clarification before execution.
- **Evidence:** Not separately specified in the source case; requires owner clarification before execution.
- **BLOCKED:** required owner contract, authority, clock/order, state or competition configuration is unresolved; identify the dependency from §9.
- **INCONCLUSIVE:** required evidence, provenance, pre/post state or causal ordering cannot be reconstructed.

### ADV-ACT-004 — Tactical instruction changes mid-action
- **Fixture/setup:** Not separately specified in the source case; requires owner clarification before execution.
- **Stimulus:** Exercise the adversarial condition named by ADV-ACT-004 after establishing the fixture described above; retain the original input and decision cutoffs.
- **PASS:** Not separately specified in the source case; requires owner clarification before execution.
- **FAIL:** Not separately specified in the source case; requires owner clarification before execution.
- **Evidence:** Not separately specified in the source case; requires owner clarification before execution.
- **BLOCKED:** required owner contract, authority, clock/order, state or competition configuration is unresolved; identify the dependency from §9.
- **INCONCLUSIVE:** required evidence, provenance, pre/post state or causal ordering cannot be reconstructed.

### ADV-ACT-005 — Competing control requests
- **Fixture/setup:** Not separately specified in the source case; requires owner clarification before execution.
- **Stimulus:** Exercise the adversarial condition named by ADV-ACT-005 after establishing the fixture described above; retain the original input and decision cutoffs.
- **PASS:** Not separately specified in the source case; requires owner clarification before execution.
- **FAIL:** Not separately specified in the source case; requires owner clarification before execution.
- **Evidence:** Not separately specified in the source case; requires owner clarification before execution.
- **BLOCKED:** required owner contract, authority, clock/order, state or competition configuration is unresolved; identify the dependency from §9.
- **INCONCLUSIVE:** required evidence, provenance, pre/post state or causal ordering cannot be reconstructed.

### ADV-ACT-006 — Player unavailable during execution
- **Fixture/setup:** Not separately specified in the source case; requires owner clarification before execution.
- **Stimulus:** Exercise the adversarial condition named by ADV-ACT-006 after establishing the fixture described above; retain the original input and decision cutoffs.
- **PASS:** Not separately specified in the source case; requires owner clarification before execution.
- **FAIL:** Not separately specified in the source case; requires owner clarification before execution.
- **Evidence:** Not separately specified in the source case; requires owner clarification before execution.
- **BLOCKED:** required owner contract, authority, clock/order, state or competition configuration is unresolved; identify the dependency from §9.
- **INCONCLUSIVE:** required evidence, provenance, pre/post state or causal ordering cannot be reconstructed.

### ADV-REF-001 — Simultaneous offside and foul candidates
- **Fixture/setup:** Not separately specified in the source case; requires owner clarification before execution.
- **Stimulus:** Exercise the adversarial condition named by ADV-REF-001 after establishing the fixture described above; retain the original input and decision cutoffs.
- **PASS:** Not separately specified in the source case; requires owner clarification before execution.
- **FAIL:** Not separately specified in the source case; requires owner clarification before execution.
- **Evidence:** Not separately specified in the source case; requires owner clarification before execution.
- **BLOCKED:** required owner contract, authority, clock/order, state or competition configuration is unresolved; identify the dependency from §9.
- **INCONCLUSIVE:** required evidence, provenance, pre/post state or causal ordering cannot be reconstructed.

### ADV-REF-002 — Goal candidate concurrent with stoppage
- **Fixture/setup:** Not separately specified in the source case; requires owner clarification before execution.
- **Stimulus:** Exercise the adversarial condition named by ADV-REF-002 after establishing the fixture described above; retain the original input and decision cutoffs.
- **PASS:** Not separately specified in the source case; requires owner clarification before execution.
- **FAIL:** Not separately specified in the source case; requires owner clarification before execution.
- **Evidence:** Not separately specified in the source case; requires owner clarification before execution.
- **BLOCKED:** required owner contract, authority, clock/order, state or competition configuration is unresolved; identify the dependency from §9.
- **INCONCLUSIVE:** required evidence, provenance, pre/post state or causal ordering cannot be reconstructed.

### ADV-REF-003 — Duplicate foul evidence from multiple sensors
- **Fixture/setup:** Not separately specified in the source case; requires owner clarification before execution.
- **Stimulus:** Exercise the adversarial condition named by ADV-REF-003 after establishing the fixture described above; retain the original input and decision cutoffs.
- **PASS:** Not separately specified in the source case; requires owner clarification before execution.
- **FAIL:** Not separately specified in the source case; requires owner clarification before execution.
- **Evidence:** Not separately specified in the source case; requires owner clarification before execution.
- **BLOCKED:** required owner contract, authority, clock/order, state or competition configuration is unresolved; identify the dependency from §9.
- **INCONCLUSIVE:** required evidence, provenance, pre/post state or causal ordering cannot be reconstructed.

### ADV-REF-004 — Two distinct offences in one sequence
- **Fixture/setup:** Not separately specified in the source case; requires owner clarification before execution.
- **Stimulus:** Exercise the adversarial condition named by ADV-REF-004 after establishing the fixture described above; retain the original input and decision cutoffs.
- **PASS:** Not separately specified in the source case; requires owner clarification before execution.
- **FAIL:** Not separately specified in the source case; requires owner clarification before execution.
- **Evidence:** Not separately specified in the source case; requires owner clarification before execution.
- **BLOCKED:** required owner contract, authority, clock/order, state or competition configuration is unresolved; identify the dependency from §9.
- **INCONCLUSIVE:** required evidence, provenance, pre/post state or causal ordering cannot be reconstructed.

### ADV-REF-005 — VAR correction after downstream notification
- **Fixture/setup:** Not separately specified in the source case; requires owner clarification before execution.
- **Stimulus:** Exercise the adversarial condition named by ADV-REF-005 after establishing the fixture described above; retain the original input and decision cutoffs.
- **PASS:** Not separately specified in the source case; requires owner clarification before execution.
- **FAIL:** Not separately specified in the source case; requires owner clarification before execution.
- **Evidence:** Not separately specified in the source case; requires owner clarification before execution.
- **BLOCKED:** required owner contract, authority, clock/order, state or competition configuration is unresolved; identify the dependency from §9.
- **INCONCLUSIVE:** required evidence, provenance, pre/post state or causal ordering cannot be reconstructed.

### ADV-REF-006 — Review arrives after restart
- **Fixture/setup:** Not separately specified in the source case; requires owner clarification before execution.
- **Stimulus:** Exercise the adversarial condition named by ADV-REF-006 after establishing the fixture described above; retain the original input and decision cutoffs.
- **PASS:** Not separately specified in the source case; requires owner clarification before execution.
- **FAIL:** Not separately specified in the source case; requires owner clarification before execution.
- **Evidence:** Not separately specified in the source case; requires owner clarification before execution.
- **BLOCKED:** required owner contract, authority, clock/order, state or competition configuration is unresolved; identify the dependency from §9.
- **INCONCLUSIVE:** required evidence, provenance, pre/post state or causal ordering cannot be reconstructed.

### ADV-REF-007 — Card/dismissal duplicate consumer
- **Fixture/setup:** Not separately specified in the source case; requires owner clarification before execution.
- **Stimulus:** Exercise the adversarial condition named by ADV-REF-007 after establishing the fixture described above; retain the original input and decision cutoffs.
- **PASS:** Not separately specified in the source case; requires owner clarification before execution.
- **FAIL:** Not separately specified in the source case; requires owner clarification before execution.
- **Evidence:** Not separately specified in the source case; requires owner clarification before execution.
- **BLOCKED:** required owner contract, authority, clock/order, state or competition configuration is unresolved; identify the dependency from §9.
- **INCONCLUSIVE:** required evidence, provenance, pre/post state or causal ordering cannot be reconstructed.

### ADV-REF-008 — Restart executed without authorization
- **Fixture/setup:** Not separately specified in the source case; requires owner clarification before execution.
- **Stimulus:** Exercise the adversarial condition named by ADV-REF-008 after establishing the fixture described above; retain the original input and decision cutoffs.
- **PASS:** Not separately specified in the source case; requires owner clarification before execution.
- **FAIL:** Not separately specified in the source case; requires owner clarification before execution.
- **Evidence:** Not separately specified in the source case; requires owner clarification before execution.
- **BLOCKED:** required owner contract, authority, clock/order, state or competition configuration is unresolved; identify the dependency from §9.
- **INCONCLUSIVE:** required evidence, provenance, pre/post state or causal ordering cannot be reconstructed.

### ADV-REF-009 — Clock boundary and delayed event
- **Fixture/setup:** Not separately specified in the source case; requires owner clarification before execution.
- **Stimulus:** Exercise the adversarial condition named by ADV-REF-009 after establishing the fixture described above; retain the original input and decision cutoffs.
- **PASS:** Not separately specified in the source case; requires owner clarification before execution.
- **FAIL:** Not separately specified in the source case; requires owner clarification before execution.
- **Evidence:** Not separately specified in the source case; requires owner clarification before execution.
- **BLOCKED:** required owner contract, authority, clock/order, state or competition configuration is unresolved; identify the dependency from §9.
- **INCONCLUSIVE:** required evidence, provenance, pre/post state or causal ordering cannot be reconstructed.

### ADV-REF-010 — Abandonment during pending review
- **Fixture/setup:** Not separately specified in the source case; requires owner clarification before execution.
- **Stimulus:** Exercise the adversarial condition named by ADV-REF-010 after establishing the fixture described above; retain the original input and decision cutoffs.
- **PASS:** Not separately specified in the source case; requires owner clarification before execution.
- **FAIL:** Not separately specified in the source case; requires owner clarification before execution.
- **Evidence:** Not separately specified in the source case; requires owner clarification before execution.
- **BLOCKED:** required owner contract, authority, clock/order, state or competition configuration is unresolved; identify the dependency from §9.
- **INCONCLUSIVE:** required evidence, provenance, pre/post state or causal ordering cannot be reconstructed.

### ADV-PRES-001 — Presentation predicts goal before confirmation
- **Fixture/setup:** Not separately specified in the source case; requires owner clarification before execution.
- **Stimulus:** Exercise the adversarial condition named by ADV-PRES-001 after establishing the fixture described above; retain the original input and decision cutoffs.
- **PASS:** Not separately specified in the source case; requires owner clarification before execution.
- **FAIL:** Not separately specified in the source case; requires owner clarification before execution.
- **Evidence:** Not separately specified in the source case; requires owner clarification before execution.
- **BLOCKED:** required owner contract, authority, clock/order, state or competition configuration is unresolved; identify the dependency from §9.
- **INCONCLUSIVE:** required evidence, provenance, pre/post state or causal ordering cannot be reconstructed.

### ADV-PRES-002 — Delayed presentation consumer
- **Fixture/setup:** Not separately specified in the source case; requires owner clarification before execution.
- **Stimulus:** Exercise the adversarial condition named by ADV-PRES-002 after establishing the fixture described above; retain the original input and decision cutoffs.
- **PASS:** Not separately specified in the source case; requires owner clarification before execution.
- **FAIL:** Not separately specified in the source case; requires owner clarification before execution.
- **Evidence:** Not separately specified in the source case; requires owner clarification before execution.
- **BLOCKED:** required owner contract, authority, clock/order, state or competition configuration is unresolved; identify the dependency from §9.
- **INCONCLUSIVE:** required evidence, provenance, pre/post state or causal ordering cannot be reconstructed.

### ADV-PRES-003 — Replay/presentation divergence
- **Fixture/setup:** Not separately specified in the source case; requires owner clarification before execution.
- **Stimulus:** Exercise the adversarial condition named by ADV-PRES-003 after establishing the fixture described above; retain the original input and decision cutoffs.
- **PASS:** Not separately specified in the source case; requires owner clarification before execution.
- **FAIL:** Not separately specified in the source case; requires owner clarification before execution.
- **Evidence:** Not separately specified in the source case; requires owner clarification before execution.
- **BLOCKED:** required owner contract, authority, clock/order, state or competition configuration is unresolved; identify the dependency from §9.
- **INCONCLUSIVE:** required evidence, provenance, pre/post state or causal ordering cannot be reconstructed.

### 5A.1 Verdict and evidence rules

- Each case receives an independent PASS, FAIL, BLOCKED or INCONCLUSIVE verdict. PASS requires all stated expected behavior and evidence plus no forbidden behavior; a suite summary cannot mask a failed or blocked case.
- Preserve both the original adversarial input and the resulting authoritative state. For action cases, distinguish request, acceptance, execution and physical outcome. For referee cases, distinguish incident candidate, evidence, decision, state resolution and correction. For presentation cases, prove that presentation input did not mutate authoritative state.
- A missing observation is not proof that an attack/defect was prevented. An unavailable prerequisite is BLOCKED; insufficient evidence after an attempted check is INCONCLUSIVE.
- These are logical test records only. No physical schema, event ID, transaction guarantee, clock representation, numeric threshold or runtime verdict is frozen.
