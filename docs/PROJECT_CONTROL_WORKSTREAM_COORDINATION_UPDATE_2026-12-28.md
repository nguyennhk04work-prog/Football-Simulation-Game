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
