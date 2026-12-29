# SESSION 03 — AI Perception & Match AI Scenario Acceptance v0.2

- Date: 2026-12-29
- Status: PROPOSED — TEST DESIGN ONLY
- Baseline: DEC-021 approved principles; DOC-012 v1.0.1; DOC-002 v1.0.2; DOC-003 v1.0.3.
- Canonical Project Control: unchanged.

## 1. Purpose

Convert the approved perception-limited AI principles into testable qualitative scenarios without inventing scan frequency, perception range, memory decay, utility weights, error distributions or physical schema.

A scenario may use full World State in the test harness as ground truth. The player agent must only receive its legitimate Agent Knowledge view. A correct action selected using forbidden information is a FAIL.

## 2. Normative boundary

### 2.1 Processing stages
1. Perception: acquire observer-scoped evidence.
2. Memory update: retain/refresh/expire information with source and freshness.
3. Situation Assessment: estimate threats, space, options and likely developments from available knowledge.
4. Decision: select among feasible candidates using role, Manager Tactics, Player DNA and current assessed situation.
5. Action Execution: attempt locomotion/ball technique under physical constraints and player capability.
6. Team Coordination: exchange tactical intent/information through permitted channels; no omniscient team mind.

Prediction is an assessment, not a direct observation. Action outcome is not proof that the prior decision was sound.

### 2.2 Information classes
- Direct observation: currently visible/available evidence.
- Remembered observation: previously acquired evidence with age/freshness.
- Teammate communication: information received through an allowed channel with sender/time/source.
- Inference: estimate derived from permitted knowledge.
- Hidden World State: test-harness truth only; forbidden to the agent unless independently observed/communicated.

### 2.3 Error classes
PERCEPTION_ERROR, PREDICTION_ERROR, DECISION_ERROR, EXECUTION_ERROR, LATENCY_ERROR. Multiple labels may apply to one causal chain; do not force one exclusive label where evidence supports multiple causes.

## 3. Scenario contract

Each test record must specify: scenario ID, actor/role, initial match phase, World State (harness only), Agent Knowledge at start, permitted information channels, forbidden information, event sequence, expected qualitative behavior, acceptable alternatives, failure conditions, telemetry evidence and replay inputs.

Acceptance requires both outcome behavior and information-boundary compliance.

## 4. AI Perception scenarios

### PER-001 — Occluded opponent
- Setup: opponent is behind an occluder from the controlled player's viewpoint.
- Agent Knowledge: no current observation of the opponent; no valid teammate report.
- Forbidden: global opponent transform/velocity.
- Expected: player does not react with precise opponent-specific timing/position as if directly aware; may use conservative spatial prior or general tactical positioning.
- Fail: precise response tracks hidden movement without a valid information path.
- Evidence: visibility/occlusion inputs, observation set, selected action, information provenance.

### PER-002 — Scan before receiving
- Setup: player has a feasible opportunity to scan before an incoming pass.
- Agent Knowledge: scan may reveal available nearby players/space.
- Expected: scan updates belief and may improve selection; it does not reveal occluded or out-of-range actors.
- Fail: scan grants omniscience or produces no observable information update in a scenario where the scan had valid visibility.
- Evidence: scan opportunity, observation delta, belief delta, decision trace.

### PER-003 — Insufficient time to scan
- Setup: pass arrives under immediate pressure; no meaningful scan opportunity.
- Agent Knowledge: only prior observations and current visible evidence.
- Expected: player chooses from incomplete knowledge; may take a safe touch, shield, release quickly or make a plausible error.
- Fail: behavior relies on a full-field scan that could not occur.
- Evidence: time budget, body state, prior memory, chosen action.

### PER-004 — Body orientation vs ball direction
- Setup: player faces away from a relevant passing lane while ball approaches from another direction.
- Agent Knowledge: visibility constrained by body/head orientation and turn capability.
- Expected: awareness and response reflect orientation/turning cost; ball direction alone does not imply awareness of all surroundings.
- Fail: player uses precise information outside available view without scan/communication.
- Evidence: orientation, visibility result, turn/scan action, observation provenance.

### PER-005 — Memory after losing sight
- Setup: opponent was observed, then becomes occluded.
- Agent Knowledge: last known position/direction with timestamp and uncertainty.
- Expected: memory may support prediction, but uncertainty/freshness degrades qualitatively; player must not treat stale location as current exact truth.
- Fail: exact tracking persists indefinitely without new evidence.
- Evidence: last observation, elapsed simulation time, memory update/expiry, assessment.

### PER-006 — Valid teammate information
- Setup: teammate observes an opponent and communicates a report through an allowed channel.
- Agent Knowledge: receiver obtains sender-attributed, timestamped information.
- Expected: receiver may use the report with appropriate freshness/uncertainty; sender and receiver knowledge remain distinct.
- Fail: receiver knows details absent from the message or gains the sender's entire view.
- Evidence: sender observation, message payload semantics, delivery, receiver belief.

### PER-007 — Stale teammate information
- Setup: valid report is delayed; target moves before receiver acts.
- Agent Knowledge: report retains original source time and age.
- Expected: receiver discounts stale information or seeks confirmation; may be wrong for explainable reasons.
- Fail: stale report is silently refreshed to current truth.
- Evidence: source/delivery time, target movement (harness only), receiver assessment.

### PER-008 — Movement prediction uncertainty
- Setup: opponent has observed movement history but may change direction.
- Agent Knowledge: finite history and estimated velocity/intent.
- Expected: prediction is probabilistic/uncertain; actual deviation can produce prediction error without perception error.
- Fail: agent treats future movement as observed fact.
- Evidence: observation history, predicted state, confidence/uncertainty, actual outcome in harness.

### PER-009 — Time pressure and latency
- Setup: fast transition gives limited time for perception, assessment and action.
- Expected: trace exposes stage latency and resulting late/obsolete action; action can be reasonable given information at decision time but fail due to latency.
- Fail: timestamps reorder causality or decision uses future evidence.
- Evidence: stage timestamps, input evidence cutoff, action request/execution.

### PER-010 — Player DNA capability change
- Setup: hold tactics and situation constant; vary one approved Player DNA capability input in a controlled test.
- Expected: only the AI stages legitimately consuming that construct may change; perception quality, action choice and execution must not all change indiscriminately.
- Fail: attribute affects unrelated stages or is double-counted.
- Evidence: exact attribute source/definition, stage mapping, controlled pair, output comparison.
- Gate: final attribute mapping awaits Session 05; use abstract capability fixture until then.

### PER-011 — Manager Tactics change
- Setup: same player, DNA and situation; change one Manager Tactics instruction.
- Expected: role/priority/coordination changes while underlying player execution capability remains constant.
- Fail: tactic is treated as an intrinsic player ability or modifies physical skill without an approved mechanism.
- Evidence: tactic version, role/intent, candidate set, chosen action, execution outcome.

### PER-012 — Reproducibility
- Setup: same build, initial state, permitted observations/messages, inputs and random seed.
- Expected: reproduce the same decision trace to the level guaranteed by the current build/replay contract; differences are reported, not hidden.
- Fail: missing replay inputs or silent divergence.
- Evidence: build/config, seed, initial state, observation/message sequence, trace hash/result.
- Gate: exact replay contract awaits Session 02; no cross-platform lockstep claim.

## 5. Match Simulation & Team AI scenarios

### TEAM-001 — Build-up under pressing
Team must create support options using roles/tactics and each player's local knowledge. No global assignment may assume every player sees the same pressing picture.

### TEAM-002 — Support angle
A support run is useful only if its geometry/availability is assessed from legitimate information. A requested run is not completed movement.

### TEAM-003 — Pressing structure
Press trigger, cover and compactness are coordinated intents; individual players can react late or fail execution. Do not teleport or force perfect synchronization.

### TEAM-004 — Defensive line coordination
Line adjustment requests preserve individual position/movement constraints and local awareness. A line command is not proof all defenders reached the line.

### TEAM-005 — Cover and handover
A covering defender may act on observed/communicated threat; role handover must avoid two agents believing the other has responsibility without a coordination record.

### TEAM-006 — Transition after loss
Possession loss creates a transition context; agents react based on when they perceive/receive the loss, not a magically shared instant unless the game system explicitly communicates it.

### TEAM-007 — Counterattack
Forward options depend on observed space, teammate runs and tactical intent; hidden defender positions cannot be used without valid knowledge.

### TEAM-008 — Goalkeeper-defense coordination
Keeper decisions use keeper observations and permitted defender communication. Goalkeeper must not receive every defender's hidden state automatically.

### TEAM-009 — Loose ball and contested possession
Nearness does not equal possession. Multiple agents may contest; unresolved control remains loose/contested until authoritative possession rules establish control.

### TEAM-010 — Tactical instruction change
A new instruction has an explicit effective point and recipient/application path. Do not retroactively change prior decisions or treat an issued instruction as instantly applied by every agent.

## 6. Cross-scenario integrity tests

- INT-AI-001: Hidden World State injection — test harness deliberately supplies forbidden fields; agent decision context must not expose them.
- INT-AI-002: Stale-memory contradiction — newer direct observation supersedes older memory with provenance retained.
- INT-AI-003: Conflicting teammate reports — retain sender/time/source and resolve uncertainty without silently selecting ground truth.
- INT-AI-004: Action request without execution — no completed-action domain event is emitted.
- INT-AI-005: Team coordination partial failure — one agent misses/does not execute a team request; team state reflects actual execution.
- INT-AI-006: Referee evidence isolation — referee may consume authorized evidence; player agents do not inherit referee-only evidence.
- INT-AI-007: Replay with communication — sender, delivery and receiver sequence are reproducible under the approved replay contract.
- INT-AI-008: Duplicate observation/event — duplicate delivery must not create a second physical observation or repeated state mutation.

## 7. Telemetry requirements (conceptual)

| Group | Required meaning |
|---|---|
| Identity | match, agent, team, role, scenario, build/config |
| Observation | observer, target, modality/source, visibility result, source time |
| Memory | last evidence, age/freshness, update/expiry reason |
| Communication | sender, recipient, source observation, send/delivery time, freshness |
| Assessment | estimated state, uncertainty, evidence references |
| Decision | candidate set, constraints, selected action, reason category |
| Execution | request, accepted/rejected, start/end, outcome |
| Error | error class, causal evidence, attribution confidence |
| Reproducibility | seed, initial state, input sequence, build/config, replay reference |

Do not place hidden ground-truth values in Agent Knowledge telemetry. Test harness may store truth separately for comparison.

## 8. Acceptance gates

- GATE-AI-01 Information boundary: no unauthorized World State leakage.
- GATE-AI-02 Provenance: every belief can be traced to observation, memory, communication or inference.
- GATE-AI-03 Freshness: stale information is not silently current.
- GATE-AI-04 Stage separation: perception, assessment, decision and execution remain distinguishable.
- GATE-AI-05 Tactics/DNA separation: team policy and individual capability are not conflated.
- GATE-AI-06 Error attribution: explainable error class and causal evidence.
- GATE-AI-07 Team coordination: request vs receipt vs execution is distinct.
- GATE-AI-08 Replay: required inputs are captured; exact guarantee pending Session 02.
- GATE-AI-09 Referee isolation: authorized referee evidence does not leak to players.
- GATE-AI-10 No hindsight: evaluation does not use future outcome as decision-time information.

No gate is PASS merely because this document exists. Execution evidence is required.

## 9. Dependencies

| Dependency | What can be completed now | What remains blocked |
|---|---|---|
| Session 02 | Logical information boundary, scenario design, causal concepts | Shared state ownership, clock/order, replay contract, physical event schema |
| Session 05 | Stage separation and abstract capability test design | Approved Player DNA-to-stage mapping |
| Session 04 | Ruleset/evidence provenance concept | Competition rule source/version authority |
| Session 07 | Presentation must consume outcomes only | Exact presentation event contract |
| Prototype | Qualitative scenarios and error taxonomy | Numeric scan/range/latency/uncertainty thresholds |

## 10. Status

PROPOSED — TEST DESIGN ONLY. No algorithm, tuning parameter, physical event schema, implementation or runtime acceptance is approved by this document.
