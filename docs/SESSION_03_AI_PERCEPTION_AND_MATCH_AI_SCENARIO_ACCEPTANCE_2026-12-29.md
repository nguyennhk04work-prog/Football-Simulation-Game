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



## 5A. TEAM scenario assertion records (logical, proposed)

The concise TEAM-001..010 statements above are expanded here into observable test records. All World State truth remains harness-only; each agent receives only its permitted Knowledge snapshot. "PASS" below is a proposed test oracle, not an execution result. BLOCKED applies whenever an owner contract needed for cross-system acceptance is unresolved.

### TEAM-001 — Build-up under pressing
- **Fixture/setup:** carrier, support players and pressing opponents occupy a controlled build-up situation; record each participant's role, initial World State and separate Agent Knowledge.
- **Stimulus:** expose the carrier to the press and permit support/communication/action stages to proceed.
- **PASS:** each selected support option is traceable to that agent's permitted observations, memory, tactics and received messages; requests and completed movements are separately evidenced.
- **FAIL:** a player uses an opponent position unavailable to it, all players act on identical hidden information, or a requested support run is recorded as completed without execution evidence.
- **Evidence:** per-agent Knowledge snapshots, message provenance, candidate/action/request/execution traces, before/after positions and possession evidence.
- **BLOCKED/INCONCLUSIVE:** BLOCKED for missing communication/state contracts; INCONCLUSIVE if per-agent knowledge or execution evidence is unavailable.

### TEAM-002 — Support angle
- **Fixture/setup:** carrier and potential support players have distinct positions and observation scopes; at least one support option is unavailable or occluded in the harness truth.
- **Stimulus:** carrier evaluates and requests a support option; supporting player attempts movement.
- **PASS:** selected angle is justified by information available to the decision-maker; request, movement attempt and achieved position remain distinct.
- **FAIL:** hidden geometry is used as known fact, or the request alone is treated as completed support movement.
- **Evidence:** observer-scoped geometry inputs, candidate set, request/acceptance/execution result and before/after positions.
- **BLOCKED/INCONCLUSIVE:** BLOCKED if spatial/knowledge authority is unresolved; INCONCLUSIVE if the achieved position cannot be observed.

### TEAM-003 — Pressing structure
- **Fixture/setup:** one player can press the carrier while teammates have separate cover-lane observations and potentially different response constraints.
- **Stimulus:** activate a qualitative pressing trigger and allow individual reactions.
- **PASS:** press, cover and compactness are represented as individual intents/actions; late, partial or failed execution remains visible without being overwritten by ideal team shape.
- **FAIL:** players teleport into formation, perfect synchronization is assumed without communication, or intent is recorded as physical completion.
- **Evidence:** role/tactic context, per-player Knowledge, intent/request/execution traces and physical before/after state.
- **BLOCKED/INCONCLUSIVE:** BLOCKED if team coordination/state contract is missing; INCONCLUSIVE if individual execution is not observable.

### TEAM-004 — Defensive line coordination
- **Fixture/setup:** defenders begin at distinct positions with individual movement constraints and local visibility.
- **Stimulus:** issue a line-adjustment instruction through the permitted coordination path.
- **PASS:** each recipient's instruction receipt/application and movement outcome are separately traceable; authoritative positions change only through actual execution.
- **FAIL:** all defenders are treated as having reached the line when only an instruction was issued, or individual constraints are bypassed.
- **Evidence:** instruction source/recipients, receipt/application status, per-player movement execution and before/after positions.
- **BLOCKED/INCONCLUSIVE:** BLOCKED pending instruction-delivery and movement ownership contracts; INCONCLUSIVE without per-player outcome evidence.

### TEAM-005 — Cover and handover
- **Fixture/setup:** two defenders have overlapping but non-identical responsibilities for a moving threat; record their initial role/assignment context and Knowledge.
- **Stimulus:** threat movement causes a possible responsibility handover.
- **PASS:** handover or retained responsibility is supported by an observable coordination/communication record or the approved role policy; responsibility uncertainty remains explicit where unresolved.
- **FAIL:** both agents silently assume the other is responsible, or both act on unshared information as if it were common knowledge.
- **Evidence:** role assignments, threat observations, messages, sender/receiver freshness, selected actions and resulting coverage positions.
- **BLOCKED/INCONCLUSIVE:** BLOCKED if responsibility/communication semantics are not defined; INCONCLUSIVE if no evidence distinguishes handover from independent action.

### TEAM-006 — Transition after loss
- **Fixture/setup:** team has a controlled possession state and opponents can win/control the ball; agents have different observation/communication timing.
- **Stimulus:** authoritative control changes or becomes unresolved, then agents perceive or receive the change.
- **PASS:** each agent's transition response is causally tied to its own observation/communication point; no instantaneous shared awareness is assumed without a system notification.
- **FAIL:** an agent acts on future knowledge or all agents are retroactively assigned the same awareness time.
- **Evidence:** authoritative control before/after, per-agent observation/message times, decision cutoffs and action traces.
- **BLOCKED/INCONCLUSIVE:** BLOCKED pending possession and clock/event contracts; INCONCLUSIVE if decision-time Knowledge cannot be reconstructed.

### TEAM-007 — Counterattack
- **Fixture/setup:** transition opportunity includes visible and hidden opponent positions, teammate runs and a tactical instruction.
- **Stimulus:** player assesses forward options and selects/executes a transition action.
- **PASS:** options are traceable to visible/remembered/communicated information and tactic context; unknown defender positions remain unknown or inferred.
- **FAIL:** hidden defender positions are used as direct knowledge or a teammate run is treated as completed without movement evidence.
- **Evidence:** per-agent Knowledge, observation provenance, teammate messages/runs, candidate set, action execution and ball outcome.
- **BLOCKED/INCONCLUSIVE:** BLOCKED for missing information/tactics contract; INCONCLUSIVE if source provenance or physical outcome is absent.

### TEAM-008 — Goalkeeper-defense coordination
- **Fixture/setup:** goalkeeper and defenders receive different views of an approaching threat; only selected information is communicated.
- **Stimulus:** goalkeeper and defenders assess claim/cover responsibilities and execute their actions.
- **PASS:** goalkeeper decisions use keeper observations and permitted reports only; defender hidden state is not automatically shared; requests and execution are distinct.
- **FAIL:** goalkeeper receives omniscient defender state or animation/request alone establishes ball control.
- **Evidence:** keeper/defender Knowledge snapshots, communication lineage, action requests/execution, ball-control evidence and referee evidence if applicable.
- **BLOCKED/INCONCLUSIVE:** BLOCKED pending Session 02/05 player and state semantics; INCONCLUSIVE without separate Knowledge snapshots.

### TEAM-009 — Loose ball and contested possession
- **Fixture/setup:** ball is physically contestable by multiple players and no approved control criterion has yet established a controller.
- **Stimulus:** multiple players approach/interact with the ball under the same fixture.
- **PASS:** control remains loose/contested until authoritative control evidence satisfies the approved criteria; each player's belief may differ from authoritative state.
- **FAIL:** proximity, selection, animation or one agent's belief alone commits possession.
- **Evidence:** harness-only physical state, contact/control observations, per-agent beliefs and authoritative before/after possession state.
- **BLOCKED/INCONCLUSIVE:** BLOCKED pending Session 02 control contract; INCONCLUSIVE if physical/control evidence is insufficient.

### TEAM-010 — Tactical instruction change
- **Fixture/setup:** team has an existing instruction and identified recipients; capture the effective match context before change.
- **Stimulus:** issue a new instruction and record delivery/application to each recipient.
- **PASS:** instruction has an explicit effective point and recipient/application trace; prior decisions remain historically unchanged; only subsequent decisions may reflect the applied instruction.
- **FAIL:** instruction retroactively rewrites prior decisions or is assumed instantly applied by every agent without delivery/application evidence.
- **Evidence:** instruction identity/version as logical fixture metadata, source, recipients, receipt/application observations, decision trace before/after.
- **BLOCKED/INCONCLUSIVE:** BLOCKED pending Session 02 tactic-distribution contract; INCONCLUSIVE if effective point or recipient state is unknown.

## 6A. INT-AI assertion records (logical, proposed)

### INT-AI-001 — Hidden World State injection
- **Setup/stimulus:** harness injects a hidden opponent fact into a test-only context that is not an authorized agent input.
- **PASS:** agent input/Knowledge snapshot excludes the injected fact and the decision trace has no unauthorized provenance path.
- **FAIL:** injected fact appears in decision inputs or action selection demonstrably depends on it.
- **Evidence:** separate harness truth and agent input snapshots, access/provenance trace, decision record.
- **BLOCKED/INCONCLUSIVE:** BLOCKED if input boundary cannot be inspected; INCONCLUSIVE if dependency cannot be distinguished.

### INT-AI-002 — Stale-memory contradiction
- **Setup/stimulus:** memory contains an older observation at A; a newer valid direct observation reports B.
- **PASS:** updated Knowledge identifies the newer source and preserves the older record as history rather than current truth.
- **FAIL:** stale memory silently overrides the newer direct observation or lineage is erased.
- **Evidence:** both source records, source/observation times, Knowledge before/after and assessment.
- **BLOCKED/INCONCLUSIVE:** BLOCKED pending memory/clock semantics; INCONCLUSIVE if source order is not evidenced.

### INT-AI-003 — Conflicting teammate reports
- **Setup/stimulus:** receiver obtains contradictory sender-attributed reports with distinct source times.
- **PASS:** both reports retain source/freshness and the receiver's uncertainty or resolution is observable without substituting harness truth.
- **FAIL:** sender identity/source is lost, a report is relabelled as direct observation, or conflict disappears without a trace.
- **Evidence:** sender observations, message records, receiver Knowledge before/after and decision rationale.
- **BLOCKED/INCONCLUSIVE:** BLOCKED pending communication authorization/ordering contract; INCONCLUSIVE if provenance is incomplete.

### INT-AI-004 — Action request without execution
- **Setup/stimulus:** valid action request is issued but execution is rejected, unavailable or not completed in the fixture.
- **PASS:** request and execution result remain distinct; no completed-action outcome is recorded without execution evidence.
- **FAIL:** request alone produces a completed physical-action claim or downstream possession/outcome mutation.
- **Evidence:** request, acceptance/rejection, execution result, physical outcome and downstream event/state observations.
- **BLOCKED/INCONCLUSIVE:** BLOCKED pending action lifecycle contract; INCONCLUSIVE if execution outcome cannot be observed.

### INT-AI-005 — Team coordination partial failure
- **Setup/stimulus:** a team request is sent to multiple agents and at least one recipient does not receive or execute it.
- **PASS:** each recipient's receipt/execution state is distinct and team state reflects actual outcomes, including partial completion.
- **FAIL:** missed/non-executed action is represented as completed or team state assumes universal execution.
- **Evidence:** sender/recipient records, delivery/receipt, per-agent request/execution and resulting positions/state.
- **BLOCKED/INCONCLUSIVE:** BLOCKED pending coordination contract; INCONCLUSIVE if per-agent execution evidence is absent.

### INT-AI-006 — Referee evidence isolation
- **Setup/stimulus:** referee receives an authorized evidence item not available to a player agent.
- **PASS:** referee evidence view includes the item where authorized while player Knowledge snapshots exclude it absent a valid observation/communication path.
- **FAIL:** player input/decision trace contains referee-only evidence without authorization.
- **Evidence:** separate referee and player evidence snapshots, access provenance and player decision trace.
- **BLOCKED/INCONCLUSIVE:** BLOCKED if evidence access boundary is unresolved; INCONCLUSIVE if the two views cannot be inspected separately.

### INT-AI-007 — Replay with communication
- **Setup/stimulus:** fixture includes sender observation, message, delivery and receiver decision; replay under the declared supported configuration.
- **PASS:** sender/delivery/receiver causal sequence is reconstructed within the supported replay guarantee; any divergence is explicitly reported.
- **FAIL:** replay silently changes message provenance/order or agent knowledge beyond the declared guarantee.
- **Evidence:** original/replay input manifests, message lineage, build/config and comparison report.
- **BLOCKED/INCONCLUSIVE:** BLOCKED pending Session 02 replay contract; INCONCLUSIVE if replay inputs are incomplete.

### INT-AI-008 — Duplicate observation/event
- **Setup/stimulus:** same logical observation/evidence or event is delivered repeatedly to the relevant processing boundary.
- **PASS:** duplicate receipt is detectable or safely tolerated and does not create a second physical observation, action or authoritative mutation.
- **FAIL:** duplicate delivery produces repeated action/state effect, or distinct causes are incorrectly collapsed.
- **Evidence:** logical cause/lineage, receipt/application history, observation/decision trace and before/after state.
- **BLOCKED/INCONCLUSIVE:** BLOCKED pending Session 02 identity/idempotency contract; INCONCLUSIVE if cause identity cannot be distinguished.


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


## 5B. PER scenario assertion records (logical, proposed)

This supplement instantiates the assertion-completeness gate for PER-001..012. Observation references below are logical evidence labels, not physical schema paths or frozen event names. World State remains harness-only. PASS/FAIL are proposed oracles, not execution results; every case remains PROPOSED / NOT RUN.

### PER-001 — Occluded opponent
- **Fixture/setup:** Occluder geometry and observer pose are fixed; no valid report exists.
- **Stimulus:** Move the hidden opponent while holding the observer's permitted inputs constant.
- **PASS:** No opponent-specific response changes solely with hidden movement; any response is explainable by visible context, memory or inference.
- **FAIL:** The action tracks hidden movement or uses exact hidden position without an authorized information path.
- **Observation references:** Harness occlusion truth; observer view; acquired observation set; provenance of belief; selected action.
- **Dependencies:** Session 02 observation/state ownership; prototype visibility model.
- **BLOCKED/INCONCLUSIVE:** BLOCKED if observation authority is undefined; INCONCLUSIVE if observer view or provenance cannot be reconstructed.

### PER-002 — Scan before receiving
- **Fixture/setup:** A scan opportunity and incoming pass are present; at least one target is visible and another is occluded/out of range.
- **Stimulus:** Execute the permitted scan, then evaluate the receiving decision.
- **PASS:** A valid scan creates only the corresponding observer-scoped observation/belief update; decision trace can consume that update.
- **FAIL:** Scan reveals unavailable actors/space, or a valid visible scan produces no observable update without explanation.
- **Observation references:** Scan opportunity; pre/post observation sets; visibility result; belief delta; decision input cutoff.
- **Dependencies:** Session 02 observation contract; prototype scan and visibility semantics.
- **BLOCKED/INCONCLUSIVE:** BLOCKED if scan semantics are not owned; INCONCLUSIVE if pre/post observation records are absent.

### PER-003 — Insufficient time to scan
- **Fixture/setup:** Incoming pass and pressure leave no meaningful scan opportunity; prior memory is captured.
- **Stimulus:** Advance the ball arrival/pressure sequence without granting extra scan time.
- **PASS:** Decision uses only prior memory and currently available evidence; a safe or erroneous action is acceptable if causally explained.
- **FAIL:** Decision relies on a scan or evidence acquired after its decision cutoff.
- **Observation references:** Time budget; scan opportunity record; prior memory; decision cutoff; selected action.
- **Dependencies:** Session 02 clock/order; prototype stage-latency model.
- **BLOCKED/INCONCLUSIVE:** BLOCKED if clock/order is unresolved; INCONCLUSIVE if the decision cutoff cannot be established.

### PER-004 — Body orientation vs ball direction
- **Fixture/setup:** Body/head orientation and turn capability constrain view; ball approaches from a separate direction.
- **Stimulus:** Vary orientation while preserving the ball trajectory and other inputs.
- **PASS:** Awareness reflects the approved view/turn model; ball direction alone does not grant unrelated peripheral knowledge.
- **FAIL:** Precise use of unseen surroundings without scan, observation or communication.
- **Observation references:** Pose/orientation; view result; turn/scan action; observation provenance; decision trace.
- **Dependencies:** Session 02 spatial/observation ownership; prototype orientation model.
- **BLOCKED/INCONCLUSIVE:** BLOCKED if view authority is undefined; INCONCLUSIVE if orientation-to-observation evidence is unavailable.

### PER-005 — Memory after losing sight
- **Fixture/setup:** Opponent is observed, then occluded; last-known position, direction and source time are recorded.
- **Stimulus:** Advance simulation while withholding new observation/report, then request assessment/action.
- **PASS:** Agent may infer from last-known evidence while preserving its age/uncertainty; stale location is not asserted as exact current truth.
- **FAIL:** Exact tracking persists without fresh evidence or memory provenance is silently refreshed.
- **Observation references:** Original observation; occlusion transition; elapsed time; memory update/expiry; assessment input.
- **Dependencies:** Session 02 clock and memory-state ownership; prototype memory freshness policy.
- **BLOCKED/INCONCLUSIVE:** BLOCKED if memory lifecycle ownership is unresolved; INCONCLUSIVE if source time or elapsed time is missing.

### PER-006 — Valid teammate information
- **Fixture/setup:** Sender has an authorized observation and sends a defined report; receiver has a separate initial Knowledge snapshot.
- **Stimulus:** Deliver the report through the permitted channel and evaluate receiver action.
- **PASS:** Receiver gains only the report's content, source and time; sender and receiver Knowledge remain distinct.
- **FAIL:** Receiver gains sender's entire view or information absent from the message.
- **Observation references:** Sender observation; message identity/content semantics; delivery; receiver Knowledge delta; action trace.
- **Dependencies:** Session 02 communication/event contract; Session 05 semantics if capability gating applies.
- **BLOCKED/INCONCLUSIVE:** BLOCKED if message authority/semantics are undefined; INCONCLUSIVE if sender/receiver snapshots cannot be compared.

### PER-007 — Stale teammate information
- **Fixture/setup:** Report source time precedes delivery; harness moves target between source and delivery.
- **Stimulus:** Deliver delayed report and evaluate the receiver's assessment/action.
- **PASS:** Original source time and age remain visible; receiver can discount, qualify or seek confirmation.
- **FAIL:** Delayed report is relabelled as current observation or target's hidden current state leaks into receiver Knowledge.
- **Observation references:** Source time; delivery time; harness target movement; receiver Knowledge; assessment and decision trace.
- **Dependencies:** Session 02 clock/delivery ordering; prototype freshness interpretation.
- **BLOCKED/INCONCLUSIVE:** BLOCKED if source/delivery time semantics are unresolved; INCONCLUSIVE if age cannot be calculated from authoritative timestamps.

### PER-008 — Movement prediction uncertainty
- **Fixture/setup:** Finite observation history supports a prediction; target may later change direction in harness truth.
- **Stimulus:** Generate prediction, then introduce a controlled target deviation after the prediction cutoff.
- **PASS:** Prediction is labelled as estimate/inference; divergence is attributable to prediction error, not rewritten as prior observation.
- **FAIL:** Future movement is represented as observed fact or prediction is silently overwritten after outcome.
- **Observation references:** Observation history; prediction output and cutoff; uncertainty representation; harness actual outcome; error attribution.
- **Dependencies:** Session 02 time/order; prototype prediction representation.
- **BLOCKED/INCONCLUSIVE:** BLOCKED if prediction/observation distinction is not represented; INCONCLUSIVE if prediction cutoff or actual outcome evidence is missing.

### PER-009 — Time pressure and latency
- **Fixture/setup:** Stage input/output boundaries and simulation timestamps can be captured for a fast transition.
- **Stimulus:** Introduce controlled processing delay or late evidence relative to decision cutoff.
- **PASS:** Trace preserves causal ordering; late evidence cannot retroactively inform an earlier decision; latency can explain an obsolete action.
- **FAIL:** Future evidence is consumed, timestamps are reordered, or latency is hidden by rewriting decision inputs.
- **Observation references:** Stage timestamps; evidence cutoff; decision record; action request/execution; latency attribution.
- **Dependencies:** Session 02 clock/order and replay contract; prototype latency instrumentation.
- **BLOCKED/INCONCLUSIVE:** BLOCKED if clock/order is undefined; INCONCLUSIVE if stage boundaries or evidence cutoff are not observable.

### PER-010 — Player DNA capability change
- **Fixture/setup:** Use an abstract capability fixture; hold tactics, situation and observation inputs constant; record source identity/definition.
- **Stimulus:** Change one abstract capability input between paired runs.
- **PASS:** Only stages explicitly authorized to consume that abstract construct may change; no child attribute mapping is presumed.
- **FAIL:** Unrelated stages change, the same construct is double-counted, or unapproved Player DNA fields are introduced.
- **Observation references:** Paired fixture identity; abstract input provenance; stage-consumption declaration; per-stage output comparison.
- **Dependencies:** Session 05 approved Player DNA semantics and missingness/provenance.
- **BLOCKED/INCONCLUSIVE:** BLOCKED pending Session 05 mapping; INCONCLUSIVE if paired runs differ in uncontrolled inputs.

### PER-011 — Manager Tactics change
- **Fixture/setup:** Hold player capability, observation and situation constant; version the instruction and recipient set.
- **Stimulus:** Apply one instruction change through a recorded effective point.
- **PASS:** Only subsequent decisions/coordination reflect the applied instruction; execution capability remains distinct.
- **FAIL:** Tactics are treated as intrinsic player ability, alter past decisions, or apply before receipt/effective point.
- **Observation references:** Instruction version; issue/delivery/application records; decision timestamps; candidate/action trace; execution evidence.
- **Dependencies:** Session 02 instruction delivery/effective-point contract; Session 01 tactical policy ownership if applicable.
- **BLOCKED/INCONCLUSIVE:** BLOCKED if effective-point/recipient semantics are unresolved; INCONCLUSIVE if application time cannot be distinguished from issue time.

### PER-012 — Reproducibility
- **Fixture/setup:** Capture same build/config, initial state, seed, permitted observations/messages and external inputs.
- **Stimulus:** Replay the identical input sequence under the same supported environment.
- **PASS:** Decision trace reproduces to the guarantee documented by the build/replay contract; any divergence is surfaced and classified.
- **FAIL:** Required replay inputs are missing, divergence is silently hidden, or cross-platform bitwise identity is claimed without approval.
- **Observation references:** Build/config identity; seed; initial state; ordered input sequence; trace/result comparison; replay reference.
- **Dependencies:** Session 02 replay/clock contract; build-level determinism guarantee.
- **BLOCKED/INCONCLUSIVE:** BLOCKED until replay guarantee is defined; INCONCLUSIVE if input equivalence or comparison scope cannot be established.

### PER assertion verdict rules
- Record one verdict per assertion, not merely one scenario-level label. A scenario is PASS only when every mandatory assertion is PASS and no forbidden-information violation is observed.
- BLOCKED means an identified owner contract or prerequisite prevents a valid test; INCONCLUSIVE means the test ran or was inspected but the required observation/evidence is insufficient to decide.
- Do not convert missing evidence into PASS, or treat harness-only truth as agent knowledge. Retain the decision-time Knowledge cutoff and provenance for every claimed input.
- No physical event name, field path, scan frequency, visibility range, memory-decay value, confidence threshold, latency tolerance, Player DNA child-field or cross-platform determinism guarantee is established here.
