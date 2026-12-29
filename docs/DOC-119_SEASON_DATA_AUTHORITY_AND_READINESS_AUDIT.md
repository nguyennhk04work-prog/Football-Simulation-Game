# DOC-119 — Season Data Authority and Readiness Audit

- Date: 2026-12-24
- Version: 1.0.0
- Status: REPOSITORY AUDIT — FINDINGS RECORDED; DOMAIN ACCEPTANCE STILL REQUIRED
- Branch: `data/season-catalog-completion-v1-20261224`
- Parent: `docs/card_seasons/SEASON_DATA_COMPLETION_MASTER_PLAN_V1.md`
- Scope: authority, attribute measurement readiness, W1 engineering coverage, season-family and manager-profile readiness.
- Limitation: this audit describes files and statuses found on the inspected branch. It does not assert that external datasets do not exist.

## 1. Executive result

The repository contains substantial design, measurement, schema and test work. It does **not** yet contain a complete, approved, populated historical football data catalog suitable for season-card production.

The immediate blocker is not a lack of documentation. It is the gap between candidate documentation / synthetic engineering fixtures and owner-approved, source-backed, domain-reviewed records.

No player-card preview or mass artwork optimization is authorized by this audit.

## 2. Authority and decision findings

| Area | Verified repository finding | Consequence |
|---|---|---|
| Project entity model | DOC-015 v0.1.7 is the approved conceptual baseline for Q-001..Q-007; physical schema/import is not thereby approved | Preserve canonical identity/crosswalk discipline; do not claim production DB readiness |
| Initial data scope | DEC-024 approves priority verification for 2026/27 Premier League, La Liga, Bundesliga, Serie A and Ligue 1; DEC-025 approves SS 26/27 as the initial card-system season | Treat these five competitions and SS 26/27 as the first finite delivery tranche; this does not certify any record as verified or close all-history coverage |
| Player DNA | DOC-011 approves the PSCIS framework and nine DNA groups; detailed numerical definitions remain pending | Keep qualitative evidence distinct from approved numerical measurement |
| OVR / traits | DEC-016/018/019/020 remain governing constraints; OVR range/formula and Bronze/Silver/Gold trait governance are not reopened here | No new weights, scales, triggers or effects |
| Attribute domain acceptance | DOC-050 is a decision pack awaiting project-owner review; publication does not approve its D-01..D-06 requests | Do not treat all 14 overlap-boundary reviews as accepted domain definitions |
| First-touch overlap | DOC-059 records owner decision DEC-027 Option C | Preserve TECH_02 and BALL_01 source IDs/definitions; shared research track only; independent scoring held pending evidence |
| Season-family policy | PR65 family registry marks SS/TOTS/UCL/WC/LEG/EVT as examples only | No family release eligibility or cadence is implied |
| Manager families | Manager registry explicitly has no approved manager family code | Do not copy player-family assumptions to managers |

## 3. AUD-002 attribute readiness

The 88-row registry and 88 candidate briefs are real project artifacts, but they are not 88 approved measurement contracts.

| Dimension | Inspected baseline | Readiness meaning |
|---|---:|---|
| Attribute identity rows | 88/88 | Structural identity coverage |
| Candidate brief coverage | 88/88 | Documentation coverage only |
| Registry contract status | 88/88 PENDING_DECOMPOSITION | No full contract approval |
| Generic measurement template | 53/88 | Attribute-specific operational definitions still required |
| Existing pilot validator | 6/88 | Only six representative pilot contracts recognized by the legacy validator |
| Empirical validation | 0/88 at DOC-019/DOC-050 audit baseline | No scientific/reliability/calibration claim |
| Runtime authorization | 0/88 | All remain NOT_AUTHORIZED |
| OVR inclusion | 0/88 by default | EXCLUDED_BY_DEFAULT remains in force |

Important source documents:
- DOC-017: structural coverage audit and six-attribute validator gap.
- DOC-018: machine-readable registry staging and CI structural checks.
- DOC-019: 53 generic measurement rows and 35 more specific but still unapproved proposals.
- DOC-034: 88/88 candidate brief coverage; every row remains draft/not approved.
- DOC-035: 14 overlap clusters are documentary hypotheses, not empirical findings.
- DOC-050: domain acceptance decisions remain awaiting owner review.
- DOC-052/053/057/061: W1 candidate protocols, not approved measurement contracts.
- DOC-056: records approved source corrections for PHY_02 and ATTACK_04; V2.2 binary was not independently available in the later DOC-058 review.
- DOC-058: unresolved TECH_02/BALL_01 construct ownership issue; DOC-059 and DEC-027 subsequently establish the interim hold.
- DOC-074: engineering scenario coverage, not domain acceptance.

Do not equate 88/88 IDs, briefs, logical mappings or CI structural validation with 88/88 measurement coverage.

## 4. W1 engineering coverage — precise interpretation

DOC-074 v0.3.0 inventories 67 scenario rows:

| Class | Rows | Interpretation |
|---|---:|---|
| Executable synthetic slice | 50/67 | Fixture/test evidence on the production v0.4.0 CLI path |
| Typed draft partial | 17/67 | Separate v0.5 draft representation; not production CLI coverage |
| Design-only | 0/67 | All listed scenario rows have at least a row-specific artifact/test path |

This is engineering structure and synthetic semantics only. It does not establish:
- football-domain correctness or accepted eligibility rules;
- real-player measurement, construct validity or reliability;
- calibration, fairness, predictive value or score validity;
- production database integration, OVR/G10 or gameplay authorization.

DOC-074 identifies open domain questions across reachability, reception lifecycle, post-contact horizon, tracking censoring, defender access, target geometry, shot/keeper attribution, visibility/occlusion, tactical choice sets and goalkeeper catchability.

DOC-072 separates safe structural rules from representation recommendations and decisions that require domain/owner approval. Do not convert its D-class questions into hard validator pass/fail rules prematurely.

## 5. Season and manager catalog readiness

The inspected branch contains:
- canonical season identity/profile schemas and cross-record validators;
- player-season and manager-season profile templates;
- family registry and purpose matrix;
- SS year-mapping rules;
- player DNA-to-season mapping contract;
- manager tactical profile registry;
- PSCIS candidate adapter and crosswalk rules.

However:
- no complete populated PSCIS export was found in the inspected repository;
- no approved, populated canonical catalog of all supported seasons, competitions/editions, clubs, national teams, players and managers was established;
- no complete source-backed Player Season Profile population was established;
- no populated manager tenure/profile population was established;
- SS/TOTS/UCL/WC/LEG/EVT remain example-only in the family registry;
- manager family codes remain unapproved;
- DOC-117/adapter candidates cannot instantiate complete PR65 profiles without canonical season/team/position/purpose/DNA/evidence enrichment.

DOC-015 is a conceptual entity-map baseline, not proof that canonical catalogs or production imports are populated.

## 6. Source and evidence implications

A candidate record must retain source IDs and provenance, but a URL alone is not a claim-level evidence record. Each approved claim needs source publisher/type, URI/archive locator, publication and event dates, retrieval date, exact claim scope, excerpt/page/match/time locator, confidence and reviewer.

Use official governing-body, club, federation and competition sources for identity, registrations, dates and results; reputable statistical sources for defined quantitative claims; full-match footage and corroborated tactical analysis for role/behavior. Fan databases may help discovery but must not be sole proof for approved claims.

Do not invent player-season history, tactical identity, DNA mappings, attribute measurements, OVR, traits, manager tenure or family eligibility to fill coverage gaps.

## 7. Ordered work packages

1. **Authority freeze:** reconcile DOC-009, DOC-015/Q-001, DEC-016/018/019/020/027, DOC-050 and DOC-095/101/102/113/115. Resolve any document-number collision before integration.
2. **Scope register:** use DEC-024/025 as the first delivery tranche: the five named 2026/27 leagues and SS 26/27. Define exact cut-off date, competition/roster eligibility, promoted/relegated clubs, mid-season transfers, cup/national-team inclusion and manager coverage. Record exclusions and unknowns. Historical expansion is a later tranche, not an implicit requirement of this first delivery.
3. **Family/purpose decision:** submit DOC-050 domain questions and season-family purpose/eligibility decisions to the owner; keep all unapproved families example-only.
4. **Attribute remediation:** retain all 88 source IDs; prioritize the 53 generic rows and unresolved 35; review overlap decisions; define atomic measures only after operational definitions, event/opportunity rules, units, provenance and domain approval are available.
5. **Canonical catalogs:** populate versioned season, competition/edition, club, national-team, player and manager IDs plus explicit crosswalks from cited sources.
6. **Profiles:** ingest source-backed player-season and manager-tenure/profile candidates; preserve unresolved fields; require claim-level evidence and human review.
7. **Variant registry:** only map variants to approved profiles and approved families; separate identity from presentation.
8. **Quality gates:** run schema, referential-integrity, evidence, duplicate, contradiction, temporal, completeness and coverage reports. Keep provisional/unavailable distinct from zero/false.
9. **Owner acceptance:** publish counts against a finite supported scope and obtain explicit acceptance.
10. **Only after acceptance:** unblock ten distinct real player-card previews; only after user review of those previews may scale optimization begin.

## 8. Stop conditions

The following remain prohibited until their respective approvals exist:
- fabricating missing history or assigning guessed canonical IDs;
- generating formal measure IDs from generic text alone;
- converting candidate protocols into approved measurement contracts;
- independent scoring of TECH_02/BALL_01;
- numerical attribute ratings or changes to OVR/position weights;
- runtime binding, G10 contribution or gameplay modifiers;
- approving example-only card families or manager families;
- ten-card preview generation and mass artwork optimization before data acceptance.

## 9. Audit conclusion

The first finite scope is already established by DEC-024/025. The next useful work is to operationalize its cut-off/eligibility rules, then populate the five 2026/27 league catalogs, club/player/manager crosswalks and claim-level evidence while separately resolving measurement/domain decisions. More synthetic fixtures or more prose alone will not complete the historical data.

This audit does not approve any unresolved domain decision, family, profile, rating, trait, runtime binding, artwork asset or release.
