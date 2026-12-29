# SESSION 03 — Integrated Scenario Crosswalk & Suite Consolidation v0.1

- Date: 2026-12-29
- Status: PROPOSED — DOCUMENTATION RECONCILIATION / NOT EXECUTED
- Owner: Session 03
- Applies to: S03-DOC-012..016 and their dependencies on S03-DOC-001..010.
- Authority: Simulation is authoritative; this document is a navigation and coverage map, not a new runtime contract.

## 1. Purpose

Consolidate the relationship between the integrated scenario suite (XSYS), event delivery/order/correction suite (EDI), supplemental event-integrity suite (EVT), fixture/evidence standard and Session 02 integration checklist. This prevents duplicate test definitions from being mistaken for independent coverage.

No existing deliverable is deleted or silently superseded. The consolidation recommendations below remain PROPOSED until Session 01 and relevant specialist owners review them.

## 2. Source-of-truth hierarchy proposed

| Concern | Primary source | Supporting source | Reconciliation rule |
|---|---|---|---|
| Integrated football interaction behavior | Cross-System Interaction Acceptance (XSYS-001..012) | AI, Referee, Match Rules and Adversarial suites | XSYS defines the end-to-end scenario; lower-level suites retain subsystem-specific assertions |
| Fixture manifest and evidence bundle | Integrated Test Fixture & Evidence Bundle Standard (S03-DOC-013) | Supplemental fixture section in S03-DOC-015 | Use S03-DOC-013 as the reusable fixture template; do not maintain two competing fixture manifests |
| Duplicate/delay/reorder/gap/stale/correction delivery behavior | Event Delivery, Ordering & Correction Integrity (EDI-001..012) | Supplemental EVT-001..012 | EDI is the primary delivery-integrity suite; EVT is a cross-system state-assertion overlay |
| Before/after state assertions | Fixture Standard assertion catalogue + Match Rules Event/State Traceability | Supplemental EVT assertions | Reuse assertion IDs where semantically identical; add new IDs only for genuinely new invariants |
| Session 02 contract questions | Session 02 Integration Contract Review Checklist (S02-S03-01..19) | Issues #114 and Session 03 traceability | Contract answers require owner document/decision references; no inference from proposed tests |
| Consumer correction/resynchronization | EDI + XSYS-010/012 | Session 07 handoff | Session 07 remains consumer owner; no presentation authority |

## 3. XSYS-to-assertion crosswalk

| Scenario | Primary behavior under test | Required assertion families | Event-integrity overlay | Contract dependency |
|---|---|---|---|---|
| XSYS-001 | Perception-limited pass; action intent vs executed action vs control | KNOW-01/02, AI-01, STATE-02/03 | EDI-001/002 | S02-S03-01/02/03/05/16/17 |
| XSYS-002 | Interception, tackle/contact and foul are distinct | STATE-02/03, REF-01/02 | EDI-001/003/010 | S02-S03-03/04/09/12/18 |
| XSYS-003 | Offside reference moment vs delayed involvement | STATE-07, REF-01/02, EINT-02 | EDI-003/009 | S02-S03-06/09/12/16 |
| XSYS-004 | Advantage and uncertain possession; preserve foul lineage | STATE-03/05, REF-01/02, EINT-02 | EDI-003/007 | S02-S03-03/04/06/11/12 |
| XSYS-005 | Pressing communication, action execution and transition after recovery | KNOW-01/02, AI-01, STATE-03 | EDI-001/004 | S02-S03-02/03/05/07/16 |
| XSYS-006 | Goalkeeper claim, contact evidence and control determination | STATE-02/03, REF-01/02 | EDI-001/003 | S02-S03-03/04/09/16/18 |
| XSYS-007 | Goal candidate vs confirmation and single score mutation | STATE-01/04, REF-01/02, EINT-01 | EDI-001/002/003 | S02-S03-03/04/06/08/12/18 |
| XSYS-008 | Prior offence invalidates goal candidate; correct restart/score | STATE-01/04/05/07, REF-01/02, EINT-02 | EDI-003/007/009 | S02-S03-03/04/06/09/11/12 |
| XSYS-009 | Penalty, encroachment, outcome and retake | STATE-01/05/06/07, REF-01/02 | EDI-001/002/009/010 | S02-S03-03/04/07/08/12/18 |
| XSYS-010 | Authorized VAR correction after consumer publication | STATE-01/04/05, EINT-01/02, PRES-01, REP-01 | EDI-007/008/012 | S02-S03-06/08/10/11/13/14/15 |
| XSYS-011 | Period boundary and active incident/restart | STATE-01/05/07, REF-01/02 | EDI-009/010 | S02-S03-07/09/12/14 |
| XSYS-012 | Replay and presentation resync after corrected restart | STATE-01/05/07, EINT-02, PRES-01, REP-01 | EDI-004/005/006/007/008/011/012 | S02-S03-06/07/10/11/13/14/15/18 |

Assertion IDs are drawn from the fixture standard and existing state traceability. This table is a proposed mapping, not proof that the implementation exposes these assertions.

## 4. EDI and EVT overlap analysis

| Integrity concern | EDI coverage | EVT coverage | Proposed disposition |
|---|---|---|---|
| Duplicate observation/delivery | EDI-001/002 | EVT-001 | Keep EDI as canonical delivery test; EVT-001 becomes cross-system assertion overlay |
| Delayed evidence/reference moment | EDI-003 | EVT-002 | Keep EDI scenario; reuse EVT temporal assertions where relevant |
| Reordered notifications | EDI-004 | EVT-003 | Keep EDI scenario; map EVT state-regression guard |
| Missing predecessor/gap | EDI-005 | Not explicit | EDI remains sole primary case |
| Stale consumer snapshot | EDI-006 | EVT-004 | Keep EDI scenario; EVT adds consumer non-authority assertion |
| Correction after application | EDI-007/008 | EVT-005/008 | EDI remains primary; map EVT lineage and post-publication state assertions |
| Replay after correction | EDI-011/012 | EVT-006/012 | Keep EDI replay cases; EVT supplies integrated period/restart overlay |
| Duplicate correction request | Not a standalone EDI case | EVT-007 | Retain EVT-007 as additional unique coverage |
| Concurrent independent/shared-state incidents | EDI-009/010 | EVT-009/010 | Retain both as complementary; EDI emphasizes delivery/concurrency, EVT emphasizes state invariants |
| Period-end active incident | EDI-009 | EVT-011 | Avoid duplicate execution; combine as one parameterized boundary fixture with two assertion profiles |

## 5. Recommended consolidation actions

1. Treat S03-DOC-013 as the only reusable fixture/evidence template.
2. Retain S03-DOC-014 EDI-001..012 as the primary event delivery/order/correction acceptance suite.
3. Retain unique EVT coverage: duplicate correction request (EVT-007), period-boundary correction/resync (EVT-011/012) and state-before/after overlays.
4. Map overlapping EVT cases to EDI rather than executing duplicate fixtures without a distinct assertion purpose.
5. Keep XSYS-001..012 as end-to-end football interaction tests; do not absorb them into EDI/EVT.
6. After owner review, consider moving duplicate fixture prose and overlapping event scenarios in S03-DOC-015 into an appendix or retiring only the redundant portions. No deletion is authorized by this proposal.
7. Preserve independent test verdicts only when the assertion oracle or failure mode is genuinely distinct.

## 6. Execution and verdict discipline

- One fixture may support multiple test assertions, but each assertion must have its own result and evidence pointer.
- A shared fixture does not mean one PASS automatically passes every mapped scenario.
- A failed prerequisite contract makes the affected case BLOCKED, not PASS or FAIL.
- Static crosswalk review may be marked DOCUMENTATION CHECKED only.
- No scenario in this crosswalk is executed; all remain PROPOSED / NOT RUN.

## 7. Owner review required

| Owner | Review request | Expected output |
|---|---|---|
| Session 01 | Approve document hierarchy and any retirement/merge scope | Recorded scope decision; no silent deletion |
| Session 02 | Confirm state/event/clock/replay mappings | Sourced answers to S02-S03-01..19 |
| Session 04 | Confirm ruleset identity/effective applicability for fixtures | Ruleset provenance contract |
| Session 05 | Confirm actor identity/availability and missing-value semantics | Player fixture input contract |
| Session 07 | Confirm consumer correction/resync assertions | Presentation consumer contract |
| Test harness owner | Map logical assertions to executable probes | Harness mapping and evidence format |

## 8. Status

**PROPOSED / NOT EXECUTED.** This crosswalk is a documentation reconciliation artifact. It does not approve physical schemas, event ordering, delivery guarantees, clock precision, replay guarantees, runtime behavior or test results.
