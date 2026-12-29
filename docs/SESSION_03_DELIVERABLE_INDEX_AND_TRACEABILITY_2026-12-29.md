# SESSION 03 — Deliverable Index & Requirements Traceability v0.1

- Date: 2026-12-29
- Status: PROPOSED — WORKSTREAM INDEX
- Branch: `docs/session-03-referee-specification-draft-20261229`
- Canonical Project Control: unchanged.

## 1. Purpose

Provide one navigation and traceability point for Session 03 deliverables. This index distinguishes approved principles, proposed logical contracts, test definitions, dependencies and evidence that does not yet exist.

## 2. Source baseline

| Source | Current status | Session 03 use |
|---|---|---|
| DEC-021 / DOC-012 v1.0.1 | Approved principles; algorithms/parameters pending prototype | Perception-limited AI and explainable error model |
| DOC-002 v1.0.2 | Baseline proposal with decision-specific status | Match simulation, Team AI, rules and presentation separation |
| DOC-003 v1.0.3 | Approved architecture principles; prototype validation pending | Simulation-first, engine boundary, testability |
| DEC-018 / DEC-019 / DEC-020 | Approved decisions | PSCIS layers, nine DNA groups, contextual traits |
| DEC-027 | Approved unresolved-overlap guard | Do not independently score ATTR_TECH_02 and ATTR_BALL_01 absent discriminant evidence |
| DEC-028 | Approved physical direction; production robustness pending | Ball collision context; not a referee ruling by itself |

## 3. Session 03 deliverable register

| ID | Document | Purpose | Status |
|---|---|---|---|
| S03-DOC-001 | `SESSION_03_AI_PERCEPTION_AND_MATCH_AI_SCENARIO_ACCEPTANCE_2026-12-29.md` | 12 Perception + 10 Team AI + 8 integrity scenarios | PROPOSED |
| S03-DOC-002 | `SESSION_03_GAMEPLAY_EVENT_SEMANTICS_AND_TRACEABILITY_2026-12-29.md` | Logical event classes, lifecycle, authority and traceability | PROPOSED |
| S03-DOC-003 | `SESSION_03_REFEREE_DECISION_AND_ACCEPTANCE_SPEC_2026-12-29.md` | Five-layer referee decision model; Offside/Foul/Goal/Penalty/VAR | PROPOSED |
| S03-DOC-004 | `SESSION_03_MATCH_RULES_DETAILED_ACCEPTANCE_2026-12-29.md` | Detailed match-rule scenario acceptance; 75 expanded scenarios | PROPOSED |
| S03-DOC-005 | `SESSION_03_CROSS_DOCUMENT_AUDIT_AND_SESSION_01_HANDOFF_2026-12-29.md` | Consistency audit and owner handoff | PROPOSED |
| S03-DOC-006 | `SESSION_03_DELIVERABLE_INDEX_AND_TRACEABILITY_2026-12-29.md` | This index | PROPOSED |
| S03-DOC-007 | `SESSION_03_ADVERSARIAL_CROSS_SYSTEM_INTEGRITY_ACCEPTANCE_2026-12-29.md` | 10 AI adversarial + 6 action/team + 10 referee/match + 3 presentation isolation tests; 12 cross-system gates | PROPOSED |
| S03-DOC-008 | `SESSION_03_MATCH_RULES_EVENT_STATE_TRACEABILITY_2026-12-29.md` | RULE-001..016 evidence/decision/event/state traceability and transition guards | PROPOSED |
| S03-DOC-009 | `SESSION_03_FAILURE_MODE_AND_RECOVERY_SPEC_2026-12-29.md` | 30 failure modes with logical assertion records, 25 recovery acceptance scenarios with per-case assertions, subsystem recovery policies and unresolved operational parameters | PROPOSED |
| S03-DOC-010 | `SESSION_03_PROTOTYPE_VERIFICATION_AND_EVIDENCE_PLAN_2026-12-29.md` | V0–V5 verification levels, test suite mapping, evidence bundle, pass/fail semantics and prototype exit criteria | PROPOSED |
| S03-DOC-011 | `SESSION_03_DOCUMENTATION_CONSISTENCY_AND_COVERAGE_AUDIT_2026-12-29.md` | Static review of deliverable inventory, scenario-ID uniqueness/counts, cross-document invariants and branch hygiene | PROPOSED |
| S03-DOC-012 | `SESSION_03_CROSS_SYSTEM_INTERACTION_ACCEPTANCE_2026-12-29.md` | 12 integrated AI–Possession–Referee–Match State–Presentation scenarios with per-case assertion records | PROPOSED |
| S03-DOC-013 | `SESSION_03_INTEGRATED_TEST_FIXTURE_AND_EVIDENCE_BUNDLE_STANDARD_2026-12-29.md` | Logical fixture manifest, execution phases, assertion catalogue and evidence bundle template | PROPOSED |
| S03-DOC-014 | `SESSION_03_EVENT_DELIVERY_ORDERING_CORRECTION_ACCEPTANCE_2026-12-29.md` | 12 logical tests plus per-case assertion records for duplicate, delayed, reordered, stale, concurrent and corrected event delivery/replay | PROPOSED |
| S03-DOC-015 | `SESSION_03_INTEGRATED_TEST_FIXTURE_AND_EVENT_INTEGRITY_ACCEPTANCE_2026-12-29.md` | Supplemental before/after state assertions and EVT-001..012; EINT-01/02 (cross-suite logical invariants) per-case integrated fixture/event integrity assertion records | PROPOSED |
| S03-DOC-016 | `SESSION_03_SESSION_02_INTEGRATION_CONTRACT_REVIEW_CHECKLIST_2026-12-29.md` | 19 owner-review questions plus sourced response/closure protocol for Session 02 state, event, clock, replay and testability contracts | PROPOSED |
| S03-DOC-017 | `SESSION_03_INTEGRATED_SCENARIO_CROSSWALK_AND_SUITE_CONSOLIDATION_2026-12-29.md` | XSYS-to-assertion-to-contract crosswalk; EDI/EVT overlap analysis and proposed suite hierarchy | PROPOSED |
| S03-DOC-018 | `SESSION_03_STATE_TRANSITION_ASSERTION_ORACLE_MATRIX_2026-12-29.md` | Before/after state-transition oracles, allowed/protected deltas, negative mutation catalogue and evidence requirements | PROPOSED |
| S03-DOC-019 | `SESSION_03_IFAB_2026_27_SOURCE_TO_SCENARIO_CROSSWALK_2026-12-29.md` | Row-level IFAB 2026/27 Law/protocol mapping and applicability classification for all 75 Match Rules scenarios | PROPOSED |

## 4. Requirements traceability

| Requirement family | Source principle | Design/specification coverage | Scenario/evidence coverage | Remaining dependency |
|---|---|---|---|---|
| Agent Knowledge boundary | DEC-021 / DOC-012 | AI Scenario §2; Event Semantics §9 | PER-001, 004–007; INT-AI-001/002/003/006 | Session 02 state/data access boundary |
| Scan and visibility | DOC-012 | AI Scenario §2–4 | PER-001..004 | Prototype visibility model and tuning |
| Memory/freshness | DOC-012 | AI Scenario §2, §4 | PER-005, PER-007; INT-AI-002 | Session 02 clock and memory ownership |
| Teammate communication | DOC-012 | AI Scenario §4, §6; Event Semantics §9 | PER-006/007; INT-AI-003/007 | Session 02 channel/ordering contract |
| Prediction uncertainty | DOC-012 | AI Scenario §2, §4 | PER-008 | Prototype prediction model |
| Decision vs execution | DOC-012 / DOC-002 | AI Scenario §2; Event Semantics §4 | PER-009; INT-AI-004 | Session 02 action ownership/events |
| Player DNA stage boundaries | DEC-019 / DEC-021 / DEC-027 | AI Scenario §4 PER-010; cross-review issue #115 | Controlled abstract test only | Session 05 mapping |
| Manager Tactics boundary | DOC-002 / DEC-021 | AI Scenario §4 PER-011 | Controlled tactics pair | Tactical domain contract/owner review |
| Team coordination | DOC-002 / DOC-012 | AI Scenario §5 | TEAM-001..010; INT-AI-005 | Session 02 state/event contract |
| Match clock and replay | DOC-003 | Event Semantics §6/8; AI Scenario §4 PER-009/012 | PER-009/012; INT-AI-007 | Session 02 authoritative clock/replay |
| Physical interaction vs foul | DEC-028 / DOC-002 | Event Semantics §5.1; Referee Spec | FOU family; collision/foul distinctions | Physical evidence contract, Session 02 |
| Offside | Laws baseline; Referee Spec | Referee Spec Offside section | OFF family | Session 02 timestamp/spatial evidence; Session 04 ruleset |
| Goal validation | Laws baseline; Referee Spec | Referee Spec Goal section | GOAL family | Session 02 ball/goal-line event; Session 04 ruleset |
| Penalty and restart | Laws baseline; Referee Spec | Referee Spec Penalty section; Event Semantics §5.6 | PEN family; restart acceptance | Session 02 Match State; Session 04 ruleset |
| VAR/correction | Laws baseline; Referee Spec | Referee Spec VAR section; Event Semantics §8 | VAR-001..013 (011..013 supplemental) | Session 01 scope, Session 04 competition option, Session 07 presentation |
| Cards/discipline | Laws baseline | Detailed Acceptance §4 | CARD-001..008 | Session 04 competition policy; Session 02 state |
| Clock/ball/restarts | Laws baseline | Detailed Acceptance §§2–3, 6–8 | CLK/BAL/FK/TI/CG/KO | Session 02 clock and state ownership |
| Substitutions/injury | Laws baseline | Detailed Acceptance §9 | SUB-001..009 | Session 04 competition configuration; Session 05 player availability |
| Abandonment/result | Laws baseline | Detailed Acceptance §10 | ABN-001..006 | Session 01 product policy; Session 04 competition rules |
| Referee positioning | Laws baseline | Detailed Acceptance §11 | REF-POS-001..006 | Prototype sensing/camera-independent referee evidence model |
| Presentation boundary | DEC-003 / DOC-003 | Event Semantics §§2, 7, 10 | INT-AI-006; VAR/replay scenarios | Session 07 consumption contract |
| Adversarial information/authority integrity | DEC-021 / DOC-012 / DOC-003 | Adversarial Acceptance §§3–7; Event Semantics integrity rules | ADV-AI-001..010; ADV-ACT-001..006; ADV-REF-001..010; ADV-PRES-001..003 | Sessions 02/04/05/07 |
| Integrated cross-system behavior | DEC-021 / DOC-012 / DOC-002 / DOC-003 | Cross-System Interaction Acceptance §§2–4 | XSYS-001..012 | Sessions 02/04/05/07; Session 01 review |
| Integrated fixture and evidence quality | DOC-003 / Session 03 acceptance suites | Integrated Test Fixture & Evidence Bundle Standard §§2–7 | STATE/KNOW/AI/REF/EVT/PRES/REP assertions | Session 02 contract mapping; Session 01 adoption |
| Event delivery/order/correction integrity | DOC-003 / Event Semantics / XSYS | Event Delivery, Ordering & Correction Acceptance §§1–7 | EDI-001..012 | Sessions 02/04/07; Session 01 review |
| Failure containment and recovery | DOC-003 / DOC-012 | Failure Mode & Recovery §§2–9 | FMR-001..030; FMR-T01..T25 | Sessions 01/02/04/05/07 |
| Verification evidence quality | Project Control status vocabulary; DOC-003 | Prototype Verification Plan §§2–10 | V0–V5 evidence and exit criteria | Session 01 acceptance authority; subsystem owners |
| Session 02 integration contract review | DEC-003 / DOC-003; Issues #114; Session 03 acceptance dependencies | Session 02 Integration Contract Review Checklist §§2–7 | S02-S03-01..19 | Session 02 owner response with source/decision references |
| Integrated scenario crosswalk and suite consolidation | DEC-021 / DOC-003; XSYS, EDI and fixture suites | Integrated Scenario Crosswalk §§2–7 | XSYS-001..012 → assertion families → S02-S03-01..19; EDI/EVT overlap map | Session 01 hierarchy review; Sessions 02/04/05/07 owner confirmation |
| Cross-document consistency | Session 03 deliverable set | Documentation Consistency Audit §§2–8 | Unique scenario ID checks; invariant and dependency review | Session 01 and specialist owner review |
| State transition assertion oracles | DOC-003 / DOC-002; S03-DOC-008/013/015 | State Transition Assertion Oracle Matrix §§2–10 | Domain transition matrix; NEG-01..12; allowed/protected state delta and evidence record | Session 02 state ownership/clock/event contracts; Sessions 04/05/07 rule, player and consumer semantics |
| Integrated fixture and event integrity | DEC-003 / DOC-003; logical event lifecycle proposal | Integrated Test Fixture & Event Integrity Acceptance §§2–9 | XSYS fixture record; EVT-001..012; state-before/after and correction lineage assertions | Sessions 02/04/05/07; Session 01 review; executable harness evidence |

| Failure containment/recovery assertion completeness | DOC-003 / Failure Mode & Recovery §3–8 | Failure Mode & Recovery §12; recovery policy and observability requirements | FMR-001..030 individual detection/containment/recovery/integrity oracles; FMR-T01..T25 recovery scenarios | Session 02 state/event/replay; Sessions 04/05/07 competition, player and consumer semantics; implementation evidence |

| State Transition Oracle Matrix — RULE-016 referee evidence | RULE-016; REF-POS-001..006 | State Transition Oracle Matrix §4, §7.1 | Authorized observer/technology channels, occlusion, evidence provenance and conflict handling | Session 02 evidence/observation contract; Session 04 competition enablement; perception validation |

| Explicit Match Rules oracle crosswalk | RULE-001..016 | State Transition Oracle Matrix §7.2 | One explicit mapping per rule group; offside, foul, penalty and restart subtype oracles | Session 04 ruleset applicability; Session 02 state/clock authority |

## 5. Event semantic lifecycle

`Evidence/Observation → Candidate → Detection → Evaluation → Decision → Authoritative Commit → Consumer Notification → Outcome Verification`

Not every domain uses every stage. A command/request or telemetry record is not a committed fact. Corrections create a new effective decision with lineage.

## 6. Acceptance status vocabulary

- **DEFINED:** requirement/scenario authored.
- **REVIEW_PENDING:** requires specialist or owner review.
- **IMPLEMENTED:** code exists; requires exact repository/commit evidence.
- **CI_PASS:** automated check passed on a named commit/run.
- **RUNTIME_PASS:** observed runtime behavior passed a defined test.
- **ACCEPTED:** authorized owner accepted the requirement and evidence.

Current Session 03 scenario packages are **DEFINED / REVIEW_PENDING**. This index does not claim implementation, CI, runtime or acceptance.

## 7. Blocking vs non-blocking work

### Can continue independently
- Expand qualitative scenario edge cases without tuning values.
- Improve requirement traceability and test record templates.
- Add negative tests for information leakage, candidate/confirmed confusion, request/execution confusion, duplicate mutation and correction lineage.
- Clarify rule decision rationale and evidence categories without choosing physical schema.
- Prepare competition configuration checklist without selecting the actual competition.
- Prepare telemetry semantics without freezing field types/IDs.
- Refine recovery/failure acceptance and prototype evidence templates.
- Expand logical duplicate/delay/reorder/correction tests without defining transport guarantees.
- Run static cross-document ID, status and reference consistency checks.

### Must remain open pending other owners
- Shared WorldState/MatchState/AgentKnowledge ownership and physical event contract — Session 02.
- Authoritative simulation clock, event ordering and replay guarantee — Session 02.
- Player DNA-to-stage mapping and missingness contract — Session 05.
- Competition rule source/version/effective date and optional rules — Session 04.
- Presentation event consumption/correction behavior — Session 07.
- VAR scope and game/competition policy — Session 01.

## 8. No-go constraints

- Do not merge draft into canonical branch without review/approval.
- Do not set perception scan rates, ranges, memory decay, confidence cutoffs or decision weights.
- Do not mint Player DNA sub-attributes, units, scales, scores or OVR weights.
- Do not freeze event IDs, serialized payloads, API, clock or ordering.
- Do not mark scenarios PASS without execution evidence.
- Do not use referee/global ground truth as player Agent Knowledge.
- Do not let Presentation determine match outcomes.

## 9. Status

PROPOSED — WORKSTREAM INDEX. It is a navigation/traceability aid, not an approval record or replacement for source decisions.

### Additional traceability supplement — IFAB 2026/27 amendments

| Requirement/source family | Scenario/assertion coverage | Status | Owner dependency |
|---|---|---|---|
| IFAB 2026/27 Law Changes (July 2026) and Circular No. 32 | LAW26-27-001..019 in Match Rules Detailed Acceptance §21 | PROPOSED / NOT RUN | Session 04 ruleset provenance; Session 01 competition policy; Session 02 state/clock ownership |

The 19 amendment-specific assertions are supplemental to the 75-case Match Rules suite and are not included in its 75 count. Classification distinguishes baseline law, conditional format, competition option, future effective date and trial-only matters. No approval or execution is implied.



| Law 12 disciplinary amendments and exact penalty outcomes | LAW26-27-005..008, LAW26-27-014 in Match Rules Detailed Acceptance §21 | PROPOSED / NOT RUN | Session 04 law provenance; Session 02 event/state authority |



| Full 2026/27 amendments, including 28 April 2026 additional changes | LAW26-27-001..019 in Match Rules Detailed Acceptance §21 | PROPOSED / NOT RUN | Session 04 law provenance; Session 01 competition policy; Session 02 state/clock authority |


## 10. IFAB 2026/27 source-to-scenario crosswalk

S03-DOC-019 maps 75/75 Match Rules scenario IDs to their primary IFAB Law/protocol family and separates baseline law, referee discretion, competition configuration, official guidance, technology/VAR options and system-integrity checks. It corrects the default minimum-player framing to Law 3's seven-player baseline plus sourced IFAB-permitted category modifications; the explicit Law 3 exclusions for temporary dismissals and one-minute periods under the two named protocols are applied narrowly, and records the 2026/27 countdown, substitution, injury, referee-positioning and VAR applicability boundaries. The mapping is PROPOSED / NOT LEGAL APPROVAL / NOT RUN; Session 04 must confirm the selected competition ruleset and effective date.


| Match Rules PASS-oracle strengthening | 70 of 75 initial scenario PASS statements strengthened; 9 additional concise oracles clarified in the latest pass | S03-DOC-004 scenario records | PASS criteria bind to observable evidence, authoritative state transitions, negative behavior and replay/idempotency where relevant | PROPOSED / NOT RUN |


| Detailed-suite scope reconciliation | 75/75 unique detailed scenario IDs; 75/75 crosswalk rows; 16/16 RULE groups mapped | S03-DOC-008 §7.2; S03-DOC-019 §7; S03-DOC-011 §8AC | Explicitly distinguishes the 75-case expanded supplement from core GOAL/OFF/FOU/PEN/VAR scenarios and the 19 amendment assertions | PROPOSED / STATIC CHECK ONLY; NOT RUN |


| PASS-oracle follow-up | 9 additional concise scenario oracles strengthened: BAL-002, CARD-004/005/008, FK-003, TI-006, CG-001/004, KO-002 | S03-DOC-004 | Evidence and state-effect specificity improved without introducing numeric tolerances or physical contracts | PROPOSED / NOT RUN |


| Current package cross-reference and scenario lint | 19/19 document rows resolve to existing files; 75/75 Match Rules scenarios retain all eight required fields with no blank Expected/Forbidden/PASS | S03-DOC-011 §8AE | Filename cross-references and structural oracle fields checked; semantic/legal correctness remains owner- and runtime-dependent | PROPOSED / STATIC CHECK ONLY; NOT RUN |


| S03-DOC-020 | Final Progress Report & Session 01 Handoff | `SESSION_03_FINAL_PROGRESS_AND_SESSION_01_HANDOFF_2026-12-29.md` | Consolidated completion scope, 19-document inventory, static audit results, cross-session blockers, branch divergence and explicit Session 01 action list | PROPOSED / HANDOFF |
