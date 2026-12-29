# PROJECT CONTROL — WORKSTREAM COORDINATION UPDATE
**Date:** 2026-12-28 (UTC+7)  
**Issued by:** Session 01 — Project Control & Game Director  
**Status:** APPROVED LEVEL 1 COORDINATION ROLLOUT  
**Applies to:** Sessions 01, 02, 03, 04, 05 and 07  
**Canonical authority:** Master Handoff Section 210

## 1. What changes now

The owner has approved the Project Control Hub governance model in Master Handoff Section 210. This update operationalizes **Level 1 — shared-document coordination only**.

All six existing sessions must use the status vocabulary and dependency/reporting rules below. This does not create new sessions, authorize implementation, change product decisions, or lift any technical HOLD.

## 2. Required status vocabulary

- **VERIFIED** — supported by identified source/evidence.
- **PROVISIONAL** — temporary working assumption; non-authoritative and replaceable.
- **BLOCKED** — cannot safely proceed without a named input or decision.
- **PROPOSED** — recommendation awaiting review/approval.
- **APPROVED** — formally approved by the authorized decision owner, with decision reference.

A specialist session's agreement does not make a cross-domain proposal APPROVED.

Continue to distinguish design, approval, implementation, test/CI, Unreal build, runtime and acceptance. Never infer one from another.

## 3. Required update format

Every session sends Session 01 a concise update in this format:

1. **Session / work package / date**
2. **Status** — overall status and status per deliverable.
3. **Completed** — actual work product, not activity claims.
4. **Evidence and canonical sources** — exact repository paths, commit/PR/decision IDs, versions or source links.
5. **Provisional assumptions** — exact assumption, why needed, owner/consumer, replacement trigger.
6. **Dependencies** — requesting session, providing session, exact input/interface/decision, purpose, blocking or non-blocking, safe provisional substitute, impact/priority, next action, responsible owner/review point.
7. **Risks / conflicts** — including contradictions with approved decisions or other workstreams.
8. **Open decisions** — recommendation, decision authority and evidence needed.
9. **Next action** — one concrete action and expected review point.

Attach or quote the actual deliverable. “Done” without the artifact and evidence is not a completion report.

## 4. Session-specific instructions

### Session 01 — Project Control & Game Director
- Establish and maintain the five registers: WORKSTREAM_STATUS, DEPENDENCY_REGISTER, DECISION_REGISTER, INTERFACE_CONTRACTS and INTEGRATION_QUEUE.
- Receive specialist reports, triage dependencies, reconcile conflicting assumptions and circulate only relevant updates to affected sessions.
- Coordinate Career Mode / Club Management requirements within Session 01's existing scope.
- Escalate owner-reserved decisions; do not approve beyond delegated authority.

### Session 02 — Game Architecture & System Design
- Provide an early architecture/responsibility and interface map to Sessions 01, 03, 04 and 05.
- For each proposed contract, name producer, consumer, ownership, versioning, invariants and unresolved fields.
- Do not freeze unresolved contracts or select technologies/physical schemas without evidence and approval.

### Session 03 — Football Simulation & Match AI
- Continue the perception scenario/telemetry specification and Match Rules & Referee Requirements Matrix.
- Identify required events/state contracts for Session 02 and Player DNA semantics needed from Session 05.
- Keep numeric perception/AI parameters open unless supported by approved evidence.

### Session 04 — Football Data Intelligence
- Continue the UFDIS lifecycle, provenance/validation proposal and failure/recovery matrix.
- Identify the exact identity/profile contract needed from Session 05 and data publication/event contracts needed from Session 02.
- Do not scrape/import data or assert unverified data rights.

### Session 05 — Season Card & Player Database
- Continue the logical PSCIS/schema proposal, attribute dictionary template, identity crosswalk and invariant/test matrix.
- Identify exact source/provenance inputs needed from Session 04, architecture contracts from Session 02 and AI/DNA consumption semantics from Session 03.
- Do not invent real-player values, final OVR formulas, physical schema or ratings weights.

### Session 07 — Unreal Engine & Match Presentation
- Continue design-only Match Presentation Design Review, if possible without local Project/Engine access.
- Report simulation events/contracts needed from Sessions 02/03 and presentation dependencies.
- **Technical HOLD remains fully in force:** no VSS, copy/clone/staging, plugin download/install/configuration, local Project/Engine/Git changes, project generation, UBT/UHT, BuildGraph, build/clean/rebuild, Editor launch or runtime tests. No Option D gate is reopened by this update.

## 5. Initial coordination registers — baseline state

These are the initial entries based only on the currently evidenced assignment package and Section 210 approval. They are not claims that specialist deliverables have been submitted or completed.

### WORKSTREAM_STATUS

| Session | Current coordination status | Expected artifact / next report |
|---|---|---|
| 01 | ACTIVE — coordination rollout | Five registers, dependency triage, Career/Club requirements coordination |
| 02 | ASSIGNED — specialist report pending | Architecture & Interface Gap Report; early contract/dependency map |
| 03 | ASSIGNED — specialist report pending | AI Perception Scenario & Telemetry Specification; Match Rules & Referee Requirements Matrix |
| 04 | ASSIGNED — specialist report pending | UFDIS Pipeline & Data Quality Gap Report; provenance/validation and failure/recovery proposals |
| 05 | ASSIGNED — specialist report pending | Player Data & Season Card Schema Proposal; attribute dictionary and invariant/test matrix |
| 07 | RESTRICTED — design-only; technical HOLD | Match Presentation Design Review; no local technical actions |

### DEPENDENCY_REGISTER — initial requests

| Requester | Provider | Required input | Status | Safe provisional handling |
|---|---|---|---|---|
| 03 | 02 | Match state/event ownership and contract map | PROPOSED / pending provider evidence | Use explicitly provisional event names/shapes; do not freeze |
| 03 | 05 | Player DNA field semantics and missingness/provenance | PROPOSED / pending provider evidence | Use approved nine-group taxonomy only; leave child definitions open |
| 04 | 02 | Data ingestion/publication and domain boundary contracts | PROPOSED / pending provider evidence | Map conceptual lifecycle; mark interface fields unresolved |
| 04 | 05 | Player/manager identity crosswalk and seasonal profile ownership | PROPOSED / pending provider evidence | Use PSCIS four-layer approved model; no invented IDs/schema |
| 05 | 04 | Source provenance, source quality and identity evidence contract | PROPOSED / pending provider evidence | Mark all unverified source facts and rights as unknown |
| 05 | 02 | Entity ownership, versioning, save and migration boundaries | PROPOSED / pending provider evidence | Logical model only; no physical schema selection |
| 07 | 02, 03 | Authoritative simulation-to-presentation events/state | PROPOSED / pending provider evidence | Design against named conceptual events; validation deferred |

### DECISION_REGISTER — coordination decisions

| Item | Status | Authority / reference |
|---|---|---|
| Shared-document Level 1 rollout | APPROVED | Owner approval recorded in Master Handoff §210 |
| Status vocabulary and dependency handling | APPROVED | Owner approval recorded in Master Handoff §210 |
| Level 2 automation | FUTURE DIRECTION ONLY; implementation not authorized | Master Handoff §210 |
| Level 3 multi-agent orchestration | NOT APPROVED FOR IMPLEMENTATION | Master Handoff §210 |
| Option D / Unreal technical HOLD | UNCHANGED; no authorization granted | Existing technical HOLD and Master Handoff |

### INTERFACE_CONTRACTS — initial catalogue

| Contract area | Producer / owner to confirm | Consumers | Status |
|---|---|---|---|
| Match state, events and results | Session 03 domain semantics; Session 02 architecture boundary | 01, 07, data/history consumers | PROVISIONAL — map required |
| Player identity and season profile | Session 05 domain semantics | 02, 03, 04 | PROVISIONAL — map required |
| Manager identity/tenure/season profile | Session 05 domain semantics | 02, Career requirements | PROVISIONAL — map required |
| Source provenance and publication | Session 04 UFDIS | 02, 05 | PROVISIONAL — map required |
| Offline save/load/version migration | Session 02 architecture; domain owners to confirm | 01 and all persistent domains | PROVISIONAL — map required |
| Simulation-to-presentation boundary | Sessions 02/03 | 07 | PROVISIONAL — design only |

No contract above is frozen or approved as an implementation interface.

### INTEGRATION_QUEUE

| Queue item | Trigger for triage | Owner |
|---|---|---|
| Reconcile architecture and domain ownership | Session 02 early map received | 01 |
| Reconcile Match events/rules with architecture | Sessions 02 and 03 reports received | 01 |
| Reconcile UFDIS provenance with PSCIS identity/profile | Sessions 04 and 05 reports received | 01 |
| Reconcile Player DNA semantics with AI perception/decision inputs | Sessions 03 and 05 reports received | 01 |
| Reconcile presentation dependencies and technical HOLD | Session 07 design review received | 01 |
| Escalate conflicting approved baselines or owner-reserved decisions | Conflict identified | 01 → Owner |

## 6. Rules for continuing work

- Do not wait for every dependency if safe independent work remains.
- Mark assumptions PROVISIONAL, name their consumers and define what evidence replaces them.
- Use BLOCKED only when proceeding would be unsafe or materially misleading; name the exact missing input and responsible provider.
- Do not silently resolve cross-domain ownership, invent authoritative facts or change approved decisions.
- Specialist deliverables remain DRAFT/PROPOSED until Session 01 review and any required owner approval.
- All repository edits to canonical Project Control records remain centralized through Session 01.
- This document is a coordination aid; the latest Master Handoff remains the canonical continuity record.

## 7. Immediate request to specialist sessions

Sessions 02, 03, 04, 05 and 07: reply in your respective session using the report format in Section 3. First return your current status, actual artifacts/evidence already produced, top dependencies and provisional assumptions. Do not restart work already completed; identify its exact source and current revision. Session 01 will consolidate the replies into the registers and issue targeted follow-up only where needed.


---

## 8. Clarified workstream allocation and immediate work packages (2026-12-28)

This section clarifies ownership so work does not overlap or leave camera/presentation unassigned. It implements Master Handoff §214; it does not change approval gates.

| Session | Owns | Immediate work package |
|---|---|---|
| 01 | Career Mode & Club Management business requirements; project control and integration | Refine Career requirements, business-rule/open-decision list, dependency and decision registers, integration triage |
| 02 | Architecture, domain/lifecycle design, interface contracts, persistence/migration | Architecture & Interface Gap Report; map Career/Season/Match/SaveProfile contracts and ownership after requirements review |
| 03 | Match simulation, AI, rules, authoritative events/results | Perception/Telemetry specification; Match Rules & Referee matrix; define events/states consumed by 02 and 07 |
| 04 | UFDIS, data provenance, validation, publication and recovery | Pipeline/data-quality report; provenance/validation proposal; failure/recovery matrix |
| 05 | Player/Manager identity, seasonal profiles, PSCIS, Player DNA and cards | Logical schema proposal; attribute dictionary; identity crosswalk; invariants/test matrix |
| 07 | Unreal integration and match presentation, explicitly including camera | Design-only camera package and Match Presentation Design Review; map camera/HUD/animation dependencies to 02/03; document UBT blocker and proposed gated recovery |

### Immediate priority rules
- All authorized design/requirements tracks continue in parallel; Career requirements are not paused by the Unreal blocker.
- Session 07 camera and presentation design is an active deliverable, not deferred behind Career work or silently reassigned.
- Session 07 owns Unreal technical diagnosis/remediation proposals; Session 01 coordinates and tracks but does not replace the specialist.
- Technical HOLD remains absolute. Session 07 may perform design/read-only evidence review only. No local changes, VSS, plugin operations, project generation, build, Editor launch or runtime test is authorized.
- Session 01 integrates reports and escalates owner-reserved decisions; it does not take over Session 02 architecture or Session 07 camera implementation.

All sessions should use the reporting format in Section 3 and identify the exact artifact/revision and next action. Pending reports remain pending; this assignment is not evidence of completion.


---

## 9. Owner priority update — Unreal technical recovery first; Career deferred (2026-12-28)

The owner has directed Session 01 to prioritize the existing Unreal technical blocker and defer new Career Mode & Club Management development work.

1. **P1 — Session 07:** Unreal/UBT technical investigation and a narrowly scoped remediation proposal. Session 01 coordinates and maintains the technical issue/evidence/approval register.
2. **Parallel design-only — Session 07:** Camera and Match Presentation remain active Session 07 responsibilities where work can proceed without restricted local operations.
3. **Deferred — Session 01:** Pause new Career requirements expansion and feature planning. Preserve the existing Career requirements draft; do not delete or treat it as approved.

The known VisualStudioTools UBT RulesError is the investigation target; root cause remains unverified. Session 07 may perform read-only review of existing logs and evidence and prepare an authorization request.

**Technical HOLD is unchanged.** This priority update does not authorize local Project/Engine/Git changes, VSS, plugin operations, copy/staging, project generation, UBT/UHT, BuildGraph, build, Editor launch or runtime testing. Any such work requires separate explicit owner authorization with a defined scope. No build/runtime success is implied.


---

## 10. Session 01 consolidation update — Session 02/03/07 reports (2026-12-29, UTC+7)

**Status:** REPORTS RECEIVED AND REVIEWED FOR COORDINATION INTAKE. Specialist specifications and cross-domain contracts remain PROPOSED / REVIEW_PENDING. This section updates the initial register baseline in §5; it does not approve implementation or acceptance.

### 10.1 WORKSTREAM_STATUS — current intake

| Session | Current coordination status | Evidence / disposition | Next action |
|---|---|---|---|
| 01 | ACTIVE — cross-workstream consolidation | Master Handoff §273; five Level-1 registers updated by this addendum | Route exact owner reviews and maintain open decisions |
| 02 | REPORT RECEIVED — INTAKE REVIEWED; architecture proposals remain PROPOSED | S02 handoff report; PR #127 OPEN / DRAFT / NOT MERGED | Respond to 19 Session 03 integration questions with source/contract references; resolve only within architecture authority |
| 03 | REPORT RECEIVED — READY FOR CONSOLIDATION REVIEW; 19 specialist docs remain PROPOSED | S03-DOC-020; 19 specialist deliverables plus one handoff artifact | Keep static checks distinct from executed verification; await owner/domain responses |
| 04 | NO NEW REPORT REVIEWED IN THIS CONSOLIDATION | Existing assignment/status remains unchanged | Confirm ruleset provenance, edition/effective date, competition options and permitted modifications for Session 03 |
| 05 | NO NEW REPORT REVIEWED IN THIS CONSOLIDATION | Existing assignment/status remains unchanged | Confirm Player DNA semantics, missingness, provenance and stable identity/profile binding |
| 07 | REPORT RECEIVED — DESIGN-ONLY; camera package incomplete against §214; TECHNICAL HOLD | S07-DR-001; PR #129 OPEN / DRAFT / NOT MERGED | Complete remaining camera design details; answer presentation event/finality/correction dependencies; no technical operations |

### 10.2 DEPENDENCY_REGISTER — reconciled requests

| Requester | Provider | Exact required input | Status / impact | Next action |
|---|---|---|---|---|
| 03 | 02 | 19 Session 03 integration questions: authoritative state/event ownership, event classes, lifecycle, clock/order, replay, correction and testability contracts | UNRESOLVED; high impact to match rules and verification design | Session 02 provide cited response per question; silence is not confirmation |
| 03 | 04 | Adopted ruleset, IFAB edition/effective date, competition options/modifications, VAR deployment applicability | PENDING; high impact to legal/competition applicability | Session 04 confirm exact source and competition configuration |
| 03 | 05 | Player DNA field semantics, missingness/provenance and AI-stage consumption; stable identity/profile binding where relevant | PENDING; high impact to AI/data boundary | Session 05 provide canonical taxonomy references and explicit unresolved fields |
| 03 | 07 | Presentation consumption of provisional/final/corrected match events and resynchronization behavior | PENDING; medium/high impact to presentation consistency | Session 07 respond without assuming authority over match outcomes |
| 07 | 02 | Presentation-facing event/state ownership, historical MatchState retrieval/revision, snapshot schema/integrity, animation context references | PROPOSED / unresolved; blocks contract freeze, not conceptual design | Session 02 cite authoritative architecture sources or mark fields TBD |
| 07 | 03 | Authoritative match/referee event semantics and provisional/final/corrected event lifecycle | PROPOSED / unresolved; blocks irreversible presentation behavior | Session 03 define event authority/finality/correction semantics |
| 07 | 05 | Stable Player Identity and profile-to-actor binding | PROPOSED / unresolved; blocks canonical target identity | Session 05 provide stable identity/profile contract |
| 07 | 01 | Approved performance targets and target platform/build assumptions | PENDING Project Control input; no numeric acceptance budget | Session 01 collect owner-approved targets; do not invent thresholds |
| 02 | 01 / domain owners | Decision ownership for DEC-02-01..14, including Save service, WorldStep/MatchState atomicity, MatchResult correction, event ordering, identity conflict, publication lineage, replay and migration | PENDING; P0/P1 architecture decisions remain unresolved | Session 01 assign review owners and escalate owner-reserved items; no unilateral approval |
| 04 | 02 / 05 | Data publication/event boundary and identity/profile/provenance contracts | Existing dependency retained; no new provider response reviewed here | Reconcile after 02/05 provide cited contracts |

### 10.3 DECISION_REGISTER — status preservation

| Decision / proposal | Current status | Authority / next action |
|---|---|---|
| Level 1 shared-document coordination and five-register maintenance | APPROVED | Owner approval, Master Handoff §210 |
| Session 02 DEC-02-01..14 | PROPOSED / PENDING; none approved by intake | Assign domain/owner review; preserve P0/P1 priority and blockers |
| Session 03 VAR game-level scope | OPEN — OWNER DECISION REQUIRED | Prepare product options and competition dependencies; do not infer universal VAR |
| Session 03 abandonment/result disposition | OPEN — OWNER DECISION REQUIRED | Separate referee suspension/abandonment facts from competition result/forfeit/replay policy |
| Session 03 competition-specific ruleset configuration | PENDING Session 04 evidence + owner approval where product choice remains | Confirm exact competition and effective ruleset |
| Session 07 Camera Director arbitration, Replay reconstruction, shutdown priority, telemetry queue/drop policy, fallback | PROPOSED / NOT APPROVED | Session 07 completes design; relevant owners review |
| Unreal technical HOLD | ACTIVE / UNCHANGED | Owner instruction; no technical work until explicit resume |
| Career Mode / Club Management expansion | DEFERRED | Existing owner priority; do not restart in this update |

### 10.4 INTERFACE_CONTRACTS — current catalogue

| Contract area | Owner(s) / consumers | Status | Guardrail |
|---|---|---|---|
| Simulation Core events vs Match Domain Events vs Telemetry vs Presentation Events | Session 02 architecture + Session 03 match domain; Session 07 consumes presentation-facing projection | PROVISIONAL / NOT FROZEN | Do not treat event classes as interchangeable |
| MatchState vs snapshot vs MatchResult and final/corrected lifecycle | Session 03 semantics + Session 02 architecture; Session 07 historical/replay consumer | UNRESOLVED | No consumer may promote provisional data to final or mutate authoritative state |
| Clock, ordering, idempotency, correction and replay | Session 02 architecture + Session 03 domain | UNRESOLVED | No physical schema, ordering guarantee or replay semantics frozen |
| Player Identity, Player DNA and seasonal profile | Session 05; Sessions 02/03/07/04 consumers | PROVISIONAL / owner confirmation pending | Use approved nine-group taxonomy only; no invented child fields or display-name identity |
| UFDIS provenance/publication and identity crosswalk | Session 04 + Session 05; Session 02 architecture boundary | PROVISIONAL / not reconciled here | Preserve provenance, revision and unknown/missing distinctions |
| Simulation-to-presentation and animation context | Sessions 02/03/05; Session 07 consumer | PROVISIONAL / design-only | Presentation read-only; no camera/HUD/animation decision authority over match outcomes |
| Camera arbitration and performance budgets | Session 07 design; Session 01 supplies approved targets | PROPOSED / incomplete | No canonical arbitration contract or numeric acceptance threshold |

### 10.5 INTEGRATION_QUEUE — active triage

| Item | Trigger / required evidence | Owner | Status |
|---|---|---|---|
| IQ-01 — Answer Session 03's 19 architecture questions | Session 02 cited response matrix | 02, coordinated by 01 | OPEN |
| IQ-02 — Confirm competition ruleset and IFAB applicability | Session 04 source/effective-date/options review | 04, coordinated by 01 | OPEN |
| IQ-03 — Confirm Player DNA and identity semantics | Session 05 canonical contract references | 05, coordinated by 01 | OPEN |
| IQ-04 — Confirm presentation event lifecycle and resynchronization | Session 03/07 consumer-provider response | 03 + 07 | OPEN |
| IQ-05 — Reconcile Session 02 architecture proposals and DEC-02-01..14 | Owner map, dependency impact and decision evidence | 01 + relevant domain owners | OPEN |
| IQ-06 — Complete Session 07 camera package against §214 | Camera modes, target loss, framing, transitions, event response, broadcast, replay, degraded behavior, diagnostics and acceptance scenarios | 07 | OPEN |
| IQ-07 — Decide VAR and abandonment/disposition policy | Product options plus Session 04 competition constraints | Owner, prepared by 01 | OWNER DECISION REQUIRED |
| IQ-08 — Reconcile specialist branch history safely | Fresh branch comparison and conflict/source review | 01 | OPEN — NO MERGE AUTHORIZED |
| IQ-09 — Resolve duplicate §257 heading without deleting history | Controlled documentation numbering correction plan | 01 | OPEN |
| IQ-10 — Preserve Unreal technical HOLD | No Pull/Build/Play/runtime/source/project/Engine/plugin/config changes until explicit owner resume | 01 + 07 | ACTIVE HOLD |

### 10.6 Branch and review evidence snapshot

The following comparisons were refreshed against the designated Project Control branch at the time of this update:

- Session 03 branch: 203 ahead / 79 behind; DIVERGED; merge base `21ea3a6e499a9c1a0fbf07ad090315b1e6a2e4ef`. No PR identified for S03-DOC-020.
- Session 02 PR #127: OPEN / DRAFT / NOT MERGED; branch 4 ahead / 327 behind; DIVERGED; merge base `365f9b526024a46b726947a7cccbc7b416d5cca9`.
- Session 07 PR #129: OPEN / DRAFT / NOT MERGED; branch 1 ahead / 22 behind; DIVERGED; merge base `b1bc98c3613aa12f5e91b80203ad251c3c9d5b58`. PR #128 is superseded/closed.

These counts are snapshots, not integration authorization. Do not merge, rebase, cherry-pick, retarget or alter PR state without the required explicit authorization.

### 10.7 Verification and approval boundary

This consolidation is documentation-only. All specialist proposals remain proposed until the proper authority approves them. Static document checks do not equal test execution; repository CI does not equal Unreal build/runtime; design does not equal implementation or acceptance. Session 07's technical HOLD is unchanged.


---

## 11. Session 01 consolidation update — Sessions 02/03/04/05/07 (2026-12-29, UTC+7)

Status: FIVE HANDOFFS RECEIVED; LIVE-STATE RECONCILIATION RECORDED. This updates the five Level-1 registers. Coordination intake only; no specialist proposal, release policy or interface contract is approved.

### 11.1 WORKSTREAM_STATUS

| Session | Current status | Evidence / next action |
|---|---|---|
| 01 | ACTIVE — five-workstream consolidation | Master Handoff §275; coordinate owner reviews and maintain blocker/dependency registers |
| 02 | REPORT RECEIVED — architecture proposals pending | PR #127 OPEN/DRAFT; 4 ahead / 331 behind Project Control, diverged; answer S03's 19 integration questions and route DEC-02-01..14 to owners |
| 03 | REPORT RECEIVED — specialist design/static evidence inventory | 19 specialist docs + S03-DOC-020; branch 203 ahead / 83 behind, diverged; keep legal/runtime claims bounded and close integration questions |
| 04 | REPORT RECEIVED — UFDIS audit snapshot | S04-DOC-075 / PR #131 OPEN/DRAFT; UFDIS PRs #67–#93 individually confirmed OPEN/DRAFT and sequentially stacked; no merge without approved integration plan |
| 05 | REPORT RECEIVED — validator/artwork tooling handoff | §274 and §§260–273; PRs #118–#126 and #130 OPEN/DRAFT; bounded independent audit candidates only, preserving identity/rights/approval gates |
| 07 | REPORT RECEIVED — design-only, camera package incomplete | PR #129 OPEN/DRAFT; 1 ahead / 26 behind Project Control, diverged; finish §214 camera package, no technical operations |

### 11.2 DEPENDENCY_REGISTER — refreshed requests

| Requester | Provider | Exact required input | Status / next action |
|---|---|---|---|
| 03 | 02 | Evidence-backed answers to 19 integration questions: event/state ownership, event classes, lifecycle, ordering/clock, replay, correction, failure and testability | OPEN; Session 02 responds per question with source/contract references |
| 03 | 04 | Ruleset source, IFAB edition/effective date, competition options/modifications, VAR applicability | OPEN; Session 04 supplies provenance and separates product choices |
| 03 | 05 | Player DNA semantics, missingness/provenance, AI-stage consumption and stable identity/profile binding | OPEN; Session 05 cites canonical taxonomy and unresolved fields |
| 03 / 07 | 03 | Authoritative match/referee event finality, correction and resynchronization semantics | OPEN; presentation must not promote provisional facts to final |
| 07 | 02 | Presentation event/state ownership, historical MatchState/revision, snapshot integrity and animation context contracts | OPEN / provisional; cite source or mark TBD |
| 07 | 05 | Stable Player Identity and profile-to-actor binding | OPEN; Session 05 provides canonical identity contract |
| 04 | 02 / 05 | Ingestion/publication boundary, identity crosswalk, seasonal profile and provenance contracts | OPEN; reconcile with source evidence before freeze |
| 01 | Owner / Sessions 02–07 | Decision authority for Save, WorldStep atomicity, MatchResult correction, VAR/abandonment, PSCIS publication, identity/rights and camera/performance policy | OWNER REVIEW REQUIRED; Session 01 coordinates, not unilaterally decides specialist semantics |

### 11.3 DECISION_REGISTER — status preservation

| Item | Status | Authority / handling |
|---|---|---|
| Session 02 DEC-02-01..14 | PROPOSED / PENDING | No decision approved by report intake; assign owner review |
| Session 04 RB-01..RB-10 | PROPOSED release blockers | Candidate blocker inventory, not approved release policy |
| PSCIS candidate/canonical publication boundary | BLOCKED / unresolved | Session 04 + Session 02 evidence and explicit owner approval |
| Player identity crosswalk/adjudication/merge | OWNER REVIEW REQUIRED | Session 05 semantics; no automatic canonical ID merge |
| VAR and abandonment/result disposition | OPEN — OWNER DECISION REQUIRED | Session 03 evidence + Session 04 competition constraints; owner decides game policy |
| Session 07 camera arbitration/replay/fallback/telemetry policy | PROPOSED / incomplete | Session 07 completes design; relevant owners review |
| Artwork identity, moment, rights, approval and production activation | OWNER-RESERVED / NOT APPROVED | Tooling CI does not grant approval |
| Unreal technical HOLD | ACTIVE / UNCHANGED | No Pull/Build/Play, Editor/runtime or source/project/Engine/plugin/config changes until explicit owner resume |
| Career Mode / Club Management expansion | DEFERRED | Preserve owner priority |

### 11.4 INTERFACE_CONTRACTS — consolidated status

| Contract area | Owner(s) / consumers | Status | Guardrail |
|---|---|---|---|
| Simulation Core vs Match Domain vs Telemetry vs Presentation events | 02 architecture + 03 domain; 07 consumer | PROVISIONAL | Event classes are not interchangeable |
| MatchState, snapshots, MatchResult, provisional/final/corrected lifecycle | 03 semantics + 02 architecture; 07 consumer | UNRESOLVED | No consumer may mutate authoritative state or promote provisional data |
| Clock, ordering, idempotency, correction and replay | 02 + 03 | UNRESOLVED | No physical schema/order/replay contract frozen |
| Player Identity, external-ID crosswalk, Player DNA and seasonal profile | 05; 02/03/04/07 consumers | PROVISIONAL | No display-name identity or invented child fields; preserve unknown/missing distinctions |
| UFDIS provenance, claim authority, snapshots, corrections and PSCIS publication | 04 + 02 boundary; 05 identity consumer | PROVISIONAL / publication BLOCKED | Candidate/review/finalized run is not canonical publication or gameplay authorization |
| Artwork catalog, sidecar, rendition and approval lifecycle | 05; Project Control/product owner | PARTIAL / owner decisions pending | Preserve revisions and inputs; catalog↔manifest linkage unresolved; tooling success is not rights/identity approval |
| Simulation-to-presentation, camera and animation context | 02/03/05 producers; 07 consumer | DESIGN-ONLY / incomplete | Presentation read-only; camera package must satisfy §214 |
| Backup/restore, migration/rollback and RBAC | 04 evidence + 02 architecture + security owner | BLOCKED | Require representative execution evidence, not source inventory alone |

### 11.5 INTEGRATION_QUEUE — refreshed items

| ID | Work item | Owner | Status |
|---|---|---|---|
| IQ-01 | Answer Session 03's 19 architecture questions | 02, coordinated by 01 | OPEN |
| IQ-02 | Confirm competition ruleset / IFAB edition / effective date / options | 04, coordinated by 01 | OPEN |
| IQ-03 | Confirm Player DNA, identity, missingness, provenance and seasonal profile | 05, coordinated by 01 | OPEN |
| IQ-04 | Define provisional/final/corrected event lifecycle and presentation resynchronization | 03 + 07, with 02 input | OPEN |
| IQ-05 | Review DEC-02-01..14 and assign owner authority | 01 + domain owners | OPEN |
| IQ-06 | Complete Session 07 camera package against §214 | 07 | OPEN |
| IQ-07 | Prepare owner options for VAR and abandonment/disposition | 01, using 03/04 evidence | OWNER DECISION REQUIRED |
| IQ-08 | Preserve specialist branch divergence and verify integration strategy | 01 | OPEN — NO MERGE AUTHORIZED |
| IQ-09 | Correct duplicate §257 numbering without deleting history | 01 | OPEN |
| IQ-10 | Preserve Unreal technical HOLD | 01 + 07 | ACTIVE HOLD |
| IQ-11 | Execute UFDIS RB-01..RB-03 evidence plan: backup/restore, migration/rollback, RBAC | 04 + 02/security owner | BLOCKED pending approved test environment and execution evidence |
| IQ-12 | Establish PSCIS publication boundary and identity adjudication workflow | 04 + 02 + 05 + owner | BLOCKED / OWNER REVIEW |
| IQ-13 | Verify UFDIS coverage denominator, temporal precision and pagination completeness | 04 | OPEN; proposed scenarios not executed |
| IQ-14 | Audit Session 05 rendition staging/recovery and filesystem/path/symlink boundaries | 05 | OPEN — read-only/source-test audit only |
| IQ-15 | Decide artwork catalog-to-rendition-manifest linkage and owner approval semantics | 05 + owner | OWNER REVIEW REQUIRED |

### 11.6 Fresh repository evidence snapshot

- main: 4ff35494ca047d6b023bcd8b50dfc407c20e8064.
- Project Control branch HEAD: 8abf9c2b3263dd3a2dcfc62a8664ef510985cce4 at the time of comparison.
- Session 02 PR #127: OPEN/DRAFT/NOT MERGED; 4 ahead / 331 behind; diverged; merge base 365f9b526024a46b726947a7cccbc7b416d5cca9.
- Session 03 branch: 203 ahead / 83 behind; diverged; merge base 21ea3a6e499a9c1a0fbf07ad090315b1e6a2e4ef.
- Session 07 PR #129: OPEN/DRAFT/NOT MERGED; 1 ahead / 26 behind; diverged; merge base b1bc98c3613aa12f5e91b80203ad251c3c9d5b58; PR #128 closed/superseded.
- UFDIS PRs #67–#93: all 27 OPEN/DRAFT/NOT MERGED; each PR base SHA matches the preceding PR head SHA across the observed stack. PR #131 (S04 report) is OPEN/DRAFT/NOT MERGED and currently reports mergeable=true, correcting the older mergeable=false snapshot.
- Session 05 PRs #118–#126 and #130: OPEN/DRAFT/NOT MERGED at this checkpoint. Exact-head CI claims remain limited to the individual PRs and SHAs recorded in Master Handoff §§273–274.

These are time-stamped snapshots, not merge authorization. No specialist branch is merged, rebased, cherry-picked or retargeted by this update.

### 11.7 Verification boundary

This addendum updates coordination records only. It does not approve specialist specifications, release blockers, schemas or interface contracts. Static test inventory is not execution; CI is not full-repository regression; source inspection is not production acceptance; design is not implementation. Unreal remains on HOLD and Career remains deferred.
