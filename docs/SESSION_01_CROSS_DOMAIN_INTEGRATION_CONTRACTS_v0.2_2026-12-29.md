# SESSION 01 — CROSS-DOMAIN INTEGRATION CONTRACTS v0.2
- Project: Pitch's Legends / Football Simulation Game
- Date: 2026-12-29 (UTC+7)
- Owner: Session 01 — Project Control & Game Director
- Status: **PROPOSED INTEGRATION WORKING CONTRACT — evidence-reconciled; not owner-approved**
- Supersedes: v0.1 as the latest integration working document; v0.1 remains historical.
- Scope: deepen the logical integration across Sessions 02/03/04/05/07. No physical schema, product policy, specialist implementation, PR state, or Unreal operation is authorized.

## 1. Evidence reviewed and confidence boundary
This revision re-reads the submitted specialist handoffs at their reported branch revisions:
- S02 architecture handoff, blob `aa7278217f64433b63046bc2c2e047edd53d9e27`, PR #127.
- S03 final handoff, blob `7de4a04510884b1cc1acdcc52ef252eee4a8e9f6`; deliverable index blob `5069fd81aed4de12c989f4fcbbd48cd6266109c2`.
- S04 UFDIS handoff, blob `e176f08abcebb11f3e31f99e4de0c6bf0af46805`, anchored to feature-stack PR #93 head `c7aa72fbe5d3893296afd628ef154a4207f89d89`.
- S07 presentation review, blob `f9f7fcef98d41f67fef7cbc8d58f14c2bd90d5b6`, PR #129.
- S05 evidence is drawn from Master Handoff §§260–274 and PR #125 head `ea254ae29bc536aae3295344891300787a05a88a`.

These are report/source snapshots, not a synchronized multi-branch checkout. This pass did not claim to inspect every source file or execute any tests. GitHub code-search queries for the targeted concepts returned no indexed results; absence from those searches is not proof that implementation is absent. All conclusions below are bounded to the cited reports and Master Handoff evidence.

## 2. Cross-domain data contract: claim to match-ready player profile

### 2.1 Required conceptual stages
1. **Provider observation** — source/provider identifier, observed locator, provider attempt, retrieval context. Multiple providers observing the same URL remain distinct observations.
2. **Immutable evidence snapshot** — content-addressed bytes and integrity identity. A snapshot is evidence, not a player identity or approved value.
3. **Claim** — a source assertion with claim type, raw value, temporal scope/precision, source authority context, parser/adapter version and provenance links. Conflicting claims remain represented; no silent winner selection.
4. **Identity candidate / crosswalk** — proposed mapping from an external identifier or candidate person to a canonical PSCIS identity. Candidate intake is not canonicalization.
5. **Adjudicated identity** — canonical Player/Manager identity after the applicable human-reviewed resolution process. Ambiguous same-name or conflicting provider mappings remain unresolved; no automatic merge.
6. **Seasonal profile candidate** — profile scoped to a canonical identity and season/competition context, with per-value evidence and revision lineage. It is not a permanent career-wide identity fact.
7. **Approved canonical profile publication** — only after the owner-approved publication policy and required reviews. UFDIS export/dry-run/run completion must remain distinguishable from canonical PSCIS publication.
8. **Match-pinned profile input** — match setup references an exact approved profile/data revision. A running match must not silently read mutable candidate/source data.

### 2.2 Claim-to-profile mapping rules
| Claim/evidence condition | Profile treatment | Match/AI treatment |
|---|---|---|
| One supported, in-scope claim; identity resolved; required review complete | Eligible for candidate profile value with provenance | Not gameplay-authorized until publication and match pin |
| Multiple agreeing claims | Preserve all supporting evidence; aggregate only under an approved attribute-specific rule | Consume only the approved published value |
| Conflicting claims | Preserve conflict and source authority/temporal differences; mark unresolved or review-required | No arbitrary winner; expose unavailable/unknown according to approved consumer contract |
| Identity ambiguous or crosswalk conflict | Keep candidate unlinked or review-required | Do not bind to a same-name player |
| Claim is stale/superseded/corrected | Retain historical claim; mark dependent assessment/profile revision stale | Existing match pin remains immutable; future match inputs require a newly approved revision |
| Temporal precision is season/year only | Preserve that precision; do not synthesize a day/time | No exact-date inference |
| No evidence / missing / unknown / explicit null / numeric zero | Preserve as distinct semantic states | Never coerce missing or unknown to zero; consumer behavior remains explicit |
| Source approved for collection but not for this claim type | Reject/withhold claim for that use; record policy reason | Not eligible for canonical profile or gameplay |
| Snapshot corrupt or unavailable | Quarantine/preserve bytes; block dependent assessment until reconciled | Do not advance profile or match data as if valid |

No universal scoring, source-precedence formula, confidence threshold, attribute-specific aggregation, child DNA field, scale, weight or OVR formula is introduced here.

### 2.3 Correction and dependency invalidation
A correction is a new revision/claim lineage event, not an overwrite:
- preserve original snapshot, claim, assessment and publication references;
- identify every derived assessment/profile candidate/publication that depends on the corrected claim;
- mark affected descendants stale or requiring reassessment;
- recompute only from retained immutable evidence and current approved rules;
- require the same applicable review/publication gate before a replacement canonical revision is exposed;
- retain the old published revision for historical match/save/replay references.

**Open implementation contract:** the exact dependency graph representation, transaction boundary, publication event and atomic commit strategy remain Session 02/04/05 design work. The safe semantic behavior above is proposed; it does not assert that the current stack implements the full graph. S04 specifically reports T006/T014 partial/proposed and RB-07 proposed.

## 3. Player DNA and AI consumption boundary

- The nine approved top-level Player DNA groups are the current approved taxonomy reference as identified by the S03 source baseline and Master Handoff. This integration does not restate or expand the taxonomy.
- Session 05 owns canonical identity, seasonal profile and DNA semantics; Session 03 owns AI/perception decision semantics and the explicit set of approved profile inputs used by each AI stage.
- Descriptive DNA is not automatically a live ability rating, tactical intent, AgentKnowledge, physical state or referee fact.
- Each AI consumer must declare, at the semantic level, which approved profile concept it consumes, for what decision stage, and how missing/unknown/conflicted/stale values are handled.
- Until such mapping exists, a value is **not authorized for AI consumption**. Do not invent a fallback, average, neutral rating, OVR or hidden default.
- A match must use a pinned profile revision; profile changes after kickoff apply only under an explicitly approved match policy, not through live source refresh.

### 3.1 Semantic mapping register
| AI stage | Permitted input class | Explicitly not implied |
|---|---|---|
| Perception | Current match observations and approved perception-relevant context | Player DNA as a substitute for observed ball/player state |
| Decision selection | Approved, match-pinned player/tactical capability inputs where Session 03/05 define semantics | Unreviewed UFDIS claims, profile candidate, inferred OVR |
| Action execution | Authoritative simulation state and approved action parameters | Canonical profile mutation or source lookup |
| Referee/rules | Match facts and applicable approved rules/competition configuration | DNA values as evidence that a foul/offside/goal occurred |

The detailed attribute-to-AI-stage mapping remains NOT DEFINED pending the underlying approved child-field semantics and Session 03/05 contract.

## 4. Match event → presentation projection contract

### 4.1 Authority and semantic lifecycle
- Session 03 owns football-domain truth, authoritative MatchState transitions, Match Domain Event meaning and MatchResult semantics.
- Session 02 owns shared transport/versioning, ordering, snapshot/replay and persistence contracts.
- Session 07 owns read-only projection and presentation reaction.
- Session 01 coordinates product policy; it does not decide referee facts.

Consumers must distinguish at least these semantic states: provisional/observed; confirmed/final; corrected/superseded; withdrawn/voided. These are conceptual categories, not serialized enum values. Exact transitions and finality conditions are Session 03's domain responsibility.

### 4.2 Consumer algorithm requirements
1. Identify the authoritative stream/scope and revision context from the eventual approved contract.
2. Deduplicate repeated delivery without repeating irreversible side effects.
3. Reject or quarantine stale revisions; never replace a newer projection with older information.
4. Do not infer authoritative order from network arrival order.
5. On correction/withdrawal, reconcile every dependent HUD item, camera cue, animation trigger, replay marker and broadcast annotation.
6. If the consumer detects a gap or cannot reconcile, request an authoritative snapshot/history or show a safe degraded state; do not fabricate missing events.
7. Rebuild replay/presentation from recorded authoritative history/projection; never re-run the simulation to recreate a past match.
8. Keep provisional cues reversible and visually distinguishable; irreversible result/score/record presentation waits for the domain's required finality.
9. Presentation failure, restart or target loss must not mutate/fail the authoritative simulation.

### 4.3 Stable identity and actor binding
- Canonical Player ID and match-scoped participation identity are data-domain concepts; Unreal actor instance is a transient presentation/runtime object.
- Bind an actor through an explicit authoritative mapping to stable match/player identity.
- Display name, shirt number, array position and actor pointer are never identity keys.
- Substitution, respawn, actor destruction or target loss invalidates the prior actor binding; presentation clears/marks unavailable until an authoritative replacement mapping arrives.
- Replay binds to historical match identity and historical participation, not the current live actor instance.

### 4.4 Still blocked
No exact event ID, payload, sequence scope, clock format, delivery guarantee, snapshot revision, replay manifest, transaction boundary or camera arbitration API is frozen. S02 DEC-02-01..14 remain proposals; DEC-02-01 Save ownership, DEC-02-02 WorldStep/MatchState atomicity and DEC-02-03 MatchResult correction after Career application remain blocked. Career is deferred.

## 5. Integrated verification matrix (test design only)

All rows below are **NOT RUN** in this integration pass. They are acceptance designs, not evidence of implementation or CI success.

| ID | Scenario / stimulus | Required oracle | Primary owners |
|---|---|---|---|
| INT-001 | Same name, same club, distinct people | No false canonical merge; both candidates retained | 04/05 |
| INT-002 | One person, multiple provider IDs | Crosswalk links only after adjudication; provenance retained | 04/05 |
| INT-003 | Conflicting claims with different authority | Conflict retained; no silent winner | 04/05 |
| INT-004 | Collection-approved source lacks claim-type authority | Claim denied/withheld for that use | 04 |
| INT-005 | Source restricted during active acquisition | Subsequent prohibited requests stop; prior evidence retained | 04 |
| INT-006 | Year/season precision presented to profile consumer | Precision unchanged; no exact date fabricated | 04/05 |
| INT-007 | Corrected claim has multiple downstream descendants | All dependent descendants marked stale and reassessed | 02/04/05 |
| INT-008 | Completeness denominator unavailable | No fabricated percentage; unknown denominator explicit | 04 |
| INT-009 | Final page empty but source total absent | Query completion distinguished from population completeness | 04 |
| INT-010 | Profile contains missing, null, unknown and zero | Four states remain distinguishable end-to-end | 02/03/05 |
| INT-011 | AI requests a DNA concept with no approved child-field mapping | Consumer refuses/omits input; no invented default | 03/05 |
| INT-012 | Match starts with approved profile revision R1; candidate R2 appears later | Running match remains pinned to R1 | 02/03/05 |
| INT-013 | Duplicate Match Domain Event delivery | One logical projection/side effect | 02/03/07 |
| INT-014 | Older event/revision arrives after newer revision | Stale update rejected; projection remains current | 02/03/07 |
| INT-015 | Provisional goal is later withdrawn/corrected | Reversible cue reconciled; no false final score/history | 03/07 |
| INT-016 | Event stream has a gap | Snapshot/history reconciliation or degraded state; no fabrication | 02/03/07 |
| INT-017 | Replay seeks across corrected event | Historical view follows recorded authoritative revision lineage | 02/03/07 |
| INT-018 | Player actor destroyed and respawned | Old binding invalidated; new binding explicit; no name-based substitution | 05/07 |
| INT-019 | Presentation crashes/restarts during match | Projection rebuilds without simulation rerun or match mutation | 02/03/07 |
| INT-020 | SQLite backup succeeds but snapshot store is omitted | Backup/restore acceptance fails closed | 02/04 |
| INT-021 | Migration interrupted between schema and snapshot metadata update | Recovery/rollback preserves source revision and reconciles both stores | 02/04 |
| INT-022 | Unauthorized operator attempts reviewer/admin action | Deny by default and auditable outcome | Security owner/04 |
| INT-023 | Artwork catalog item points to absent/mismatched rendition | No inferred identity/approval; mismatch surfaced | 05/owner |
| INT-024 | Camera target lost while replay/broadcast also requests control | Single arbitration authority; safe fallback; no dual ownership | 02/07 |

For every executed test, the evidence record must identify exact commit/HEAD, test ID/version, environment, fixture, timestamp, expected and actual result, status, logs/artifacts, and reviewer. A design row cannot be marked PASS by inspection alone.

## 6. Operational evidence gates retained from UFDIS audit

S04's T010/T011/T015 remain BLOCKED in its inspected baseline; RB-01..RB-03 remain proposed blockers, not approved release policy:
- **RB-01 coordinated backup/restore:** SQLite plus snapshot store; verify hashes, references, checkpoint consistency, orphan reconciliation and restore completeness.
- **RB-02 migration/rollback:** representative persisted data; versioned migration; interruption/retry; rollback/recovery; verify both relational state and immutable snapshot references.
- **RB-03 RBAC:** positive and negative authorization matrix across operator, reviewer, steward and admin actions; verify denial and audit records end-to-end.
- These cannot be closed by static test-name inventory, schema validation, a successful isolated unit test, or CI on a feature PR alone.
- Full repository regression and staging acceptance remain separate gates.

S04's counts remain dated findings at PR #93 HEAD: 40 test modules / 216 method names (inventory only); 88 registered measurement attributes; 14 covered and 74 uncovered by the inspected W1 matrix; 0/88 empirical validation in that baseline. Do not represent these as fresh current counts or successful test execution.

## 7. Artwork rendition and filesystem audit disposition

Session 05 evidence through Master Handoff §§260–274 supports specific artwork tooling improvements, including sidecar snapshot integrity and geometry type-safety, with exact-head CI on the cited PRs. It does **not** settle:
- safe staging/recovery lifecycle for partial or interrupted rendition output;
- path traversal, symlink escape, hardlink and race boundaries across all file operations;
- catalog-to-rendition-manifest discovery/linkage convention;
- artwork identity, depicted moment, rights, human approval or production activation.

Session 01 may continue a bounded read-only source/test audit of staging and path safety. Any new linkage convention or production approval remains owner-reviewed. No artwork is promoted by this document.

## 8. Owner-reserved decisions and exact stop conditions

| Decision | Current disposition | Stop condition |
|---|---|---|
| UFDIS candidate → canonical PSCIS publication policy and approvers | OWNER DECISION / BLOCKED | No canonical publication or gameplay authorization |
| Human identity adjudication and merge authority | OWNER DECISION / BLOCKED | No automatic identity merge |
| DNA child fields, scales, weights, OVR and AI input mapping | Session 05 + Session 03 contract required | No invented field/default/score |
| Save ownership, WorldStep atomicity, MatchResult correction | DEC-02-01..03 BLOCKED | No implementation assumption |
| Match event payload/order/replay schema | Session 02/03 contract required | Logical semantics only |
| IFAB edition/effective date/competition options and VAR applicability | Session 04 evidence + Session 01 product policy | No universal competition assumption |
| VAR game-level scope; abandonment/forfeit/result disposition | OWNER DECISION | No product policy inferred from Laws alone |
| Camera package and arbitration details | Session 07 incomplete against Master Handoff §214 | No camera API/acceptance freeze |
| Performance budgets/platform targets | OWNER INPUT required | No numeric performance PASS |
| Artwork identity/rights/approval/activation | OWNER DECISION | No production activation |

## 9. Immediate Session 01 execution queue

1. Complete the bounded Session 05 read-only audit of rendition staging/recovery and filesystem/path/symlink handling against exact source and test files.
2. Reconcile the Session 04 T001–T029 matrix against exact source/test evidence, especially the boundary between code presence, test assertions, executed tests and operational acceptance.
3. Produce the owner decision brief for canonical publication, identity adjudication and match-result correction without deciding them.
4. Reconcile the Session 03 19 integration questions against the existing S02/S03 documents and close only those answered by cited authoritative content.
5. Track Session 07 §214 camera omissions as a specialist design gap; do not fill it with invented details.
6. Update Master Handoff append-only after each evidence-backed milestone. Do not merge specialist branches, change PR states, write `main`, or perform Unreal operations.

## 10. Explicit non-claims
No test in §5 was executed. No live source acquisition, legal review, empirical attribute validation, production database operation, backup/restore rehearsal, migration, RBAC execution, canonical PSCIS publication, identity adjudication, artwork rights approval, Unreal Pull/Build/Play/runtime, full regression or product acceptance is claimed. Unreal technical HOLD remains active; Career remains deferred.
