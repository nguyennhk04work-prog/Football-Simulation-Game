# SESSION 03 — Prototype Verification Plan & Evidence Package v0.1

- Date: 2026-12-29
- Status: PROPOSED — TEST PLANNING ONLY
- Purpose: define how Session 03 specifications can be verified once owners provide contracts and a runnable prototype.
- No test has been executed by this document; no CI/runtime/build acceptance is claimed.

## 1. Verification objectives

The verification effort must establish, separately:
1. Information integrity: agents act only on permitted knowledge.
2. Decision integrity: assessment, prediction, decision and execution are distinguishable.
3. Team coordination integrity: sent/received/applied/executed are separately evidenced.
4. Match authority: only authoritative Simulation/Referee paths commit match state.
5. Rules correctness: decision is evaluated against the correct ruleset and evidence.
6. Event integrity: causality, duplicate handling, correction and replay are traceable.
7. Recovery integrity: failures are contained without inventing knowledge or state.
8. Presentation isolation: rendered output never becomes match authority.

## 2. Verification levels

| Level | Name | What it verifies | Typical evidence |
|---|---|---|---|
| V0 | Static specification review | IDs, definitions, ownership, traceability and contradiction checks | Review checklist, issue references |
| V1 | Unit/contract test | Isolated rule/decision/state boundary behavior | Test output, fixtures, assertions |
| V2 | Subsystem integration | Perception→Decision→Execution; Referee→State; event consumer paths | Correlated traces and state diffs |
| V3 | Match scenario | Multi-agent, match-phase, restart and incident interaction | Scenario replay, match event log |
| V4 | Determinism/replay | Reproduction within declared replay scope | Input bundle, environment/build metadata, replay comparison |
| V5 | Runtime/acceptance | Actual supported target and product acceptance | Build identity, runtime evidence, approved acceptance record |

Passing a lower level does not imply a higher level passed. Static review is not implementation evidence.

## 3. Test suite mapping

| Test suite | Source specification | Primary verification level | Required owners/dependencies |
|---|---|---|---|
| Perception positive/negative | AI Perception & Match AI Scenario Acceptance | V1–V3 | Session 02 contracts; Session 05 DNA semantics |
| Team AI coordination | AI Perception & Match AI Scenario Acceptance | V2–V3 | Session 02 event/state contracts |
| Referee law decisions | Referee Decision & Acceptance Spec | V1–V3 | Session 04 ruleset provenance; Session 02 evidence/state |
| Match Rules coverage | Match Rules Detailed Acceptance | V1–V3 | Session 02 clock/state; Session 04 competition rules |
| Event semantics and causality | Gameplay Event Semantics & Traceability | V1–V4 | Session 02 event contract |
| Adversarial cross-system | Adversarial & Cross-System Integrity Acceptance | V2–V4 | Sessions 02/04/05/07 |
| Failure/recovery | Failure Mode & Recovery Specification | V2–V5 | Sessions 01/02/04/05/07 |
| Replay integrity | Event semantics, adversarial and recovery specs | V3–V5 | Session 02 replay contract |

## 4. Required test fixture classes

A prototype test harness should support:
- controlled World State fixtures that are explicitly test-only;
- per-agent observation/knowledge snapshots;
- source provenance and simulated event/delivery time;
- controllable occlusion, orientation, distance and observation availability;
- message loss, delay, duplication, conflict and invalid sender;
- action acceptance/rejection/partial execution;
- controlled simultaneous and sequential incidents;
- ruleset identity/version/effective-date selection;
- candidate, confirmed, rejected and corrected event paths;
- consumer delay, duplication, reordering and missing predecessor;
- replay input capture and environment metadata;
- explicit failure injection and recovery-state inspection.

Test harness truth must never be exposed as player decision input unless the scenario explicitly models a permitted information channel.

## 5. Standard evidence bundle

Every executable test result should be packaged with:
1. Test ID and specification revision.
2. Test fixture/input identifier and checksum where supported.
3. Repository commit and build identifier.
4. Engine/runtime/platform configuration when relevant.
5. Ruleset/configuration version and effective date.
6. Initial authoritative Match State.
7. Harness-only World State reference.
8. Per-agent Agent Knowledge snapshots.
9. Observation/message/action/decision causal trace.
10. Logical domain event trace and state transitions.
11. Expected vs actual outcome.
12. Assertion results and failure classification.
13. Replay input/environment bundle where applicable.
14. Known limitations and unresolved dependencies.
15. Reviewer/acceptance authority and decision reference.

Do not include private or unrelated player information in test artifacts.

## 6. Pass/fail semantics

A test is PASS only when:
- all required assertions pass;
- forbidden-information and authority-boundary assertions pass;
- the evidence bundle is complete enough to reproduce or audit the result;
- no unresolved critical discrepancy is hidden by the final outcome.

A test is FAIL when any mandatory assertion fails, including a correct visible outcome produced through a forbidden information path.

A test is BLOCKED when a required contract, ruleset, fixture, build or owner decision is unavailable.

A test is NOT RUN when no execution evidence exists.

A test is INCONCLUSIVE when execution occurred but evidence cannot establish pass or fail.

These statuses apply to test executions, not merely to specification documents.

## 7. Defect severity proposal

| Severity | Definition | Examples |
|---|---|---|
| S0 Critical | Corrupts authoritative result or violates core information/authority boundary | Hidden-state AI advantage; duplicate score; unauthorized state writer |
| S1 High | Produces materially incorrect referee, possession, player availability or restart behavior | Incorrect offside decision; invalid restart; dismissal not reconciled |
| S2 Medium | Degrades team behavior, recoverability, traceability or replay without immediate result corruption | Stale teammate info; action failure not clearly attributed |
| S3 Low | Non-authoritative presentation/diagnostic issue with no gameplay mutation | Delayed animation; incomplete noncritical telemetry |
| Unknown | Impact not yet classifiable | Missing evidence or unclear causal trace |

Severity is a proposal; project-wide defect triage policy remains with Session 01.

 
### 7.1 Defect classification (proposed)

Severity describes impact; defect class describes the failed boundary. Do not infer severity from the subsystem name alone. A Presentation defect can be S0 if it mutates authoritative state; an AI defect can be S3 if it affects only non-authoritative diagnostics.

| Class | Meaning | Typical evidence to inspect |
|---|---|---|
| KNOWLEDGE_LEAKAGE | Agent receives unavailable, stale-as-current, private or harness-only information | Per-agent Knowledge snapshot, source/provenance, access path |
| PERCEPTION | Valid observable fact is missed, misclassified or assigned incorrect freshness | Observation input, visibility/occlusion context, perception output |
| ASSESSMENT_PREDICTION | Situation or future outcome is incorrectly inferred or uncertainty is lost | Assessment/prediction trace and later authoritative evidence |
| DECISION | Action/rule choice violates policy despite valid inputs | Candidate set, policy/ruleset context, selected decision |
| EXECUTION | Requested action is rejected, partial or physically different from claimed completion | Request/acknowledgement/execution/outcome chain |
| STATE_AUTHORITY | Unauthorized writer or invalid transition changes authoritative match state | Owner identity, pre/post state, transition cause |
| RULE_EVALUATION | Evidence, law, exception, identity or ruleset is evaluated incorrectly | Evidence set, ruleset provenance, decision rationale |
| EVENT_INTEGRITY | Duplicate, missing, delayed, reordered or misattributed event causes an invalid effect | Event lineage, causal links, consumer application history |
| CORRECTION_RECONCILIATION | Authorized correction is lost, duplicated, erased or not reconciled | Original/corrected decisions, state delta, consumer convergence |
| RECOVERY | Failure is not contained or recovery invents state/knowledge | Failure lifecycle, containment evidence, recovery before/after |
| REPLAY_REPRODUCIBILITY | Replay differs outside the declared guarantee or is judged against an unsupported guarantee | Inputs, build/config, checkpoint, declared replay scope |
| PRESENTATION_ISOLATION | Consumer/rendering feedback mutates gameplay or displays stale state as authoritative | Authoritative state reference, consumer projection/cursor |
| OBSERVABILITY | Required evidence is absent, contradictory or not attributable | Trace completeness, timestamps/provenance, evidence pointers |
| CONFIGURATION_COMPATIBILITY | Incompatible ruleset/build/contract configuration is accepted | Version/config identity and compatibility decision |

One defect may have multiple contributing classes. Record one primary class for triage and optional contributing classes; do not create duplicate defects for one causal failure chain unless independently actionable failures are demonstrated.

### 7.2 Required defect record

Every defect record should contain:
- unique defect reference and affected test/scenario/assertion IDs;
- primary class and contributing classes;
- severity S0–S3 or Unknown, with impact rationale;
- observed vs expected behavior and exact violated oracle;
- authoritative before/after state evidence, where state is involved;
- agent Knowledge and provenance evidence, where AI is involved;
- event/decision/action causal chain and relevant ruleset/configuration;
- reproduction fixture, commit/build/runtime identity and replay scope;
- containment/workaround status and affected scope;
- owner, triage decision, linked fix/change and regression tests;
- closure evidence and reviewer/acceptance authority.

If the evidence is insufficient to classify impact, use **Unknown** and keep the defect open for evidence gathering. Do not downgrade severity merely because a reproduction is intermittent or difficult.

### 7.3 Defect lifecycle and closure gates

Logical lifecycle: **OPEN → TRIAGED → CONTAINED (if required) → FIXED → REGRESSION_VERIFIED → CLOSED**. A defect may instead be **DEFERRED** or **ACCEPTED_RISK** only with an explicit authorized decision and scope. These are workflow labels, not a required issue-tracker state machine.

- **OPEN:** symptom and initial evidence recorded; severity may be Unknown.
- **TRIAGED:** primary class, impact, owner and priority/urgency are recorded.
- **CONTAINED:** unsafe effect is prevented or affected feature/scope is isolated; containment is not a fix.
- **FIXED:** change reference exists; this alone does not prove the defect is resolved.
- **REGRESSION_VERIFIED:** original failing assertion and relevant neighboring negative/regression cases pass on a named build/config with evidence.
- **CLOSED:** authorized reviewer accepts closure evidence.
- **DEFERRED / ACCEPTED_RISK:** explicit owner, rationale, residual impact and revisit condition are recorded.

A defect is not CLOSED solely because a code change merged, a test was skipped, a visible outcome looks correct, or the original scenario no longer reproduces without a controlled fixture.

## 8. Exit criteria for Session 03 prototype verification

The specification can move from design to prototype verification only when:
- Session 02 publishes the required Match State, event ownership, clock/causality and replay contracts;
- Session 04 identifies authoritative ruleset source/version and applicable competition options;
- Session 05 provides the approved Player DNA consumption semantics and missingness/provenance rules;
- Session 07 confirms the Presentation consumer boundary where relevant;
- Session 01 confirms scope, priority and acceptance authority;
- a build/fixture capable of capturing required evidence is available.

A subsystem may begin isolated tests earlier if its dependencies are not exercised and the limitation is recorded. Cross-system acceptance must wait for the relevant contracts.

## 9. What can proceed before dependencies arrive

- Static consistency review of all Session 03 documents.
- Test ID and requirement traceability maintenance.
- Authoring test fixtures at logical level.
- Negative test design for information and authority boundaries.
- Evidence bundle template preparation.
- Ruleset-independent referee pipeline tests.
- Logical duplicate/correction/replay acceptance criteria.
- Review of scenario wording for observable pass/fail conditions.

## 10. Current execution status

| Level | Status | Reason |
|---|---|---|
| V0 Static specification review | PARTIAL | Session 03 internal review ongoing; cross-session responses pending |
| V1 Unit/contract | NOT RUN | No implementation/build evidence in this workstream |
| V2 Subsystem integration | NOT RUN | Contracts and runnable integration fixture pending |
| V3 Match scenario | NOT RUN | Runtime scenario evidence pending |
| V4 Determinism/replay | NOT RUN | Approved replay contract and execution evidence pending |
| V5 Runtime/acceptance | NOT RUN | Build, target and acceptance authority evidence pending |

## 11. Status

PROPOSED — VERIFICATION PLAN ONLY. It does not certify implementation readiness, test completion, runtime correctness or production readiness.
