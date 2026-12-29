# PITCH'S LEGENDS — PARALLEL WORKSTREAM HANDOFF
**Date:** 2026-12-28 (UTC+7)  
**Issued by:** Session 01 — Project Control & Game Director  
**Status:** INITIAL ASSIGNMENT PACKAGE — DESIGN / RESEARCH ONLY  
**Repository:** https://github.com/nguyennhk04work-prog/Football-Simulation-Game  
**Canonical continuity:** `docs/PROJECT_CONTROL_CONTINUITY_RULES.md` and `docs/MASTER_HANDOFF_PROJECT_CONTROL_2026-12-26.md`  
**Document branch:** `docs/project-control-master-handoff-20261226`

---

## 1. Purpose and operating model

This is the common handoff for the four specialist workstreams (Sessions 02, 03, 04 and 05) and the constrained Session 07 workstream. It allows product design and specification to advance while the Unreal/VSS technical track remains on HOLD.

Use only the six approved sessions: 01, 02, 03, 04, 05 and 07. This package does not create Sessions 06, 08 or 09.

**Session 01 is the integration authority:** assigns work, resolves dependencies, checks consistency with approved decisions, maintains the canonical handoff and submits new decisions for owner approval. Specialist sessions own their domain analysis and deliverables; they do not silently change cross-domain ownership or approved baselines.

### Global rules for every workstream

1. First read `docs/PROJECT_CONTROL_CONTINUITY_RULES.md` and the complete latest `docs/MASTER_HANDOFF_PROJECT_CONTROL_2026-12-26.md` on the designated branch.
2. Re-read the canonical domain documents and decision records relevant to the assignment. Verify current GitHub state; do not assume old chat summaries are current.
3. Begin with read-only review, research, gap analysis and draft specifications. Do not edit canonical documents concurrently with another session.
4. Distinguish **approved baseline**, **proposal**, **assumption**, **evidence**, **open question**, and **owner decision required**.
5. Do not invent thresholds, formulas, schemas, data sources, product decisions or acceptance results where the baseline leaves them open.
6. Do not weaken fail-closed behavior, tests, fixtures, acceptance criteria, evidence requirements or existing governance.
7. This package does not authorize production-code changes, repository feature-branch implementation, data import, local file operations, Unreal operations, builds, PR merge or changes to main. Those remain subject to their own existing approvals.
8. Each session reports its findings to Session 01. Session 01 reconciles and commits canonical changes. Do not create a competing handoff or independent “latest” document.

## 2. Session 02 — Game Architecture & System Design

**Mission:** Establish a coherent architecture and contract map that lets simulation, football data, player/card data, Career and Unreal presentation evolve without coupling their ownership or breaking approved boundaries.

**Read first:**
- `docs/TECHNICAL_ARCHITECTURE.md` (DOC-003)
- `docs/GAMEPLAY_SYSTEMS.md` (DOC-002)
- `docs/DATA_MODEL.md` (DOC-004)
- `docs/ROADMAP.md` (DOC-005)
- `docs/PROTOTYPE_PLAN.md` (DOC-007)
- Relevant QLDA-001 / QLDA-002 decisions and Master Handoff sections.

**Tasks:**
1. Map Domain, Simulation, Application, Infrastructure and Presentation responsibilities; identify authoritative state and ownership.
2. Map key entities, state transitions, events and interfaces across Match, Player, PlayerSeasonProfile, Manager, Club, Competition, Season, SaveProfile and data pipeline boundaries.
3. Define draft contracts for match initialization, match events/results, player identity/profile references, data import/publication and offline save/load/migration.
4. Specify the Unreal adapter boundary: what Unreal may consume/present, what remains engine-independent, and what must never be decided by Presentation.
5. Identify contract collisions, duplicated ownership, missing invariants, versioning and migration risks.
6. Coordinate with Sessions 03, 04 and 05. Publish a small early dependency/contract map before deepening the report.

**Deliverables:**
- Architecture & Interface Gap Report.
- System/context map and responsibility matrix.
- Draft interface/event/data contract catalogue with owner, producer, consumer, versioning and unresolved fields.
- Dependency register: blocking / non-blocking / decision-required.
- Recommendations clearly labeled as proposals, not approved decisions.

**Do not:** select a final database, UUIDv7 vs ULID, final physical schema, final engine, or new subsystem design without evidence and owner approval. Do not let architecture work redefine football rules or domain data semantics owned by specialist sessions.

## 3. Session 03 — Football Simulation & Match AI

**Mission:** Specify observable, testable football simulation and match-AI behavior, starting with the approved perception-limited AI principles.

**Read first:**
- `docs/AI_NHAN_THUC_CAU_THU.md` (DOC-012; DEC-021)
- `docs/GAMEPLAY_SYSTEMS.md` (DOC-002)
- `docs/TECHNICAL_ARCHITECTURE.md` (DOC-003)
- `docs/PSCIS_PLAYER_DNA.md` (DOC-011)
- Relevant approved football rules / decisions and Master Handoff sections.

**Tasks:**
1. Produce the AI Perception Scenario & Telemetry Specification for: occluded opponent; pre-reception scan; body orientation/line of sight; stale memory; valid teammate information; perception/decision latency; reproducibility.
2. For each scenario state setup, legitimate observations, forbidden/hidden information, expected qualitative behavior, telemetry, failure examples, and acceptance evidence.
3. Separate perception error, prediction error, decision-selection error, execution error and latency.
4. Define telemetry fields needed to explain why an agent chose an action, what it knew, the age/confidence of information, and what happened next.
5. Inventory football simulation and match-rule/referee requirements: clock, ball in/out, goal, offside, foul, advantage, cards, penalties, restarts and stoppage time. Separate settled rules from unresolved edge cases.
6. Coordinate event/state contracts with Session 02 and Player DNA input semantics with Session 05.

**Deliverables:**
- AI Perception Scenario & Telemetry Specification (draft linked to DOC-012 / DEC-021).
- Match Rules & Referee Requirements Matrix (baseline vs unresolved).
- Scenario catalogue and proposed qualitative acceptance checks.
- Explicit list of parameters that remain open pending prototype measurement.

**Do not:** invent numeric FOV, scan frequency, memory decay, confidence threshold, utility weights or benchmark targets. Do not use omniscient ground truth as agent input. Do not claim prototype, runtime or implementation PASS.

## 4. Session 04 — Football Data Intelligence

**Mission:** Review and specify the UFDIS data lifecycle so football information can be acquired, traced, validated, transformed and published with controlled quality and recovery.

**Read first:**
- Current UFDIS specifications, decision records and data-source policies in the repository and Master Handoff. Locate the current canonical UFDIS documents from the repository index; do not create a competing specification or assume an unverified filename.
- `docs/DATA_MODEL.md` (DOC-004)
- `docs/TECHNICAL_ARCHITECTURE.md` (DOC-003)
- `docs/ROADMAP.md` (DOC-005)
- Relevant QLDA-002 decisions.

**Tasks:**
1. Map the end-to-end lifecycle: source registration/acquisition, raw capture, provenance, parsing, normalization, validation, review, publication, versioning and audit.
2. Identify data ownership and handoff contracts between UFDIS, the canonical domain model, Session 05 player/manager identity and seasonal profiles.
3. Specify source provenance: source identity, retrieval/observation time, effective period/season, attribution, license/usage status, confidence, transformations and lineage.
4. Define validation layers and failure classes: malformed input, missing/ambiguous identity, conflicting facts, stale data, unsupported source, rights restriction and partial batch failure.
5. Specify idempotency, retry/recovery, quarantine, rollback/publication safety and audit requirements at a conceptual level.
6. Identify quality metrics and evidence needed before a dataset can be considered publishable. Do not set unsupported numerical thresholds.
7. Coordinate identity crosswalk and seasonal profile boundaries with Session 05; coordinate data/event contracts with Session 02.

**Deliverables:**
- UFDIS Pipeline & Data Quality Gap Report.
- Source-to-publication lifecycle map.
- Provenance and validation contract proposal.
- Failure/recovery matrix and audit/evidence checklist.
- Open decisions and data-rights risks.

**Do not:** scrape/import data, run ETL, modify workbooks or production datasets, assert licensing rights without evidence, or select numerical quality thresholds without an approved basis.

## 5. Session 05 — Season Card & Player Database

**Mission:** Refine the approved PSCIS four-layer model and Player DNA taxonomy into a coherent, reviewable data proposal while preserving stable identity and season history.

**Read first:**
- `docs/PSCIS_PLAYER_DNA.md` (DOC-011)
- `docs/DATA_MODEL.md` (DOC-004)
- `docs/TECHNICAL_ARCHITECTURE.md` (DOC-003)
- `docs/AI_NHAN_THUC_CAU_THU.md` (DOC-012)
- Relevant DEC-018, DEC-019, DEC-020 and QLDA-002 records; inspect current Master Handoff for newer workbooks/specifications.

**Tasks:**
1. Preserve and clarify PSCIS ownership boundaries: Player identity → Player Season Profile → Card Variant → Card Inventory.
2. Map Manager identity, Manager Season Profile and Manager Tenure boundaries where relevant to the same card/data lifecycle.
3. Review Player DNA nine-group taxonomy; identify candidate child-attribute dictionary fields (definition, unit/scale, direction, evidence/source, missingness, confidence, version) without inventing approved ratings or gameplay weights.
4. Clarify season/competition profile relationships, historical immutability, source crosswalks, duplicate resolution and identity merge/split audit.
5. Propose logical constraints for CardVariant and CardInventory, including the approved XOR player/manager profile reference and ownership by SaveProfile.
6. Map card artwork/asset metadata and rights/provenance separately from simulation data.
7. Coordinate identity and profile contracts with Session 02; source provenance with Session 04; AI/DNA consumption semantics with Session 03.

**Deliverables:**
- Player Data & Season Card Schema Proposal (logical, not physical).
- Entity/relationship and lifecycle diagrams or tables.
- Attribute dictionary template and open-definition register.
- Identity crosswalk, duplicate-resolution and provenance rules.
- Validation/invariant proposal with test scenarios and unresolved decisions.

**Do not:** choose UUIDv7 vs ULID, physical SQL types/indexes, final OVR formulas, attribute weights, production schema or unverified real-player data. Do not conflate PlayerSeasonProfile, CardVariant and CardInventory.

## 6. Session 07 — Unreal Engine & Match Presentation (restricted work package)

**Mission:** Preserve the existing technical HOLD while preparing only non-invasive Match Presentation design material that does not require local Project/Engine access or contradict a stop instruction.

**Read first:**
- Latest Master Handoff, especially Gate 1B / Option D / VSS sections and current authorization state.
- `docs/TECHNICAL_ARCHITECTURE.md` (DOC-003)
- `docs/GAMEPLAY_SYSTEMS.md` (DOC-002)
- `docs/PROTOTYPE_PLAN.md` (DOC-007)
- Relevant presentation, camera, animation and UI design documents already in the repository.

**Allowed design-only tasks:**
1. Review presentation responsibilities and the authoritative simulation-to-presentation boundary.
2. Draft a Match Presentation Design Review covering camera states/transitions, replay triggers, HUD information hierarchy, animation synchronization, broadcast presentation and debug/telemetry needs.
3. Identify required simulation events/contracts and dependencies on Session 02 / Session 03.
4. Record which design items cannot be validated until the Unreal technical gates reopen.

**HARD HOLD — prohibited unless a new explicit owner authorization is issued:**
- Any VSS operation, query or snapshot action.
- Any copy/clone/Robocopy/staging of Project or Engine.
- Any plugin download, installation, copying or configuration change.
- Any local Project, Engine, Git working-tree or repository change.
- Generate Project Files, UBT, UHT, BuildGraph, Build, Clean, Rebuild, Editor launch or runtime test.
- Any attempt to bypass Gate A/B/C, Gate 1B, or the current Option D experimental gates.
- Any change to the original `F:\Football-Simulation-Game` or `F:\UE_5.9` paths.

**Deliverable:** Match Presentation Design Review only, with dependencies, assumptions, risks, unresolved design questions and validation deferred until separately authorized. If a proposed task might require touching local files or tools, stop and ask Session 01 for a scope ruling before acting.

## 7. Session 01 — integration and Career Mode coordination

Session 01 owns:
- Career Mode / Club Management requirements until the owner authorizes a separate session.
- Cross-session dependency and conflict management.
- Consolidation of architecture, simulation, data intelligence, player database and presentation outputs.
- Decision log proposals, acceptance evidence mapping and owner escalation.
- Canonical Master Handoff synchronization after each project-advancing response.

Career requirements to outline: offline save profiles/slots, season lifecycle, competitions/fixtures, squad registration, manager tenure, transfers, injuries/suspensions, historical records and versioned save migration. Keep economy/Box Draw decisions behind their existing gates.

## 8. Required report format for every session

Return to Session 01 using this structure:

1. **Session / work package / date**
2. **Scope completed** (and explicitly not completed)
3. **Canonical sources read** (paths, versions, decision IDs)
4. **Findings** — separate approved baseline, direct evidence, inference and proposal
5. **Deliverables** — draft text/tables/diagrams, with clear status
6. **Cross-session dependencies** — owner, required input, blocking/non-blocking
7. **Risks and edge cases**
8. **Open questions / owner decisions required**
9. **Acceptance evidence proposed** — not a claim of acceptance
10. **Next action**

Do not report “done” without attaching or quoting the actual deliverable. Do not change canonical files directly unless specifically authorized. Send material results to Session 01 for reconciliation.

## 9. Start sequence

- Sessions 02, 03, 04 and 05 begin their read-only review and first deliverables in parallel.
- Session 02 sends an early contract/dependency map to Sessions 03–05 and Session 01.
- Sessions 03–05 continue their own domain reports without waiting for every cross-session question to be resolved.
- Session 07 may perform only the design-only review above; technical HOLD remains unchanged.
- Session 01 coordinates Career requirements and integrates all submissions.

**This handoff assigns design/research work. It is not implementation approval, a product decision, a build authorization, or acceptance.**
