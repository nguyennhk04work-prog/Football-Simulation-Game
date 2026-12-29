# SESSION 01 — CROSS-DOMAIN INTEGRATION CONTRACTS v0.1

- Project: Pitch's Legends / Football Simulation Game
- Date: 2026-12-29 (UTC+7)
- Owner: Session 01 — Project Control & Game Director
- Status: **PROPOSED INTEGRATION BASELINE — evidence-reconciled, not owner-approved**
- Scope: integrate the existing design/evidence from Sessions 02, 03, 04, 05 and 07 into one coherent cross-domain contract.
- Canonical coordination branch: `docs/project-control-master-handoff-20261226`
- This document does not merge specialist branches, approve physical schemas, authorize implementation, or reopen Unreal testing.

## 1. Why this document exists

The specialist workstreams have independently produced useful material, but their interfaces were left as questions between sessions. Session 01 has therefore performed the first cross-domain synthesis directly from the submitted repository artifacts.

This document is not another list of requests. It defines the safest integrated logical model that can be supported now, identifies which boundaries can be treated as stable coordination rules, and explicitly isolates the few semantics that cannot be decided without owner authority or further evidence.

Evidence basis:
- Session 02 architecture handoff: `docs/SESSION_02_ARCHITECTURE_PROGRESS_AND_HANDOFF_2026-12-29.md`, blob `aa7278217f64433b63046bc2c2e047edd53d9e27`, PR #127.
- Session 03 final handoff: `docs/SESSION_03_FINAL_PROGRESS_AND_SESSION_01_HANDOFF_2026-12-29.md`, blob `7de4a04510884b1cc1acdcc52ef252eee4a8e9f6`; deliverable index blob `5069fd81aed4de12c989f4fcbbd48cd6266109c2`.
- Session 04 UFDIS handoff: `docs/S04_UFDIS_PROGRESS_REPORT_SESSION_01_HANDOFF_20261229.md`, blob `e176f08abcebb11f3e31f99e4de0c6bf0af46805`, PR #131; implementation evidence baseline is stacked PR #93 head `c7aa72fbe5d3893296afd628ef154a4207f89d89`.
- Session 05 validator/artwork status: Master Handoff §§260–274, including §274; PR #125 head `ea254ae29bc536aae3295344891300787a05a88a`. Approved PSCIS/DNA principles are referenced by Session 03's source baseline as DEC-018/019/020.
- Session 07 presentation review: `docs/SESSION_07_MATCH_PRESENTATION_DESIGN_REVIEW_2026-12-29.md`, blob `f9f7fcef98d41f67fef7cbc8d58f14c2bd90d5b6`, PR #129.

The reports are evidence inputs, not approvals. Exact branch heads and PR states are time-sensitive and must be refreshed before code integration.

## 2. Integrated ownership model

| Domain / capability | Accountable specialist | Owns | Must not own |
|---|---|---|---|
| Project policy, priorities, cross-domain integration | 01 | Product-level policy decisions within delegated authority; dependency integration; Career/progression policy when resumed; canonical project registers | Specialist implementation semantics, architecture technology choices, referee rulings |
| Architecture and shared contracts | 02 | Logical boundaries, lifecycle, persistence/versioning constraints, cross-domain interface definitions | Match-domain truth, UFDIS claim authority, player identity adjudication, camera behavior |
| Match simulation, AI, referee and rules | 03 | Authoritative match state and football decisions; Match Domain Event and MatchResult meaning; perception/decision semantics | External source truth, canonical player identity, presentation rendering |
| Football data intelligence | 04 | Source governance, acquisition, provenance, evidence/claim validation, UFDIS run lifecycle and candidate publication preparation | Canonical Player ID adjudication, match outcomes, final product policy for canonical publication |
| Player/manager data and season cards | 05 | PSCIS identity layers, player/manager identity semantics, seasonal profile and Player DNA/card data semantics | Source collection approval, match referee decisions, presentation actor lifecycle |
| Match presentation / Unreal | 07 | Read-only presentation projection, camera/HUD/replay/broadcast/animation design and rendering lifecycle | Authoritative MatchState, rules, score/result correction, player identity adjudication |

**Cross-cutting principle:** architecture describes how domains interact; it does not take ownership of their facts. A consumer may cache or project another domain's data but may not promote it into that domain's authority.

## 3. Canonical logical entity distinctions

These distinctions are mandatory for all integrated work:

1. **External Source Identity** — identifier assigned by a provider/source. It is not a canonical Player ID.
2. **Canonical Player/Manager Identity** — PSCIS identity resolved under Session 05's identity and adjudication rules.
3. **Seasonal Profile** — a time/competition-scoped profile belonging to a canonical identity; not the identity itself and not a permanent career-wide truth.
4. **Player DNA** — descriptive attribute taxonomy/profile semantics. The nine approved top-level groups are the current approved taxonomy reference; child fields, scales, weights and OVR formulas are not to be invented.
5. **UFDIS Claim/Evidence** — sourced assertion with provenance, source authority, temporal precision and revision lineage. It is evidence for assessment, not automatically a canonical gameplay value.
6. **MatchState** — authoritative current match-domain state owned by Session 03.
7. **Match Domain Event** — domain-level fact/decision emitted by the match domain. It is distinct from internal simulation events, telemetry and presentation cues.
8. **MatchResult** — domain result record with its own finality/correction semantics; it is not interchangeable with MatchState or a completion notification.
9. **Presentation Projection** — read-only, reconstructable representation for camera/HUD/replay/animation/broadcast. It is not a second authoritative match state.
10. **Save/Progression Commit** — persistence/application boundary. Match completion, result finalization, Career application and durable save commit are distinct transitions.

Never collapse Missing, Null, Unknown and Zero; never use display name, shirt number or actor pointer as canonical identity; never treat a schema version as a record revision or publication version.

## 4. Integrated data-to-gameplay path

The only safe end-to-end logical path supported by current evidence is:

`External Source → governed acquisition → immutable evidence snapshot → claim/provenance assessment → identity crosswalk/adjudication → seasonal profile / candidate data → explicit approved publication boundary → match configuration pin → authoritative match simulation → Match Domain Events / MatchResult → read-only presentation projection`

Important qualifications:

- Source access approval is not claim authority for every attribute.
- Acquisition can be at-least-once; content-addressed snapshot deduplication does not mean exactly-once external requests.
- UFDIS's SQLite state and filesystem snapshot publication are separate resources; no distributed atomic transaction is evidenced.
- A UFDIS candidate export/dry-run is not canonical PSCIS publication.
- Session 04 reports 88 attributes in the inspected baseline; 14 covered by the W1 matrix, 74 uncovered, and 0/88 empirically validated in that baseline. These are baseline-specific evidence findings, not timeless product facts.
- Before a match begins, the match configuration must conceptually pin the exact approved ruleset, competition configuration and data/profile revisions it uses. The physical manifest and pinning mechanism remain an architecture decision, not defined here.
- During a match, authoritative match decisions must not silently re-read mutable external source data or unreviewed candidate profiles.

## 5. Match authority and event integration

### 5.1 Authority chain

- Simulation Core calculates physical/simulation outcomes and internal Simulation Events.
- Session 03's match-domain logic/referee layer evaluates applicable football rules and authoritative match decisions.
- MatchState changes only through the authoritative match-domain transition boundary.
- Match Domain Events communicate domain facts/decisions to consumers.
- Telemetry records diagnostic/measurement information and is not an authority channel.
- Presentation Events/cues are derived consumer-side reactions and never become match decisions.

The following are not interchangeable: SimulationEvent ≠ MatchDomainEvent ≠ TelemetryEvent ≠ PresentationEvent.

### 5.2 Event lifecycle — semantic minimum

The integrated contract requires consumers to distinguish:
- **observed/provisional:** a fact or decision is not yet final for irreversible consumer behavior;
- **confirmed/final:** authoritative domain owner has declared it final under the applicable rules/product policy;
- **corrected/superseded:** a prior event/result is no longer the current authoritative interpretation;
- **withdrawn/voided:** a prior provisional or erroneous record must no longer be presented as active truth.

These are semantic categories for safe integration, not approved serialized enum values. Session 03 owns the exact match-domain meanings and Session 02 owns the transport/versioning contract. Do not freeze names, payload fields, event IDs, sequence scope, clock representation or delivery guarantees from this document.

### 5.3 Consumer rules

- Consumers must be idempotent with respect to duplicate delivery.
- Consumers must not assume arrival order equals authoritative order.
- Consumers must detect stale revisions and must not overwrite newer state with older messages.
- A correction must be traceable to the superseded fact and must trigger consumer reconciliation.
- Presentation may show reversible cues for provisional information only if clearly treated as provisional; irreversible presentation (e.g. final-result display, committed highlight metadata) must wait for the required authoritative finality.
- A presentation rebuild/replay must reconstruct from recorded authoritative history/projections; it must not rerun the live simulation to recreate a past match.
- If event history has a gap or cannot be reconciled, consumer must request/rebuild from an authoritative snapshot or enter a visible degraded state. It must not fabricate missing facts.

The exact ordering, correction transaction, snapshot revision and replay manifest are unresolved DEC-02 decisions; this section sets consumer safety requirements, not implementation details.

## 6. Player identity, DNA and presentation binding

1. External provider IDs map through Session 05's crosswalk to a canonical Player/Manager Identity.
2. Ambiguous or conflicting crosswalks remain unresolved/review-required; no automatic canonical merge is allowed.
3. A Seasonal Profile is linked to a canonical identity and scoped by season/competition or other approved context; profile revisions must not mutate the identity itself.
4. Player DNA uses the approved nine-group top-level taxonomy. Child attribute names, numeric ranges, weights, derived OVR and empirical values require their own approved source/decision.
5. Missing/unknown profile values remain missing/unknown. No fallback to another same-name player or invented default rating.
6. Session 07 binds a presentation actor to stable match/player identity through a mapping supplied by the authoritative match/presentation integration boundary. Actor instance, display name and shirt number are presentation attributes, not identity keys.
7. Substitution, actor respawn, camera target loss or player identity ambiguity must not silently transfer identity to another actor. Presentation should clear/mark target unavailable and await authoritative rebinding.
8. Session 03 may consume only the player attributes explicitly designated for match simulation/AI; descriptive DNA is not automatically a live ability rating or an in-match state variable.

The approved PSCIS layer and nine-group taxonomy references are recognized from DEC-018/019/020 as listed in Session 03's source baseline. Detailed child-field semantics and profile binding remain open where the underlying approved records do not specify them.

## 7. UFDIS ↔ PSCIS publication and correction boundary

The integrated boundary is:

- Session 04 owns source registry, access review, acquisition attempts, immutable snapshots, provenance and evidence/claim assessment.
- Session 05 owns canonical identity resolution and the logical PSCIS identity/profile representation.
- Session 02 owns cross-domain persistence, versioning, transaction and publication-interface architecture.
- Session 01/authorized owner approves the product policy that determines when candidate data may become canonical gameplay data.

Until that policy is approved:
- UFDIS output is evidence/candidate material, not gameplay-authorized canonical publication.
- Candidate export/dry-run must remain distinguishable from canonical publication.
- Identity crosswalk conflicts require human adjudication.
- Corrections must preserve prior evidence and revision history; they must not silently overwrite the old claim.
- A corrected source claim must invalidate or mark stale every downstream assessment/profile/publication that depends on it, then require reassessment before a new canonical version is released.
- The system must retain source authority, claim type, temporal precision and review history at claim level; source-level collection approval alone is insufficient.

**Not resolved here:** the final PSCIS publication authority, approval roles, merge/adjudication workflow, publication event schema and atomic commit strategy. These require an owner decision and Session 02/04/05 implementation-level contract.

## 8. Presentation, replay and camera integration

The safe boundary is a one-way read model:

`Authoritative Match Domain → presentation-facing projection/read model → HUD / camera / replay / animation / broadcast`

Rules:
- Session 07 is read-only with respect to match outcomes and authoritative state.
- Session 07 may select camera framing, animation, HUD layout and broadcast composition, but cannot determine whether a goal, foul, offside, penalty or result is valid.
- Replay is a historical presentation of recorded match facts; it does not re-run match simulation.
- Camera requests from live match, replay and broadcast must be arbitrated by one authority. The exact Camera Director design remains Session 07's responsibility and is not frozen by this integration document.
- Target identity comes from stable match/player identity, never a display name.
- Correction/retraction must invalidate or revise dependent cues, overlays, event markers and replay annotations.
- Presentation failure must be isolated from authoritative simulation; shutdown/cancellation must invalidate outstanding callbacks before resource release.
- Missing data must produce a safe fallback/degraded state, not fabricated player/event facts.
- Telemetry must be bounded/non-blocking; no numeric budget is approved until platform/workload targets are supplied.
- Session 07's §214 camera package remains incomplete: modes/use cases, target selection/loss, framing, transitions/ownership, event response, spectator/broadcast, replay/live arbitration, degraded/fallback, diagnostics and acceptance scenarios still require its specialist design.

Unreal technical HOLD remains active. This contract does not authorize Pull, Build, Play, runtime, local project/Engine/configuration, plugin, VSS or staging operations.

## 9. Integrated failure and recovery rules

| Failure | Required cross-domain behavior | Owner |
|---|---|---|
| Source unavailable/restricted | Stop prohibited requests; preserve prior evidence; mark new claim unavailable, not zero | 04 |
| Snapshot corrupt | Preserve bytes/quarantine and require guarded recovery; do not advance checkpoint as if valid | 04 |
| Duplicate/reordered/stale event | Idempotent consume; reject stale revision; reconcile ordering from authoritative source | 02 + 03 |
| Match event corrected | Preserve superseded history; update MatchState/MatchResult through authoritative owner; consumers reconcile | 03 + 02 |
| Identity collision | Keep identities separate; flag conflict for human adjudication | 05 + 04 |
| Profile missing/ambiguous | Do not invent/fallback by name; expose missing state to match/presentation consumers | 05 |
| Presentation target lost | Clear target safely; request authoritative rebind; do not attach to a same-name actor | 07 |
| Presentation crash/restart | Rebuild read model from authoritative snapshot/history; no simulation replay | 07 + 02/03 |
| Backup/restore incomplete | Block operational readiness until coordinated SQLite + snapshot-store restore is rehearsed and reconciled | 04 + 02 |
| Migration interrupted | Preserve source revision; resume/rollback with representative-data evidence before acceptance | 02 + 04 |
| RBAC unauthorized action | Deny by default and record auditable outcome; acceptance remains blocked absent execution evidence | Security owner + 04 |
| Artwork manifest/catalog mismatch | Preserve source/catalog/rendition records; do not infer identity or production approval | 05 + owner |

Session 04's RB-01/02/03 remain proposed P0 release blockers and operationally blocked on evidence: coordinated backup/restore; migration/rollback; RBAC. RB-04..10 also remain proposals, not approved release policy.

## 10. Integrated decision disposition

| Decision | Integrated disposition | Why |
|---|---|---|
| Domain ownership boundaries above | PROPOSED coordination baseline | Consistent with specialist responsibility proposals; needs owner/domain review before freeze |
| Event class separation and presentation read-only rule | VERIFIED as existing approved design principles / reaffirmed integration guardrail | Supported by Session 02/03/07 reports and approved architecture principles referenced by S03 |
| PSCIS four-layer model and nine DNA groups | APPROVED existing baseline reference | DEC-018/019/020 are identified as approved in S03 source baseline; do not expand child fields without approval |
| Candidate vs canonical UFDIS/PSCIS publication | BLOCKED / OWNER DECISION | RB-04 and PSCIS boundary lack explicit owner-approved contract |
| Identity auto-merge | PROHIBITED pending adjudication policy | S04 RB-05 requires human-reviewed crosswalk; no automatic Player ID merge |
| Match event finality/correction exact schema | BLOCKED / DOMAIN + ARCHITECTURE CONTRACT | S03 scenarios exist but no frozen event payload/order/replay contract |
| Save service owner | BLOCKED | DEC-02-01 |
| WorldStep ↔ MatchState atomicity | BLOCKED | DEC-02-02 |
| MatchResult correction after Career application | BLOCKED | DEC-02-03; Career deferred |
| IFAB 2026/27 competition applicability | BLOCKED pending selected competition/effective-date evidence | S03 requires S04 source/effective-date/configuration confirmation |
| VAR game-level scope | OWNER DECISION | Competition permission and product feature policy are distinct |
| Abandonment/result/forfeit/replay disposition | OWNER DECISION | Referee facts and competition/game policy must remain separate |
| Camera arbitration and detailed camera modes | PROPOSED / Session 07 design incomplete | S07-DR-001 explicitly lists missing §214 package items |
| Performance numeric budgets | BLOCKED / OWNER INPUT | No approved platform/workload thresholds |
| Artwork catalog↔rendition manifest and rights/approval | OWNER REVIEW | Session 05 explicitly leaves linkage and approval semantics unresolved |

## 11. Integrated verification matrix (design-level only)

| ID | Integration assertion | Source work | Current status |
|---|---|---|---|
| IC-01 | Simulation, match-domain, telemetry and presentation events are separate classes | S02 WP-02-01..03; S03-DOC-002; S07 principles | PROPOSED / source-aligned |
| IC-02 | Presentation cannot mutate authoritative MatchState or MatchResult | S02 ownership proposal; S03 no-go constraints; S07 invariant | VERIFIED design principle; runtime NOT RUN |
| IC-03 | Player external ID is not canonical identity | S04 T001–T003; S05 PSCIS baseline | PROPOSED integration rule |
| IC-04 | Candidate UFDIS export is not canonical PSCIS publication | S04 T012, RB-04 | VERIFIED current limitation; publication BLOCKED |
| IC-05 | Source correction invalidates dependent assessments before republishing | S04 T006/T014/RB-07 | PROPOSED; end-to-end evidence absent |
| IC-06 | Match consumers handle duplicate, delayed, reordered, stale and corrected events | S03-DOC-014 | Scenario design exists; NOT RUN |
| IC-07 | Replay does not re-run simulation | S02 replay distinctions; S07 invariant | PROPOSED design principle; NOT RUN |
| IC-08 | Presentation actor binding uses stable identity and safe target-loss handling | S05 identity dependency; S07 PL-DEP-006 | PROPOSED; interface TBD |
| IC-09 | Missing/unknown values are not coerced to zero or fabricated | S02 canonical field dictionary; S04 temporal/coverage audit; S05 semantics | PROPOSED integration invariant |
| IC-10 | SQLite + snapshot-store restore is rehearsed and reconciled | S04 RB-01/T010 | BLOCKED / no complete evidence |
| IC-11 | Migration/rollback is tested against representative persisted data | S04 RB-02/T011 | BLOCKED |
| IC-12 | RBAC positive/negative role tests are executed | S04 RB-03/T015 | BLOCKED |
| IC-13 | Camera arbitration and all §214 requirements are specified | S07-DR-001 | INCOMPLETE / design gap |
| IC-14 | Numeric presentation/performance budgets are owner-approved | S07-DR-001; DEC-02-12 | BLOCKED |
| IC-15 | Artwork identity, rights, catalog-manifest linkage and activation are governed | S05 §§260–274; IQ-15 | OWNER REVIEW / not approved |

No assertion in this table is a runtime PASS. "VERIFIED design principle" means the source documents establish the stated design boundary; it does not mean implemented behavior was tested.

## 12. Decisions deliberately not invented

The following remain explicit blockers/reservations:
- DEC-02-01 Save service ownership.
- DEC-02-02 WorldStep/MatchState atomicity.
- DEC-02-03 MatchResult correction after downstream Career application.
- DEC-02-04 event sequence scope/order guarantee.
- DEC-02-05 identity conflict resolution/mapping revision.
- DEC-02-06 publication correction lineage/immutable snapshot policy.
- DEC-02-07 PlayerSeasonProfile revision/definition/fallback.
- DEC-02-08 PresentationReadModel freshness/delta/snapshot/rebuild.
- DEC-02-09 deterministic replay target/manifest.
- DEC-02-10 Save migration/restore policy.
- DEC-02-11 security review authority.
- DEC-02-12 performance thresholds.
- DEC-02-13 retention durations.
- DEC-02-14 architecture consolidation/closure approval.
- Owner policy for VAR, abandonment/result disposition, canonical publication, artwork rights/approval/activation, target platform and performance budgets.

Session 01 will prepare decision briefs with options and consequences. This integration document does not exercise the owner's reserved authority.

## 13. What Session 01 has resolved now

The following integration questions are resolved at the logical coordination level, without waiting for cross-session replies:

1. **Ownership:** each domain's authoritative owner and non-ownership boundaries are stated in §2.
2. **Data lineage:** source evidence → identity/profile → approved publication → match-pinned data → authoritative match → read-only presentation is the only accepted conceptual flow.
3. **Identity:** provider IDs, canonical identity, seasonal profile, Player DNA and presentation actor are distinct.
4. **Event authority:** simulation outputs, match-domain decisions, telemetry and presentation cues are distinct; consumers cannot promote or mutate authority.
5. **Correction:** source and match corrections preserve history and require dependent-consumer reconciliation; no silent overwrite.
6. **Presentation:** one-way read model, replay without simulation rerun, stable identity binding and failure isolation are required.
7. **Quality gate:** source inventory, static scenarios, CI and design artifacts are not interchangeable with empirical validity, executed tests, runtime or acceptance.
8. **Open authority:** exact physical schemas, event payloads/order, publication approval, Save ownership, match atomicity, Career correction and owner product policies remain unapproved rather than being guessed.

## 14. Next Session 01 execution

- Use this document as the integration baseline for subsequent source audits and decision briefs.
- Compare every new specialist artifact against these contracts; update this document only when evidence or an approved decision changes the baseline.
- Continue the independent Session 04 evidence audit and Session 05 rendition/filesystem audit.
- Prepare a concise owner decision pack for the items in §12.
- Keep specialist PRs separate and preserve branch histories. Do not merge/rebase/cherry-pick/retarget without explicit owner authorization.
- Keep Unreal HOLD and Career DEFERRED.

**End of Session 01 cross-domain integration contracts v0.1.**
