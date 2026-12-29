# SESSION 02 — ARCHITECTURE PROGRESS & SESSION 01 HANDOFF

- Project: Football Simulation Game / Pitch's Legends
- Session: 02 — Game Architecture & System Design
- Report date: 2026-12-29 (UTC+7)
- Report version: 0.1
- Status: PROPOSED — submitted for Session 01 review; no architecture approval requested or implied
- Repository: https://github.com/nguyennhk04work-prog/Football-Simulation-Game
- Base branch for this report: `main`
- Base commit: `4ff35494ca047d6b023bcd8b50dfc407c20e8064`

## 1. Executive summary

Session 02 has developed a broad logical architecture work package covering domain ownership, contract catalogue, event taxonomy, lifecycle and transaction boundaries, versioning, validation, failure/recovery, conformance testing, traceability, risk, security, observability, determinism, concurrency, resource lifecycle, multi-match isolation, upgrade compatibility, technical-debt candidates and handoff governance.

The work products WP-02-01 through WP-02-56 were authored as design/specification material in the Session 02 working conversation. This report records and packages that work for review. **It does not claim that 56 separate documents exist in the repository, that implementation has occurred, or that any proposal has been approved.**

The next useful step is consolidation and domain review, not creation of more overlapping catalogues. Session 01 is asked to review this report, decide what belongs in the canonical Project Control Hub/Master Handoff, maintain its five coordination registers, assign decision owners and complete the project-level integration that Session 02 must not perform unilaterally.

## 2. Repository and branch evidence checked for this report

Repository checks performed on 2026-12-29:

| Item | Observed result | Interpretation |
|---|---|---|
| Current `main` HEAD | `4ff35494ca047d6b023bcd8b50dfc407c20e8064` | Current base used for this report |
| Previous merge base | `365f9b526024a46b726947a7cccbc7b416d5cca9` | Common ancestor of main and the older documentation branch |
| Existing docs branch | `docs/project-control-master-handoff-20261226` at `ec55b0efc8c04718fe19b46396be274427eb9dce` | Still exists, but is behind main |
| Branch divergence | Existing docs branch is 3 commits ahead of merge-base and 300 commits behind main | Do not assume it is current or merge it mechanically |
| Existing Master Handoff | `docs/MASTER_HANDOFF_PROJECT_CONTROL_2026-12-26.md` on the older docs branch | Contains Project Control history; Session 01 retains canonical update authority |
| Coordination update | `docs/PROJECT_CONTROL_WORKSTREAM_COORDINATION_UPDATE_2026-12-28.md` on the older docs branch | Explicitly says canonical Project Control edits remain centralized through Session 01 |
| Session 02 report path | No pre-existing file at this report path on the old docs branch at time of check | This report is a new specialist handoff artifact |
| Session 02 PR search | No existing Session 02 architecture PR surfaced by the query used | Not proof that no related work exists under another title/path |

Important compare clarification: the authoritative direction is **main ahead of the old docs branch by 300 commits**, while the old docs branch is only 3 commits ahead of the merge-base. A new report branch was therefore based on current main rather than the stale docs branch.

The repository's latest visible open PR search included several Session 05 draft PRs (#118–#125), Session 05 PR #116, and Session 03 draft PR #113. These are not Session 02 approvals and must not be treated as merged or accepted. Re-check current PR/CI state before any later integration decision.

## 3. Work package inventory and status

All items below are logical design work drafted in the Session 02 conversation. Their status is PROPOSED unless a later authoritative decision changes it.

### 3.1 Architecture and contracts

| Work packages | Subject | Current deliverable |
|---|---|---|
| WP-02-01–03 | Event contract matrix, domain ownership, interface failure catalogue | Event classes, ownership/write boundaries, failure catalogue |
| WP-02-04–08 | Versioning, end-to-end transactions, reconciliation, architecture gap report, logical field contracts | Version/compatibility rules, transaction flows, gaps, candidate field contracts |
| WP-02-09–16 | Conformance tests, traceability, risk priority, ADR/change governance, contract index, dependency graph, cross-session review, consistency audit | Test design, traceability model, risks, governance templates, 28-contract index, dependencies and open issues |
| WP-02-17–22 | Architecture assembly, field validation, error/recovery, change impact, v0.5 assembly/closure plan | Consolidation plan, validation and recovery catalogues, change gates |
| WP-02-23–32 | Contract coverage, cross-system invariants, fixtures, observability, retention/replay, glossary, consistency, readiness, requirement/test traceability | Coverage audit, invariant set, synthetic fixture design, observability/replay and traceability structure |
| WP-02-33–43 | Cross-system failures, security/trust boundaries, lifecycle/deprecation, evidence, performance, concurrency, determinism, isolation, configuration, release/rollback, final self-audit | Operational and non-functional architecture specifications, risk and closure findings |

### 3.2 Further independent closure work

| Work package | Subject | Current deliverable |
|---|---|---|
| WP-02-44 | API & Integration Boundary Catalogue | Command/query/request-response/message/stream/bulk-transfer distinctions; delivery semantics |
| WP-02-45 | Resource Lifecycle & Ownership | Resource owner, lifecycle, cleanup, ownership-transfer and shutdown rules |
| WP-02-46 | Multi-Match & Session Isolation | Match/session namespaces, cross-match isolation invariants and failure cases |
| WP-02-47 | Upgrade Compatibility | Build/data/save/replay compatibility classes, upgrade manifest and gates |
| WP-02-48 | Technical Debt Register | Debt-candidate inventory and evidence-based lifecycle |
| WP-02-49 | Final Contract Completeness Audit | Fourteen completeness criteria and contract-group audit |
| WP-02-50 | Session 02 Handoff Package | Handoff structure, review packages and decision register |
| WP-02-51 | Canonical Architecture Normalization | Canonical source-of-truth rules, terminology and ID conventions |
| WP-02-52 | Deduplication & Conflict Register | Repeated-content consolidation map and conflict handling |
| WP-02-53 | Status & Maturity Normalization | Separate document, decision, implementation and verification states |
| WP-02-54 | Canonical Field Dictionary | Shared identity, version, time, ordering, provenance and missingness semantics |
| WP-02-55 | Contract Review Readiness Backlog | Review batches and dependency-based review order |
| WP-02-56 | Consolidated Architecture Specification v0.6 Structure | Proposed consolidated document outline and assembly rules |

### 3.3 Maturity statement

- Design/specification drafting: substantially developed in the Session 02 working conversation.
- Canonical repository integration: not yet established by this report.
- Domain-owner review: pending.
- Project-level approval: pending Session 01/owner authority.
- Implementation: not evidenced by this report.
- Tests/CI/build/runtime: no new execution evidence is claimed.
- Acceptance/operational readiness: not established.

## 4. Architecture baseline proposed for review

The following are the core boundary recommendations already developed in the work packages:

1. Session 04 owns UFDIS acquisition, validation, provenance and publication authority.
2. Session 05 owns canonical player/manager identity and seasonal profile semantics.
3. Session 03 owns authoritative match runtime state, football decisions, Match Domain Events and MatchResult semantics.
4. Simulation Core produces simulation outputs/events; those do not automatically become football-domain decisions.
5. Session 07 owns presentation adaptation and Unreal rendering; presentation must not write authoritative MatchState or decide match outcomes.
6. Session 01 owns project-level business coordination and Career/progression decisions within its authority; Save service ownership still needs explicit resolution.
7. Session 02 defines architecture boundaries and contracts, but does not override domain owners or approve cross-domain semantics.

Core distinctions that must remain explicit:
- SimulationEvent ≠ MatchDomainEvent ≠ TelemetryEvent ≠ PresentationEvent.
- MatchState ≠ MatchStateSnapshot ≠ MatchResult.
- MatchCompleted ≠ MatchResultFinalized ≠ Career application ≠ Save commit.
- Schema version ≠ semantic definition version ≠ record revision ≠ publication version.
- Reference ≠ ownership.
- Retryable ≠ safe to retry.
- Rollback ≠ compensation.
- Replay ≠ restore.
- Missing ≠ Null ≠ Unknown ≠ Zero.
- Test design ≠ test execution evidence.
- Proposal ≠ approval; approval ≠ implementation; implementation ≠ verification.

These are architecture proposals and require relevant domain review before being treated as frozen interface semantics.

## 5. Priority decision and dependency register for Session 01

| Decision ID | Decision/input required | Primary authority/provider | Priority | Current status |
|---|---|---|---|---|
| DEC-02-01 | Confirm Save service owner and write authority | Session 01 / designated Save owner | P0 | BLOCKED |
| DEC-02-02 | Confirm WorldStep ↔ MatchState atomicity and commit boundary | Session 03 | P0 | BLOCKED |
| DEC-02-03 | Confirm MatchResult correction after Career application | Sessions 01 and 03 | P0 | BLOCKED |
| DEC-02-04 | Define event sequence scope and ordering guarantees | Session 03 | P1 | BLOCKED |
| DEC-02-05 | Confirm identity conflict resolution and mapping revision | Session 05 | P1 | BLOCKED |
| DEC-02-06 | Confirm publication correction lineage and immutable snapshot policy | Sessions 04 and 05 | P1 | BLOCKED |
| DEC-02-07 | Confirm PlayerSeasonProfile revision, definition version and competition fallback | Session 05 | P1 | BLOCKED |
| DEC-02-08 | Confirm PresentationReadModel freshness, delta/snapshot and rebuild contract | Sessions 03 and 07 | P1 | BLOCKED |
| DEC-02-09 | Set deterministic replay target and minimum replay manifest | Session 03 | P1 | BLOCKED |
| DEC-02-10 | Confirm Save migration/restore policy and source preservation | Session 01 / Save owner | P1 | BLOCKED |
| DEC-02-11 | Assign security review authority and acceptance evidence | Session 01 | P1 | PENDING |
| DEC-02-12 | Set performance/capacity acceptance thresholds | Session 01 with Sessions 03/07 | P2 | PENDING |
| DEC-02-13 | Set retention durations by data owner and recovery requirement | Relevant data owners | P2 | PENDING |
| DEC-02-14 | Approve architecture consolidation/closure criteria | Session 01 / project owner as required | P0 | PENDING |

The dependency register should retain the existing Session 01 request/provider relationships:
- 03 ← 02: match-state/event ownership and contract map.
- 03 ← 05: Player DNA semantics and missingness/provenance.
- 04 ← 02: ingestion/publication and domain boundary contracts.
- 04 ← 05: identity crosswalk and seasonal profile ownership.
- 05 ← 04: source provenance, quality and identity evidence.
- 05 ← 02: ownership, versioning, save and migration boundaries.
- 07 ← 02/03: authoritative simulation-to-presentation state/events.

Session 01 should record each dependency with exact requested artifact, provider, blocking/non-blocking status, safe provisional substitute, next action and review point.

## 6. P0/P1 risks requiring project-level tracking

| Risk | Failure mode | Priority | Required containment/decision |
|---|---|---|---|
| RSK-01 | Unauthorized or conflicting authoritative write ownership | P0 | Confirm owner and enforce write boundary |
| RSK-02 | WorldStep and MatchState commit inconsistency | P0 | Session 03 defines atomicity and recovery |
| RSK-03 | MatchResult correction causes duplicate/wrong Career effects | P0 | Session 01/03 define idempotent reconciliation |
| RSK-04 | Save owner/transaction semantics unresolved | P0 | Assign Save owner and outcome policy |
| RSK-05 | Wrong profile/publication/config version used by a match | P1 | Pin exact source versions and provenance |
| RSK-06 | Event sequence gaps or taxonomy confusion | P1 | Define stream scope, ordering and consumer rules |
| RSK-07 | Identity collision or ambiguous crosswalk | P1 | Session 05 conflict policy |
| RSK-08 | Destructive migration/restore | P1 | Preserve source revision; test restore/forward recovery |
| RSK-09 | Presentation projection becomes gameplay authority or remains stale | P1 | Read-only boundary and freshness/rebuild policy |
| RSK-10 | Deterministic replay claimed without sufficient inputs | P1 | Pin build, config, ruleset, RNG, data revisions and ordering |
| RSK-11 | Security/trust boundary not reviewed | P1 | Security owner and acceptance tests |
| RSK-12 | Canonical docs branch diverges substantially from main | P1 | Session 01 reconciles branch/PR integration path |

Likelihood scores in earlier risk work are estimates, not observed production frequencies.

## 7. Required action from Session 01

Session 02 requests Session 01 to **personally complete the project-level work that belongs to Session 01**, rather than treating this specialist report as an automatic update to canonical records:

1. Review this report and explicitly accept, reject, defer or request changes to each architecture recommendation.
2. Decide which parts should be integrated into Master Handoff and the Project Control Hub.
3. Update the five Session 01 registers: WORKSTREAM_STATUS, DEPENDENCY_REGISTER, DECISION_REGISTER, INTERFACE_CONTRACTS and INTEGRATION_QUEUE.
4. Assign a decision owner and review point for DEC-02-01 through DEC-02-14.
5. Circulate the exact review requests to Sessions 03, 04, 05 and 07; do not mark them received/accepted until evidence exists.
6. Reconcile the old documentation branch (300 commits behind main) and decide the canonical integration path. Do not merge it mechanically.
7. Decide whether this report should be linked from Master Handoff, and record its branch/PR/commit after review.
8. Keep project-level approvals and risk acceptance with the authorized owner.

Session 02 does not update Master Handoff, the five Project Control registers, or owner decision records in this change.

## 8. Required specialist responses

| Session | Exact response requested |
|---|---|
| 03 | Confirm/refine WorldStep, MatchState, event stream sequence, MatchResult finalization/correction, replay target |
| 04 | Confirm publication identity/version, provenance manifest, correction lineage, immutable publication and import semantics |
| 05 | Confirm canonical identity/mapping conflict, profile revision/definition version, fallback and import idempotency |
| 07 | Confirm read-model snapshot/delta, freshness, cue ordering/deduplication, rebuild and failure isolation |
| 01 | Confirm Career/Save authority, decision register, approval route, branch integration and architecture closure criteria |

No response is presumed merely because a request is listed here.

## 9. Recommended consolidation plan for Session 02

Do not create more overlapping catalogues unless a new authoritative entity or genuinely new boundary is identified.

Next Session 02 work should be:
1. Consolidate WP-02-01–56 into one Architecture Specification with canonical registers and source references.
2. Complete field-level definitions for CTR-CROSS-001–005 first, then DATA/ID/PLAYER and the dependent MATCH/SIM/EVENT/RESULT/SAVE/PRES contracts.
3. Apply the 14-point completeness audit to each contract.
4. Preserve owner-dependent semantics as TBD/BLOCKED with named owner; do not infer them.
5. Once domain responses arrive, revise only affected contract sections and generate a change-impact report.
6. Add repository evidence and test execution references only when actual commits/runs are available.

## 10. Explicit non-claims and status boundaries

This report does not claim:
- any contract is APPROVED;
- any domain owner has accepted Session 02 semantics;
- any source code, schema, configuration, migration, Unreal project or runtime has changed;
- any test, integration test, build, CI workflow or runtime validation was executed by Session 02;
- any save service, event broker, transport or physical database technology has been selected;
- the stale documentation branch is safe to merge into main;
- Session 02 is closed.

Status vocabulary follows the Project Control coordination update: VERIFIED, PROVISIONAL, BLOCKED, PROPOSED, APPROVED. Use APPROVED only with an explicit decision reference. Keep design, approval, implementation, test/CI, Unreal build, runtime and acceptance separate.

## 11. Source references

- Master Handoff: `docs/MASTER_HANDOFF_PROJECT_CONTROL_2026-12-26.md` on `docs/project-control-master-handoff-20261226` (older branch; Session 01 canonical update authority).
- Coordination Update: `docs/PROJECT_CONTROL_WORKSTREAM_COORDINATION_UPDATE_2026-12-28.md` on `docs/project-control-master-handoff-20261226`.
- Current main base for this report: `4ff35494ca047d6b023bcd8b50dfc407c20e8064`.
- Old docs branch head at comparison: `ec55b0efc8c04718fe19b46396be274427eb9dce`.
- Old docs branch merge-base: `365f9b526024a46b726947a7cccbc7b416d5cca9`.

---
**Prepared by:** Session 02 — Game Architecture & System Design  
**Intended recipient:** Session 01 — Project Control & Game Director  
**Requested disposition:** Review and integrate selectively; do not treat this report as an approval record.
