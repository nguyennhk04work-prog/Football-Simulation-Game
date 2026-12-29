# Session 03 — Cross-document Consistency Audit & Session 01 Handoff

- Date: 2026-12-29
- Status: PROPOSED — FOR SESSION 01 REVIEW
- Branch: `docs/session-03-referee-specification-draft-20261229`
- Scope: Session 03 specialist documentation only
- Canonical Project Control: unchanged

## 1. Executive result

The referee/match-rules acceptance package has been expanded and corrected against the IFAB 2026/27 material. This audit is a documentation consistency review, not implementation verification or owner approval.

Current deliverables on this branch:
1. `SESSION_03_REFEREE_DECISION_AND_ACCEPTANCE_SPEC_2026-12-29.md` — Referee Decision Specification v0.1.
2. `SESSION_03_MATCH_RULES_DETAILED_ACCEPTANCE_2026-12-29.md` — Detailed Acceptance v0.2, 75 proposed scenario definitions.

The two documents retain PROPOSED / NOT APPROVED status. No Unreal, runtime, CI, code or canonical Project Control changes are included.

## 1A. Additional independent deliverables completed

The following Session 03 documents were added after the initial referee-focused audit:
3. `SESSION_03_GAMEPLAY_EVENT_SEMANTICS_AND_TRACEABILITY_2026-12-29.md` — logical semantic classes, lifecycle vocabulary, authority boundaries, Agent Knowledge safety and event integrity rules. No physical schema/API is frozen.
4. `SESSION_03_AI_PERCEPTION_AND_MATCH_AI_SCENARIO_ACCEPTANCE_2026-12-29.md` — 12 Perception scenarios, 10 Team AI scenarios, 8 cross-scenario integrity tests, conceptual telemetry and acceptance gates. No tuning parameters are set.
6. `SESSION_03_DELIVERABLE_INDEX_AND_TRACEABILITY_2026-12-29.md` — consolidated source baseline, deliverable register, requirements traceability, status vocabulary and dependency boundary.

These close the documentation gap between the approved DOC-012 principles and the referee/match-rules acceptance package without waiting for Sessions 02/05. Shared state ownership, replay/clock contracts and approved Player DNA stage mapping remain explicitly open.

## 1B. Further independent work completed

7. `SESSION_03_ADVERSARIAL_CROSS_SYSTEM_INTEGRITY_ACCEPTANCE_2026-12-29.md` — adversarial negative and cross-system tests covering Agent Knowledge leakage, message trust/freshness, action lifecycle, concurrent referee incidents, idempotency, VAR correction and Presentation isolation.
8. `SESSION_03_MATCH_RULES_EVENT_STATE_TRACEABILITY_2026-12-29.md` — RULE-001..016 mapped to evidence, decision boundary, logical events, state effects and scenario families; includes transition guards and evidence completeness checklist.

These additions remain logical/test-design proposals. They do not close the Session 02/04/05/07/01 ownership dependencies.

## 1C. Failure and recovery work completed

9. `SESSION_03_FAILURE_MODE_AND_RECOVERY_SPEC_2026-12-29.md` — 30 logical failure modes across Perception, Memory, Communication, Decision, Execution, Team AI, Simulation, Referee, Match State, event consumers, replay, persistence and Presentation; includes containment/recovery policy and 16 recovery acceptance scenarios.

The specification deliberately leaves retries, timeouts, event delivery/ordering, persistence mechanism and match pause policy unresolved pending the owning sessions and prototype evidence.

## 1D. Prototype verification planning completed

10. `SESSION_03_PROTOTYPE_VERIFICATION_AND_EVIDENCE_PLAN_2026-12-29.md` — verification levels V0–V5, test-suite mapping, harness fixture requirements, standard evidence bundle, pass/fail/blocked semantics, defect severity proposal and prototype verification exit criteria. Current V1–V5 execution status is explicitly NOT RUN.

This plan separates static specification quality from executable test, integration, replay and runtime acceptance. It does not claim implementation readiness.

## 1E. Static consistency and coverage audit completed

11. `SESSION_03_DOCUMENTATION_CONSISTENCY_AND_COVERAGE_AUDIT_2026-12-29.md` — static review of the Session 03 deliverables, scenario ID counts/uniqueness and cross-document invariants. Static review only, not runtime verification.
12. `SESSION_03_CROSS_SYSTEM_INTERACTION_ACCEPTANCE_2026-12-29.md` — 12 integrated scenarios joining AI Perception/Decision/Execution, Possession, Referee, Match State, VAR correction, replay and Presentation. All are PROPOSED / NOT RUN.

## 1F. Integrated cross-system acceptance completed

12. `SESSION_03_CROSS_SYSTEM_INTERACTION_ACCEPTANCE_2026-12-29.md` adds XSYS-001..012 for pass/possession contests, tackle/foul evaluation, offside involvement, advantage, team pressing, goalkeeper claims, goal validation, penalty/retake, VAR correction, period-end ordering and replay/consumer resynchronization. The suite is logical test design only and leaves physical contracts with Sessions 02/04/05/07.

## 1G. Integrated fixture and event integrity work completed

13. `SESSION_03_INTEGRATED_TEST_FIXTURE_AND_EVENT_INTEGRITY_ACCEPTANCE_2026-12-29.md` — standard logical fixture/evidence record, before/after state assertions, and EVT-001..012 for duplicate delivery, delayed evidence, reordered notifications, stale consumers, correction lineage, replay, concurrent incidents and period-boundary conflicts. All cases remain PROPOSED / NOT RUN; no physical event, clock, delivery or replay guarantee is defined.

The Deliverable Index and traceability table now register S03-DOC-013 and the integrated fixture/event-integrity requirement family.

## 1H. Fixture, evidence and event integrity suites

The branch also contains three related specialist deliverables: S03-DOC-013 (Integrated Test Fixture & Evidence Bundle Standard), S03-DOC-014 (Event Delivery, Ordering & Correction Integrity Acceptance, EDI-001..012), and S03-DOC-015 (supplemental Integrated Test Fixture & Event Integrity Acceptance, EVT-001..012). They standardize logical fixture/evidence capture and test duplicate, delayed, reordered, stale, concurrent and corrected-event behavior. Their overlap is intentional but must be consolidated during cross-session review; none defines physical transport, event schema, clock, ordering guarantee or replay implementation. All remain PROPOSED / NOT RUN.

The branch also includes S03-DOC-016, `SESSION_03_SESSION_02_INTEGRATION_CONTRACT_REVIEW_CHECKLIST_2026-12-29.md`, a 19-question owner checklist for state authority, event causality/delivery, clock, replay, telemetry and harness testability. All items remain UNRESOLVED pending Session 02's sourced response; this checklist records questions, not answers or approvals.

The branch now includes S03-DOC-017, `SESSION_03_INTEGRATED_SCENARIO_CROSSWALK_AND_SUITE_CONSOLIDATION_2026-12-29.md`. It maps XSYS-001..012 to assertion families and Session 02 contract questions, analyzes EDI/EVT overlap, and proposes a source-of-truth hierarchy. It does not delete or supersede existing documents; consolidation remains subject to Session 01 and specialist owner review.

## 2. Consistency checks

| Check | Result | Notes |
|---|---|---|
| Simulation authority | CONSISTENT | Match Rules/Referee decisions resolve through authoritative simulation; Presentation is a consumer only. |
| Candidate vs confirmed | CONSISTENT | Candidate evidence is not itself a confirmed infringement, goal or state mutation. |
| Evidence provenance | CONSISTENT | Decision trace retains evidence source, timing and rule/ruleset provenance. |
| Match State ownership | DEPENDENCY OPEN | Physical ownership/event contracts require Session 02 review. |
| Rule version/provenance | DEPENDENCY OPEN | Competition identity, effective date and overrides require Session 04. |
| Player identity/availability | DEPENDENCY OPEN | Roster/player-data semantics require Session 05. |
| Presentation consumption/correction | DEPENDENCY OPEN | Presentation-facing event and correction behavior requires Session 07. |
| Competition-specific options | PROVISIONAL | VAR corner review and competition adjustments remain configuration-gated. |
| Test status | NOT EXECUTED | All scenarios are test definitions only; no PASS claim. |

## 3. IFAB 2026/27 corrections incorporated

The acceptance draft was amended to include:
- More complete 10-second substitution-exit consequences: outgoing player must still leave; substitute entry is delayed until the first stoppage after one minute of running time following restart; substitution cannot be cancelled or substitute changed; injury/safety exceptions and near-boundary treatment are represented.
- Off-field injury assessment: player leaves and remains off for one minute of running time after play restarts; this is distinct from a substitution and must not corrupt substitution counts.
- VAR option for a clearly incorrect corner award, only where the competition has opted in and review can be completed immediately without delaying the restart.
- VAR review coverage for clearly incorrect second-yellow dismissals and mistaken identity.

These are tied to IFAB 2026/27 effective-date rules. Competitions starting before 1 July 2026 may implement changes earlier; the actual competition ruleset remains the source of effective applicability.

## 4. Scenario coverage

The detailed acceptance document now contains 75 proposed scenarios across:
- Match Clock: 6
- Ball In/Out: 6
- Cards: 8
- Free Kicks: 6
- Throw-ins: 6
- Corner/Goal Kick: 8
- Kick-off: 5
- Substitution and injury exit/return: 9
- Abandonment: 6
- Referee Positioning: 6
- Advantage: 6
- VAR additions: 3

Earlier OFF/FOU/GOAL/PEN/VAR scenario sets and interaction tests remain included as separate coverage families. The count of 75 refers to the detailed acceptance expansion table, not every scenario across every earlier document combined.

## 5. Cross-session review status

| Issue | Owner requested | Current GitHub state | Required next action |
|---|---|---|---|
| #114 Architecture contracts for Perception, Match AI and Referee | Session 02 | OPEN; no response/comments observed | Obtain authoritative ownership, event/clock/replay contracts and mark each answer by status/source. |
| #115 Player DNA consumption boundaries across AI stages | Session 05 | OPEN; no response/comments observed | Obtain approved/proposed/unresolved DNA-to-stage mapping; preserve DEC-027 boundary. |

Session 04, Session 07 and Session 01 dependencies remain open as listed in the detailed acceptance document.

## 5A. Branch hygiene verification

Compared with `docs/project-control-master-handoff-20261226`, this draft branch is **DIVERGED** at the latest comparison. Exact ahead/behind counts are deliberately not frozen here because the canonical branch may advance; re-run comparison immediately before any PR/merge. The four checked baseline files DOC-012, DOC-002, DOC-003 and QLDA-002 have identical blob SHAs between the draft branch and canonical Project Control branch. This does not establish that every inherited file is current.

**Merge instruction:** do not merge this branch directly. Before any PR/merge, refresh/rebase or cherry-pick the seventeen Session 03 Markdown documents onto the current canonical branch, then re-run conflict and source-baseline checks. This handoff makes no rebase or canonical mutation.

## 6. Known limits and risks

1. The exact physical event names, payloads, ordering guarantees and state owners are not approved here.
2. The referee evidence model does not set numeric spatial/temporal tolerances or perception coefficients.
3. Ruleset-specific choices (VAR scope, competition format, substitution rules, abandonment/result policy) must not be treated as universal defaults.
4. Some 2026/27 protocols need target-competition applicability review; this document is not a substitute for selecting the actual competition ruleset.
5. No scenario has been run in an automated harness, CI, Unreal or runtime.
6. The logical event semantics proposal is now present on this branch. Reconciliation with Session 02's authoritative physical event/state contract remains pending; do not treat the logical names as approved event IDs or API schema.

## 7. Recommended Session 01 decision

Request Session 01 to:
- Review this package as specialist Draft material.
- Confirm whether the 2026/27 rule baseline matches the project's intended competition model.
- Assign/confirm the competition ruleset authority and effective-date policy.
- Route Issues #114 and #115 to Sessions 02 and 05 for response.
- Decide whether a formal review PR should be opened after the dependent workstreams respond.

No merge to the canonical branch is requested by this document. No approval is implied.

## 8. Status

**PROPOSED — FOR SESSION 01 REVIEW.** The specialist package, including the integrated XSYS acceptance suite, fixture/evidence standard, EDI suite and supplemental EVT suite, is documented on this draft branch. Canonical Project Control remains unchanged. Implementation and acceptance evidence are still outstanding.


## 1G. Fixture/evidence and event-integrity suites completed

13. `SESSION_03_INTEGRATED_TEST_FIXTURE_AND_EVIDENCE_BUNDLE_STANDARD_2026-12-29.md` — logical fixture manifest, execution phases, evidence bundle, assertion catalogue and result vocabulary. It separates harness-only World State from per-agent Agent Knowledge and explicitly avoids physical schema/API commitments.
14. `SESSION_03_EVENT_DELIVERY_ORDERING_CORRECTION_ACCEPTANCE_2026-12-29.md` — EDI-001..012 covering duplicate observation/notification, delayed historical evidence, reordered notifications, missing predecessors, stale consumer snapshots, corrections arriving before/after originals, concurrent incidents and replay integrity.

The Deliverable Index and traceability matrix now register S03-DOC-013 and S03-DOC-014. All new suites remain PROPOSED / NOT RUN. They do not promise exactly-once transport, global total ordering, retry policy, transaction semantics or cross-platform deterministic lockstep. Session 02 must map the logical assertions to approved contracts before executable acceptance; Session 04 supplies ruleset fixtures; Session 07 supplies consumer reconciliation behavior.


## 1H. Session 02 integration checklist completed

15. `SESSION_03_SESSION_02_INTEGRATION_CONTRACT_REVIEW_CHECKLIST_2026-12-29.md` — nineteen focused questions covering state authority, Agent Knowledge isolation, action lifecycle, event causality/delivery, clock/reference moments, correction lineage, replay guarantees and testability. Every item remains UNRESOLVED in this handoff until Session 02 supplies a source-backed response; this does not assert that no contract exists elsewhere.

The Deliverable Index registers S03-DOC-015. The checklist is a routing aid for Session 02, not a competing architecture decision or physical schema proposal.
