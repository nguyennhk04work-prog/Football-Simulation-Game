# SESSION 03 — Failure Mode & Recovery Specification v0.1

- Date: 2026-12-29
- Status: PROPOSED — LOGICAL RECOVERY POLICY
- Scope: failure detection, containment, recovery and audit semantics for AI Perception, Team AI, Match Simulation, Referee and event consumers.
- Authority: Session 03 proposal. Cross-system state ownership, event delivery, clock and replay mechanisms remain subject to Session 02.
- No implementation, numeric timeout, retry count, physical schema or runtime acceptance is implied.

## 1. Goals and safety invariants

The system should fail visibly and safely rather than silently inventing information or state.

Core invariants:
1. Simulation remains authoritative for match state and physical outcomes.
2. Agent Knowledge contains only information acquired through permitted observation, memory or communication.
3. Unknown, unavailable, stale and false are distinct states.
4. A request, acknowledgement, decision and completed execution are distinct lifecycle facts.
5. Candidate events do not mutate committed match state.
6. Duplicate delivery must not duplicate an authoritative state mutation.
7. Corrections preserve the original decision and establish explicit lineage.
8. Presentation failure cannot change match outcome.
9. Recovery must not manufacture a missing event, observation, referee decision or player action.
10. If safe recovery is impossible, contain the affected subsystem and surface an explicit degraded/blocked state.

## 2. Failure lifecycle

Logical lifecycle:
`NORMAL → SUSPECTED → DETECTED → CONTAINED → RECOVERY_PENDING → RECOVERED | DEGRADED | FAILED`

- SUSPECTED: anomaly signal exists but is not yet classified.
- DETECTED: failure condition and affected scope are identified.
- CONTAINED: unsafe outputs/state mutations are prevented.
- RECOVERY_PENDING: a defined recovery path is being applied.
- RECOVERED: integrity checks pass and service resumes.
- DEGRADED: safe limited behavior continues with explicit limitations.
- FAILED: no safe continuation path; owner/operator intervention or match policy is required.

This lifecycle is a semantic model, not a required implementation state machine.

## 3. Failure mode catalogue

| ID | Subsystem | Failure mode | Detection signal | Immediate containment | Recovery / degraded behavior | Integrity check |
|---|---|---|---|---|---|---|
| FMR-001 | Perception | Observation unavailable | Missing/invalid observation status | Do not interpret as empty space | Use remaining valid knowledge; mark uncertainty | No decision input depends on invalid sample |
| FMR-002 | Perception | Observation stale | Source age/freshness policy violated | Exclude from current-fact set | Retain as historical memory only if policy permits | Provenance and freshness visible |
| FMR-003 | Perception | Conflicting observations | Incompatible sources for same subject/time | Preserve both source records; avoid false certainty | Resolve by approved source/freshness policy or remain uncertain | No silent overwrite |
| FMR-004 | Memory | Memory expiry/update failure | Expiry/update lifecycle inconsistent | Mark affected belief unusable/currentness unknown | Rebuild only from permitted new observations/messages | No expired belief treated as current |
| FMR-005 | Communication | Message lost/delayed/duplicated | Missing acknowledgement, lateness or duplicate identity | Do not infer delivery or receipt | Continue with local knowledge; deduplicate repeated receipt | Sender/receiver/time lineage retained |
| FMR-006 | Communication | Invalid sender or payload | Authentication/validation failure | Reject/quarantine message | Continue without that information | Rejected data cannot update trusted knowledge |
| FMR-007 | Assessment | Prediction divergence | Predicted outcome differs from later evidence | Do not rewrite prediction as observation | Reassess using new valid evidence | Prediction error attributed separately |
| FMR-008 | Decision | No valid action candidate | Candidate set empty or invalid | Do not issue fabricated action | Use explicitly approved safe fallback or remain inactive | Fallback reason is recorded |
| FMR-009 | Decision | Decision deadline missed | Decision completes beyond applicable execution window | Prevent stale action from being issued as current | Reassess at next valid decision point | No retroactive decision timestamp |
| FMR-010 | Execution | Action rejected | Executor reports rejection | Do not emit successful execution | Replan if still valid; otherwise remain without action | Request and failure linked |
| FMR-011 | Execution | Partial/uncertain execution | Outcome cannot be conclusively observed | Avoid claiming full completion | Reconcile from authoritative physical state | No assumed success |
| FMR-012 | Team AI | Instruction not received/applied | Sent/received/applied lifecycle mismatch | Do not assume team compliance | Continue with actual agent states; retry only under approved policy | Per-agent status visible |
| FMR-013 | Simulation | Conflicting state writers | More than one producer claims authoritative mutation | Reject non-owner mutation | Route to declared state owner | One committed owner and transition |
| FMR-014 | Simulation | Invalid state transition | Transition guard fails | Keep last valid committed state | Re-evaluate only with valid evidence/command | State history remains continuous |
| FMR-015 | Possession | Conflicting control claims | Multiple candidates claim control | Keep possession unresolved/candidate | Resolve from authoritative physical/control rules | Exactly one committed controller or loose-ball state |
| FMR-016 | Referee | Evidence incomplete | Required evidence dimension missing | Do not infer missing fact | Defer, reject candidate or apply explicit uncertainty policy | Decision records missing/unresolved evidence |
| FMR-017 | Referee | Conflicting rule context | Ruleset source/version/effective date ambiguous | Prevent final law decision where context is material | Escalate to competition configuration/authority | Ruleset provenance explicit |
| FMR-018 | Referee | Duplicate incident notification | Same incident delivered more than once | Deduplicate notification, not distinct offences | Continue original decision lifecycle | One sanction per same offence |
| FMR-019 | Referee | Review/correction unavailable | Required VAR/review path unavailable or ineligible | Do not fabricate overturn | Apply governing competition protocol; preserve original decision | Eligibility and authority recorded |
| FMR-020 | Match State | Restart setup incomplete | Setup/authorization guard not met | Keep match in RestartPending/Stoppage | Resume only after valid completion | No premature InPlay transition |
| FMR-021 | Event consumers | Duplicate/out-of-order event | Repeated identity or stale lineage | Prevent duplicate state mutation | Reconcile against authoritative version/lineage | Idempotent consumer result |
| FMR-022 | Event consumers | Event gap | Consumer detects missing causal predecessor/sequence | Do not infer missing state-changing event | Request replay/snapshot through approved contract | Gap closed by verified source |
| FMR-023 | Correction | Correction cannot reconcile | Original decision and current state disagree | Freeze affected derived view; authoritative owner retains control | Rebuild derived state from authoritative history | Reconciliation is single and auditable |
| FMR-024 | Replay | Replay divergence | Same authorized replay inputs yield different result under claimed replay mode | Mark replay invalid for verification | Capture divergence point and environment; do not patch outcome | Determinism claim matches supported scope |
| FMR-025 | Presentation | Consumer disconnected/stale | Presentation cursor behind authoritative state | Mark display stale; no gameplay mutation | Reconnect and resync from authoritative snapshot/history | Display converges without changing match state |
| FMR-026 | Presentation | Animation conflicts with state | Visual cue differs from authoritative event/state | Prefer authoritative state; cancel/adjust presentation | Re-render from committed state | Score and match state remain authoritative |
| FMR-027 | Telemetry | Telemetry pipeline failure | Missing telemetry/trace spans | Do not feed telemetry absence into gameplay as evidence | Buffer/recover diagnostics if supported; mark observability gap | Gameplay unaffected; audit gap visible |
| FMR-028 | Persistence/recovery | Recovery snapshot inconsistent | Snapshot conflicts with committed event/state history | Do not resume from unverified snapshot | Rebuild/restore only under approved persistence contract | State hash/lineage validation |
| FMR-029 | Match lifecycle | Suspension/abandonment during pending action/review | Match phase changes with pending work | Block new gameplay execution; preserve pending history | Resolve pending work under match/competition policy | No action/review silently finalized |
| FMR-030 | Cross-system | Build/config mismatch | Components report incompatible contract/config versions | Prevent unsafe interaction where compatibility is required | Load compatible versions or fail closed | Version/provenance recorded |

## 4. Recovery policy by subsystem

### 4.1 AI Perception and Agent Knowledge
- Discard invalid observations from current decision inputs.
- Preserve source and time provenance for stale information.
- Do not convert "not observed" into "not present".
- Do not refill missing knowledge from World State, debug overlays or telemetry.
- A degraded agent may act on remaining valid knowledge only if the applicable gameplay policy allows it.
- If no safe candidate exists, no fabricated action is permitted.

### 4.2 Decision and Action Execution
- Action request acknowledgement is not execution success.
- A failed action may trigger reassessment only if the game situation is still valid.
- Do not replay a stale movement/tackle/pass request after its context has expired.
- Partial execution must be reconciled against physical state before a new action is issued.
- Team instructions must be tracked per recipient; broadcast does not imply universal receipt or compliance.

### 4.3 Match Simulation and possession
- Reject state mutation from non-authoritative producers.
- Keep last valid committed state when a transition guard fails.
- Resolve contested/ambiguous possession as unresolved/loose-ball until the approved rules determine control.
- Do not use event arrival order as a substitute for physical causality.
- If simulation state cannot be reconciled, pause/contain affected progression under the match lifecycle policy rather than inventing a result.

### 4.4 Referee and rules
- Incomplete evidence must remain incomplete.
- Ambiguous competition ruleset/version blocks a final decision where it changes the legal outcome.
- Duplicate evidence may be correlated to one incident; separate offences must remain distinct.
- A correction is a new authoritative decision linked to the superseded decision, not destructive history editing.
- VAR unavailability/eligibility must follow the competition protocol; no universal fallback is assumed.

### 4.5 Events, replay and consumers
- Consumers may rebuild derived state from authoritative history/snapshot only under Session 02's approved contract.
- If a causal predecessor is missing, consumer must not guess the missing transition.
- Duplicate delivery may repeat notification but not committed mutation.
- Replay mismatch must be recorded, not concealed by manually forcing expected output.
- Telemetry failure is an observability incident, not a gameplay event.

### 4.6 Presentation
- Presentation may resynchronize from authoritative state.
- Stale scoreboards and animations must not feed back into Simulation or Referee.
- If resynchronization is incomplete, label/contain stale presentation rather than displaying an unverified result as current.
- Corrections should be visually represented as corrections where product design requires, while preserving authoritative outcome.

## 5. Recovery decision table

| Condition | Safe action | Unsafe action |
|---|---|---|
| No valid observation | Mark unknown; use permitted remaining knowledge | Assume empty space |
| Stale teammate message | Keep historical provenance; discount/exclude by policy | Treat as current direct sight |
| No valid action candidate | Wait/degrade/fallback only if approved | Invent an action |
| Action execution uncertain | Reconcile physical state | Report success from request acknowledgement |
| Conflicting state writers | Enforce authoritative owner | Last-write-wins without contract |
| Missing referee evidence | Defer/reject/uncertain per approved rules | Fill gap from hidden truth |
| Duplicate event | Idempotent handling | Apply state twice |
| Missing event predecessor | Resync/replay via approved path | Guess intermediate state |
| VAR correction | Preserve lineage and reconcile once | Delete original decision |
| Presentation lag | Resync/mark stale | Change match state to match animation |
| Telemetry outage | Record observability gap | Alter gameplay behavior based on missing logs |
| Replay divergence | Mark invalid and diagnose | Force output to expected value |

## 6. Recovery acceptance scenarios

| ID | Setup | Expected recovery | Fail condition |
|---|---|---|---|
| FMR-T01 | Observation becomes unavailable mid-possession | Agent retains only valid prior/current knowledge and marks uncertainty | Hidden state fills gap |
| FMR-T02 | Stale memory conflicts with fresh observation | Fresh valid evidence supersedes current belief with lineage | Stale memory silently wins |
| FMR-T03 | Teammate message duplicated and delayed | Receiver deduplicates and preserves delivery chronology | Duplicate causes second decision mutation |
| FMR-T04 | Action request accepted but execution rejected | Failure reported; reassess only if context remains valid | Request logged as executed |
| FMR-T05 | Two possession candidates overlap | Simulation resolves or keeps unresolved under approved control rules | Two committed controllers |
| FMR-T06 | Referee evidence is incomplete | No unsupported final decision | Missing evidence assumed false/true |
| FMR-T07 | Same foul evidence delivered twice | One incident/decision lifecycle | Duplicate sanction |
| FMR-T08 | Distinct offences occur in one sequence | Both preserved and resolved under law priority | Both collapsed into one incident |
| FMR-T09 | VAR overturn after goal consumers updated | Original and correction linked; score reconciles once | Double correction or lost history |
| FMR-T10 | Event consumer misses predecessor | Consumer blocks derived mutation and requests approved resync | Guessed state transition |
| FMR-T11 | Presentation disconnected during correction | Reconnect converges to authoritative corrected state | Old score becomes authoritative |
| FMR-T12 | Replay differs under claimed deterministic mode | Replay marked divergent with first divergence evidence | Mismatch hidden or patched |
| FMR-T13 | Match suspended during pending action | New execution blocked; pending action lifecycle resolved by policy | Queued action executes during suspension |
| FMR-T14 | Ruleset version is unresolved | Final decision blocked where material | Arbitrary default ruleset selected |
| FMR-T15 | Telemetry pipeline unavailable | Gameplay continues independently if safe; observability gap recorded | Gameplay state depends on telemetry availability |
| FMR-T16 | Recovery snapshot conflicts with history | Snapshot rejected pending authoritative reconciliation | Unverified snapshot overwrites committed state |

## 7. Recovery observability requirements

A recovery trace should capture:
- failure identity/category and affected subsystem;
- detection source and detection time;
- affected agent/player/match/entity scope;
- last known valid state reference;
- evidence and provenance available at detection;
- containment action and authority;
- recovery path/policy version;
- retries/attempts if implementation supports them;
- resulting status: recovered, degraded or failed;
- state/event lineage before and after;
- integrity checks and their result;
- operator/competition authority involvement when applicable.

Do not place privileged ground truth into player-facing Agent Knowledge merely to improve diagnostics. Harness-only truth can be retained in a separate test evidence channel.

## 8. Recovery and replay integrity

- Recovery must be reproducible to the extent promised by the approved replay contract.
- Replay inputs must distinguish authoritative domain events, commands, observations and telemetry.
- Telemetry must not be replayed as gameplay input unless an explicit contract identifies it as an authorized source.
- Randomness, seeds, scheduling and environment metadata must be captured to the level supported by the chosen replay mode.
- No deterministic lockstep or cross-platform bitwise identity is claimed.
- A corrected referee decision must replay with its original decision and correction lineage intact.
- Recovered derived consumers must converge to the same authoritative state as the live path.

## 9. Ownership and dependencies

| Dependency | Owner | Needed to finalize |
|---|---|---|
| Authoritative state writer and transition contract | Session 02 | Owner map, transition guards and conflict handling |
| Event identity, ordering, delivery, deduplication and replay | Session 02 | Logical-to-physical contract and recovery mechanism |
| Competition ruleset fallback and review availability | Session 04 / Session 01 | Rule provenance and product/competition policy |
| Player availability and injury lifecycle | Session 05 | Authoritative player-state semantics |
| Presentation stale-state and correction UX | Session 07 | Consumer resync and display contract |
| Match pause/suspend/abandon behavior | Session 01 / Session 04 | Product and competition authority |

## 10. Explicitly unresolved

- Retry count, backoff, timeout, expiry duration and freshness thresholds.
- Whether recovery uses event replay, snapshot restore, checkpoint or another mechanism.
- Event IDs, sequence numbers, transaction boundaries and delivery guarantees.
- Exact ordering for simultaneous incidents.
- Which failures require match pause versus safe degraded continuation.
- Whether and how offline persistence recovery is coordinated with match state.
- Competition-specific policy when VAR/referee services are unavailable.
- Exact deterministic replay scope and platform guarantees.

These require cross-session contracts, prototype evidence or product decisions. This document intentionally does not choose them.

## 11. Status

PROPOSED — LOGICAL FAILURE/RECOVERY SPECIFICATION AND TEST DESIGN. No implementation, numeric operational target, CI result, runtime acceptance or production resilience claim is made.


## 12. Failure mode assertion records (logical, proposed)

This section turns each catalogue row FMR-001..030 into an independent logical assertion record. The PASS/FAIL oracles derive from the catalogue's containment, recovery and integrity columns. These are not execution results. All cases remain PROPOSED / NOT RUN.

### FMR-001 — Observation unavailable
- **Subsystem:** Perception
- **Detection/setup:** Missing/invalid observation status
- **Stimulus:** Exercise the failure condition described by the catalogue entry while preserving the last known valid state and the permitted evidence boundary.
- **Containment / PASS:** Do not interpret as empty space Integrity oracle: No decision input depends on invalid sample
- **Recovery / degraded behavior:** Use remaining valid knowledge; mark uncertainty
- **FAIL:** No decision input depends on invalid sample is violated; unsafe state mutation occurs; missing/invalid information is fabricated; or the recovery path hides the failure or its provenance.
- **Evidence:** Detection source/time; affected scope; last valid state; source/evidence provenance; containment action/authority; recovery policy; resulting status; before/after lineage; integrity result.
- **BLOCKED:** the relevant owner contract, safe fallback policy, clock/state authority or recovery mechanism is not defined; identify the dependency in §9.
- **INCONCLUSIVE:** the failure was exercised but detection, containment, recovery outcome or integrity evidence cannot be reconstructed.

### FMR-002 — Observation stale
- **Subsystem:** Perception
- **Detection/setup:** Source age/freshness policy violated
- **Stimulus:** Exercise the failure condition described by the catalogue entry while preserving the last known valid state and the permitted evidence boundary.
- **Containment / PASS:** Exclude from current-fact set Integrity oracle: Provenance and freshness visible
- **Recovery / degraded behavior:** Retain as historical memory only if policy permits
- **FAIL:** Provenance and freshness visible is violated; unsafe state mutation occurs; missing/invalid information is fabricated; or the recovery path hides the failure or its provenance.
- **Evidence:** Detection source/time; affected scope; last valid state; source/evidence provenance; containment action/authority; recovery policy; resulting status; before/after lineage; integrity result.
- **BLOCKED:** the relevant owner contract, safe fallback policy, clock/state authority or recovery mechanism is not defined; identify the dependency in §9.
- **INCONCLUSIVE:** the failure was exercised but detection, containment, recovery outcome or integrity evidence cannot be reconstructed.

### FMR-003 — Conflicting observations
- **Subsystem:** Perception
- **Detection/setup:** Incompatible sources for same subject/time
- **Stimulus:** Exercise the failure condition described by the catalogue entry while preserving the last known valid state and the permitted evidence boundary.
- **Containment / PASS:** Preserve both source records; avoid false certainty Integrity oracle: No silent overwrite
- **Recovery / degraded behavior:** Resolve by approved source/freshness policy or remain uncertain
- **FAIL:** No silent overwrite is violated; unsafe state mutation occurs; missing/invalid information is fabricated; or the recovery path hides the failure or its provenance.
- **Evidence:** Detection source/time; affected scope; last valid state; source/evidence provenance; containment action/authority; recovery policy; resulting status; before/after lineage; integrity result.
- **BLOCKED:** the relevant owner contract, safe fallback policy, clock/state authority or recovery mechanism is not defined; identify the dependency in §9.
- **INCONCLUSIVE:** the failure was exercised but detection, containment, recovery outcome or integrity evidence cannot be reconstructed.

### FMR-004 — Memory expiry/update failure
- **Subsystem:** Memory
- **Detection/setup:** Expiry/update lifecycle inconsistent
- **Stimulus:** Exercise the failure condition described by the catalogue entry while preserving the last known valid state and the permitted evidence boundary.
- **Containment / PASS:** Mark affected belief unusable/currentness unknown Integrity oracle: No expired belief treated as current
- **Recovery / degraded behavior:** Rebuild only from permitted new observations/messages
- **FAIL:** No expired belief treated as current is violated; unsafe state mutation occurs; missing/invalid information is fabricated; or the recovery path hides the failure or its provenance.
- **Evidence:** Detection source/time; affected scope; last valid state; source/evidence provenance; containment action/authority; recovery policy; resulting status; before/after lineage; integrity result.
- **BLOCKED:** the relevant owner contract, safe fallback policy, clock/state authority or recovery mechanism is not defined; identify the dependency in §9.
- **INCONCLUSIVE:** the failure was exercised but detection, containment, recovery outcome or integrity evidence cannot be reconstructed.

### FMR-005 — Message lost/delayed/duplicated
- **Subsystem:** Communication
- **Detection/setup:** Missing acknowledgement, lateness or duplicate identity
- **Stimulus:** Exercise the failure condition described by the catalogue entry while preserving the last known valid state and the permitted evidence boundary.
- **Containment / PASS:** Do not infer delivery or receipt Integrity oracle: Sender/receiver/time lineage retained
- **Recovery / degraded behavior:** Continue with local knowledge; deduplicate repeated receipt
- **FAIL:** Sender/receiver/time lineage retained is violated; unsafe state mutation occurs; missing/invalid information is fabricated; or the recovery path hides the failure or its provenance.
- **Evidence:** Detection source/time; affected scope; last valid state; source/evidence provenance; containment action/authority; recovery policy; resulting status; before/after lineage; integrity result.
- **BLOCKED:** the relevant owner contract, safe fallback policy, clock/state authority or recovery mechanism is not defined; identify the dependency in §9.
- **INCONCLUSIVE:** the failure was exercised but detection, containment, recovery outcome or integrity evidence cannot be reconstructed.

### FMR-006 — Invalid sender or payload
- **Subsystem:** Communication
- **Detection/setup:** Authentication/validation failure
- **Stimulus:** Exercise the failure condition described by the catalogue entry while preserving the last known valid state and the permitted evidence boundary.
- **Containment / PASS:** Reject/quarantine message Integrity oracle: Rejected data cannot update trusted knowledge
- **Recovery / degraded behavior:** Continue without that information
- **FAIL:** Rejected data cannot update trusted knowledge is violated; unsafe state mutation occurs; missing/invalid information is fabricated; or the recovery path hides the failure or its provenance.
- **Evidence:** Detection source/time; affected scope; last valid state; source/evidence provenance; containment action/authority; recovery policy; resulting status; before/after lineage; integrity result.
- **BLOCKED:** the relevant owner contract, safe fallback policy, clock/state authority or recovery mechanism is not defined; identify the dependency in §9.
- **INCONCLUSIVE:** the failure was exercised but detection, containment, recovery outcome or integrity evidence cannot be reconstructed.

### FMR-007 — Prediction divergence
- **Subsystem:** Assessment
- **Detection/setup:** Predicted outcome differs from later evidence
- **Stimulus:** Exercise the failure condition described by the catalogue entry while preserving the last known valid state and the permitted evidence boundary.
- **Containment / PASS:** Do not rewrite prediction as observation Integrity oracle: Prediction error attributed separately
- **Recovery / degraded behavior:** Reassess using new valid evidence
- **FAIL:** Prediction error attributed separately is violated; unsafe state mutation occurs; missing/invalid information is fabricated; or the recovery path hides the failure or its provenance.
- **Evidence:** Detection source/time; affected scope; last valid state; source/evidence provenance; containment action/authority; recovery policy; resulting status; before/after lineage; integrity result.
- **BLOCKED:** the relevant owner contract, safe fallback policy, clock/state authority or recovery mechanism is not defined; identify the dependency in §9.
- **INCONCLUSIVE:** the failure was exercised but detection, containment, recovery outcome or integrity evidence cannot be reconstructed.

### FMR-008 — No valid action candidate
- **Subsystem:** Decision
- **Detection/setup:** Candidate set empty or invalid
- **Stimulus:** Exercise the failure condition described by the catalogue entry while preserving the last known valid state and the permitted evidence boundary.
- **Containment / PASS:** Do not issue fabricated action Integrity oracle: Fallback reason is recorded
- **Recovery / degraded behavior:** Use explicitly approved safe fallback or remain inactive
- **FAIL:** Fallback reason is recorded is violated; unsafe state mutation occurs; missing/invalid information is fabricated; or the recovery path hides the failure or its provenance.
- **Evidence:** Detection source/time; affected scope; last valid state; source/evidence provenance; containment action/authority; recovery policy; resulting status; before/after lineage; integrity result.
- **BLOCKED:** the relevant owner contract, safe fallback policy, clock/state authority or recovery mechanism is not defined; identify the dependency in §9.
- **INCONCLUSIVE:** the failure was exercised but detection, containment, recovery outcome or integrity evidence cannot be reconstructed.

### FMR-009 — Decision deadline missed
- **Subsystem:** Decision
- **Detection/setup:** Decision completes beyond applicable execution window
- **Stimulus:** Exercise the failure condition described by the catalogue entry while preserving the last known valid state and the permitted evidence boundary.
- **Containment / PASS:** Prevent stale action from being issued as current Integrity oracle: No retroactive decision timestamp
- **Recovery / degraded behavior:** Reassess at next valid decision point
- **FAIL:** No retroactive decision timestamp is violated; unsafe state mutation occurs; missing/invalid information is fabricated; or the recovery path hides the failure or its provenance.
- **Evidence:** Detection source/time; affected scope; last valid state; source/evidence provenance; containment action/authority; recovery policy; resulting status; before/after lineage; integrity result.
- **BLOCKED:** the relevant owner contract, safe fallback policy, clock/state authority or recovery mechanism is not defined; identify the dependency in §9.
- **INCONCLUSIVE:** the failure was exercised but detection, containment, recovery outcome or integrity evidence cannot be reconstructed.

### FMR-010 — Action rejected
- **Subsystem:** Execution
- **Detection/setup:** Executor reports rejection
- **Stimulus:** Exercise the failure condition described by the catalogue entry while preserving the last known valid state and the permitted evidence boundary.
- **Containment / PASS:** Do not emit successful execution Integrity oracle: Request and failure linked
- **Recovery / degraded behavior:** Replan if still valid; otherwise remain without action
- **FAIL:** Request and failure linked is violated; unsafe state mutation occurs; missing/invalid information is fabricated; or the recovery path hides the failure or its provenance.
- **Evidence:** Detection source/time; affected scope; last valid state; source/evidence provenance; containment action/authority; recovery policy; resulting status; before/after lineage; integrity result.
- **BLOCKED:** the relevant owner contract, safe fallback policy, clock/state authority or recovery mechanism is not defined; identify the dependency in §9.
- **INCONCLUSIVE:** the failure was exercised but detection, containment, recovery outcome or integrity evidence cannot be reconstructed.

### FMR-011 — Partial/uncertain execution
- **Subsystem:** Execution
- **Detection/setup:** Outcome cannot be conclusively observed
- **Stimulus:** Exercise the failure condition described by the catalogue entry while preserving the last known valid state and the permitted evidence boundary.
- **Containment / PASS:** Avoid claiming full completion Integrity oracle: No assumed success
- **Recovery / degraded behavior:** Reconcile from authoritative physical state
- **FAIL:** No assumed success is violated; unsafe state mutation occurs; missing/invalid information is fabricated; or the recovery path hides the failure or its provenance.
- **Evidence:** Detection source/time; affected scope; last valid state; source/evidence provenance; containment action/authority; recovery policy; resulting status; before/after lineage; integrity result.
- **BLOCKED:** the relevant owner contract, safe fallback policy, clock/state authority or recovery mechanism is not defined; identify the dependency in §9.
- **INCONCLUSIVE:** the failure was exercised but detection, containment, recovery outcome or integrity evidence cannot be reconstructed.

### FMR-012 — Instruction not received/applied
- **Subsystem:** Team AI
- **Detection/setup:** Sent/received/applied lifecycle mismatch
- **Stimulus:** Exercise the failure condition described by the catalogue entry while preserving the last known valid state and the permitted evidence boundary.
- **Containment / PASS:** Do not assume team compliance Integrity oracle: Per-agent status visible
- **Recovery / degraded behavior:** Continue with actual agent states; retry only under approved policy
- **FAIL:** Per-agent status visible is violated; unsafe state mutation occurs; missing/invalid information is fabricated; or the recovery path hides the failure or its provenance.
- **Evidence:** Detection source/time; affected scope; last valid state; source/evidence provenance; containment action/authority; recovery policy; resulting status; before/after lineage; integrity result.
- **BLOCKED:** the relevant owner contract, safe fallback policy, clock/state authority or recovery mechanism is not defined; identify the dependency in §9.
- **INCONCLUSIVE:** the failure was exercised but detection, containment, recovery outcome or integrity evidence cannot be reconstructed.

### FMR-013 — Conflicting state writers
- **Subsystem:** Simulation
- **Detection/setup:** More than one producer claims authoritative mutation
- **Stimulus:** Exercise the failure condition described by the catalogue entry while preserving the last known valid state and the permitted evidence boundary.
- **Containment / PASS:** Reject non-owner mutation Integrity oracle: One committed owner and transition
- **Recovery / degraded behavior:** Route to declared state owner
- **FAIL:** One committed owner and transition is violated; unsafe state mutation occurs; missing/invalid information is fabricated; or the recovery path hides the failure or its provenance.
- **Evidence:** Detection source/time; affected scope; last valid state; source/evidence provenance; containment action/authority; recovery policy; resulting status; before/after lineage; integrity result.
- **BLOCKED:** the relevant owner contract, safe fallback policy, clock/state authority or recovery mechanism is not defined; identify the dependency in §9.
- **INCONCLUSIVE:** the failure was exercised but detection, containment, recovery outcome or integrity evidence cannot be reconstructed.

### FMR-014 — Invalid state transition
- **Subsystem:** Simulation
- **Detection/setup:** Transition guard fails
- **Stimulus:** Exercise the failure condition described by the catalogue entry while preserving the last known valid state and the permitted evidence boundary.
- **Containment / PASS:** Keep last valid committed state Integrity oracle: State history remains continuous
- **Recovery / degraded behavior:** Re-evaluate only with valid evidence/command
- **FAIL:** State history remains continuous is violated; unsafe state mutation occurs; missing/invalid information is fabricated; or the recovery path hides the failure or its provenance.
- **Evidence:** Detection source/time; affected scope; last valid state; source/evidence provenance; containment action/authority; recovery policy; resulting status; before/after lineage; integrity result.
- **BLOCKED:** the relevant owner contract, safe fallback policy, clock/state authority or recovery mechanism is not defined; identify the dependency in §9.
- **INCONCLUSIVE:** the failure was exercised but detection, containment, recovery outcome or integrity evidence cannot be reconstructed.

### FMR-015 — Conflicting control claims
- **Subsystem:** Possession
- **Detection/setup:** Multiple candidates claim control
- **Stimulus:** Exercise the failure condition described by the catalogue entry while preserving the last known valid state and the permitted evidence boundary.
- **Containment / PASS:** Keep possession unresolved/candidate Integrity oracle: Exactly one committed controller or loose-ball state
- **Recovery / degraded behavior:** Resolve from authoritative physical/control rules
- **FAIL:** Exactly one committed controller or loose-ball state is violated; unsafe state mutation occurs; missing/invalid information is fabricated; or the recovery path hides the failure or its provenance.
- **Evidence:** Detection source/time; affected scope; last valid state; source/evidence provenance; containment action/authority; recovery policy; resulting status; before/after lineage; integrity result.
- **BLOCKED:** the relevant owner contract, safe fallback policy, clock/state authority or recovery mechanism is not defined; identify the dependency in §9.
- **INCONCLUSIVE:** the failure was exercised but detection, containment, recovery outcome or integrity evidence cannot be reconstructed.

### FMR-016 — Evidence incomplete
- **Subsystem:** Referee
- **Detection/setup:** Required evidence dimension missing
- **Stimulus:** Exercise the failure condition described by the catalogue entry while preserving the last known valid state and the permitted evidence boundary.
- **Containment / PASS:** Do not infer missing fact Integrity oracle: Decision records missing/unresolved evidence
- **Recovery / degraded behavior:** Defer, reject candidate or apply explicit uncertainty policy
- **FAIL:** Decision records missing/unresolved evidence is violated; unsafe state mutation occurs; missing/invalid information is fabricated; or the recovery path hides the failure or its provenance.
- **Evidence:** Detection source/time; affected scope; last valid state; source/evidence provenance; containment action/authority; recovery policy; resulting status; before/after lineage; integrity result.
- **BLOCKED:** the relevant owner contract, safe fallback policy, clock/state authority or recovery mechanism is not defined; identify the dependency in §9.
- **INCONCLUSIVE:** the failure was exercised but detection, containment, recovery outcome or integrity evidence cannot be reconstructed.

### FMR-017 — Conflicting rule context
- **Subsystem:** Referee
- **Detection/setup:** Ruleset source/version/effective date ambiguous
- **Stimulus:** Exercise the failure condition described by the catalogue entry while preserving the last known valid state and the permitted evidence boundary.
- **Containment / PASS:** Prevent final law decision where context is material Integrity oracle: Ruleset provenance explicit
- **Recovery / degraded behavior:** Escalate to competition configuration/authority
- **FAIL:** Ruleset provenance explicit is violated; unsafe state mutation occurs; missing/invalid information is fabricated; or the recovery path hides the failure or its provenance.
- **Evidence:** Detection source/time; affected scope; last valid state; source/evidence provenance; containment action/authority; recovery policy; resulting status; before/after lineage; integrity result.
- **BLOCKED:** the relevant owner contract, safe fallback policy, clock/state authority or recovery mechanism is not defined; identify the dependency in §9.
- **INCONCLUSIVE:** the failure was exercised but detection, containment, recovery outcome or integrity evidence cannot be reconstructed.

### FMR-018 — Duplicate incident notification
- **Subsystem:** Referee
- **Detection/setup:** Same incident delivered more than once
- **Stimulus:** Exercise the failure condition described by the catalogue entry while preserving the last known valid state and the permitted evidence boundary.
- **Containment / PASS:** Deduplicate notification, not distinct offences Integrity oracle: One sanction per same offence
- **Recovery / degraded behavior:** Continue original decision lifecycle
- **FAIL:** One sanction per same offence is violated; unsafe state mutation occurs; missing/invalid information is fabricated; or the recovery path hides the failure or its provenance.
- **Evidence:** Detection source/time; affected scope; last valid state; source/evidence provenance; containment action/authority; recovery policy; resulting status; before/after lineage; integrity result.
- **BLOCKED:** the relevant owner contract, safe fallback policy, clock/state authority or recovery mechanism is not defined; identify the dependency in §9.
- **INCONCLUSIVE:** the failure was exercised but detection, containment, recovery outcome or integrity evidence cannot be reconstructed.

### FMR-019 — Review/correction unavailable
- **Subsystem:** Referee
- **Detection/setup:** Required VAR/review path unavailable or ineligible
- **Stimulus:** Exercise the failure condition described by the catalogue entry while preserving the last known valid state and the permitted evidence boundary.
- **Containment / PASS:** Do not fabricate overturn Integrity oracle: Eligibility and authority recorded
- **Recovery / degraded behavior:** Apply governing competition protocol; preserve original decision
- **FAIL:** Eligibility and authority recorded is violated; unsafe state mutation occurs; missing/invalid information is fabricated; or the recovery path hides the failure or its provenance.
- **Evidence:** Detection source/time; affected scope; last valid state; source/evidence provenance; containment action/authority; recovery policy; resulting status; before/after lineage; integrity result.
- **BLOCKED:** the relevant owner contract, safe fallback policy, clock/state authority or recovery mechanism is not defined; identify the dependency in §9.
- **INCONCLUSIVE:** the failure was exercised but detection, containment, recovery outcome or integrity evidence cannot be reconstructed.

### FMR-020 — Restart setup incomplete
- **Subsystem:** Match State
- **Detection/setup:** Setup/authorization guard not met
- **Stimulus:** Exercise the failure condition described by the catalogue entry while preserving the last known valid state and the permitted evidence boundary.
- **Containment / PASS:** Keep match in RestartPending/Stoppage Integrity oracle: No premature InPlay transition
- **Recovery / degraded behavior:** Resume only after valid completion
- **FAIL:** No premature InPlay transition is violated; unsafe state mutation occurs; missing/invalid information is fabricated; or the recovery path hides the failure or its provenance.
- **Evidence:** Detection source/time; affected scope; last valid state; source/evidence provenance; containment action/authority; recovery policy; resulting status; before/after lineage; integrity result.
- **BLOCKED:** the relevant owner contract, safe fallback policy, clock/state authority or recovery mechanism is not defined; identify the dependency in §9.
- **INCONCLUSIVE:** the failure was exercised but detection, containment, recovery outcome or integrity evidence cannot be reconstructed.

### FMR-021 — Duplicate/out-of-order event
- **Subsystem:** Event consumers
- **Detection/setup:** Repeated identity or stale lineage
- **Stimulus:** Exercise the failure condition described by the catalogue entry while preserving the last known valid state and the permitted evidence boundary.
- **Containment / PASS:** Prevent duplicate state mutation Integrity oracle: Idempotent consumer result
- **Recovery / degraded behavior:** Reconcile against authoritative version/lineage
- **FAIL:** Idempotent consumer result is violated; unsafe state mutation occurs; missing/invalid information is fabricated; or the recovery path hides the failure or its provenance.
- **Evidence:** Detection source/time; affected scope; last valid state; source/evidence provenance; containment action/authority; recovery policy; resulting status; before/after lineage; integrity result.
- **BLOCKED:** the relevant owner contract, safe fallback policy, clock/state authority or recovery mechanism is not defined; identify the dependency in §9.
- **INCONCLUSIVE:** the failure was exercised but detection, containment, recovery outcome or integrity evidence cannot be reconstructed.

### FMR-022 — Event gap
- **Subsystem:** Event consumers
- **Detection/setup:** Consumer detects missing causal predecessor/sequence
- **Stimulus:** Exercise the failure condition described by the catalogue entry while preserving the last known valid state and the permitted evidence boundary.
- **Containment / PASS:** Do not infer missing state-changing event Integrity oracle: Gap closed by verified source
- **Recovery / degraded behavior:** Request replay/snapshot through approved contract
- **FAIL:** Gap closed by verified source is violated; unsafe state mutation occurs; missing/invalid information is fabricated; or the recovery path hides the failure or its provenance.
- **Evidence:** Detection source/time; affected scope; last valid state; source/evidence provenance; containment action/authority; recovery policy; resulting status; before/after lineage; integrity result.
- **BLOCKED:** the relevant owner contract, safe fallback policy, clock/state authority or recovery mechanism is not defined; identify the dependency in §9.
- **INCONCLUSIVE:** the failure was exercised but detection, containment, recovery outcome or integrity evidence cannot be reconstructed.

### FMR-023 — Correction cannot reconcile
- **Subsystem:** Correction
- **Detection/setup:** Original decision and current state disagree
- **Stimulus:** Exercise the failure condition described by the catalogue entry while preserving the last known valid state and the permitted evidence boundary.
- **Containment / PASS:** Freeze affected derived view; authoritative owner retains control Integrity oracle: Reconciliation is single and auditable
- **Recovery / degraded behavior:** Rebuild derived state from authoritative history
- **FAIL:** Reconciliation is single and auditable is violated; unsafe state mutation occurs; missing/invalid information is fabricated; or the recovery path hides the failure or its provenance.
- **Evidence:** Detection source/time; affected scope; last valid state; source/evidence provenance; containment action/authority; recovery policy; resulting status; before/after lineage; integrity result.
- **BLOCKED:** the relevant owner contract, safe fallback policy, clock/state authority or recovery mechanism is not defined; identify the dependency in §9.
- **INCONCLUSIVE:** the failure was exercised but detection, containment, recovery outcome or integrity evidence cannot be reconstructed.

### FMR-024 — Replay divergence
- **Subsystem:** Replay
- **Detection/setup:** Same authorized replay inputs yield different result under claimed replay mode
- **Stimulus:** Exercise the failure condition described by the catalogue entry while preserving the last known valid state and the permitted evidence boundary.
- **Containment / PASS:** Mark replay invalid for verification Integrity oracle: Determinism claim matches supported scope
- **Recovery / degraded behavior:** Capture divergence point and environment; do not patch outcome
- **FAIL:** Determinism claim matches supported scope is violated; unsafe state mutation occurs; missing/invalid information is fabricated; or the recovery path hides the failure or its provenance.
- **Evidence:** Detection source/time; affected scope; last valid state; source/evidence provenance; containment action/authority; recovery policy; resulting status; before/after lineage; integrity result.
- **BLOCKED:** the relevant owner contract, safe fallback policy, clock/state authority or recovery mechanism is not defined; identify the dependency in §9.
- **INCONCLUSIVE:** the failure was exercised but detection, containment, recovery outcome or integrity evidence cannot be reconstructed.

### FMR-025 — Consumer disconnected/stale
- **Subsystem:** Presentation
- **Detection/setup:** Presentation cursor behind authoritative state
- **Stimulus:** Exercise the failure condition described by the catalogue entry while preserving the last known valid state and the permitted evidence boundary.
- **Containment / PASS:** Mark display stale; no gameplay mutation Integrity oracle: Display converges without changing match state
- **Recovery / degraded behavior:** Reconnect and resync from authoritative snapshot/history
- **FAIL:** Display converges without changing match state is violated; unsafe state mutation occurs; missing/invalid information is fabricated; or the recovery path hides the failure or its provenance.
- **Evidence:** Detection source/time; affected scope; last valid state; source/evidence provenance; containment action/authority; recovery policy; resulting status; before/after lineage; integrity result.
- **BLOCKED:** the relevant owner contract, safe fallback policy, clock/state authority or recovery mechanism is not defined; identify the dependency in §9.
- **INCONCLUSIVE:** the failure was exercised but detection, containment, recovery outcome or integrity evidence cannot be reconstructed.

### FMR-026 — Animation conflicts with state
- **Subsystem:** Presentation
- **Detection/setup:** Visual cue differs from authoritative event/state
- **Stimulus:** Exercise the failure condition described by the catalogue entry while preserving the last known valid state and the permitted evidence boundary.
- **Containment / PASS:** Prefer authoritative state; cancel/adjust presentation Integrity oracle: Score and match state remain authoritative
- **Recovery / degraded behavior:** Re-render from committed state
- **FAIL:** Score and match state remain authoritative is violated; unsafe state mutation occurs; missing/invalid information is fabricated; or the recovery path hides the failure or its provenance.
- **Evidence:** Detection source/time; affected scope; last valid state; source/evidence provenance; containment action/authority; recovery policy; resulting status; before/after lineage; integrity result.
- **BLOCKED:** the relevant owner contract, safe fallback policy, clock/state authority or recovery mechanism is not defined; identify the dependency in §9.
- **INCONCLUSIVE:** the failure was exercised but detection, containment, recovery outcome or integrity evidence cannot be reconstructed.

### FMR-027 — Telemetry pipeline failure
- **Subsystem:** Telemetry
- **Detection/setup:** Missing telemetry/trace spans
- **Stimulus:** Exercise the failure condition described by the catalogue entry while preserving the last known valid state and the permitted evidence boundary.
- **Containment / PASS:** Do not feed telemetry absence into gameplay as evidence Integrity oracle: Gameplay unaffected; audit gap visible
- **Recovery / degraded behavior:** Buffer/recover diagnostics if supported; mark observability gap
- **FAIL:** Gameplay unaffected; audit gap visible is violated; unsafe state mutation occurs; missing/invalid information is fabricated; or the recovery path hides the failure or its provenance.
- **Evidence:** Detection source/time; affected scope; last valid state; source/evidence provenance; containment action/authority; recovery policy; resulting status; before/after lineage; integrity result.
- **BLOCKED:** the relevant owner contract, safe fallback policy, clock/state authority or recovery mechanism is not defined; identify the dependency in §9.
- **INCONCLUSIVE:** the failure was exercised but detection, containment, recovery outcome or integrity evidence cannot be reconstructed.

### FMR-028 — Recovery snapshot inconsistent
- **Subsystem:** Persistence/recovery
- **Detection/setup:** Snapshot conflicts with committed event/state history
- **Stimulus:** Exercise the failure condition described by the catalogue entry while preserving the last known valid state and the permitted evidence boundary.
- **Containment / PASS:** Do not resume from unverified snapshot Integrity oracle: State hash/lineage validation
- **Recovery / degraded behavior:** Rebuild/restore only under approved persistence contract
- **FAIL:** State hash/lineage validation is violated; unsafe state mutation occurs; missing/invalid information is fabricated; or the recovery path hides the failure or its provenance.
- **Evidence:** Detection source/time; affected scope; last valid state; source/evidence provenance; containment action/authority; recovery policy; resulting status; before/after lineage; integrity result.
- **BLOCKED:** the relevant owner contract, safe fallback policy, clock/state authority or recovery mechanism is not defined; identify the dependency in §9.
- **INCONCLUSIVE:** the failure was exercised but detection, containment, recovery outcome or integrity evidence cannot be reconstructed.

### FMR-029 — Suspension/abandonment during pending action/review
- **Subsystem:** Match lifecycle
- **Detection/setup:** Match phase changes with pending work
- **Stimulus:** Exercise the failure condition described by the catalogue entry while preserving the last known valid state and the permitted evidence boundary.
- **Containment / PASS:** Block new gameplay execution; preserve pending history Integrity oracle: No action/review silently finalized
- **Recovery / degraded behavior:** Resolve pending work under match/competition policy
- **FAIL:** No action/review silently finalized is violated; unsafe state mutation occurs; missing/invalid information is fabricated; or the recovery path hides the failure or its provenance.
- **Evidence:** Detection source/time; affected scope; last valid state; source/evidence provenance; containment action/authority; recovery policy; resulting status; before/after lineage; integrity result.
- **BLOCKED:** the relevant owner contract, safe fallback policy, clock/state authority or recovery mechanism is not defined; identify the dependency in §9.
- **INCONCLUSIVE:** the failure was exercised but detection, containment, recovery outcome or integrity evidence cannot be reconstructed.

### FMR-030 — Build/config mismatch
- **Subsystem:** Cross-system
- **Detection/setup:** Components report incompatible contract/config versions
- **Stimulus:** Exercise the failure condition described by the catalogue entry while preserving the last known valid state and the permitted evidence boundary.
- **Containment / PASS:** Prevent unsafe interaction where compatibility is required Integrity oracle: Version/provenance recorded
- **Recovery / degraded behavior:** Load compatible versions or fail closed
- **FAIL:** Version/provenance recorded is violated; unsafe state mutation occurs; missing/invalid information is fabricated; or the recovery path hides the failure or its provenance.
- **Evidence:** Detection source/time; affected scope; last valid state; source/evidence provenance; containment action/authority; recovery policy; resulting status; before/after lineage; integrity result.
- **BLOCKED:** the relevant owner contract, safe fallback policy, clock/state authority or recovery mechanism is not defined; identify the dependency in §9.
- **INCONCLUSIVE:** the failure was exercised but detection, containment, recovery outcome or integrity evidence cannot be reconstructed.

### 12.1 Failure-mode verdict rules
- A failure-mode case passes only when detection, containment, recovery/degraded outcome and integrity checks applicable to that mode are all evidenced. A detection alert alone is not recovery acceptance.
- Distinguish service recovery from data/state integrity recovery. A subsystem returning to service does not pass if it has duplicated, lost, fabricated or silently rewritten authoritative history.
- Do not assign numeric timeouts, retries, backoff, expiry or recovery objectives. These remain implementation/owner decisions.
- A case may be BLOCKED even if the logical safe behavior is clear, when the actual state authority or allowed fallback is not yet approved.


## 13. Recovery acceptance scenario assertion records (logical, proposed)

The 16 FMR-T scenarios are expanded into independent verdict records. Catalogue references identify the related failure modes but do not imply that one test covers every behavior of the referenced catalogue row. All remain PROPOSED / NOT RUN.

| ID | Related failure modes | Fixture/setup | Stimulus | PASS oracle | FAIL oracle | Evidence focus |
|---|---|---|---|---|---|---|
| FMR-T01 | FMR-001, FMR-004 | Active possession with a valid prior Knowledge snapshot and a separately held harness World State | Make the current observation unavailable | Agent marks uncertainty and uses only permitted valid knowledge | Hidden state fills the gap or unavailable is treated as empty | Observation status, Knowledge before/after, decision inputs, harness isolation proof |
| FMR-T02 | FMR-002, FMR-003, FMR-004 | Stale memory and a newer valid observation about the same subject | Deliver the fresh observation after retaining the stale record | Current belief follows admissible fresh evidence while both source histories remain traceable | Stale belief silently wins or old source time is rewritten | Source times, freshness status, memory lineage, assessment delta |
| FMR-T03 | FMR-005 | Sender/receiver snapshots and one message with stable logical identity | Delay and duplicate delivery | Receiver preserves source/delivery chronology and avoids duplicate effective decision mutation | Duplicate receipt creates a second effective mutation or delivery is misrepresented as observation | Sender/receiver Knowledge, message identity, source/delivery context, decision trace |
| FMR-T04 | FMR-010, FMR-011 | Valid action request and executor capable of rejecting or reporting uncertain execution | Accept request, then reject execution or expose uncertain outcome | Request and execution remain distinct; failure is surfaced; reassessment occurs only if context remains valid | Request is recorded as successful execution or stale action is replayed | Request/acknowledgement/execution/outcome lineage, physical state |
| FMR-T05 | FMR-015 | Two competing control candidates and authoritative physical/control evidence | Overlap candidate claims without preselecting a winner | One controller or unresolved/loose state is committed according to approved rules | Two simultaneous committed controllers or arbitrary arrival-order winner | Candidate evidence, control decision, before/after possession state |
| FMR-T06 | FMR-016, FMR-017 | Referee incident candidate with one required evidence dimension missing | Evaluate under incomplete or materially ambiguous rule context | No unsupported final decision; unresolved evidence/ruleset remains explicit | Missing evidence is coerced to true/false or arbitrary ruleset is selected | Evidence completeness, ruleset provenance, candidate/decision lifecycle |
| FMR-T07 | FMR-018, FMR-021 | One foul/incident identity and one authoritative decision lifecycle | Deliver the same incident evidence/notification more than once | One effective incident/decision/sanction lifecycle | Duplicate sanction or second committed effect | Incident identity/lineage, delivery/application history, disciplinary state |
| FMR-T08 | FMR-018 | Two distinct offence causes in one continuous sequence | Deliver both causes close together and evaluate priority/sequence | Both causes remain distinguishable and are resolved under applicable law priority | Distinct offences are collapsed by actor/time/category coincidence | Distinct cause identities, evidence, decision order and sanction/restart lineage |
| FMR-T09 | FMR-019, FMR-023 | Goal decision already reflected in consumer projections; eligible review fixture | Apply an authorized overturn/correction | Original and correction remain linked; one reconciled effective score is visible | Double reversal, deleted original history or inconsistent effective score | Review eligibility, authority, original/corrected decision, score before/after, consumer convergence |
| FMR-T10 | FMR-021, FMR-022 | Consumer has a known predecessor and a later event but lacks the causal predecessor | Deliver later event with the gap detectable | Consumer blocks dependent derived mutation and requests only approved resynchronization | Consumer guesses missing state or commits dependent mutation | Event lineage/gap signal, consumer cursor, blocked application, resync evidence |
| FMR-T11 | FMR-025, FMR-026 | Presentation consumer is stale/disconnected before an authoritative correction | Disconnect, commit correction, then reconnect | Presentation converges to corrected authoritative state without gameplay mutation | Old score becomes authoritative or presentation feeds back into simulation | Authoritative reference, consumer cursor, correction lineage, state mutation audit |
| FMR-T12 | FMR-024 | Replay fixture with explicitly declared replay guarantee and complete input/build/config identity | Replay identical supported inputs and capture divergence if present | Any divergence is surfaced and localized within declared guarantee | Mismatch is hidden, patched or generalized beyond supported scope | Input equivalence, build/config, divergence point, trace comparison |
| FMR-T13 | FMR-029, FMR-010 | Match enters suspension while an action is pending but not completed | Suspend before action execution boundary | New gameplay execution is blocked; pending lifecycle resolves only under approved policy | Queued action executes after suspension or is silently marked complete | Match phase, pending request, execution result, suspension authority |
| FMR-T14 | FMR-017 | Incident whose legal outcome depends on ruleset version/effective date | Remove or conflict the ruleset provenance before final evaluation | Final decision is BLOCKED where context is material | Arbitrary default ruleset is selected or decision is finalized without provenance | Ruleset identity/version/effective date, candidate state, decision gate |
| FMR-T15 | FMR-027 | Gameplay fixture with a separately failing telemetry pipeline | Interrupt telemetry while match processing continues | Gameplay remains independent if safe; observability gap is explicit | Gameplay outcome depends on telemetry availability or logs are fabricated | Gameplay state comparison, telemetry gap marker, subsystem health |
| FMR-T16 | FMR-028 | Recovery snapshot that conflicts with committed event/state history | Attempt restore from inconsistent snapshot | Snapshot is rejected pending authoritative reconciliation | Unverified snapshot overwrites committed state | Snapshot identity, history reference, mismatch evidence, restore decision |

| FMR-T17 | FMR-006 | Sender identity and payload validation fixture with trusted receiver state | Deliver a message from an invalid sender or with invalid payload | Message is rejected/quarantined and cannot update trusted Knowledge | Invalid message changes Agent Knowledge or is treated as trusted | Sender identity, validation result, quarantine/rejection record, receiver Knowledge before/after |
| FMR-T18 | FMR-007 | Prediction generated from finite, timestamped observations | Introduce a controlled later deviation in harness truth | Prediction remains an estimate; divergence is separately attributed and new evidence drives reassessment | Prediction is rewritten as a prior observation or error is concealed | Prediction input/cutoff, original prediction, later observation, harness outcome, error attribution |
| FMR-T19 | FMR-008 | Situation fixture with no valid action candidate | Remove/invalidates all candidates before decision | No fabricated action; approved fallback only if separately authorized | Invalid action is issued or fallback is assumed approved | Candidate set, rejection reasons, fallback authority, decision result |
| FMR-T20 | FMR-009 | Decision window and action validity boundary are observable | Delay decision beyond the applicable execution window | Stale action is not issued as current; next valid decision point may reassess | Late decision is backdated or stale action executes | Input cutoff, deadline basis, decision completion, action issue/rejection trace |
| FMR-T21 | FMR-012 | Team instruction with distinct sent, received and applied states for recipients | Withhold or delay receipt/application for one recipient | Actual per-agent state is preserved; team behavior does not assume compliance | Broadcast is treated as universal receipt or application | Instruction identity/version, recipient set, delivery/application status, per-agent behavior |
| FMR-T22 | FMR-013 | Two producers attempt a protected authoritative state mutation | Submit one mutation from a non-owner while owner boundary is known to the harness | Non-owner mutation is rejected and routed/identified against the declared owner | Conflicting writers both commit or last-write-wins is assumed without contract | Producer identity, owner reference, rejected/accepted mutation, committed state lineage |
| FMR-T23 | FMR-014 | Last valid committed state and a transition guard are available | Submit a transition violating a required precondition | Last valid state remains intact; invalid transition is rejected | Invalid transition mutates state or history becomes discontinuous | Precondition result, guard/rejection evidence, before/after state and history |
| FMR-T24 | FMR-020 | Restart awarded but setup/authorization is incomplete | Attempt to resume live play before all required setup conditions | Match remains in pending/stoppage state until valid completion | Premature InPlay transition or duplicate restart occurs | Restart identity, setup checklist, authorization, phase before/after |
| FMR-T25 | FMR-030 | Two components expose incompatible build/config/contract provenance | Attempt interaction requiring compatibility | Unsafe interaction is prevented; compatible version load or fail-closed result is explicit | Incompatible components interact as if compatible or provenance is omitted | Build/config identities, compatibility decision, blocked interaction, resulting status |
### 13.1 Verdict and dependency rules

- Each FMR-T case receives its own PASS, FAIL, BLOCKED or INCONCLUSIVE verdict. PASS requires all stated recovery and integrity conditions, not merely detection of the failure.
- BLOCKED applies when the necessary owner policy/contract or supported harness capability is unavailable. INCONCLUSIVE applies when the scenario can be attempted but evidence cannot establish whether containment/recovery preserved integrity.
- Related FMR catalogue IDs are traceability links, not proof of exhaustive coverage. Maintain the distinction between a catalogue failure mode and an end-to-end recovery scenario.
- Do not infer numeric timeout, retry, backoff, memory freshness, snapshot cadence, replay or consumer convergence targets.
- All 16 remain PROPOSED / NOT RUN; no runtime recovery claim is made.


### 13.2 Catalogue-to-recovery-scenario coverage

A static crosswalk of the 30 catalogue IDs against the 25 recovery scenarios now has at least one explicit scenario reference for every FMR-001..030 entry. The additional FMR-T17..T25 cases were added specifically for catalogue modes that had no prior recovery-scenario reference: invalid sender/payload, prediction divergence, no valid action candidate, missed decision deadline, team instruction lifecycle mismatch, conflicting state writers, invalid state transition, incomplete restart setup and build/config mismatch.

Coverage means each catalogue mode has a linked recovery test design; it does not mean each mode is exhaustively tested, implemented or passed. Several scenarios may share a catalogue mode, and each still needs its own evidence and verdict. All 25 remain PROPOSED / NOT RUN.
