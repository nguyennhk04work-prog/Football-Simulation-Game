# SESSION 03 — Session 02 Integration Contract Review Checklist v0.1

- Date: 2026-12-29
- Status: PROPOSED — OWNER REVIEW CHECKLIST
- Prepared by: Session 03
- Audience: Session 02 Architecture & Interface
- Scope: logical requirements needed to instantiate Session 03 AI, Match Rules, Referee, XSYS and EDI acceptance suites.
- Non-goal: this checklist does not prescribe the physical design or pre-empt Session 02 ownership.

## 1. How to use

For every row, Session 02 should record one of: **CONFIRMED**, **PROPOSED**, **UNRESOLVED**, **NOT APPLICABLE**. Each CONFIRMED item must cite its owning document/decision and version. Do not treat a verbal assumption or test-harness convenience as an approved runtime contract.

## 2. State and authority boundaries

| ID | Contract question for Session 02 | Session 03 use | Required evidence/reference | Status |
|---|---|---|---|---|
| S02-S03-01 | Which component owns authoritative World State and Match State? | AI/referee state assertions | Owner + state transition authority | UNRESOLVED |
| S02-S03-02 | How is per-agent Agent Knowledge isolated from World State? | PER/XSYS knowledge-leakage tests | Read boundary and permitted observation path | UNRESOLVED |
| S02-S03-03 | Which system commits possession/control, score, sanctions and restart? | XSYS-001/002/007/009 | Authoritative mutation owner per state domain | UNRESOLVED |
| S02-S03-04 | How are candidate incidents distinguished from confirmed decisions and committed state? | OFF/FOU/GOAL/PEN/VAR | Lifecycle and transition guard | UNRESOLVED |
| S02-S03-05 | How are action request, acceptance, execution and physical outcome represented distinctly? | AI and possession acceptance | Action lifecycle contract | UNRESOLVED |

## 3. Event semantics, causality and delivery

| ID | Contract question for Session 02 | Session 03 use | Required evidence/reference | Status |
|---|---|---|---|---|
| S02-S03-06 | What is the authoritative identity/lineage mechanism for logical occurrences and decisions? | XSYS/EDI correction and traceability | Event/decision identity contract | UNRESOLVED |
| S02-S03-07 | Which causal/order guarantees are supported, and within what scope? | EDI-003/004/009/010 | Explicit ordering guarantee and limits | UNRESOLVED |
| S02-S03-08 | How are duplicate delivery and repeated application made safe? | EDI-001/002 | Idempotency/deduplication contract | UNRESOLVED |
| S02-S03-09 | How are late evidence and delayed notifications distinguished from occurrence/reference time? | XSYS-003/010/011; EDI-003 | Time semantics and provenance | UNRESOLVED |
| S02-S03-10 | What happens when a predecessor is missing or a consumer detects a gap? | EDI-005/006 | Gap detection and recovery/resync contract | UNRESOLVED |
| S02-S03-11 | How is a correction represented without destroying original lineage? | XSYS-010/012; EDI-007/008/012 | Supersession/correction contract | UNRESOLVED |
| S02-S03-12 | What is the authoritative clock source and legal reference-moment policy? | XSYS-003/009/011; EDI-003/009 | Clock ownership, snapshots and supported precision | UNRESOLVED |

## 4. Replay and reproducibility

| ID | Contract question for Session 02 | Session 03 use | Required evidence/reference | Status |
|---|---|---|---|---|
| S02-S03-13 | What replay guarantee is supported (same build/config, same platform, cross-platform)? | PER-012; XSYS-010/012; EDI-011/012 | Explicit supported scope; do not assume bitwise lockstep | UNRESOLVED |
| S02-S03-14 | What authoritative checkpoint/state is needed to reconstruct a match segment? | EDI-011/012 | Checkpoint and state reconstruction contract | UNRESOLVED |
| S02-S03-15 | How do consumers reconcile stale snapshots and corrected history? | XSYS-012; EDI-004..008 | Version/reconciliation and resynchronization behavior | UNRESOLVED |

## 5. Telemetry and testability

| ID | Contract question for Session 02 | Session 03 use | Required evidence/reference | Status |
|---|---|---|---|---|
| S02-S03-16 | Can traces correlate observation → assessment → decision → action → outcome? | AI error attribution | Causal trace capability | UNRESOLVED |
| S02-S03-17 | Can harness-only World State be captured without exposing it to runtime AI? | Fixture standard | Test/runtime isolation evidence | UNRESOLVED |
| S02-S03-18 | Can tests inspect state transitions and rejected/duplicate/stale consumer applications? | Fixture + EDI suite | Assertion hooks or supported diagnostics | UNRESOLVED |
| S02-S03-19 | Which guarantees are deterministic and which are statistical/behavioral? | Prototype evidence plan | Reproducibility and acceptance boundary | UNRESOLVED |

## 6. Minimum mapping expected back to Session 03

Session 02 response should provide:
1. Contract/document/decision reference and version for each CONFIRMED item.
2. Exact owner and boundary for each authoritative state domain.
3. Explicit unsupported or unresolved guarantees; do not infer them.
4. A mapping from logical Session 03 concepts to physical contract concepts, including any renamed or intentionally omitted concept.
5. Test-harness access method that preserves Agent Knowledge isolation.
6. Known limitations affecting XSYS/EDI testability and proposed follow-up owner.

## 7. Scenario-to-contract routing

- Perception/Agent Knowledge: PER-001..012; XSYS-001/005; KNOW-01/02.
- Action and possession: XSYS-001/002/005/006; AI-01; STATE-03.
- Referee and state resolution: XSYS-002..011; REF-01/02; STATE-04/05/06/07.
- Duplicate/delay/reorder/correction: EDI-001..010; EINT-01/02.
- Replay and consumers: XSYS-010/012; EDI-011/012; REP-01; PRES-01.

## 8. Status

All checklist rows are currently **UNRESOLVED** in this Session 03 document pending Session 02's authoritative response. This is not a claim that Session 02 lacks work elsewhere; it means this handoff has not yet recorded a verified mapping.

**Status: PROPOSED — FOR SESSION 02 OWNER REVIEW.**


## 9. Owner response capture and closure protocol (proposed)

This section makes the existing 19 questions straightforward to close when Session 02 supplies authoritative answers. It does not answer any question on Session 02's behalf and does not change the current UNRESOLVED status of any row.

### 9.1 Required response record per question

For each S02-S03-01..19, record:

| Field | Required content |
|---|---|
| Checklist ID | Exact stable ID (S02-S03-01..19) |
| Owner response | CONFIRMED / PROPOSED / UNRESOLVED / NOT APPLICABLE |
| Authoritative source | Repository path or decision ID, exact version/revision and section |
| Responsible owner | Owning subsystem/session and accountable role |
| Contract statement | Concise statement of the supported behavior and boundary |
| Supported scope | Builds/configurations/platforms/competition contexts covered |
| Explicit exclusions | Unsupported cases and guarantees that must not be inferred |
| Session 03 mapping | Logical concept(s), scenario(s) and assertion(s) affected |
| Test access | Supported harness/diagnostic method and Agent Knowledge isolation boundary |
| Evidence | Source reference and, when implemented, test/build/run evidence |
| Follow-up | Gap, action owner and next review condition |

### 9.2 Status gates

- **CONFIRMED:** source and version are cited; the source is authoritative for the stated scope; owner and boundary are explicit; exclusions are recorded. A verbal answer or undocumented implementation observation is insufficient.
- **PROPOSED:** owner has supplied a candidate contract but approval/effective status is pending. Session 03 may map it provisionally but must retain dependent scenarios as REVIEW_PENDING/BLOCKED for cross-system acceptance.
- **UNRESOLVED:** no sufficiently sourced answer exists, or the source conflicts with another owner contract. Keep dependent acceptance blocked.
- **NOT APPLICABLE:** the owner explains why the question does not apply, cites the scope that excludes it, and identifies any replacement contract. Silence or omission is not N/A.

### 9.3 Change-impact and closure rules

1. Update only the row(s) supported by the response; do not bulk-close neighboring questions by implication.
2. Record the exact source version/revision and the date of review. If the source later changes, re-open affected mappings.
3. For renamed concepts, map old logical term → new owner term explicitly; do not silently drop a requirement.
4. For partially supported behavior, split the supported and unsupported scope in the response record; do not mark the entire question CONFIRMED.
5. Re-run affected traceability checks for PER, TEAM, INT-AI, XSYS, EDI, EVT, Referee, Match Rules, replay and state-transition assertions.
6. Preserve a history of prior responses and supersession; never overwrite a previously confirmed source without recording what changed.
7. Session 03 records the mapping and impact. Session 02 remains the authority for its owned architecture/interface contracts.

### 9.4 Dependency-to-test impact map

| Contract IDs | Primary affected assertions | Minimum re-review |
|---|---|---|
| 01–05 | PER, TEAM, INT-AI, XSYS-001..009, referee/state transition | Authority, Agent Knowledge isolation, action lifecycle, candidate/commit boundary |
| 06–12 | EDI-001..010, EVT-001..012, XSYS-002..012 | Identity, causality, ordering, duplicate, late evidence, correction, clock |
| 13–15 | PER-012, EDI-011/012, XSYS-010/012, FMR-024/028 | Replay scope, checkpoint, consumer reconciliation |
| 16–19 | AI telemetry, fixture/evidence standard, assertion oracle matrix, verification plan | Trace correlation, harness isolation, state inspection and determinism scope |

### 9.5 Current status preservation

All 19 rows remain **UNRESOLVED** until Session 02 supplies the required sourced responses. This protocol improves response capture and closure discipline; it is not evidence that any contract has been received, confirmed or implemented.
