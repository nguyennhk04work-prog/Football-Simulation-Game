# SESSION 03 — Documentation Consistency & Coverage Audit v0.1

- Date: 2026-12-29
- Status: PROPOSED — STATIC DOCUMENT REVIEW
- Compared branch: `docs/session-03-referee-specification-draft-20261229`
- Canonical comparison base: `docs/project-control-master-handoff-20261226`
- Scope: seventeen Session 03 Markdown deliverables present on the draft branch at the latest incremental audit.
- Method: fetch current branch files, inspect headings/tables/status language, compare scenario IDs and cross-references. No source code, build or runtime execution.

## 1. Executive result

The ten-file Session 03 package is internally navigable and preserves the main architecture boundaries:
- Simulation/Referee owns authoritative match outcomes.
- Agent Knowledge remains distinct from harness-only World State.
- Candidate evidence, decision, committed state and consumer notification remain separate.
- Logical event names are not physical event/API approvals.
- Presentation is a consumer, not an authority.
- All scenario/test packages remain proposals; execution evidence is not claimed.

The static review identified documentation-maintenance corrections, which are recorded in this audit and applied to the index/handoff:
1. The handoff's branch divergence numbers were stale.
2. The handoff's merge instruction still referred to six deliverable files although the branch now contains ten Session 03 documents.
3. The handoff's section 1B numbering repeated item 5.
4. The requirements traceability matrix did not yet reference the newly added adversarial, recovery and verification documents.

These are documentation consistency defects, not runtime defects.

## 2. Inventory and structural checks

| Artifact | Structural result | Scope check |
|---|---|---|
| Referee Decision & Acceptance | Fetched; 12 main sections; detailed five-layer decision model and open dependencies | PROPOSED / NOT APPROVED |
| Match Rules Detailed Acceptance | 75 scenario headings; 75 unique IDs; no duplicate heading IDs found | PROPOSED / NOT APPROVED |
| AI Perception & Match AI Acceptance | 22 primary scenario headings (12 PER + 10 TEAM); cross-integrity cases are separately indexed in document | PROPOSED |
| Gameplay Event Semantics | Fetched; logical event taxonomy, lifecycle and integrity requirements | PROPOSED |
| Adversarial Cross-System Acceptance | 29 scenario headings; 29 unique IDs; no duplicate heading IDs found | PROPOSED |
| Match Rules Event-State Traceability | RULE-001..016 coverage and state transition guards present | PROPOSED |
| Failure Mode & Recovery | FMR-001..030 and 16 recovery acceptance tests described | PROPOSED |
| Prototype Verification & Evidence Plan | V0–V5 verification levels and execution status table present | PROPOSED |
| Deliverable Index | S03-DOC-001..010 registered | PROPOSED |
| Cross-document Audit & Handoff | Cross-session owners, issue status, branch hygiene and Session 01 request | PROPOSED |

Counts are local to each artifact's declared scope. They must not be summed as if all scenario families were mutually exclusive: several test families intentionally exercise the same underlying requirement from different angles.

## 3. Cross-document invariant review

| Invariant | Result | Notes |
|---|---|---|
| Simulation is authoritative | CONSISTENT | No document grants Presentation authority to mutate score or Match State. |
| Agent Knowledge is observer-scoped | CONSISTENT | Harness World State is reserved for test assertions; hidden-state leakage is explicitly negative-tested. |
| Candidate vs confirmed | CONSISTENT | Candidate events do not themselves commit score, sanction or restart state. |
| Request vs execution | CONSISTENT | Action requests/acknowledgements remain distinct from physical execution. |
| Decision vs state resolution | CONSISTENT | Referee decision and authoritative state mutation are separate stages. |
| Event vs command/observation/telemetry | CONSISTENT | Semantic classes are distinguished; physical contract remains Session 02-owned. |
| Duplicate vs distinct incident | CONSISTENT | Same incident can be deduplicated; distinct offences must remain distinct. |
| Correction lineage | CONSISTENT | Original and corrected decisions remain traceable; no destructive history rewrite. |
| Ruleset provenance | DEPENDENCY OPEN | Session 04 must provide source/version/effective date and competition options. |
| Match State, clock, ordering, replay | DEPENDENCY OPEN | Session 02 must define authoritative contracts. |
| Player DNA consumption | DEPENDENCY OPEN | Session 05 must resolve mapping/missingness/provenance; DEC-027 guard remains. |
| Presentation resync/correction | DEPENDENCY OPEN | Session 07 contract remains required. |

## 4. Scenario and acceptance checks

- The detailed Match Rules document contains exactly 75 scenario headings with unique IDs in that document.
- The adversarial document contains exactly 29 scenario headings with unique IDs in that document.
- The AI Perception/Team AI package declares 12 Perception and 10 Team AI primary scenarios; its eight integrity tests are a separate family and must be included when reporting its full coverage.
- The recovery package declares 30 failure modes and 16 recovery tests.
- The integrated cross-system package declares 12 scenarios (XSYS-001..012), spanning AI-to-possession, possession-to-referee, referee-to-restart/state, VAR correction and replay/consumer resynchronization.
- The prototype verification plan distinguishes DEFINED/REVIEW_PENDING from IMPLEMENTED, CI_PASS, RUNTIME_PASS and ACCEPTED.
- No scenario has been marked PASS based solely on authoring.

Static ID checks do not prove that scenario setup, expected outcomes or assertions are correct under the target competition ruleset. Specialist and owner review remains necessary.

## 5. Current branch hygiene

A fresh comparison against `docs/project-control-master-handoff-20261226` reports:
- Status: DIVERGED.
- Ahead/behind counts are intentionally not frozen in this document; re-run the comparison immediately before any PR/merge.
- Session 03 files in the comparison: seventeen at the latest audit; refresh this value after subsequent commits.

The comparison does not authorize merge. Before any PR/merge:
1. Refresh the latest canonical branch.
2. Rebase or cherry-pick the seventeen Session 03 documents onto that base in a controlled review branch.
3. Re-fetch and compare all inherited source baselines.
4. Re-run static ID, reference, section and cross-document checks.
5. Obtain Session 01 review and required specialist-owner approvals.
6. Open a review PR only when the handoff criteria are met.

No rebase, cherry-pick, PR or canonical mutation was performed by this audit.

## 6. Cross-session review state

Issues #114 (Session 02 architecture contracts) and #115 (Session 05 Player DNA boundaries) were checked during this review and remained OPEN with no comments at that check. This is a point-in-time observation, not a claim that no other communication exists outside those issue threads.

Session 04 ruleset provenance, Session 07 Presentation consumption and Session 01 product/VAR policy remain open dependencies.

## 7. Remaining independent work

Can still proceed without resolving cross-session contracts:
- Refine scenario wording and expected assertions.
- Maintain requirement-to-test traceability.
- Add competition-neutral negative tests.
- Review logical event lifecycle, correction and replay semantics.
- Prepare a Session 01 decision log proposal and owner response checklist.
- Prepare test fixture/evidence templates without committing physical schema.

Must not be finalized independently:
- Physical event schema, Match State ownership, authoritative clock/order/replay.
- Player DNA attribute-to-stage mapping.
- Competition ruleset/effective-date policy.
- Presentation consumer/resynchronization contract.
- Product-level VAR and match-abandonment policy.

## 8. Status

PROPOSED — STATIC DOCUMENTATION AUDIT ONLY. It is not specialist approval, code review, CI, build, runtime, rules certification or production acceptance.


## 8. Incremental audit — S03-DOC-013..017

The branch now includes three related but distinct deliverables: S03-DOC-013 defines fixture/evidence structure and a reusable assertion catalogue; S03-DOC-014 defines EDI-001..012 for duplicate, delayed, reordered, stale, concurrent and corrected delivery/replay; S03-DOC-015 adds before/after state assertions and EVT-001..012 as integrated acceptance scenarios. Their overlapping coverage is intentional at this draft stage and should be consolidated after Session 02/07 contract review.

Static checks applied to these materials:
- Harness-only World State is separated from per-agent Agent Knowledge.
- Assessment, candidate actions, selected action, request and execution remain distinct.
- Referee evidence, candidate, evaluation, decision and state resolution remain distinct.
- Duplicate, delayed, reordered, stale-consumer and corrected-event cases preserve authority and lineage.
- No physical event schema, transport guarantee, total ordering, retry policy, clock representation, numeric threshold or engine implementation is frozen.
- All new tests are PROPOSED / NOT RUN; no implementation, CI, runtime or owner acceptance is claimed.

S03-DOC-016 adds a Session 02 Integration Contract Review Checklist with 19 sourced-response questions; all remain UNRESOLVED. S03-DOC-017 adds the XSYS-to-assertion-to-contract crosswalk and documents EDI/EVT overlap. It recommends S03-DOC-013 as the fixture standard and S03-DOC-014 as the primary event-delivery suite, while retaining unique EVT overlays pending owner review. The index now registers seventeen deliverables. This is a static documentation update only; scenario execution and specialist contract reconciliation remain outstanding.
