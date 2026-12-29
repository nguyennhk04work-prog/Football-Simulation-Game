# SESSION 07 — MATCH PRESENTATION DESIGN REVIEW & PROJECT CONTROL HANDOFF

- Project: Pitch's Legends / Football Simulation Game
- Report ID: S07-DR-001
- Date: 2026-12-29 (UTC+7)
- Authoring workstream: Session 07 — Unreal Engine & Match Presentation
- Recipient: Session 01 — Project Control & Game Director
- Status: DRAFT / DESIGN-ONLY / FOR SESSION 01 RECONCILIATION
- Repository: https://github.com/nguyennhk04work-prog/Football-Simulation-Game
- Source branch reviewed: `docs/project-control-master-handoff-20261226`
- Source branch HEAD at review: `90676dffd858ecde5f38286ae95645fb22b6fe54`
- This report branch: `docs/session-07-design-review-handoff-20261229`

> This is a specialist handoff for Session 01. It is not a canonical Project Control update, design approval, implementation authorization, Unreal build result, runtime verification, or acceptance.

---

## 1. Executive summary

Session 07 has produced substantial design-only discussion material in its working conversation, covering presentation architecture, camera/replay/HUD/animation/broadcast/telemetry, lifecycle, failure isolation, test concepts, interface boundaries, traceability, and release gates.

However, the conversation material has not yet been reconciled line-by-line against the canonical domain specifications on GitHub. Therefore:
- It must not be represented as an approved or verified Session 07 specification.
- The proposed PL-PRES / PL-DEC / PL-TEST identifiers are working identifiers only until Session 01 confirms they do not collide with existing canonical IDs.
- The proposed 38-test registry is not an established project test registry. PL-TEST-001–025 were described in the conversation; PL-TEST-026–038 were proposed as additions. None has execution evidence.
- The previous claim of complete requirement/test mapping is provisional and must be recalculated after source reconciliation.
- No Unreal implementation, local Project/Engine operation, build, Editor launch, runtime test, or Git working-tree operation was performed.

**Recommended disposition:** accept this report as a design-only specialist submission for Session 01 review; retain all proposals as PROPOSED/PROVISIONAL; keep technical HOLD unchanged.

## 2. Canonical GitHub sources inspected

The following sources were fetched from the designated Project Control branch:

| Source | Verified state / use |
|---|---|
| `docs/PROJECT_CONTROL_CONTINUITY_RULES.md` | Defines mandatory handoff synchronization, write/read-back verification, designated branch, and central Project Control ownership |
| `docs/MASTER_HANDOFF_PROJECT_CONTROL_2026-12-26.md` | Current fetched blob SHA: `feefe59f09a98674e5184bc0ee0aebcbce9a8283`; contains session authority, project status vocabulary, Session 07 boundaries and §214 allocation |
| `docs/PARALLEL_WORKSTREAM_HANDOFF_2026-12-28.md` | Current fetched blob SHA: `00067ea381d3db235a1a93995feede75c4659d1f`; defines Session 07 design-only assignment and reporting format |
| Repository branch ref | `docs/project-control-master-handoff-20261226` at `90676dffd858ecde5f38286ae95645fb22b6fe54` |

Repository: https://github.com/nguyennhk04work-prog/Football-Simulation-Game

### 2.1. Assignment and authority confirmed

The parallel handoff §6 limits Session 07 to non-invasive Match Presentation design work. The deliverable is a Match Presentation Design Review, including dependencies, assumptions, risks, unresolved design questions, and validation deferred until technical gates reopen.

Master Handoff §214 explicitly assigns Session 07:
- Match Presentation Design Review.
- Camera requirements/design package: camera modes, follow/target rules, framing, transitions, event response, spectator/replay considerations as applicable.
- Presentation-to-simulation dependency list.
- Technical issue evidence package for the existing UBT blocker.

Master Handoff §214 also states that the technical HOLD remains in force: design/read-only work only; no local Engine/Project/Git/plugin/build/Editor/runtime actions.

### 2.2. Repository discovery limitation

A repository branch listing and the `docs/` tree on the designated Project Control branch were inspected for Session 07 / presentation / Unreal-specific paths. No dedicated Session 07 documentation branch or matching canonical Session 07 presentation artifact was identified in that inspected branch/tree.

This is a bounded discovery result, not proof that no relevant presentation documents exist anywhere in the repository or on every historical branch. Session 01 should perform the final repository-wide source reconciliation before promoting this report.

## 3. Session 07 work completed in the working conversation

The following work packages were drafted or reviewed in the conversation. They are recorded here as work products for review, not as approved canonical documents.

| WP | Work product | Current disposition |
|---|---|---|
| WP-01 | Presentation requirements audit: simulation authority, event identity, historical consistency, arbitration, degraded mode, debug/user separation | PROVISIONAL |
| WP-02 | Lifecycle/state-transition invariants | PROPOSED |
| WP-03 | Failure scenario expansion | PARTIALLY SPECIFIED |
| WP-04 | Replay integrity principles and historical metadata candidates | PROVISIONAL; depends on Session 02/03 |
| WP-05 | Security/trust-boundary principles | PROPOSED |
| WP-06 | Performance workload and metric design | PROPOSED; no approved budgets |
| WP-07 | Cross-system integration acceptance matrix | PROVISIONAL / BLOCKED on cross-session contracts |
| WP-08 | Requirement-to-test mapping correction | PROVISIONAL; source reconciliation required |
| WP-09 | Test coverage audit and candidate tests | PROPOSED |
| WP-10 | Test duplication/scope review | PROPOSED |
| WP-11 | Decision-to-test consequence review | PROVISIONAL |
| WP-12 | Failure scenario completeness audit | PARTIALLY SPECIFIED |
| WP-13 | Terminology glossary | PROPOSED |
| WP-14 | Acceptance measurability audit | PROPOSED; thresholds remain open |
| WP-15 | Master acceptance/traceability matrix concept | PROVISIONAL |
| WP-16 | Presentation interface boundary audit | PROVISIONAL / BLOCKED on owners and schemas |
| WP-17 | Release readiness and exit gates | PROPOSED |
| WP-18 | Evidence and change-control audit | PROPOSED |
| WP-19 | Internal consistency/orphan audit | PROVISIONAL |
| WP-20 | Lifecycle deadlock/recovery audit | PROPOSED |
| WP-21 | Dependency/blocker closure audit | PROVISIONAL |
| WP-22 | Negative acceptance conditions | PROPOSED |
| WP-23 | Design consistency checklist | PROPOSED |
| WP-24 | Consolidated Session 07 design review package | DRAFT / NOT CANONICAL |

### 3.1. Core presentation invariants proposed

1. Simulation remains authoritative for match state, rules, clock, and outcomes.
2. Presentation consumes simulation outputs and must not alter authoritative match state.
3. Replay reconstructs historical presentation and must not execute the match simulation a second time.
4. Camera ownership must be unambiguous; Replay and Broadcast submit intents to a single arbitration authority rather than independently taking control.
5. Shutdown/cancellation must invalidate outstanding operations and callbacks before resources are released.
6. A Presentation failure must be contained and must not fail or mutate Simulation.
7. Missing or invalid historical/player/event data must not be silently fabricated or substituted.
8. Debug presentation and diagnostic controls must remain isolated from player-facing HUD and gameplay state.
9. Telemetry must be bounded and must not block authoritative simulation.
10. Performance acceptance requires approved platform, workload, and numeric budget; none is inferred here.

These are proposed design invariants. Session 01 must compare them with the approved architecture and product decisions before treating them as baseline.

## 4. Camera package — priority gap against Master Handoff §214

The earlier conversation developed camera arbitration and lifecycle concepts, but did not establish a complete, source-reconciled camera design package covering every explicit §214 item.

The following must therefore remain open for Session 07 review:
- Camera modes and their intended use cases.
- Follow/target selection rules and target-loss behavior.
- Framing constraints and composition rules.
- Transition rules, interruption, blending and ownership handoff.
- Match-event response mapping, without assigning gameplay semantics outside Session 03.
- Spectator and broadcast behavior.
- Replay camera behavior and arbitration with live/broadcast requests.
- Degraded/fallback camera behavior.
- Debug visibility and diagnostics.
- Camera acceptance scenarios and evidence requirements.

**Owner:** Session 07.  
**Session 01 role:** track priority, reconcile cross-session dependencies, review status, and integrate the handoff. Session 01 should not author Session 07's specialist camera design or take over Session 02's interface/architecture ownership.

## 5. Working identifiers and test registry — important correction

The conversation used the following candidate namespaces:
- Requirements: `PL-PRES-001` through `PL-PRES-012`.
- Decisions: `PL-DEC-001` through `PL-DEC-008`.
- Tests: `PL-TEST-001` through `PL-TEST-038`.
- Dependencies: `PL-DEP-001` through `PL-DEP-010`.
- Release blockers: `REL-001` through `REL-010`.

These identifiers are **not confirmed as canonical or collision-free**.

Test status correction:
- PL-TEST-001–025: test concepts/descriptions drafted in the conversation; no execution evidence.
- PL-TEST-026–038: proposed additional test concepts; not approved and not executed.
- All tests: `NOT_RUN` unless a later verified execution record proves otherwise.
- Do not claim 38/38 canonical test coverage or complete traceability until Session 01 confirms the canonical requirement/test inventory and validates each mapping against the actual test content.

Any test record promoted into a canonical register should include: test ID, requirement ID(s), version, build/environment, preconditions, fixture, timestamp, expected/actual result, status, evidence reference, failure reference and reviewer.

## 6. Cross-session dependencies for Project Control triage

| Dependency | Provider | Required input | Impact on Session 07 |
|---|---|---|---|
| PL-DEP-001 | Sessions 02/03 | Stable event identity, sequence and timestamp semantics | Event routing, ordering, replay and animation |
| PL-DEP-002 | Session 02 | Historical Match State retrieval/revision contract | Replay reconstruction and seek |
| PL-DEP-003 | Sessions 02/03 | Snapshot schema/version/integrity semantics | Replay integrity and compatibility |
| PL-DEP-004 | Session 03 | Authoritative match/referee event semantics | Camera/HUD/broadcast event response |
| PL-DEP-005 | Session 03 | Provisional/final/corrected event lifecycle | Prevent incorrect irreversible presentation |
| PL-DEP-006 | Session 05 | Stable Player Identity and profile binding | HUD, camera target and animation actor binding |
| PL-DEP-007 | Sessions 02/03/05 | Animation context and actor/action/event/timing references | Animation synchronization |
| PL-DEP-008 | Session 01 / Project Control | Approved performance targets and hardware assumptions | Performance acceptance |
| PL-DEP-009 | Session 01 / Project Control | Approved target platform/build configuration | Validation environment |
| PL-DEP-010 | Project owner / authorized Project Control | Explicit HOLD status and permitted scope | Any technical implementation or runtime validation |

Session 07 can continue conceptual design without freezing these contracts. Any interface field, timing semantic, identity shape or numeric target not supported by a canonical source must remain TBD/PROVISIONAL.

## 7. Key risks and unresolved items

| ID | Risk / unresolved item | Required disposition |
|---|---|---|
| S07-R01 | Presentation may consume event fields that Session 02/03 have not defined | Keep interface conceptual; request exact contract |
| S07-R02 | Replay may present corrected/provisional events as final | Wait for Session 03 event lifecycle semantics |
| S07-R03 | Player identity may be confused with display name or shirt number | Require Session 05 stable identity contract |
| S07-R04 | Camera ownership can deadlock during Replay/Broadcast/Shutdown | Keep single arbitration proposal; require Session 02 review |
| S07-R05 | Recovery and fallback behavior is not fully specified per failure record | Do not mark failure registry complete |
| S07-R06 | Performance budgets are absent | No numeric acceptance claim |
| S07-R07 | Candidate IDs/mappings may collide with canonical records | Session 01 must reconcile before promotion |
| S07-R08 | Earlier reports may overstate coverage/completion | Use the corrected status in §5 |
| S07-R09 | Camera design package does not yet demonstrate complete §214 coverage | Session 07 to complete design-only camera review |
| S07-R10 | Technical HOLD blocks implementation/runtime proof | Keep all implementation and verification gates closed |

## 8. Decisions and approvals

No new product or cross-domain architecture decision is requested for approval by this report.

The following remain proposals or provisional design principles:
- Central Camera Director arbitration.
- Replay reconstruction completion before playback.
- Shutdown priority over recovery.
- Bounded telemetry queue and drop policy.
- Debug Overlay separation from HUD.
- Replay integrity/fallback policy.
- Lifecycle retry limits and timeout behavior.

Do not change any of these to APPROVED without the authorized decision record.

## 9. Session 01 action list — consolidate and close within Project Control scope

Session 01 is requested to perform the following actions after reviewing this submission:

### PC-01 — Register this specialist submission
- Record report ID S07-DR-001 and its branch/PR reference in WORKSTREAM_STATUS or the appropriate handoff section.
- Mark it DRAFT / DESIGN-ONLY / awaiting Session 01 review.
- Do not call it accepted until reviewed.

### PC-02 — Reconcile canonical sources
- Inspect current DOC-003 Technical Architecture, DOC-002 Gameplay Systems, DOC-007 Prototype Plan, current approved presentation/camera/UI/animation documents, and the latest Session 02/03/05 outputs.
- Compare every proposed invariant, dependency and interface against actual source text.
- Replace unsupported assumptions with exact source references or retain TBD/BLOCKED.
- Check whether any existing canonical Session 07 artifact already covers some of this work.

### PC-03 — Reconcile identifiers and traceability
- Determine whether PL-PRES, PL-DEC, PL-TEST, PL-DEP and REL identifiers are unused and appropriate.
- Do not promote conversation-generated IDs blindly.
- Rebuild the requirement/test/decision/failure/interface traceability from canonical artifacts and test descriptions.
- Keep test execution state NOT_RUN absent evidence.

### PC-04 — Update Project Control registers
Within Session 01's authority, update the five Level-1 registers:
- WORKSTREAM_STATUS: Session 07 deliverable and current camera design gap.
- DEPENDENCY_REGISTER: exact provider, required contract, blocking/non-blocking status, owner and next review.
- DECISION_REGISTER: only decisions actually approved; keep all Session 07 proposals proposed/provisional.
- INTERFACE_CONTRACTS: simulation-to-presentation, identity, historical state, animation context and camera arbitration status.
- INTEGRATION_QUEUE: reconcile Sessions 02/03/05 outputs with Session 07 presentation needs.

### PC-05 — Issue targeted follow-up
- Ask Session 02 for authoritative interface/ownership and historical-state contract references.
- Ask Session 03 for event semantics and correction/finality lifecycle needed by presentation.
- Ask Session 05 for stable Player Identity/actor binding reference.
- Keep questions limited to exact blocking fields; do not restart completed workstreams.

### PC-06 — Track Session 07 camera deliverable
- Confirm Session 07's camera package against Master Handoff §214.
- Keep camera design ownership in Session 07.
- Track the technical UBT issue separately from design completeness; do not let the technical HOLD erase the camera design deliverable.

### PC-07 — Preserve technical HOLD and approval gates
- No VSS, local Project/Engine/Git working-tree operation, plugin operation, build, Editor, runtime or implementation action under this report.
- Do not merge this report PR or change canonical branch state without the appropriate review/authorization.
- No technical gate is reopened by submitting or accepting this design report.

### PC-08 — Canonical handoff synchronization
After review, Session 01 should make the canonical Project Control update on the designated documentation branch, fetch it back, and record the resulting commit SHA and file link per `docs/PROJECT_CONTROL_CONTINUITY_RULES.md`.

## 10. Explicitly not completed

- No canonical Session 07 specification was edited.
- No canonical Project Control Master Handoff was edited.
- No Session 02/03/05 contract was approved or frozen.
- No camera design package meeting all §214 details is claimed complete.
- No Unreal source or project files were changed.
- No VSS or local Git operation was performed.
- No build, Editor launch, runtime test, profiling, or acceptance was performed.
- No PR merge or main-branch write was performed.

## 11. Recommended next action

Session 01 reviews this report and reconciles it with the latest canonical domain sources. In parallel, Session 07 continues only the missing camera design details from §4. After that, Session 01 records the accepted findings and exact remaining dependencies in the Master Handoff and five coordination registers.

---

**End of specialist handoff — S07-DR-001**


## 12. Project Control update observed during final verification

After the report branch and draft PR were created, the designated Project Control branch advanced. Final verification fetched:
- Current Project Control branch HEAD: `993c28fc621bef04320b94e623612e3bd1d40c47`.
- Latest Master Handoff blob SHA: `563291431320ff9a3540a8953c9c9968537118aa`.
- New entry: Master Handoff §257, **SESSION 01 — OWNER PAUSE OF UNREAL ENGINE TESTING (2026-12-29, UTC+7)**.

Section 257 records an owner-directed pause effective immediately:
- No further Unreal Pull, Build, Play, runtime smoke test, crash reproduction, or validation request/action is authorized.
- No further source, project, asset, Engine, plugin or Unreal configuration changes as part of the paused test effort.
- PR #95 and its branch/metadata must be preserved; no merge, close, retarget or draft-state change.
- The latest two approved source changes on PR #95 remain unverified by build/runtime.
- Resume Unreal testing only after a new explicit owner instruction.

**Effect on this report:** the owner pause is stricter and more specific than the general design/technical HOLD. Session 07 must not request or perform any Unreal test action. Design-only documentation work remains subject to the restricted Session 07 assignment and the no-canonical-edit boundary. Session 01 should include §257 in its current status reconciliation and must not treat this report/PR as permission to resume Unreal testing.

The report's original source SHA/branch HEAD in §2 records the source snapshot used at initial review. The values above record the later state observed during final verification; they do not overwrite the historical review snapshot.


## 13. Latest Project Control snapshot and handoff-integrity note

A final read-back of the designated branch immediately before preparing this refreshed review branch confirmed:
- Project Control branch HEAD: `b1bc98c3613aa12f5e91b80203ad251c3c9d5b58`.
- Latest fetched Master Handoff blob SHA: `9ea6e9b6174a23b3721d10280bfa86c736e707b6`.
- The Master Handoff currently contains two headings numbered `## 257.`: one for the Session 01 owner pause of Unreal testing and another for the Session 05 batch-discovery update.

This is a document-structure inconsistency for Session 01 to reconcile. Preserve both entries and their evidence; renumber using the next available unique section number rather than deleting or rewriting either historical record.

The Session 01 owner pause remains effective. It prohibits further Unreal Pull/Build/Play/runtime/crash-reproduction/validation and further source/project/asset/Engine/plugin/configuration changes until a new explicit owner instruction. This specialist report does not request or authorize any such action.
