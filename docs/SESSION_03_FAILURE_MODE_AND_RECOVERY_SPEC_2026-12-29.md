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
