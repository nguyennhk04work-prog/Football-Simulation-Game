# SESSION 03 — Documentation Consistency & Coverage Audit v0.2

- Date: 2026-12-29
- Status: PROPOSED — STATIC DOCUMENT REVIEW
- Compared branch: `docs/session-03-referee-specification-draft-20261229`
- Canonical comparison base: `docs/project-control-master-handoff-20261226`
- Scope: 19 Session 03 Markdown deliverables registered in the current draft-branch index. Historical scans that covered 18 documents are explicitly identified as dated snapshots below.
- Method: fetch current GitHub files; inspect scenario headings, declared counts, cross-references, status language and branch comparison. No source code, build, CI or runtime execution.

## 1. Executive result

The current Session 03 package is navigable and preserves the core invariants:
- Simulation remains authoritative for match outcomes and state.
- Agent Knowledge remains distinct from harness-only World State.
- Perception, Situation Assessment, Decision, Action Execution and Team Coordination remain distinct.
- Referee evidence, candidate incident, rule evaluation, decision and state resolution remain distinct.
- Event receipt/publication/consumer application do not confer authority.
- Presentation remains a consumer, not a gameplay authority.
- Corrections preserve original/corrected lineage.
- Proposed logical event concepts do not freeze physical event/API, clock, delivery or replay contracts.

The latest additions create deliberate overlap between the fixture/evidence standard, EDI suite and supplemental EVT suite. S03-DOC-017 now maps that overlap and proposes a hierarchy. No existing file was deleted or silently superseded.

## 2. Current deliverable inventory

| ID | Deliverable | Static result |
|---|---|---|
| S03-DOC-001 | AI Perception & Match AI Scenario Acceptance | 12 PER + 10 TEAM primary scenarios; 8 integrity tests separately identified |
| S03-DOC-002 | Gameplay Event Semantics & Traceability | Logical event taxonomy/lifecycle; no physical contract freeze |
| S03-DOC-003 | Referee Decision & Acceptance | Five-layer referee decision model and rule-family acceptance |
| S03-DOC-004 | Match Rules Detailed Acceptance | 75 scenario headings; unique within document |
| S03-DOC-005 | Cross-document Audit & Session 01 Handoff | Owner dependencies and handoff |
| S03-DOC-006 | Deliverable Index & Requirements Traceability | S03-DOC-001..019 registered |
| S03-DOC-007 | Adversarial Cross-System Integrity | 29 scenario headings; unique within document |
| S03-DOC-008 | Match Rules Event-State Traceability | RULE-001..016 mapping and transition guards |
| S03-DOC-009 | Failure Mode & Recovery | 30 failure modes and 25 recovery tests declared |
| S03-DOC-010 | Prototype Verification & Evidence Plan | V0–V5 verification levels; defect classes, severity, evidence record and closure gates |
| S03-DOC-011 | Documentation Consistency & Coverage Audit | This static audit |
| S03-DOC-012 | Cross-System Interaction Acceptance | XSYS-001..012; 12 scenario headings |
| S03-DOC-013 | Integrated Test Fixture & Evidence Bundle Standard | Reusable logical fixture, execution phases, assertion/evidence catalogue |
| S03-DOC-014 | Event Delivery, Ordering & Correction Integrity | EDI-001..012; 12 scenario headings |
| S03-DOC-015 | Integrated Test Fixture & Event Integrity Acceptance | EVT-001..012; 12 scenario headings and state-before/after assertions |
| S03-DOC-016 | Session 02 Integration Contract Review Checklist | 19 owner questions; currently UNRESOLVED in this handoff |
| S03-DOC-017 | Integrated Scenario Crosswalk & Suite Consolidation | XSYS-to-assertion-to-contract map and EDI/EVT overlap analysis |
| S03-DOC-018 | State Transition Assertion Oracle Matrix | Domain transition oracles, allowed/protected deltas, negative mutation catalogue and evidence record |

Counts are local to their declared scope and must not be summed as if every suite were independent. Several suites intentionally test the same requirement at different levels.

## 3. Static scenario-ID checks

The latest GitHub fetch/heading scan found:
- Match Rules: 75 scenario headings; no duplicate heading IDs within that document.
- Adversarial integrity: 29 scenario headings; no duplicate heading IDs within that document.
- AI Perception/Team AI: 22 primary scenario headings (12 PER + 10 TEAM); 8 integrity tests are separately indexed in the source document.
- Cross-System Interaction: 12 XSYS scenario headings.
- Event Delivery/Ordering/Correction: 12 EDI scenario headings.
- Supplemental Event Integrity: 12 EVT scenario headings.

The scan is a documentation-level heading check. It does not prove that IDs referenced only in tables/body text are globally unique, that every cross-reference resolves, or that scenario logic is correct under an adopted competition ruleset. Those require a broader automated validation and owner review.

## 4. Cross-document invariant review

| Invariant | Static result | Notes |
|---|---|---|
| Simulation authority | CONSISTENT | No presentation-owned gameplay mutation found in reviewed deliverables |
| Agent Knowledge boundary | CONSISTENT | Harness World State is not a runtime AI input |
| AI stage separation | CONSISTENT | Observation/assessment/decision/request/execution/outcome remain distinguishable |
| Candidate vs confirmed incident | CONSISTENT | Candidate does not itself commit score/sanction/restart |
| Decision vs state resolution | CONSISTENT | Referee decision and state mutation remain separate |
| Duplicate delivery | CONSISTENT AS REQUIREMENT | Implementation idempotency contract remains Session 02-owned |
| Correction lineage | CONSISTENT AS REQUIREMENT | Original and corrected history remain traceable |
| Ruleset provenance | DEPENDENCY OPEN | Session 04 must provide identity/version/effective applicability |
| State/clock/order/replay | DEPENDENCY OPEN | Session 02 must provide authoritative contracts |
| Player identity/DNA semantics | DEPENDENCY OPEN | Session 05 must provide mapping/missingness/provenance |
| Presentation resync | DEPENDENCY OPEN | Session 07 consumer contract remains required |
| Product/VAR policy | DEPENDENCY OPEN | Session 01 decision authority remains required |

## 5. Suite overlap and consolidation status

S03-DOC-017 proposes:
1. S03-DOC-013 as the reusable fixture/evidence template.
2. S03-DOC-014 EDI-001..012 as the primary event delivery/order/correction suite.
3. S03-DOC-015 EVT-001..012 as a supplemental cross-system state-assertion overlay.
4. XSYS-001..012 as end-to-end football interaction scenarios, not replaced by EDI/EVT.
5. No deletion or retirement until Session 01 and relevant owners approve consolidation scope.

Unique supplemental coverage such as duplicate correction request and period-boundary correction/resynchronization should be retained even if overlapping fixture prose is later consolidated.

## 6. Session 02 contract readiness

S03-DOC-016 lists 19 questions covering:
- authoritative state and mutation ownership;
- Agent Knowledge isolation;
- event identity, causality, ordering, duplicate handling and gaps;
- historical reference moments and authoritative clock;
- correction/supersession lineage;
- replay guarantees/checkpoints;
- consumer reconciliation;
- telemetry correlation and test-harness isolation.

All 19 rows remain UNRESOLVED in the Session 03 handoff until Session 02 provides a cited owner document/decision and version. This is not a claim that Session 02 has no corresponding work elsewhere.

## 7. Branch hygiene

A fresh comparison against `docs/project-control-master-handoff-20261226` reports:
- Status: DIVERGED.
- Ahead/behind counts are not frozen in this document; refresh immediately before any PR/merge.
- Historical branch-comparison checkpoint: 18 Session 03 files appeared in that comparison before S03-DOC-019 was registered. Refresh the comparison before any PR/merge; this is not the current inventory.

The comparison does not authorize merge. Before any PR/merge:
1. Refresh the latest canonical branch.
2. Rebase or cherry-pick all currently registered 19 Session 03 documents onto the refreshed base in a controlled review branch, after Session 01 authorizes that integration step.
3. Re-fetch inherited source baselines and resolve conflicts.
4. Re-run static ID, cross-reference, inventory and status checks.
5. Obtain Session 01 review and required specialist-owner approvals.
6. Open a review PR only when the handoff criteria are met.

No rebase, cherry-pick, PR or canonical mutation was performed by this audit.

## 8. Remaining independent work and blockers

Can continue independently:
- improve requirement-to-test mapping and scenario crosswalks;
- remove documentation duplication after preserving unique coverage;
- add competition-neutral negative cases;
- refine assertion oracles and evidence completeness criteria;
- run static consistency checks against current draft files.

Cannot be finalized independently:
- physical event schema, state ownership, clock/order/replay guarantees;
- Player DNA attribute-to-stage mapping;
- ruleset effective-date/competition adoption policy;
- Presentation consumer/resynchronization contract;
- product-level VAR and match-abandonment policy.

## 8A. State-transition oracle review

S03-DOC-018 adds explicit logical before/after oracles for match phase, ball status, possession/control, score, incidents, sanctions, restarts, substitutions, suspension/abandonment, VAR correction, consumers and replay. It defines NEG-01..12 for candidate leakage, authority spoofing, intent-as-outcome, duplicate effects, over-deduplication, temporal rewrite, unknown coercion, unjustified side effects, correction erasure/double correction, presentation feedback and Agent Knowledge contamination.

Static consistency review: the matrix reuses the existing RULE/STATE/XSYS/EDI/EVT/FMR families and does not introduce physical event IDs, clock formats, numeric thresholds or new state ownership. Every cross-system oracle remains BLOCKED for acceptance where its Session 02/04/05/07 contract is unresolved. The matrix is PROPOSED / NOT RUN; no executable validation is claimed.

## 8B. Cross-document heading identity and index integrity

Historical snapshot: a static scan fetched the then-registered 18 Markdown deliverables (S03-DOC-001..018) and inspected second- through sixth-level headings for recognized Session 03 scenario/document ID families. S03-DOC-019 was added later and is covered by the current 19/19 inventory checks below.

Observed results:
- Deliverable register: S03-DOC-001..018 are each present once as document rows in the index.
- Historical heading identity result: 175 recognized ID-bearing headings across the 18 files present at that checkpoint; this is not a current 19-file total.
- Duplicate heading definitions across the scanned package: 0.
- Scenario-family spot checks: PER/TEAM, RULE, CLK/BAL/CARD/FK/TI/CG/KO/SUB/ABN/REF-POS/ADV/VAR, ADV-AI/ACT/REF/PRES, XSYS, EDI, EVT and FMR families appear in their expected source documents.
- The earlier raw token-frequency scan produced repeated IDs because references, tables and crosswalks repeat IDs by design; repeated mentions are not duplicate definitions.

Limitations:
- This scan detects heading definitions, not every definition embedded in prose, numbered lists or tables. For example, several scenario families in the Referee Decision specification are defined in body tables rather than Markdown headings.
- It does not establish that every range expression (for example, ID-001..012) expands to a complete uninterrupted set, nor that every body/table reference resolves to the intended definition.
- It does not validate semantic correctness, ruleset applicability or runtime behavior.
- The index file and audit file were checked for accidental literal backslash-n sequences introduced during editing; those line-break artifacts were repaired before this scan.

Follow-up remains: a structured parser should separately extract heading, table and list definitions, normalize range expressions, and compare references against a family-aware registry. Until that is implemented and reviewed, report only the heading-level uniqueness result above, not global ID integrity.

## 8C. Defect classification and closure consistency

S03-DOC-010 now separates **severity** (impact) from **defect class** (failed boundary), adds a primary/contributing class taxonomy, a minimum defect evidence record and explicit closure gates. In particular, FIXED is not equivalent to REGRESSION_VERIFIED or CLOSED; DEFERRED and ACCEPTED_RISK require explicit authority and residual-risk scope.

This is internally consistent with the Session 03 verdict vocabulary: NOT RUN/BLOCKED/INCONCLUSIVE/FAIL/PASS describe test execution; OPEN/TRIAGED/CONTAINED/FIXED/REGRESSION_VERIFIED/CLOSED describe defect workflow. They must not be interchanged. No actual defect status is asserted by this documentation change.
 
## 9. Status

**PROPOSED — STATIC DOCUMENTATION AUDIT ONLY.** No specialist approval, code review, CI, build, runtime, rules certification or production acceptance is claimed.


## 8D. Structured ID-marker and range-expansion scan

Historical snapshot: a structured scan was run against the then-registered 18 Session 03 Markdown deliverables. It recognizes ID markers in headings, table first cells and bold-prefixed list items, while excluding ordinary inline cross-reference prose from the marker count; its counts are not current package totals.

Observed results:
- Historical snapshot files fetched from the Session 03 draft branch: 18/18 (S03-DOC-001..018); current inventory is 19/19.
- Recognized ID-marker occurrences: 356.
- Distinct ID strings among those markers: 293.
- Marker breakdown: 153 headings, 189 table first cells, 14 structured list items.
- Range expressions recognized and expanded using the source token's digit width: 111.
- Expanded range members with no matching ID marker anywhere in the scanned package: 0.

Interpretation and limitations:
1. These counts are marker occurrences, not a count of authoritative definitions. A table first cell may be a definition, an index entry, a traceability row or a cross-reference. The scan does not infer authority from syntax alone.
2. The 63 repeated marker occurrences (356 occurrences minus 293 distinct strings) include expected reuse across index, crosswalk, traceability and acceptance documents. They are not automatically duplicate definitions.
3. Range expansion preserves each family's written digit width (for example, NEG-01..12 remains two-digit; FMR-001..030 remains three-digit). This avoids false missing-ID reports caused by zero-padding assumptions.
4. The zero unresolved-range result means every expanded member was found as a recognized marker somewhere in the package. It does not prove that each member has exactly one authoritative definition, that references point to the correct owning document, or that a family has no duplicate semantic definitions.
5. The scan does not resolve slash-compressed references, arbitrary prose/code-block mentions, semantic ownership, ruleset correctness or runtime behavior. It is a static syntax check, not a complete Markdown AST or approved registry.
6. All deliverables retain their existing PROPOSED / REVIEW_PENDING status. No PASS, implementation, CI, runtime or acceptance status is inferred.

Recommended follow-up: maintain a family-aware registry with separate fields for canonical definition location, aliases, references, range membership and owner approval. Session 01 and specialist owners must review any proposed ID retirement, reassignment or renumbering before it is applied.


## 8E. Referee scenario range reconciliation

A cross-check between the Referee Decision & Acceptance Specification, the Detailed Match Rules Acceptance document and the deliverable traceability index found two stale ranges in the Referee rule-to-scenario coverage table:
- RULE-013 Substitution listed SUB-001..008, while the detailed acceptance document and index include SUB-009 (off-field treatment and assessment protocol).
- RULE-015 VAR listed VAR-001..010, while the same specification's VAR supplement and index include VAR-011..013.

The Referee coverage table has been corrected to SUB-001..009 and VAR-001..013. The VAR row now explicitly distinguishes base VAR cases 001..010 from supplemental cases 011..013, whose applicability depends on competition options and effective rules. This is a traceability range correction only; it does not assert that all VAR options are enabled in every competition or that any scenario has passed.

The Detailed Match Rules Acceptance total remains 75 scenarios. A heading-level recount across its 12 scenario groups confirms 75 unique scenario headings; the earlier 75 total was not changed. The correction therefore concerns the two stale cross-document range references, not the scenario count.


## 8F. Assertion observability and verdict-completeness review

A focused static review compared the fixture/evidence standard (S03-DOC-013) with representative acceptance suites EDI-001..012, EVT-001..012, XSYS-001..012 and the state-transition oracle matrix (S03-DOC-018).

Findings:
- The package already defines the major evidence families, before/after state checks, authority/causality/provenance requirements, negative outcomes and suite-level verdict vocabulary.
- EDI/EVT/XSYS cases commonly state Stimulus/Setup, Expected, Forbidden and/or Evidence/Telemetry. This is a useful design basis but does not consistently spell out a separately evaluable PASS condition, FAIL condition, BLOCKED condition and INCONCLUSIVE condition for each individual assertion.
- The state-transition oracle matrix defines allowed deltas, protected dimensions and evidence intent, but its rows are logical oracles rather than executable assertion records tied to concrete observation paths.
- The existing fixture checklist is strongest at evidence-family coverage; it does not by itself guarantee that every mandatory assertion has an observable oracle and explicit verdict rule.

S03-DOC-013 §6A now adds a proposed assertion-completeness gate: one record per assertion, explicit applicability/preconditions/stimulus/authority/oracle/observation/evidence pointer, PASS/FAIL/BLOCKED/INCONCLUSIVE conditions, dependency scope, and conjunctive scenario verdict rules.

Scope and limitations:
1. This is a static design review and a proposed documentation gate, not a completed row-by-row certification of all 36 EDI/EVT/XSYS cases or every RULE/FMR/AI scenario.
2. Existing cases must be audited against §6A before they are labelled assertion-complete; no test has been executed or passed by this change.
3. Concrete observation paths and authoritative state fields remain dependent on Session 02 contracts; ruleset applicability remains dependent on Session 04; Player DNA and identity semantics on Session 05; consumer reconciliation on Session 07.
4. Where those dependencies are unresolved, the assertion may be design-specified but must remain BLOCKED for cross-system acceptance.

Result: **independent documentation improvement completed; full assertion-by-assertion conformance audit remains open.** No physical schema, implementation, CI, Unreal build, runtime or acceptance claim is made.


## 8G. Row-by-row assertion observability audit — EDI / EVT / XSYS

A static, scenario-by-scenario review was completed against the §6A assertion-completeness gate. The audit checks whether each scenario visibly supplies (a) setup/stimulus, (b) expected and forbidden outcome, (c) concrete evidence/telemetry, and (d) independently evaluable PASS/FAIL/BLOCKED/INCONCLUSIVE conditions and an observation path.

Status legend:
- **PARTIAL:** useful scenario intent and evidence categories exist, but the case is not yet a §6A-complete assertion record.
- **BLOCKED dependency:** the cross-system oracle cannot be finalized until the named owner contract/ruleset is supplied.
- This is documentation status only. None of these rows is an execution verdict.

### EDI-001..012

| Case | Existing observable basis | Main assertion-completeness gap / owner dependency |
|---|---|---|
| EDI-001 | Duplicate observation; repeated evidence; KNOW-01/REF-02/EINT-01 | Separate duplicate observation from duplicate authoritative commit; define the collector/application observation and explicit no-extra-effect FAIL oracle. **PARTIAL;** Session 02/04 contracts. |
| EDI-002 | Repeated committed notification; state application; duplicate receipt | Name the authoritative state delta and per-consumer applied-state evidence; distinguish receipt count from mutation count. **PARTIAL;** Session 02 event/state contract. |
| EDI-003 | Delayed evidence; historical reference moment; provenance | Identify the legal reference-time evidence and distinguish event, observation, receipt and decision contexts; explicit historical-position FAIL oracle. **PARTIAL/BLOCKED;** Sessions 02/04. |
| EDI-004 | Reordered related notifications; stale overwrite/restart forbidden | Define the observable consumer state/cursor or reconciliation result without prescribing transport; explicit acceptable defer/reconcile outcomes. **PARTIAL/BLOCKED;** Sessions 02/07. |
| EDI-005 | Missing predecessor; gap detection; no fabricated event | Specify observable gap/incomplete-state indication and the evidence that proves no fabricated transition occurred. **PARTIAL/BLOCKED;** Sessions 02/07. |
| EDI-006 | Stale snapshot; score/clock/sanction/restart rollback forbidden | Define compared authoritative base/current state and stale rejection/reconciliation evidence; avoid assuming a version mechanism. **PARTIAL/BLOCKED;** Sessions 02/07. |
| EDI-007 | Correction after consumer application; original lineage and state reconciliation | Separate original commit, correction authority, effective state delta and consumer acknowledgement; assert one effective reconciliation. **PARTIAL/BLOCKED;** Sessions 02/04/07. |
| EDI-008 | Correction before original notification; missing lineage/context | Define the observable deferred/unresolved state and later reconciliation proof; distinguish defer from silent discard. **PARTIAL/BLOCKED;** Sessions 02/07. |
| EDI-009 | Concurrent incident at period boundary; clock/ruleset evidence | Define the competing candidate set and exact legal reference evidence; PASS cannot be fixed until clock and competition policy are known. **PARTIAL/BLOCKED;** Sessions 02/04. |
| EDI-010 | Overlapping contact/control/offence evidence; incompatible outcomes forbidden | Define which state dimensions are mutually exclusive under the approved model and how distinct incidents remain separately observable. **PARTIAL/BLOCKED;** Sessions 02/04. |
| EDI-011 | Replay trace with duplicate/delay/reorder; declared replay scope | Identify the authoritative replay comparison output and distinguish delivery-attempt history from reconstructed gameplay history. **PARTIAL/BLOCKED;** Session 02. |
| EDI-012 | Replay around correction; consumer snapshots; preserved lineage | Define convergence comparison point, correction lineage evidence and divergence verdict within the actual replay guarantee. **PARTIAL/BLOCKED;** Sessions 02/07. |

### EVT-001..012

| Case | Existing observable basis | Main assertion-completeness gap / owner dependency |
|---|---|---|
| EVT-001 | Event identity/lineage, application history, before/after state | Define one effective mutation observation per logical cause and a distinct duplicate-receipt diagnostic; **PARTIAL/BLOCKED**, Session 02. |
| EVT-002 | Evidence provenance, temporal context, candidate/decision history | Separate what referee may later evaluate from what an agent knew at the earlier moment; **PARTIAL/BLOCKED**, Sessions 02/04. |
| EVT-003 | Causal links, consumer snapshots, reconciliation result | Define an observable non-regression and gap/reconcile outcome without assuming buffering policy; **PARTIAL/BLOCKED**, Sessions 02/07. |
| EVT-004 | Authoritative state reference, consumer applied-state reference, resync trace | Make stale projection observable and prove simulation state is unchanged by consumer staleness; **PARTIAL/BLOCKED**, Sessions 02/07. |
| EVT-005 | Original/corrected decision, lineage, state delta, consumer correction | Define authority/reason evidence and assert exactly one effective current state while original remains inspectable; **PARTIAL/BLOCKED**, Sessions 02/04/07. |
| EVT-006 | Replay manifest, build/ruleset identity, lineage comparison | Define comparison scope and acceptable divergence report; no cross-platform identity assumption; **PARTIAL/BLOCKED**, Session 02. |
| EVT-007 | Request identity, correction lineage, state assertions | Separate duplicate request receipt from correction execution and assert no second state delta; **PARTIAL/BLOCKED**, Sessions 02/07. |
| EVT-008 | Consumer before/after projection, correction and resync trace | Define observable superseded/current projection and prove consumer did not originate simulation mutation; **PARTIAL/BLOCKED**, Sessions 02/07. |
| EVT-009 | Incident identities, causal relations, state deltas, rationale | Need explicit per-incident outcome plus protected-state checks; avoid implicit global lock/order; **PARTIAL/BLOCKED**, Sessions 02/04. |
| EVT-010 | Shared-state ownership, preconditions, resolution lineage | Define candidate winner/supersession evidence and forbidden simultaneous committed state as explicit oracle; **PARTIAL/BLOCKED**, Sessions 02/04. |
| EVT-011 | Clock authority, incident evidence, ruleset, period transition | PASS/FAIL depends on law-specific period-end continuation and authoritative clock evidence; **PARTIAL/BLOCKED**, Sessions 02/04. |
| EVT-012 | Original/corrected state, consumer checkpoints, replay comparison | Define one authoritative post-correction reference and consumer/replay comparison; **PARTIAL/BLOCKED**, Sessions 02/07. |

### XSYS-001..012

| Case | Existing observable basis | Main assertion-completeness gap / owner dependency |
|---|---|---|
| XSYS-001 | Observation provenance, scan, candidates, execution, trajectory, possession | Define per-actor admissible Knowledge snapshot and concrete control oracle; scan/visibility tuning remains open. **PARTIAL/BLOCKED**, Sessions 02/05. |
| XSYS-002 | Contact/control, challenge, candidate incident, rule rationale | Separate control change from offence decision with explicit evidence for both and ruleset-specific foul oracle. **PARTIAL/BLOCKED**, Sessions 02/04. |
| XSYS-003 | Reference moment, evidence times, candidate, involvement, decision time | Define admissible evidence for involvement and historical position; legal interpretation/ruleset and clock remain dependencies. **PARTIAL/BLOCKED**, Sessions 02/04. |
| XSYS-004 | Foul evidence, advantage lifecycle, possession, resolution/restart | Define observable criteria for advantage materialization and lawful return to offence; **PARTIAL/BLOCKED**, Sessions 02/04. |
| XSYS-005 | Message provenance/freshness, roles, action requests/results, possession | Define each participant's Knowledge boundary and evidence of completed physical recovery; DNA/team semantics remain dependent. **PARTIAL/BLOCKED**, Sessions 02/05. |
| XSYS-006 | Keeper observation, execution, ball control, interaction and rule trace | Define control evidence independently of animation and competition-specific goalkeeper/offence interpretation; **PARTIAL/BLOCKED**, Sessions 02/04/05. |
| XSYS-007 | Ball crossing/touch evidence, candidate/confirmation, score before/after | Define admissible full-crossing evidence and score commit owner; avoid inferring a sensor or geometry threshold. **PARTIAL/BLOCKED**, Sessions 02/04. |
| XSYS-008 | Incident lineage, evidence completeness, ruleset, rationale, score/restart | Define the validity dependency between prior offence and goal decision, including unknown/incomplete evidence outcomes. **PARTIAL/BLOCKED**, Sessions 02/04. |
| XSYS-009 | Award/restart, setup positions, kick outcome, retake rationale | Define applicable encroachment/outcome branch and the evidence needed for each; competition options remain open. **PARTIAL/BLOCKED**, Sessions 02/04. |
| XSYS-010 | Original/corrected decision, review eligibility, evidence, delta, consumer acknowledgement | Define who authorizes review and exact post-correction state/consumer oracle; **PARTIAL/BLOCKED**, Sessions 01/02/04/07. |
| XSYS-011 | Clock snapshot, causal ordering, incident reference, ruleset | Define law-specific period-end treatment and reference-time authority; **PARTIAL/BLOCKED**, Sessions 02/04. |
| XSYS-012 | Event lineage, consumer version/acknowledgement, snapshot/hash, checkpoint | Define supported replay equivalence and consumer convergence evidence; hash is optional only if implementation provides it. **PARTIAL/BLOCKED**, Sessions 02/07. |

### Aggregate result and required next pass

- Cases reviewed: **36/36** (12 EDI + 12 EVT + 12 XSYS).
- Cases that can be labelled fully §6A-complete from current documents: **0/36**.
- Cases with meaningful setup/expected-or-forbidden behavior and at least one evidence/telemetry category: **36/36**.
- Cases still requiring explicit per-assertion PASS/FAIL/BLOCKED/INCONCLUSIVE criteria and concrete observation references: **36/36**.
- Cross-system acceptance remains blocked wherever the owner contract or competition policy listed above is unresolved.

This does **not** mean 36 scenarios are defective or unusable. It means their current authored form is a scenario-level test design, not yet a fully instantiated assertion record. The next independent improvement is to instantiate §6A assertion records for the highest-value cases using only logical observations already named in the documents, while leaving physical field paths and owner-specific semantics UNRESOLVED. No scenario is promoted to PASS or ACCEPTED.



## 8H. AI Perception and Team AI assertion observability audit

A static review applied the §6A completeness gate to PER-001..012, TEAM-001..010 and INT-AI-001..008 in S03-DOC-001.

### PER-001..012

| Scenario | Existing strengths | Remaining assertion gap |
|---|---|---|
| PER-001 Occluded opponent | Setup, Agent Knowledge, forbidden input, expected behavior, explicit fail and evidence | Define positive PASS observation and exact observer-scoped input snapshot reference; harness ground truth remains separate. |
| PER-002 Scan before receiving | Scan opportunity, expected belief update, explicit fail and evidence | Distinguish scan-capable visible evidence from no-opportunity case; define PASS/FAIL using before/after observation/belief evidence, not numeric scan tuning. |
| PER-003 Insufficient time to scan | Time-pressure setup, allowed knowledge, alternatives, explicit fail/evidence | Define PASS alternatives and observable proof that no meaningful scan opportunity existed; do not set time threshold here. |
| PER-004 Body orientation | Orientation/visibility constraints, expected response, explicit fail/evidence | Define the approved visibility evidence source and positive PASS condition; turn-cost parameters remain prototype-owned. |
| PER-005 Memory after losing sight | Last-known position, timestamp/uncertainty, explicit fail/evidence | Define freshness/expiry observation and PASS scope without inventing decay duration; Session 02 memory/clock contract remains needed. |
| PER-006 Valid teammate information | Sender-attributed/time-stamped report, expected bounded use, explicit fail/evidence | Define authorization/delivery observation and PASS boundary; communication contract remains Session 02-owned. |
| PER-007 Stale teammate information | Source/delivery time, movement truth isolated to harness, explicit fail/evidence | Define stale classification and acceptable response oracle without numeric age cutoff; Session 02 contract/prototype policy. |
| PER-008 Movement prediction uncertainty | Separates observed history, prediction and actual harness outcome | Define PASS when prediction is explicitly uncertain and not relabelled as observation; no numeric confidence threshold. |
| PER-009 Time pressure and latency | Stage latency, input cutoff, request/execution trace, explicit fail | Define legal causal ordering evidence and PASS latency attribution; authoritative clock/replay semantics await Session 02. |
| PER-010 Player DNA capability change | Controlled pair and stage mapping intent; explicit fail/evidence | PASS cannot assert a real attribute-stage mapping until Session 05 approves it; abstract capability fixture only. |
| PER-011 Manager Tactics change | Controlled pair, tactic version, expected role/priority separation, explicit fail | Define observable unchanged execution-capability dimensions and positive PASS comparison; tactic application contract remains open. |
| PER-012 Reproducibility | Inputs/build/seed/trace evidence, explicit fail | PASS must name the supported replay guarantee and comparison scope; Session 02 contract required. |

**PER finding:** 12/12 have relatively strong scenario-level structure including explicit failure language and evidence categories. They are **PARTIAL**, not §6A-complete, because most lack separate PASS/BLOCKED/INCONCLUSIVE conditions, stable observation pointers and authority/dependency status per assertion.

### TEAM-001..010

| Scenario | Current authored coverage | Main gap |
|---|---|---|
| TEAM-001 Build-up under pressing | Qualitative expected behavior and local-knowledge boundary | No scenario-local setup, explicit FAIL/PASS, telemetry/evidence list or fixture oracle. |
| TEAM-002 Support angle | Geometry/availability and request-vs-movement distinction | No concrete evidence pointer or explicit FAIL/BLOCKED conditions. |
| TEAM-003 Pressing structure | Intent vs execution and no forced synchronization | No participant-level setup, execution evidence or positive/negative verdict rule. |
| TEAM-004 Defensive line coordination | Individual constraints and command-vs-completion distinction | No observable per-player state delta or protected-state oracle. |
| TEAM-005 Cover and handover | Responsibility gap/double-coverage risk | No explicit communication/ownership trace or PASS/FAIL criteria. |
| TEAM-006 Transition after loss | Local perception/communication timing | No loss-notification evidence or per-agent decision cutoff oracle. |
| TEAM-007 Counterattack | Visible space, teammate runs and hidden defender restriction | No scenario-specific observation provenance or outcome/evidence criteria. |
| TEAM-008 Goalkeeper-defense coordination | Keeper local knowledge and permitted communication | No sender/receiver evidence or goalkeeper decision/execution oracle. |
| TEAM-009 Loose ball and contested possession | Nearness distinct from possession; unresolved control allowed | No explicit control evidence, before/after state or FAIL criteria. |
| TEAM-010 Tactical instruction change | Effective point and recipient/application path; no retroactive mutation | No instruction delivery/application trace or PASS/FAIL criteria. |

**TEAM finding:** 10/10 are compact qualitative behavior statements, not fully instantiated scenarios. They require setup/Agent Knowledge, stimulus sequence, expected and forbidden outcomes, evidence/telemetry, and explicit verdict conditions before §6A completion.

### INT-AI-001..008

| Test | Existing intent | Main gap |
|---|---|---|
| INT-AI-001 Hidden World State injection | Forbidden-field injection and decision-context isolation | Add exact injected field category, agent input observation and FAIL/PASS oracle; no real field schema assumed. |
| INT-AI-002 Stale-memory contradiction | New direct observation supersedes old memory with provenance | Add controlled before/after knowledge snapshot and source-time comparison. |
| INT-AI-003 Conflicting teammate reports | Preserve sender/time/source; no ground-truth shortcut | Add report fixtures, receiver uncertainty observation and resolution oracle. |
| INT-AI-004 Action request without execution | No completed-action event without execution | Add request/accept/reject/execution evidence and explicit absence/presence oracle for completion. |
| INT-AI-005 Team coordination partial failure | Missed/non-executed request reflected in team state | Add per-agent receipt/execution trace and protected teammate state. |
| INT-AI-006 Referee evidence isolation | Referee-only evidence excluded from player Agent Knowledge | Add separate referee/player snapshots and explicit non-interference assertion. |
| INT-AI-007 Replay with communication | Sender/delivery/receiver sequence replay | Add declared replay scope, message lineage and divergence verdict. |
| INT-AI-008 Duplicate observation/event | Duplicate does not create repeated observation or mutation | Separate duplicate observation from duplicate committed effect and identify both evidence points. |

**INT-AI finding:** 8/8 have a testable intent but are currently one-line integrity assertions without complete fixture, evidence and verdict records.

### Aggregate result

- PER scenarios reviewed: **12/12 — PARTIAL**.
- TEAM scenarios reviewed: **10/10 — qualitative only / incomplete record**.
- INT-AI tests reviewed: **8/8 — intent defined / incomplete record**.
- Total reviewed: **30/30**.
- No scenario is promoted to PASS, IMPLEMENTED or ACCEPTED.
- No scan rate, visibility range, memory decay, confidence cutoff, decision weight, latency threshold or DNA child-field mapping was introduced.

Recommended independent next step: expand TEAM-001..010 and INT-AI-001..008 into complete logical fixture/assertion records, then instantiate the §6A PASS/FAIL/BLOCKED/INCONCLUSIVE gate for PER cases. Session 02/05 and prototype-dependent semantics remain explicitly unresolved.



## 8I. TEAM and INT-AI logical assertion expansion verification

S03-DOC-001 has been expanded with TEAM-001..010 logical assertion records and INT-AI-001..008 assertion records. The supplement adds controlled setup/stimulus, proposed PASS/FAIL oracles, evidence requirements and BLOCKED/INCONCLUSIVE handling. It explicitly keeps hidden World State harness-only and does not add numeric thresholds, physical schemas or Player DNA child-field mappings.

Verification performed after that write: fetched the updated AI scenario document from the draft branch and confirmed both supplement sections and the 18 TEAM/INT-AI assertion IDs covered by that supplement. This verifies documentation content only; it does not execute any scenario or establish a runtime PASS.

The original §8H audit classification is refined as follows:
- TEAM-001..010: upgraded from qualitative-only descriptions to **logical assertion records authored / PROPOSED / NOT RUN**.
- INT-AI-001..008: upgraded from one-line integrity intents to **logical assertion records authored / PROPOSED / NOT RUN**.
- PER-001..012 remain **PARTIAL** pending separate PASS/BLOCKED/INCONCLUSIVE records, concrete observation pointers and owner-specific semantics.



## 8J. PER-001..012 assertion-completeness expansion

S03-DOC-001 §5B now gives each of PER-001..012 a logical fixture/setup, stimulus, proposed PASS and FAIL oracle, named observation-evidence categories, owner dependencies, and explicit BLOCKED/INCONCLUSIVE treatment. It also adds per-assertion verdict rules and a scenario-level conjunctive PASS rule.

**Documentation audit result:** 12/12 PER scenarios now have explicit logical assertion records at the same design level as TEAM and INT-AI. This closes the prior gap for separated verdict handling and scenario-local observation references at the logical design level. It does not close physical evidence integration, owner semantics, implementation, or execution.

**Limits preserved:** observation references are logical labels, not physical event/schema paths; World State remains harness-only; no scan/range/freshness/latency numeric values, Player DNA child fields, or replay guarantees were invented. All 12 remain PROPOSED / NOT RUN. A fetch verification is required after this edit; it establishes document presence only.


## 8K. Match Rules 75-case structural and state-transition audit

A static source-text audit of S03-DOC-004 (Match Rules Detailed Acceptance) identified 75 scenario headings across CLK, BAL, CARD, FK, TI, CG, KO, SUB, ABN, REF-POS, ADV and VAR ranges. All 75/75 contain the eight expected structural labels: Setup, World State, Evidence, Events, Expected, Forbidden, Telemetry and PASS.

S03-DOC-002 §20 adds a per-scenario verdict mapping (PASS/FAIL/BLOCKED/INCONCLUSIVE), a logical precondition/evidence/decision/request/commit/postcondition/negative-assertion/replay overlay, and a competition ruleset applicability gate. This is a structural/documentation finding, not legal sign-off or runtime evidence. The audit does not assert that every existing prose oracle is fully observable in an implementation.

All 75 remain PROPOSED / NOT RUN. Physical event paths, state ownership, clock/order and competition policy remain with their named owners. No numeric tolerances or implementation contracts were invented.


## 8L. Adversarial cross-system assertion expansion

The adversarial suite contains 29 cases: ADV-AI-001..010 (10), ADV-ACT-001..006 (6), ADV-REF-001..010 (10) and ADV-PRES-001..003 (3). S03-DOC-005 §5A now normalizes each case into fixture/setup, stimulus, PASS/FAIL oracle, evidence, BLOCKED and INCONCLUSIVE handling using the source case's original intent. This completes logical assertion-record coverage for all 29 cases.

The expansion does not prove that every evidence item is currently observable. Cases with missing source setup/oracle/evidence text are explicitly marked for owner clarification rather than invented. All cases remain PROPOSED / NOT RUN; no implementation, CI or runtime result is claimed.


## 8M. Integrated EDI / EVT / XSYS assertion-record expansion

The three integrated suites now contain independent logical assertion records for all 36 cases: EDI-001..012 in S03-DOC-014 §8A, EVT-001..012 in S03-DOC-015 §11A, and XSYS-001..012 in S03-DOC-012 §7A. Each record carries fixture/setup, stimulus, PASS/FAIL oracle, evidence and explicit BLOCKED/INCONCLUSIVE treatment. The XSYS records preserve the scenario sequence, telemetry and source references; EDI preserves its original assertion references; EVT preserves its original evidence categories.

This closes the documentation gap for logical verdict records across the 36 integrated cases. It does not make them §6A-complete at implementation level: stable observation pointers, owner-approved event/state/clock contracts, executable fixtures and concrete run evidence remain pending. All 36 remain PROPOSED / NOT RUN.


## 8N. Failure recovery assertions, Session 02 response protocol and index traceability

- **FMR catalogue:** S03-DOC-009 §12 expands all 30 catalogue entries FMR-001..030 into individual logical records containing subsystem, detection/setup, stimulus, containment/PASS, recovery/degraded behavior, FAIL, evidence, BLOCKED and INCONCLUSIVE.
- **Session 02 response readiness:** S03-DOC-016 §9 defines the per-question sourced response record, status gates, partial-support handling, change-impact rules and dependency-to-test mapping for S02-S03-01..19. The 19 owner responses remain UNRESOLVED; no answer or approval has been inferred.
- **Index synchronization:** S03-DOC-006 now reflects the new per-case assertion records for FMR/EDI/EVT/XSYS and the Session 02 response/closure protocol, and adds a traceability row for FMR-001..030.
- **Audit boundary:** these are documentation and traceability updates only. They do not establish recovery implementation, owner contracts, runtime results or accepted status. All 30 FMR cases remain PROPOSED / NOT RUN; all 19 Session 02 questions remain UNRESOLVED.


## 8O. Recovery acceptance scenario assertion expansion

S03-DOC-009 §13 now contains 16 individual FMR-T01..T16 assertion records with fixture/setup, stimulus, PASS/FAIL oracle, evidence focus, and explicit BLOCKED/INCONCLUSIVE verdict rules. Each case is mapped to related FMR-001..030 catalogue entries where applicable. The mapping is a traceability aid, not a claim that a scenario exhaustively verifies every linked failure mode.

S03-DOC-006 was synchronized to describe both the 30 catalogue assertion records and 16 recovery scenario assertion records. All 16 recovery scenarios and 30 failure-mode assertions remain PROPOSED / NOT RUN; no recovery implementation or runtime result is implied.


## 8P. FMR catalogue-to-recovery-scenario coverage closure

A static crosswalk found that the original 16 recovery scenarios referenced 21 of 30 failure-mode catalogue IDs; nine modes had no linked recovery scenario: FMR-006, 007, 008, 009, 012, 013, 014, 020 and 030. S03-DOC-009 §13 now adds FMR-T17..T25 for those exact gaps. The expanded suite therefore has 25 recovery scenarios and covers all 30 catalogue IDs at least once by explicit reference.

S03-DOC-006 now reports 25 recovery acceptance scenarios. This is traceability coverage only, not exhaustive test coverage or execution. All FMR-T01..T25 and FMR-001..030 assertions remain PROPOSED / NOT RUN.


## 8Q. Global namespace, RULE-016 oracle and verification-readiness audit

- **Identifier namespace:** a cross-document scan found that generic event-integrity invariants `EVT-01/02` were visually confusable with the numbered EVT-001..012 scenario suite. The generic invariants have been renamed `EINT-01/02` in the fixture standard, EDI assertion references, Session 02 checklist, integrated crosswalk and this audit. EVT-001..012 remain unchanged as scenario IDs.
- **RULE-016 omission:** the State Transition Oracle Matrix previously lacked a dedicated oracle for referee positioning/observation and authorized evidence channels. It now adds a RULE-016 / REF-POS-001..006 evidence-acquisition oracle and coverage crosswalk. This closes documentation mapping, not perception validation or competition approval.
- **Verification readiness:** S03-DOC-008 §10A adds a suite-level inventory and V0 static-review checklist plus V1–V5 promotion gates. It explicitly marks the inventories as overlapping/non-additive and preserves all execution levels as NOT RUN.
- **Index:** S03-DOC-006 now indexes RULE-016 oracle coverage and the EINT-01/02 invariant namespace.

The audit is static and limited to the 19 registered Session 03 deliverables. It does not certify semantic correctness of owner contracts, implementation, CI, Unreal build or runtime acceptance.


## 8R. Explicit Match Rules oracle crosswalk completion

A deeper comparison of the State Transition Oracle Matrix against the authoritative RULE-001..016 group table found that shorthand references did not expose a complete rule-by-rule mapping, and the matrix had combined offside/foul without separate oracles and lacked a dedicated penalty oracle. S03-DOC-018 §4 and §7.2 now provide separate offside (RULE-004), foul (RULE-005) and penalty (RULE-008) oracles, plus one explicit row for each RULE-001..016 group mapped to its detailed scenario family (CLK, BAL, GOAL, OFF, FOU, ADV, CARD, PEN, FK, TI, CG, KO, SUB, ABN, VAR, REF-POS).

The generic restart lifecycle remains shared, while free kick, throw-in, corner/goal kick and kick-off retain distinct legal subtype mappings. This closes the static rule-ID mapping gap; it does not certify legal correctness, competition applicability or execution.

## 8S. IFAB 2026/27 amendment-to-scenario coverage audit

A source-led review compared S03-DOC-002 §17/§21 and its 75 supplemental Match Rules scenarios with the IFAB *Law changes 2026/27* document updated July 2026 and Circular No. 32. The audit found that the earlier source note and broad scenario families did not, by themselves, establish dedicated oracles for several amendments: safe covered accessories; advantage after an incorrectly taken restart when the ball is in play; dropped-ball recipient/location clarifications; accidental double touch in match penalties and shoot-outs; simultaneous kicker/goalkeeper offences; DOGSO advantage followed by a goal; senior ‘A’ international friendly substitution allowance; optional body-camera/technology evidence availability; the ‘Only the captain’ future effective-date gate; and the seven-player threshold exceptions in the current Law 3 text.

S03-DOC-002 §21 now adds an explicit amendment-to-existing-scenario crosswalk, classifies each item as BASELINE LAW, CONDITIONAL FORMAT, COMPETITION OPTION, TRANSITIONAL/FUTURE EFFECTIVE DATE or TRIAL/NOT A UNIVERSAL RULE, and defines 13 supplemental logical assertion records LAW26-27-001..013. Existing TI-005, CG-005, SUB-006, SUB-009 and VAR-011..013 remain useful candidates, but their presence is not treated as proof of complete legal oracle coverage. The 13 new records are additional to the 75-case supplement, not included in its count.

The source baseline was refreshed against the July 2026 IFAB law-change document and Circular No. 32. This matters because a summary from the initial announcement alone is not a complete change register. The new records remain PROPOSED / NOT RUN; no legal sign-off, competition adoption, implementation, CI or runtime acceptance is claimed. The Session 04 ruleset/provenance owner and Session 01 competition-policy owner must supply effective-date, competition-format and option decisions before affected cases can execute.



## 8T. Law 12 sanction-oracle precision and amendment delta

A line-level check of the IFAB 2026/27 Law Changes document (updated July 2026) refined the new penalty and disciplinary assertions in S03-DOC-002 §21. LAW26-27-005 now states the in-match penalty accidental-double-touch consequence precisely: goal from the kick → retake; no goal → indirect free kick. LAW26-27-006 separately states the shoot-out consequence: goal → retake; no goal → kick recorded as missed. LAW26-27-007 rejects the former automatic caution/indirect-free-kick branch for simultaneous kicker/goalkeeper offences and follows the current Law 14 table. LAW26-27-008 now specifies no disciplinary sanction for DOGSO when advantage results in a goal, includes the unsuccessful handball attempt to prevent a goal when advantage is played, and records attackers among the DOGSO considerations.

The same source review identified Law 12 changes to delay-of-restart caution examples and added LAW26-27-014. The amendment crosswalk now maps these changes explicitly. LAW26-27-001..014 are logical assertions only, all PROPOSED / NOT RUN. No runtime or legal approval is inferred.



## 8U. Full 2026/27 amendment delta — competition options and edge cases

A second source pass used the current IFAB Law changes page, including additional changes approved on 28 April 2026, rather than relying only on the AGM circular summary. It identified further matters that needed explicit treatment: the optional Law 12 sending-off offences for protest walk-offs/encouragement and provocative mouth-covering; the Law 7 default replay disposition for abandoned matches and in-principle forfeiture where a responsible team causes abandonment because it has fewer than seven players; the ten-second substitution window for multiple substitutions in one stoppage being measured from the last substitution indicated; and the Law 5 injury exceptions to the one-minute off-field protocol.

S03-DOC-002 §21 now includes LAW26-27-015..019 for these cases and strengthens LAW26-27-010, LAW26-27-011 and VAR-011 applicability wording. The amendment-specific suite is therefore LAW26-27-001..019 (19 logical assertion records), additional to the 75-case supplemental suite. Optional offences and technologies remain gated by explicit competition adoption; the Law 7 disposition remains subject to competition regulations. All 19 are PROPOSED / NOT RUN.


## 8V. IFAB 2026/27 row-level crosswalk and applicability audit

S03-DOC-019 was created from the current draft-branch S03-DOC-004 source. A static extraction of scenario headings returned **75 headings and 75 unique IDs**, spanning CLK, BAL, CARD, FK, TI, CG, KO, SUB, ABN, REF-POS, ADV and VAR. The new crosswalk contains one row for each extracted ID and maps it to its primary Law/protocol family and applicability class. The source baseline is the official IFAB Laws of the Game 2026/27 edition, effective 1 July 2026.

The audit identified a wording risk in CARD-007 and ABN-003: “configured minimum threshold” could imply an arbitrary competition threshold. S03-DOC-004 was corrected to state Law 3's seven-player baseline, the deliberate-departure no-resume rule, and only IFAB-permitted category modifications/exact temporary exceptions. Competition regulations remain relevant to delegated result/forfeit consequences, not as an unrestricted threshold override.

The crosswalk also distinguishes: (a) five-second countdown only for unfair/deliberate delay in TI-005/CG-005; (b) competition-sourced substitution limits and separate injury protocol exceptions; (c) practical referee-positioning guidance from mandatory match-state law; (d) approved VAR deployment from the competition-option corner review; and (e) event idempotency/replay/correction requirements from IFAB legal clauses.

Verification scope: source-text extraction and documentation comparison only. It does not prove semantic legal correctness of every detailed oracle, run any scenario, approve a competition's ruleset, or replace Session 04 review. S03-DOC-019 and all 75 scenarios remain PROPOSED / NOT RUN. Official source: IFAB Laws of the Game 2026/27, effective 1 July 2026; https://downloads.theifab.com/downloads/laws-of-the-game-202627-double-pages?l=en.


Static registration update: S03-DOC-019 is now registered as the IFAB 2026/27 source-to-scenario crosswalk. The registered Session 03 package count is 19 documents; the crosswalk extraction itself is 75/75 unique scenario IDs. The row-level RULE mapping was checked against S03-DOC-018 §7.2 and aligned: CG-001..008 → RULE-011; KO-001..005 → RULE-012.


## 8W. Law 3 minimum-player exclusions — explicit text verified and corrected

A fresh source check against the official IFAB 2026/27 Law changes page and detailed Law 3 text found that the previous Session 03 interpretation was too restrictive. Law 3 expressly states that the seven-player minimum does not include temporary dismissals or one-minute periods off the field connected with the Time-limited substitution protocol or Off-field treatment and assessment protocol. This is an explicit Law-level exclusion, not an exception inferred from a competition rule.

S03-DOC-004 CARD-007, ABN-003 and LAW26-27-013 and S03-DOC-019 §5.3 have been corrected to apply those exact exclusions, retain the deliberate-departure no-immediate-stop / no-resume-after-ball-out rule, and prevent extending the exclusions to ordinary injury absence, unrelated substitution delay or other temporary unavailability. Competition regulations still govern delegated result/forfeit consequences and any permitted category modifications must be sourced.

The prior wording that blocked the temporary-state interaction pending a generic authoritative interpretation is superseded. Remaining BLOCKED conditions are limited to missing participant-status classification, protocol timing/evidence, category applicability or competition-specific consequence. This is a source-text correction and documentation verification, not legal sign-off or runtime acceptance.

## 8X. Current 19-document inventory and final crosswalk verification

A fresh GitHub fetch verified all **19/19** registered Session 03 Markdown deliverables exist on the current draft branch and contain substantive content. This is a current inventory check; the earlier 18-document scans in §§8A–8Q are retained as historical audit snapshots from before S03-DOC-019 was created.

The IFAB source-to-scenario crosswalk was fetched again after its last edit. It contains **75 row records and 75 unique scenario IDs**. Its restart mapping matches S03-DOC-018 §7.2: CG-001..008 → RULE-011 and KO-001..005 → RULE-012. The Match Rules source was also fetched after the wording changes: TI-005/CG-005 are framed as five-second countdowns for unfair/deliberate delay, not competition opt-ins; CARD-007/ABN-003 use the Law 3 seven-player baseline; LAW26-27-013 no longer invents a general temporary-state exemption.

This check confirms document existence and source-text alignment only. It does not establish legal approval, owner acceptance, implementation, CI, runtime or Unreal evidence. All 75 scenarios, 19 amendment assertions and S03-DOC-019 remain PROPOSED / NOT RUN; the exact Law 3 temporary-status exclusions are now represented; evidence/status classification and competition-specific consequences remain owner-dependent.


## 8Y. Post-correction Match Rules and amendment assertion structural gate

After the Law 3 and countdown wording corrections, S03-DOC-004 was fetched and re-scanned. The 75 Match Rules scenario headings remain **75/75 unique**. Every one of the 75 scenario blocks still contains all eight required structural labels: Setup, World State, Evidence, Events, Expected, Forbidden, Telemetry and PASS. No scenario block was structurally incomplete.

The 19 amendment-specific logical assertion records LAW26-27-001..019 were also re-scanned. All **19/19 unique** records contain Fixture, Stimulus, PASS, FAIL, Evidence, BLOCKED and INCONCLUSIVE. This is a documentation-shape check only; it does not establish that each legal oracle is correct, evidence is available, or any scenario has run. All remain PROPOSED / NOT RUN.


## 8Z. Law 12 excessive-delay oracle corrected against current text

A source-level check of the official IFAB 2026/27 Law 12 page found that the current “Delaying the restart of play” section still requires a caution where a player excessively delays the restart and expressly includes appearing to take a throw-in then leaving it to a team-mate, delaying leaving for substitution, excessive restart delay and taking a free kick from the wrong position to force a retake. The earlier LAW26-27-014 wording incorrectly implied those examples had been removed. S03-DOC-004 §21.3 and its amendment crosswalk row were corrected to preserve the current positive caution cases, distinguish ordinary/non-excessive setup time, and keep five-second countdown expiry separate from an automatic caution. Source: IFAB Law 12, “Delaying the restart of play”, https://theifab.com/laws/latest/fouls-and-misconduct/ . This is source-text correction only; LAW26-27-014 remains PROPOSED / NOT RUN.


## 8AA. Post-correction structural verification

After the Law 3 and Law 12 source corrections, the current Match Rules document was fetched and re-scanned. It contains 75/75 unique Match Rules scenario headings; every scenario retains all eight required fields (Setup, World State, Evidence, Events, Expected, Forbidden, Telemetry and PASS). The amendment supplement contains LAW26-27-001..019 with 19/19 unique IDs and all seven required logical assertion fields (Fixture, Stimulus, PASS, FAIL, Evidence, BLOCKED and INCONCLUSIVE). The Law 3 exclusions are explicit in CARD-007, ABN-003 and LAW26-27-013; LAW26-27-014 now preserves the current Law 12 excessive-delay caution examples and separates them from ordinary setup time and countdown expiry. This verifies source-text and documentation structure only; all cases remain PROPOSED / NOT RUN.


## 8AB. Match Rules PASS oracle specificity audit

A static review found that a subset of the 75 scenario PASS statements described outcomes too generically (for example “correct”, “traceable”, “reproduces” or “one outcome”) without naming the evidence or authoritative transition that proves the verdict. S03-DOC-004 was strengthened in 70 scenario records across clock, boundary, cards, free kicks, throw-ins, corner/goal kicks, kick-off, substitutions, abandonment, referee positioning and advantage. The revised PASS clauses now identify the relevant evidence ledger/provenance, rule/configuration basis, state transition, duplicate/replay guard or uncertainty handling as appropriate to each case. The remaining five scenario PASS statements were reviewed and retained where already scenario-specific or dependent on an unapproved model/parameter; they were not mechanically expanded with invented thresholds. A second pass also strengthened the protocol/correction oracles for TI-005, CG-005/006/007/008, SUB-008, ABN-005/006, REF-POS-003, ADV-003/006 and VAR-011/012/013. Structural recheck: 75 scenario records remain present; the amendment supplement remains LAW26-27-001..019. This is oracle-text strengthening only; all cases remain PROPOSED / NOT RUN.


## 8AC. Detailed-suite and full rule-group scope reconciliation

A fresh static comparison of S03-DOC-004, S03-DOC-008 §7.2 and S03-DOC-019 was performed to detect apparent coverage holes caused by different suite boundaries. Results: **75/75** unique scenario headings in the expanded Match Rules supplement; **75/75** corresponding unique crosswalk rows; every row has one primary RULE mapping; no missing or orphan IDs; and the state-transition matrix lists **RULE-001..016 (16/16)**. The 75-case supplement comprises CLK, BAL, CARD, FK, TI, CG, KO, SUB, ABN, REF-POS, ADV and VAR-011..013. The core Referee Decision Specification separately covers GOAL, OFF, FOU, PEN and VAR-001..010. LAW26-27-001..019 remain a separate amendment-assertion layer, not silently added to the 75 count.

Finding: no ID-level coverage hole was found in the declared scope. The separation is intentional and must remain visible in reporting: do not describe the 75-case crosswalk as the complete count of every Session 03 referee scenario. RULE-015's VAR coverage is split across the core and supplemental suites; RULE-009..012 retain separate restart subtype oracles over a shared lifecycle. No family is promoted to runtime PASS. This audit is static documentation reconciliation only; legal review, competition applicability, implementation, CI, runtime and owner acceptance remain open.


## 8AD. Current inventory and PASS-oracle follow-up

The current deliverable index registers S03-DOC-001..019 (19/19 documents). Earlier 18-document heading/marker scans and their counts remain historical checkpoints only; they must not be quoted as current package totals. A stale document reference in the earlier Match Rules audit paragraph was corrected from S03-DOC-002 to S03-DOC-004.

A further review of concise PASS clauses in S03-DOC-004 strengthened nine additional scenarios: BAL-002, CARD-004, CARD-005, CARD-008, FK-003, TI-006, CG-001, CG-004 and KO-002. The clauses now specify observable geometry, incident/player identity, disciplinary ledger, rule/configuration basis, restart entitlement and authorization evidence. This supplements the prior 70/75 pass and targeted protocol corrections; it is not a claim that the remaining five were all weak or that any case ran.


## 8AE. Current 19-document cross-reference and scenario-oracle lint

A fresh fetch of all S03-DOC-001..019 files on the current draft branch succeeded (19/19). The deliverable index contains 19 unique document rows; every registered filename exists; filename-style Session 03 cross-references found across the package resolve to one of those 19 files. The current audit no longer labels the historical 18-document scan as current, and the 75-scenario source attribution points to S03-DOC-004.

A scenario-record lint on S03-DOC-004 found 75/75 unique scenario headings, each with Setup, World State, Evidence, Events, Expected, Forbidden, Telemetry and PASS; no required field is absent and no Expected, Forbidden or PASS field is blank. The check does not establish semantic correctness or prove that Expected/Forbidden/PASS are logically exhaustive in every edge case. It identifies no structural contradiction, but nuanced legal branches still require Session 04 source/competition review and runtime evidence. The additional nine concise PASS clauses are recorded in §8AD and the handoff §1AK.

This is a current static documentation check only. No test execution, implementation, CI, Unreal build, runtime acceptance or legal approval is claimed.


## 8AF. Final handoff publication

S03-DOC-020 publishes the consolidated Session 03 progress report and explicit Session 01 action list. It records the current 19 specialist deliverables, latest static-quality results, unresolved owner dependencies, branch divergence and the boundaries of work not performed. This report is a handoff artifact, not approval or closure of any owner decision. The report is stored on the Session 03 draft branch only.


## 8AG. Handoff artifact count distinction

The index now registers 20 artifacts: 19 specialist deliverables (S03-DOC-001..019) plus S03-DOC-020, the final Project Control handoff report. References in earlier audit sections to a 19-document specialist inventory refer to the 19 substantive workstream deliverables; the handoff report is a separate control artifact and is not counted as a twentieth specialist specification. Inventory checks should report both figures to avoid ambiguity.
