# Session 03 — Cross-document Consistency Audit & Session 01 Handoff

- Date: 2026-12-29
- Status: PROPOSED — FOR SESSION 01 REVIEW
- Branch: `docs/session-03-referee-specification-draft-20261229`
- Scope: Session 03 specialist documentation only
- Canonical Project Control: unchanged

## 1. Executive result and current deliverable inventory

The Session 03 draft package now contains **19 registered Markdown deliverables**. It covers AI Perception/Team AI, gameplay event semantics, Referee and Match Rules, adversarial integrity, state traceability, failure/recovery, prototype verification, integrated XSYS scenarios, fixture/evidence standards, EDI/EVT event-integrity suites, Session 02 contract questions and cross-suite consolidation.

The current inventory is maintained in the Deliverable Index (S03-DOC-006). The additional crosswalk (S03-DOC-017) proposes:
- S03-DOC-013 as the reusable fixture/evidence standard;
- S03-DOC-014 EDI-001..012 as the primary event delivery/order/correction suite;
- S03-DOC-015 EVT-001..012 as a supplemental cross-system state-assertion overlay;
- S03-DOC-012 XSYS-001..012 as end-to-end football interaction scenarios.

This is a proposed documentation hierarchy only. No existing document has been deleted or silently superseded. Any consolidation/retirement requires Session 01 and relevant specialist-owner review.

All Session 03 deliverables remain PROPOSED unless an individual source decision explicitly states otherwise. Scenario definitions are NOT RUN; no implementation, CI, Unreal, runtime or acceptance result is claimed.

### 1A. Cross-session ownership and boundaries

- Session 02 owns authoritative state/event/clock/replay contracts. The 19-question checklist S03-DOC-016 remains UNRESOLVED until answers cite an owner document/decision and version.
- Session 04 owns ruleset identity, effective applicability and competition options.
- Session 05 owns player identity/availability and Player DNA semantics; DEC-027 remains in force.
- Session 07 owns Presentation consumer and correction/resynchronization behavior. Presentation does not gain gameplay authority.
- Session 01 owns Project Control coordination and any required product-level decisions.

### 1B. Integrated test and evidence status

- XSYS-001..012 tests integrated AI, possession, referee, match-state, VAR and presentation boundaries.
- S03-DOC-013 defines a reusable logical fixture and evidence bundle without freezing physical schema.
- EDI-001..012 covers duplicate, delayed, reordered, gap, stale-consumer, correction and replay conditions.
- EVT-001..012 supplies supplemental state-before/after and cross-system integrity assertions.
- S03-DOC-017 maps XSYS to assertion families and Session 02 questions, and documents EDI/EVT overlap.

The overlapping fixture/event coverage is deliberately retained pending review. Duplicate tests should not be executed as independent coverage unless their assertion oracle or failure mode is distinct. S03-DOC-018 adds state-transition assertion oracles and explicit negative mutation cases without freezing physical contracts.

### 1C. Verification boundary

Static documentation review and heading-ID scans do not prove runtime correctness. PASS requires executable test evidence under a declared supported configuration. No physical event schema, state ownership, delivery guarantee, total ordering, clock representation, replay guarantee, numeric AI parameter or production threshold is approved by this handoff.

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


## 1I. State-transition assertion oracles completed

18. `SESSION_03_STATE_TRANSITION_ASSERTION_ORACLE_MATRIX_2026-12-29.md` — explicit logical preconditions, allowed state deltas, protected dimensions, causal evidence and before/after oracles across match phase, ball status, possession/control, score, incidents, discipline, restart, substitutions, match lifecycle, VAR correction, consumers and replay. It adds NEG-01..12 for candidate leakage, authority spoofing, intent-as-outcome, duplicate/over-deduplication, temporal rewrite, unknown coercion, unjustified side effects, correction erasure/double correction, presentation feedback and Agent Knowledge contamination.

The matrix is a test-design aid, not an implementation contract. Where Session 02 state ownership/clock/event semantics or Session 04/05/07 domain contracts are unresolved, cross-system acceptance remains BLOCKED. All oracles remain PROPOSED / NOT RUN. The Deliverable Index and static audit now register S03-DOC-018.

## 1J. Defect triage and closure evidence refinement

S03-DOC-010 now supplements its S0–S3/Unknown severity proposal with a defect-class taxonomy covering Knowledge leakage, Perception, Assessment/Prediction, Decision, Execution, State Authority, Rule Evaluation, Event Integrity, Correction Reconciliation, Recovery, Replay, Presentation Isolation, Observability and Configuration Compatibility. It adds a required defect record and closure gates distinguishing FIXED from REGRESSION_VERIFIED and CLOSED.

These are proposed Session 03 verification conventions. Project-wide triage priority, issue workflow and risk acceptance remain subject to Session 01 authority. No project defect has been triaged, fixed or closed by this documentation update.


## 1K. Structured ID-marker and range scan

The static documentation audit was extended beyond heading-only checks. A syntax-based scan of the 18 registered deliverables at that historical checkpoint recognized 356 ID-marker occurrences across headings, table first cells and structured list items, representing 293 distinct ID strings. It expanded 111 range expressions while preserving each source family's digit width; every expanded member had a matching marker somewhere in the package.

This does not establish 293 authoritative definitions or prove unique ownership: repeated markers include index, traceability and crosswalk references. The audit explicitly records this limitation and recommends a family-aware registry separating canonical definition locations from references and aliases. No ID was renamed, retired or reassigned. The updated static audit remains PROPOSED and does not claim semantic, CI, runtime or specialist acceptance.


## 1L. Referee scenario range reconciliation

Cross-document review found and corrected two stale ranges in the Referee Decision & Acceptance rule-coverage table: RULE-013 now includes SUB-009, and RULE-015 now includes VAR-011..013. The supplemental VAR cases are explicitly distinguished from the base VAR family and remain subject to competition-option/effective-date applicability. The Detailed Match Rules Acceptance total was independently recounted as 75 unique scenario headings and remains unchanged.

This is a documentation/traceability correction only. It does not approve competition policy, activate optional laws, or claim scenario execution or acceptance. The detailed audit is recorded in S03-DOC-011 §8E.


## 1M. Assertion observability and verdict-completeness gate

A static review of the fixture standard and representative EDI/EVT/XSYS/state-transition suites found that expected/forbidden outcomes and evidence categories are generally present, but individual assertions do not consistently state separately evaluable PASS, FAIL, BLOCKED and INCONCLUSIVE conditions or a concrete observation path. S03-DOC-013 §6A now proposes a per-assertion completeness gate and conjunctive scenario verdict rules.

This closes an independent documentation gap at the standard level only. A full row-by-row audit of all scenario assertions remains open; no case is thereby certified complete or executed. Concrete observation paths remain subject to Session 02/04/05/07 owner contracts. The detailed static finding and limitations are recorded in S03-DOC-011 §8F.


## 1N. Row-by-row EDI / EVT / XSYS assertion audit

A static review has now covered all 36 integrated cases individually: EDI-001..012, EVT-001..012 and XSYS-001..012. All 36 contain useful scenario setup/stimulus and expected/forbidden behavior plus at least one evidence/telemetry category. None can yet be labelled fully §6A-complete: each still needs explicit per-assertion PASS/FAIL/BLOCKED/INCONCLUSIVE conditions and a concrete observation reference. The detailed case-by-case gap register and owner dependencies are in S03-DOC-011 §8G.

This is a documentation completeness finding, not a finding that the scenarios are invalid and not a test execution result. Cross-system acceptance remains BLOCKED where Session 02/04/05/07 contracts are required; XSYS-010 also depends on Session 01 review scope. No physical schema, runtime field path or numerical threshold was invented.



## 1O. AI scenario assertion observability audit

A static §6A review has covered PER-001..012, TEAM-001..010 and INT-AI-001..008 (30/30). PER cases have comparatively strong expected/failure/evidence structure but still lack fully separated verdict conditions and stable observation references. TEAM cases are compact qualitative statements without scenario-local evidence/verdict records. INT-AI cases define integrity intent but need controlled fixtures and explicit evidence/oracles. Detailed findings are in S03-DOC-011 §8H.

The audit does not alter DEC-021, define numeric perception/AI parameters or approve Player DNA stage mappings. Recommended next independent work is to expand TEAM and INT-AI logical fixtures while leaving Session 02/05 contracts and prototype values open.



## 1P. TEAM and INT-AI assertion records expanded

S03-DOC-001 now contains proposed logical assertion records for TEAM-001..010 and INT-AI-001..008, including setup/stimulus, PASS/FAIL oracles, evidence and BLOCKED/INCONCLUSIVE handling. This closes the prior documentation gap in those 18 concise scenario statements at the logical test-design level. All remain PROPOSED / NOT RUN; physical owner contracts and runtime evidence are still pending. Verification is recorded in S03-DOC-011 §8I.



## 1Q. PER scenario assertion records completed at logical design level

S03-DOC-001 §5B now expands PER-001..012 into individual logical assertion records: fixture/setup, stimulus, PASS/FAIL oracle, observation-evidence categories, dependencies, and BLOCKED/INCONCLUSIVE rules. It also defines per-assertion verdict handling and prevents missing evidence or harness-only truth from being treated as PASS or Agent Knowledge.

This closes the prior documentation-only gap identified in S03-DOC-011 §8H for separate PER verdict handling and scenario-local observation references. It does **not** establish physical schema/event paths, owner approval, numeric perception parameters, runtime implementation or execution acceptance. All cases remain PROPOSED / NOT RUN. Verification is recorded in S03-DOC-011 §8J.


## 1R. Match Rules 75-case audit and assertion overlay

S03-DOC-002 §20 records a static audit of all 75 expanded Match Rules scenarios. Each contains Setup, World State, Evidence, Events, Expected, Forbidden, Telemetry and PASS labels. The new overlay defines per-scenario PASS/FAIL/BLOCKED/INCONCLUSIVE semantics, state-transition checkpoints and competition ruleset applicability gating.

This closes the structural audit and logical verdict/state-transition design work that can be completed independently. It does not constitute legal approval, implementation, CI/runtime execution or acceptance. All 75 scenarios remain PROPOSED / NOT RUN; Session 02/04 and Session 01 ownership boundaries remain intact. Verification is recorded in S03-DOC-011 §8K.


## 1S. Adversarial suite assertion records expanded

S03-DOC-005 §5A now contains logical assertion records for all 29 adversarial cases across AI knowledge isolation, action/team coordination, referee/rule integrity and presentation isolation. Each record has source-derived fixture, stimulus, PASS/FAIL oracle and evidence, plus explicit BLOCKED/INCONCLUSIVE handling. Any source case lacking a distinct setup/oracle/evidence statement is left as an explicit owner clarification gap rather than filled with invented semantics.

All 29 remain PROPOSED / NOT RUN. This is documentation/test-design completion only; implementation hooks, owner contracts and runtime evidence remain pending. Verification is recorded in S03-DOC-011 §8L.


## 1T. Integrated EDI / EVT / XSYS logical assertion records expanded

S03-DOC-014 §8A, S03-DOC-015 §11A and S03-DOC-012 §7A now normalize all 36 integrated cases (12 EDI, 12 EVT, 12 XSYS) into independent logical assertion records with setup, stimulus, PASS/FAIL, evidence, BLOCKED and INCONCLUSIVE handling. Source references and causal intent are retained; no physical schema, transport guarantee, event ID, clock model or numeric threshold is introduced.

This closes the logical documentation-record gap only. Session 02/04/05/07 contracts, stable implementation observation pointers, executable fixtures and runtime evidence remain outstanding. All 36 remain PROPOSED / NOT RUN. Verification is recorded in S03-DOC-011 §8M.


## 1U. Failure recovery assertion expansion and Session 02 response protocol

S03-DOC-009 §12 now expands FMR-001..030 into individual logical assertion records for detection, containment, recovery/degraded behavior, integrity evidence, FAIL, BLOCKED and INCONCLUSIVE. S03-DOC-016 §9 now defines a sourced owner-response and closure protocol for all 19 Session 02 integration questions, including status gates, partial support, source versioning and downstream test impact. S03-DOC-006 has been synchronized with both changes and now traces the FMR assertion family.

No Session 02 contract response has been received or inferred: S02-S03-01..19 remain UNRESOLVED. FMR assertions remain PROPOSED / NOT RUN. These are documentation-level completions only; implementation, runtime and owner acceptance remain outstanding. Verification is recorded in S03-DOC-011 §8N.


## 1V. Recovery acceptance scenarios expanded to per-case assertions

S03-DOC-009 §13 expands all 16 FMR-T01..T16 recovery acceptance scenarios into independent assertion records with fixture, stimulus, PASS/FAIL, evidence and BLOCKED/INCONCLUSIVE handling, with traceability to related FMR catalogue entries. S03-DOC-006 has been synchronized accordingly.

This is test-design completion only. The 16 scenarios and 30 failure-mode assertions remain PROPOSED / NOT RUN; recovery policy implementation, owner contracts and runtime evidence remain outstanding. Verification is recorded in S03-DOC-011 §8O.


## 1W. FMR catalogue-to-recovery-scenario traceability completed

The initial FMR-T01..T16 scenarios referenced only 21/30 catalogue modes. S03-DOC-009 §13 now adds FMR-T17..T25 to cover the nine previously unreferenced modes (FMR-006/007/008/009/012/013/014/020/030). All FMR-001..030 catalogue entries now have at least one explicit recovery-scenario reference. S03-DOC-006 and the audit have been synchronized to 25 recovery scenarios.

This closes a traceability gap only; all scenarios remain PROPOSED / NOT RUN. It does not imply exhaustive verification, implementation or recovery acceptance. Verification is recorded in S03-DOC-011 §8P.


## 1X. Global traceability and verification-readiness updates

The Session 03 static cross-document scan found and resolved an identifier namespace ambiguity: generic event-integrity invariants EVT-01/02 are now EINT-01/02, distinct from EVT-001..012 scenario IDs. The State Transition Oracle Matrix now includes the previously omitted RULE-016 referee evidence acquisition oracle, mapped to REF-POS-001..006. The Prototype Verification Plan now has suite-level inventories, a V0 documentation-review exit checklist and explicit V1–V5 promotion gates. The Deliverable Index is synchronized.

These are documentation/traceability completions only. V1–V5 remain NOT RUN; owner dependencies and all existing PROPOSED/UNRESOLVED statuses remain unchanged. Details and limits are recorded in S03-DOC-011 §8Q.


## 1Y. Explicit RULE-001..016 state-oracle mapping completed

S03-DOC-018 §4 and §7.2 now map all 16 Match Rules groups individually to their state/evidence oracle and detailed scenario family. Separate offside (RULE-004), foul (RULE-005) and penalty (RULE-008) oracles were added; restart subtypes RULE-009..012 remain legally distinct while sharing the generic lifecycle. S03-DOC-006 indexes the crosswalk. The mapping is documentation-level only and does not approve legal/competition applicability or runtime behavior. Verification is recorded in S03-DOC-011 §8R.

## 1Z. IFAB 2026/27 amendment coverage and applicability audit

Session 03 completed a source-led crosswalk against the IFAB 2026/27 Law Changes document updated July 2026 and Circular No. 32. S03-DOC-002 §21 classifies changes by baseline law, conditional format, competition option, future effective date or trial-only status, and adds 13 amendment-specific logical assertions LAW26-27-001..013. The supplement covers safe covered accessories; advantage after an incorrectly taken restart; dropped-ball recipient/location; accidental double touch in match penalty and shoot-out; simultaneous kicker/goalkeeper offences; DOGSO advantage followed by goal; senior ‘A’ international friendly substitutions; optional body-camera and technology evidence; ‘Only the captain’ effective-date gating; and minimum-player threshold exceptions.

The 13 cases are additional to (not included in) the 75 supplemental Match Rules scenarios. Existing broad candidates such as TI-005, CG-005, SUB-006, SUB-009 and VAR-011..013 are not overstated as full legal coverage without their specific oracle. All new cases remain PROPOSED / NOT RUN. Session 04 must confirm ruleset source/version/effective-date and competition options; Session 01 must resolve competition policy where required. No canonical branch change, implementation or Unreal test was performed.



## 1AA. Law 12 and penalty outcome oracle precision

A line-level review of the July 2026 IFAB Law Changes source refined the 2026/27 amendment assertions: LAW26-27-005 distinguishes in-match penalty outcomes (goal: retake; no goal: indirect free kick); LAW26-27-006 distinguishes shoot-out outcomes (goal: retake; no goal: recorded missed); LAW26-27-007 rejects the removed automatic caution/indirect-free-kick branch for simultaneous kicker/goalkeeper offences; LAW26-27-008 specifies no disciplinary sanction when DOGSO advantage results in a goal, includes the unsuccessful handball-prevention advantage case, and adds attackers to DOGSO considerations. LAW26-27-014 covers Law 12 delay-of-restart disciplinary changes and stale-rule rejection. The amendment-specific suite is now LAW26-27-001..014, additional to the 75-case suite, and remains PROPOSED / NOT RUN.



## 1AB. Full IFAB 2026/27 amendment delta and additional edge-case coverage

A second pass against the current IFAB Law changes page incorporated the additional changes approved 28 April 2026. S03-DOC-002 §21 now also covers optional Law 12 sending-off offences for protest walk-offs/encouragement and provocative mouth-covering (LAW26-27-015/016), Law 7 replay-default/responsible-team forfeiture handling (LAW26-27-017), multiple-substitution timing from the last substitution indicated (LAW26-27-018), and Law 5 injury exceptions to the one-minute off-field protocol (LAW26-27-019). The suite now contains LAW26-27-001..019, additional to the 75-case supplement. Competition options, exception conditions and local regulations remain unresolved until the relevant owners confirm them. All records remain PROPOSED / NOT RUN.


## 1AC. IFAB 2026/27 row-level source crosswalk completed

Session 03 added S03-DOC-019, mapping all 75 Match Rules scenario IDs in S03-DOC-004 to the official IFAB Laws of the Game 2026/27 Law/protocol family and applicability class. The source edition is effective 1 July 2026. The crosswalk separates baseline law, referee discretion, competition configuration, conditional format/modification, official positioning guidance, approved technology/VAR options and software integrity.

A wording correction was also made to CARD-007 and ABN-003: Law 3's baseline is seven players; only sourced IFAB-permitted category modifications may alter the player-number baseline. The Law 3 text does not state a blanket exception for temporary dismissal, delayed substitute entry or off-field injury; that interaction is explicitly unresolved pending authoritative interpretation. Competition rules govern delegated match-result/forfeit consequences, not an arbitrary minimum-player slider. TI-005/CG-005 are gated on unfair/deliberate delay, and their exact countdown consequences are recorded.

This closes a documentation-level source-traceability task only. It does not approve the selected competition ruleset, legal interpretation, VAR deployment, implementation or runtime tests. All 75 cases and S03-DOC-019 remain PROPOSED / NOT RUN. Session 04 must confirm source/version/effective date and permitted options; Session 01 retains Project Control acceptance. No canonical branch change or Unreal test was performed.


## 1AD. Law 3 explicit temporary-status exclusions corrected

A further line-level check of the official IFAB 2026/27 Law changes source corrected the previous interpretation: Law 3 expressly excludes temporary dismissals and one-minute periods off the field connected with the Time-limited substitution protocol or Off-field treatment and assessment protocol from the seven-player count. This is not a competition-inferred exemption. Session 03 corrected CARD-007, ABN-003, LAW26-27-013 and S03-DOC-019 §5.3 to implement only those named exclusions, preserve the deliberate-departure no-resume rule, and prohibit extending the exclusions to unrelated temporary absences. Remaining owner dependencies concern status/evidence classification and competition-specific consequences. All assertions remain PROPOSED / NOT RUN; no legal approval or execution is claimed.

## 1AE. Current package inventory verified

A fresh fetch verified all 19/19 registered Session 03 deliverables exist on the draft branch. S03-DOC-019 contains 75/75 unique Match Rules scenario rows and its RULE mapping agrees with S03-DOC-018 §7.2. The historical 18-document/356-marker/293-ID scan remains a dated checkpoint and is not represented as a current 19-document count. Current verification is documentation-only; no implementation or test execution is claimed.


## 1AF. Post-correction static acceptance-shape check

After the source crosswalk and Law 3/countdown corrections, the 75 Match Rules scenario blocks were re-scanned: 75/75 unique IDs and 75/75 retained all eight required structural fields (Setup, World State, Evidence, Events, Expected, Forbidden, Telemetry, PASS). The 19 LAW26-27-001..019 amendment assertions were also re-scanned: 19/19 unique records retained Fixture, Stimulus, PASS, FAIL, Evidence, BLOCKED and INCONCLUSIVE. This confirms documentation structure only, not legal correctness, implementation or execution. Verification details are in S03-DOC-011 §8Y.

## 1AG. Law 12 excessive-delay examples corrected against current text

A source-level check of the official IFAB 2026/27 Law 12 page corrected LAW26-27-014: the current text still includes feigning a throw-in then leaving it to a team-mate, delaying exit for substitution, excessive restart delay and taking a free kick from the wrong position to force a retake among the excessive-delay caution examples. The assertion now preserves those positive cases, distinguishes ordinary/non-excessive setup time, and does not add an automatic caution solely because a five-second countdown expires. Source: https://theifab.com/laws/latest/fouls-and-misconduct/ . This is a documentation/source correction only; the assertion remains PROPOSED / NOT RUN.

## 1AH. Final post-correction structural check

A fresh fetch after the Law 3 and Law 12 amendments verified 75/75 unique Match Rules scenarios with all eight required structural fields and 19/19 unique amendment assertions with all seven logical assertion fields. LAW26-27-014 now reflects the current Law 12 excessive-delay caution examples; the five-second countdown remains a separate protocol whose expiry alone does not create an automatic caution. Documentation/source verification only; no legal approval, implementation, CI, runtime, Unreal test or acceptance is claimed.


## 1AI. Match Rules PASS-oracle specificity improvement

S03-DOC-004 had previously received a 70/75 PASS-oracle specificity pass and targeted protocol/correction strengthening. The current pass reviewed the remaining terse clauses and strengthened nine additional scenario oracles: BAL-002, CARD-004, CARD-005, CARD-008, FK-003, TI-006, CG-001, CG-004 and KO-002. These revisions now name the relevant geometry/ledger/identity/rule-configuration/terminal-restart/authorization evidence and the state effects that must remain absent or singular. Numeric tolerances remain owner/prototype-controlled; no unapproved values, physical schemas or implementation contracts were introduced. Structural review still treats all 75 as PROPOSED / NOT RUN; this is documentation-quality work, not test execution or acceptance.


## 1AJ. Detailed Match Rules suite scope reconciliation

S03-DOC-004, S03-DOC-008 §7.2 and S03-DOC-019 were reconciled to prevent a false “75 equals all referee scenarios” interpretation. The expanded supplement has 75/75 unique IDs and S03-DOC-019 has 75/75 corresponding rows, one primary rule mapping per row, with no missing/orphan IDs. The complete RULE-001..016 mapping is 16/16. GOAL/OFF/FOU/PEN and VAR-001..010 remain in the core Referee Decision Specification; VAR-011..013 are in the detailed supplement; LAW26-27-001..019 are separate amendment assertions. This is a deliberate suite boundary, not a missing-ID defect. No legal approval, implementation, CI, runtime or acceptance is implied; all remain PROPOSED / NOT RUN.


## 1AK. Current inventory correction and additional PASS-oracle strengthening

The current index contains S03-DOC-001..019 (19/19). Historical 18-document scans in S03-DOC-011 §§8B/8D and earlier branch-comparison counts are explicitly treated as dated checkpoints, not current inventory. The current audit header, scope, integration checklist and source-document references were corrected accordingly; an incorrect attribution of the 75 Match Rules scan to S03-DOC-002 was corrected to S03-DOC-004.

A further review strengthened nine concise PASS clauses in BAL-002, CARD-004, CARD-005, CARD-008, FK-003, TI-006, CG-001, CG-004 and KO-002. Each now names the relevant evidence and authoritative state effect/guard. This remains static specification refinement; all scenarios are PROPOSED / NOT RUN and no execution or acceptance is claimed.


## 1AL. Current 19-document and Match Rules structural lint

Fresh GitHub fetches verified all 19 registered Session 03 documents. The index has 19 unique document rows, every registered filename exists, and filename-style Session 03 cross-references found in the package resolve to registered files. S03-DOC-004 has 75/75 unique scenario headings; each has Setup, World State, Evidence, Events, Expected, Forbidden, Telemetry and PASS, with no blank Expected/Forbidden/PASS field. This is structural lint only, not proof of semantic completeness, legal correctness, implementation or execution. The 9 additional concise PASS oracle improvements are in S03-DOC-004 and S03-DOC-011 §8AD. All remain PROPOSED / NOT RUN.


## 1AM. Final progress report published for Project Control

Created S03-DOC-020, `SESSION_03_FINAL_PROGRESS_AND_SESSION_01_HANDOFF_2026-12-29.md`. It consolidates the specialist scope, 19 deliverables, latest Match Rules oracle and cross-reference lint, all unresolved cross-session dependencies, exact Session 01 actions, current branch divergence and no-go boundaries. Session 01 is asked to own canonical history reconciliation, specialist review/approval routing, product-level VAR/abandonment decisions and the next authorized milestone. The report is PROPOSED / HANDOFF and does not authorize merge or imply runtime acceptance.


## 1AN. Distinguish specialist inventory from handoff artifact

S03-DOC-020 is registered as the final progress/handoff report. The package therefore contains 19 specialist deliverables (S03-DOC-001..019) plus one control/handoff artifact (S03-DOC-020), 20 registered artifacts in total. Do not count the report as an additional specialist specification when describing workstream scope.
