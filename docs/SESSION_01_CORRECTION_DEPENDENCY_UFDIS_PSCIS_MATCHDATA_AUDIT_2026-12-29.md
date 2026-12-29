# Session 01 — Correction Dependency Audit: UFDIS → PSCIS / Player Profile → Match Data
**Date:** 2026-12-29 (UTC+7)  
**Status:** PROPOSED INTEGRATION CONTRACT + EVIDENCE GAP AUDIT; no implementation or tests executed.

## 1. Purpose and evidence boundary
This document reconciles the Session 04 UFDIS T001–T029 evidence report, Session 02 architecture handoff, Session 03 match-domain handoff, Session 05 player-data authority, the Session 01 cross-domain contract v0.2 as summarized in Master Handoff §278, and workbook AUD-002 supplied in this project conversation.

The workbook is a logical Player Data / AUD-002 proposal, not an implementation authority. Its own sheets state:
- 88/88 attribute IDs map structurally; the source/mapping symmetric difference is zero.
- 22/22 reference scenarios PASS only on synthetic fixtures using a Python validator.
- 28 conceptual constraints are specified but not implemented as DB constraints.
- DB-specific tests: 0; migration/restore has two described scenarios but neither was run on a real save format or engine.
- 0/88 attributes empirically validated; physical DDL and runtime bindings are not implemented; OVR/gameplay integration remains locked.
- Mapping to subsystems is proposed and read-only; it does not activate runtime bindings.

Session 04 evidence recorded in Master Handoff §280 is scoped to PR #93 HEAD c7aa72fbe5d3893296afd628ef154a4207f89d89 and a CI run dated 2026-12-25: 216 unit tests plus JSON Schema/fixture validation succeeded. It does not prove coordinated backup/restore, schema migration/rollback, RBAC, full source completeness, canonical identity adjudication or downstream correction invalidation.

## 2. Main finding
The most important cross-domain gap is not merely recording that a source claim was corrected. The system needs an explicit, auditable dependency chain from the corrected evidence to every derived object that consumed it, while preserving already-published revisions and match-pinned historical inputs.

Append-only provenance and snapshot recovery alone do not establish dependency invalidation/reassessment. Session 04's T014 remains unresolved in its evidence report. AUD-002's revision/evidence model provides useful logical constraints, but it does not implement the UFDIS-to-PSCIS correction workflow.

## 3. Proposed dependency model (not approved schema)
Represent the logical chain as:
1. **Source claim / evidence revision** — external source identity, claim type, source record/version, collected_at, valid-time interval, method, rights/license, and correction/supersession relationship.
2. **UFDIS assessment** — claim-level acceptance/rejection/conflict/unknown status, reviewer/adjudication reference where required, and the exact evidence revision set assessed.
3. **Identity resolution** — external subject IDs remain distinct from canonical Player identity. Ambiguous or conflicting identity requires adjudication; never auto-merge based only on name or a single corrected claim.
4. **PSCIS candidate profile revision** — a derived candidate references exact evidence IDs/revisions, identity-crosswalk revision, attribute-definition version, transform/mapping version, and uncertainty/confidence. It is not canonical merely because derivation succeeded.
5. **Canonical publication revision** — only after the authorized review/publication gate; preserve prior published revision and its lineage. A correction creates a new candidate/review path, not an in-place rewrite.
6. **Match-pinned input snapshot** — each match references the exact canonical profile/publication revision and relevant definition/config versions used at match initialization. A later correction does not silently mutate a historical match input.

No physical table names, serialized enums, API fields, or publication authority are frozen by this proposal.

## 4. Correction propagation protocol
### 4.1 Intake and classification
- Accept the correction as a new immutable evidence/claim revision; preserve the prior claim and source payload reference subject to source-license retention rules.
- Classify whether it is a source-content correction, identity correction, temporal-validity correction, measurement correction, definition/mapping correction, or withdrawal/retraction.
- Record both transaction time (when the system learned/recorded it) and valid time (when the fact is asserted to apply), without inventing precision absent from the source.
- If the correction conflicts with another source or identity mapping, retain the conflict and route it to the appropriate adjudication authority; do not resolve by silent source priority unless an approved policy exists.

### 4.2 Dependency discovery
- Determine which UFDIS assessments, identity crosswalk revisions, attribute evidence aggregates, PSCIS candidate revisions, canonical publication revisions, and downstream derived outputs depend on the superseded evidence.
- Dependency edges must be traceable to exact source/evidence revision IDs and transformation/definition versions.
- If complete dependency discovery cannot be demonstrated, mark the affected scope as unknown/incomplete and prevent an unqualified completeness claim.

### 4.3 Invalidation and reassessment
- Mark affected *derived candidates* as requiring reassessment; do not delete or rewrite historical evidence, prior published revisions, or match snapshots.
- Recompute only from a reproducible input set and versioned transformation. Preserve the prior result and record why the new result differs.
- If the corrected claim is irrelevant to a derived attribute or falls outside its valid-time interval, record the non-impact decision and evidence.
- If identity is now ambiguous, suspend automatic publication for affected profile scope pending human adjudication.
- A withdrawn claim must not be treated as a numeric zero or silently converted into MISSING/UNKNOWN without explicit value-status semantics.

### 4.4 Publication and consumer notification
- Candidate reassessment is not canonical publication. A new canonical revision requires the designated approval gate.
- Consumers must identify which revision they use. New matches may consume a newly approved revision; existing matches retain their pinned revision unless an explicit product-level correction policy authorizes a separate result correction workflow.
- Notify downstream consumers of revision availability/invalidation through a durable, idempotent mechanism. Delivery retry must not create duplicate revisions or duplicate side effects.
- Keep the lineage from old revision to replacement/superseding revision and expose whether a consumer is current, stale, blocked, or unaffected.

## 5. AUD-002 compatibility constraints
The workbook's logical model is directionally compatible with this protocol in several important ways:
- PlayerSeasonProfile is season-scoped and revised rather than overwritten.
- PlayerCompetitionProfile is a sparse delta with fallback; absent override differs from explicit null.
- PlayerAttributeValue keeps raw/normalized/game-score distinctions, definition version, provenance and value status; MISSING is not zero.
- AttributeEvidence is append-only; evidence and revisions remain auditable.
- MatchState is runtime state and must not write back into season baseline.
- MatchStateSnapshot/StateEvent preserve history needed for replay/audit.
- InjuryRiskProfile is a forecast with as_of_time, horizon and model version, not a factual injury state.
- SaveProfile/SaveRevision require atomicity, monotonic revision, backup/restore and duplicate-reward protection, but the workbook explicitly says those operational guarantees are not yet tested.
- AttributeGameplayBinding is versioned and defaults false for composite/unaccepted attributes; no OVR weights or runtime bindings are approved.

Potential contract mismatch requiring resolution before implementation: AUD-002 describes MatchState snapshots/events and profile revisions, while Session 02 DEC-02-02 (WorldStep/MatchState atomicity) and DEC-02-01 (Save ownership) remain blocked. This audit therefore does not prescribe transaction boundaries, commit ordering, or authoritative persistence owner.

## 6. Match-domain and presentation boundary
- Match simulation and Session 03 remain authoritative for match outcomes and Match Domain Events.
- Match initialization should pin the exact approved player profile revision and relevant config/definition versions used as inputs; the exact snapshot mechanism remains subject to architecture decisions.
- A correction to external player data after kickoff must not mutate the active simulation state or historical MatchState snapshots.
- A later profile correction does not itself amend MatchResult. Any result correction must follow Session 03 domain semantics and unresolved DEC-02-03 authority.
- Session 07 presentation is a read-only consumer. It may reflect a formally published correction/finality event, but it must not infer or independently apply player-data corrections to authoritative match state.
- Replay uses recorded match state/events and pinned inputs; it must not rerun simulation against today's corrected player profile.

## 7. Cross-domain acceptance test design (NOT RUN)
| ID | Scenario | Expected invariant | Evidence required |
|---|---|---|---|
| CORR-01 | Source claim corrected after candidate derivation | New evidence revision; old evidence retained | Claim/evidence revision lineage |
| CORR-02 | Correction changes a derived attribute | Affected candidate marked stale and reassessed | Dependency graph + before/after derivation |
| CORR-03 | Correction does not affect attribute/time scope | Explicit non-impact disposition | Assessment record + valid-time comparison |
| CORR-04 | Conflicting source correction | Conflict preserved; no silent winner | Conflict record + adjudication state |
| CORR-05 | External ID correction changes identity mapping | Affected candidates blocked pending adjudication | Crosswalk revision + review evidence |
| CORR-06 | Duplicate correction delivered twice | Idempotent; no duplicate candidate/publication | Stable correction identity + duplicate test |
| CORR-07 | Older correction arrives after newer revision | Stale/out-of-order input cannot roll back current state | Ordering/version test |
| CORR-08 | Correction invalidates a published profile | Prior publication remains immutable; replacement requires gate | Publication history + approval evidence |
| CORR-09 | Correction arrives after match kickoff | Match-pinned input and active MatchState unchanged | Match snapshot and state hashes/revisions |
| CORR-10 | Correction arrives after match completion | MatchResult unchanged absent explicit result-correction workflow | MatchResult history and domain decision |
| CORR-11 | Replay after profile correction | Replay uses original pinned inputs/events | Replay determinism evidence |
| CORR-12 | Consumer misses invalidation notification | Reconciliation detects stale consumer state | Durable outbox/reconciliation evidence |
| CORR-13 | Partial failure during reassessment | No half-published profile; retry resumes safely | Failure injection + transaction/recovery evidence |
| CORR-14 | Dependency discovery incomplete | Scope marked unknown; no completeness PASS | Coverage denominator and unresolved-edge report |
| CORR-15 | Definition or transform version changes | Reassessment distinguishes source correction from transform change | Versioned derivation lineage |
| CORR-16 | Evidence withdrawn under license/retention constraints | Preserve permitted tombstone/audit without retaining prohibited payload | Rights decision + retention evidence |

These are design scenarios, not executed tests.

## 8. Open decisions and ownership
| Topic | Authority | Current disposition |
|---|---|---|
| Source claim authority, acquisition, provenance, UFDIS assessment | Session 04 | Existing governance evidence is partial; exact policy/revocation gaps remain |
| Canonical player identity and profile revisions | Session 05 | Logical model only; adjudication/publication gate needs approval |
| Architecture persistence, transaction, version and Save ownership | Session 02 + owner | DEC-02-01/02 remain blocked |
| MatchState and MatchResult correction semantics | Session 03 + Session 02 + owner | DEC-02-02/03 remain blocked |
| Presentation projection and replay consumption | Session 07 + Session 02/03 | Read-only boundary proposed; camera/event contract incomplete |
| Product policy for retroactive match/result correction | Project owner | Not decided here |

## 9. Immediate next work
1. Build a source-backed field/semantic crosswalk for claim revision → evidence → profile revision → match-pinned revision, using exact specialist source artifacts.
2. Reconcile the 88-attribute workbook mapping with Session 05's approved nine Player DNA groups without inventing child fields, weights, or OVR.
3. Expand T014 into executable acceptance prerequisites once the missing implementation and authority decisions exist.
4. Keep RB-01..03 blocked; AUD-002 reference PASS is not operational acceptance.
5. Update Master Handoff append-only; do not merge specialist branches, modify main, or resume Unreal testing.

## 10. Guardrails
No source code, schema, tests, specialist branches, PR state, main, or Unreal files were changed. No test was executed. All contracts and scenarios in this document are proposals/design only. Unreal technical HOLD and Career DEFERRED remain in force.
