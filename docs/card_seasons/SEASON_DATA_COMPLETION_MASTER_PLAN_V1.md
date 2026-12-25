# Season Data Completion — Master Plan v1

- Date: 2026-12-24
- Status: **DATA COMPLETION WORKING CONTRACT — NOT A CLAIM THAT DATA IS POPULATED**
- Branch: `data/season-catalog-completion-v1-20261224`
- Depends on: DOC-011, DOC-015/Q-001, DEC-016/018/019/020/027, DOC-050, DOC-074, DOC-095/101/102, DOC-116 preview gate, DOC-117 PSCIS export, DOC-118 and DOC-119.
- Explicitly out of scope: artwork preview generation, mass image optimization, OVR formula changes, runtime/physics changes, new DNA taxonomy.

## 1. Objective and hard sequencing rule

Complete and validate the source-backed season-domain data required to design every approved card family, player season profile, manager season profile and card variant **before** starting the ten-card image test.

The ten-card preview gate and all image-generation/scale-optimization work remain blocked until:
1. the season-family and purpose registry is explicitly approved;
2. canonical entity catalogs and crosswalks are populated;
3. player and manager season profiles meet their evidence and completeness gates;
4. the approved attribute/position/role vocabulary is available and versioned;
5. card-family/variant eligibility and release policies are approved;
6. unresolved, provisional and unavailable claims are reported rather than silently filled;
7. the user accepts the data-completion report.

This document does not authorize any family, player, profile, numerical rating, trait effect or release by itself.

## 2. Authority and immutable guardrails

- DOC-011 PSCIS four-layer hierarchy remains authoritative: Player → Player Season Profile → Card Variant → Card Inventory.
- Use only the nine approved DNA groups: Technical, Physical, Cognitive, Attacking, Defensive, Goalkeeping, Ball Interaction, Movement, Form.
- Preserve OVR range 40–99 and the approved formula, position weights and distribution. OVR 99 remains extremely rare. No recalculation or invented rating scale is authorized here.
- Preserve Bronze/Silver/Gold specialty/hidden-trait governance. No new triggers, effects or OVR additions are invented.
- No power creep: rarity, price, release date, newer season or premium art does not imply stronger performance.
- Do not merge best attributes from unrelated seasons into a fictional composite.
- Match simulation remains authoritative; card art, animation, signature moves and celebrations cannot alter match outcomes.
- Physical/movement data must remain within the already approved runtime and physics limits.
- Distinguish observed fact, sourced statistic, analyst interpretation, provisional claim and unavailable data.
- Rights/likeness, source photo, kit, crest, league/competition marks and commercial use are separately reviewed.

## 3. Data domains to complete

| Domain | Required records / fields | Completion evidence | Current known gap |
|---|---|---|---|
| Season-family registry | Canonical family ID/code, name, purpose, scope, identity layer, eligibility, exclusions, evidence threshold, release cadence, retirement, owner decision | Explicit owner decision and family-specific policy | SS/TOTS/UCL/WC/LEG/EVT are examples only; none may be assumed release-approved |
| Purpose ontology | Approved purpose keys and definitions; profile-vs-variant-vs-presentation-only boundary | Approved purpose matrix and examples | UCL competition-edition purpose unresolved; LEG and EVT boundaries unresolved |
| Canonical football seasons | Season ID, label, start/end dates, calendar convention, supported competitions, exceptional calendar rules | Official league/federation/competition records | DEC-025 approves SS 26/27 as the initial card-system season; canonical competition/season records and source-backed crosswalks still need population |
| Clubs and national teams | Stable IDs, official names, aliases, country, active periods, historical name changes | Official federation/club/competition sources | Canonical entity catalog/crosswalk not yet evidenced |
| Competitions and editions | Competition ID, edition/season ID, governing body, dates, stage, eligibility and team scope | Governing-body records | DEC-024 sets the initial verification scope to 2026/27 Premier League, La Liga, Bundesliga, Serie A and Ligue 1; complete records and eligibility/cut-off rules still need population |
| Players | Stable player ID, canonical name, aliases, date/place only where permitted and necessary, nationality, position history, team links, identity evidence | Official roster, club/federation records and reputable corroboration | No populated source-backed PSCIS export in repository |
| Player season profiles | Player, exact season/edition, club/national team, appearances/role, position, transfers, match scope, purpose, strengths, limitations, comparisons | Season-specific sources and match evidence per material claim | No populated set of approved profiles |
| Player attributes | Approved attribute key, definition, unit/scale, supported positions, valid evidence type, data version | Approved attribute catalog and rating/data methodology | 88-row registry exists; all 88 rows remain `PENDING_DECOMPOSITION`, `data_shape/unit_code=TBD`, runtime `NOT_AUTHORIZED`, OVR `EXCLUDED_BY_DEFAULT`. DOC-020..033 provide 88/88 candidate briefs, not approved measurement contracts |
| DNA mappings | Exactly nine group keys, claim, behavior hypothesis, sample window, strengths, limitations, counter-context, evidence and confidence | Claim-level evidence and reviewer decision | Existing guide is conceptual; player-season mappings are not populated |
| Specialty/hidden traits | Existing approved trait ID, tier, trigger/scope/effect/counterplay only as authorized by DEC-020 and governing contract | Approved trait registry and scenario tests | Do not invent triggers/effects or treat tiers as OVR boosts |
| Manager identities | Stable manager ID, aliases, career/team links, tenure dates | Official appointment/club records and corroboration | No populated canonical manager catalog shown |
| Manager tenures/seasons | Manager, team, exact tenure/season, competitions, squad context, match samples | Official tenure records and tactical evidence | No populated manager-season dataset |
| Manager tactical profiles | Philosophy, formations, build-up, pressing, block, transitions, width/depth, set pieces, organization, adaptation, strengths/weaknesses | Multiple representative match samples and analyst review | Schema exists; real profiles are not populated |
| Card variants | Variant ID, source profile, family, edition/event, eligibility, identity-vs-presentation boundary, release status | Approved family policy and source profile | Existing family names remain examples; source variant records absent |
| Rights and provenance | Source URI/archive locator, publisher, publication/event date, access date, license/rights status, permitted use, reviewer | Rights-holder/official license or documented legal review | Sporting evidence does not automatically grant image/likeness/logo rights |
| Historical visual references | Correct player, exact season/moment, source image, crop/derivative lineage, checksum, alpha/edge QA, kit/crest rights | DOC-095 review and asset manifest | No ten real approved photo assets; image gate remains blocked |

## 4. Evidence model and claim-level requirements

Every material claim must have a provenance record with:
- stable evidence ID;
- source type and publisher;
- source URI or archival locator;
- publication date and event date (separate fields);
- retrieval/access date;
- exact claim and entity/profile scope supported;
- relevant excerpt, timestamp, match ID or page locator;
- confidence: verified, supported, provisional, unavailable or rejected;
- reviewer, review date and decision rationale.

Evidence hierarchy:
1. Governing-body, competition, club, federation and official match records for registrations, dates, appearances, rosters and results.
2. Reputable statistical providers and archived match/event data for quantitative performance, with definitions and sample windows.
3. Full-match footage and reputable tactical analysis for role, movement, decisions and tactical behavior.
4. Reputable contemporary reporting/interviews for context, corroborated where material.
5. Fan databases and unsourced summaries may be discovery leads only, not sole proof for an approved claim.

A source may only support claims within its actual scope. A biography does not prove a specific season role; a highlight clip does not prove season-long consistency; a photo caption does not prove player identity without corroboration.

## 5. Attribute catalog completion gate

Before numerical attribute mapping:
- retrieve and inspect the governing approved attribute catalog and all related decisions;
- reconcile every draft attribute candidate against approved taxonomy, definitions, units, scales and position applicability;
- classify each candidate as approved, duplicate/alias, draft, rejected or unresolved;
- record catalog version and migration/crosswalk;
- ensure no guessed sub-attribute names or numeric ranges are introduced;
- preserve the existing OVR formula and position weights exactly.

If the authoritative attribute catalog or rating methodology cannot be found, profiles may carry qualitative, evidence-backed notes only. They must not be marked numerically complete.

## 6. Player profile completeness gate

A Player Season Profile is eligible for approval only when:
- canonical player, season, club/team and competition crosswalks resolve;
- season scope and dates are unambiguous;
- position and role use approved vocabulary;
- purpose statement answers context, distinctiveness, football identity and use case;
- strengths and limitations are both evidenced;
- each material DNA claim maps to one or more of the nine approved groups;
- evidence windows and confidence are recorded;
- adjacent-season comparisons avoid composite peak profiles;
- no unapproved attribute, hidden-trait effect, OVR change or physics behavior is introduced;
- reviewer and version history are present.

A profile with missing evidence remains provisional/unavailable and cannot silently enter release.

## 7. Manager profile completeness gate

A Manager Season Profile is eligible only when:
- manager identity, club/team, tenure and season IDs resolve;
- representative match samples span the stated tactical context;
- tactical claims separate manager instruction from player/squad constraints;
- formations, build-up, pressing, defensive block, transitions, width/depth, set pieces and adaptation are described where evidence exists;
- strengths, vulnerabilities and opponent counters are recorded;
- no unsupported numerical sliders, AI multipliers or scripted outcomes are created;
- reviewer and version history are present.

## 8. Family and variant approval gate

Each family must have an explicit owner decision covering:
- sporting identity purpose and scope;
- whether it creates/references a Player Season Profile, Card Variant or presentation-only wrapper;
- season/competition/award/event eligibility and exclusions;
- selection/award authority where relevant;
- evidence threshold and confidence;
- duplicate/overlap policy with other families;
- gameplay effect policy (default: identity through profile only; no generic family bonus);
- visual/rights requirements;
- cadence, retirement and migration policy.

Existing examples SS, TOTS, UCL, WC, LEG and EVT remain example_only until explicit approval. Do not silently add TOTY, ICON, Future Stars or any other family.

## 9. Coverage and reporting metrics

The data-completion report must publish counts and coverage, not only a narrative:
- canonical players / players with verified identity;
- profiles by season, competition, club/team and family eligibility;
- profiles complete / provisional / unavailable / rejected;
- claim-level evidence coverage by profile and DNA group;
- attribute catalog keys approved / draft / unresolved;
- managers, tenures and manager-season profiles with representative match evidence;
- card variants mapped to valid profiles and approved families;
- duplicate/conflicting IDs and unresolved crosswalks;
- rights-cleared / restricted / unknown visual sources;
- source freshness and review backlog.

No arbitrary target count should be called “complete.” Define the supported historical scope and eligible population first, then report coverage against it.

## 10. Work sequence

1. Repository authority audit: locate and reconcile DOC-015/Q-001, DEC-016/018/019/020, DOC-095, DOC-101, DOC-113/115, AUD-002 and any canonical attribute/position/role catalogs. Resolve the DOC-116 numbering collision across PR63/PR64 before integration.
2. Operationalize the already approved first tranche in DEC-024/025: 2026/27 Premier League, La Liga, Bundesliga, Serie A and Ligue 1, with SS 26/27 as the initial card-system season. Freeze cut-off date, club/player/manager eligibility, transfer handling, competition inclusion and exclusions. Historical expansion is a later tranche and must be explicitly scoped.
3. Approve family registry and purpose ontology.
4. Establish canonical IDs and crosswalks for seasons, competitions/editions, clubs, national teams, players and managers.
5. Populate and review source-backed Player and Manager records.
6. Complete player season and manager season profiles with evidence and DNA/tactical mappings.
7. Approve attribute catalog and any permitted quantitative ingestion without altering OVR.
8. Populate Card Variant registry and family eligibility.
9. Run schema, cross-record, evidence, duplicate, coverage, rights and domain QA; publish unresolved-data report.
10. Obtain owner acceptance of the data-completion report.
11. Only then unblock the ten real player-card image previews.
12. Only after user approval of the ten previews may scale optimization for hundreds of thousands of images begin.

## 11. Artwork-selection boundary (DOC-095)\n\nDOC-095 is an owner-confirmed baseline for selecting real player/manager photos: correct identity and moment outrank pose and aesthetics; no AI replacement of face/body/pose; retain source/derivative traceability and follow the documented crop/segmentation rules. DOC-095 states that rights clearance is not a blocker for the current personal prototype workflow and does not make a legal exemption claim. Do not incorrectly turn commercial rights clearance into a data-completion blocker for the personal prototype; still record source provenance and do not infer permission for commercial release. Artwork testing remains deferred by the user's requested sequence, not because DOC-095 itself is unfinished.\n\n## 12. Explicit external dependencies

The repository does not currently contain a complete populated, source-backed PSCIS export. The adapter and selector validate/transform records supplied to them; they do not discover or prove the truth of all historical football data by themselves.

External data acquisition may require:
- user-approved source/provider selection and terms of use;
- licensed statistical/event data where public sources are insufficient;
- authoritative historical records and match footage;
- image and likeness rights clearance;
- human football-domain review for tactical interpretation and ambiguous historical records.

Do not bypass these dependencies by fabricating data, scraping restricted systems, or treating synthetic test fixtures as production records.

## 13. Current status at creation

- Structural framework: substantially drafted in PR63/PR65.
- Source-backed populated PSCIS player/season/variant export: **not present / blocking**.
- Attribute measurement registry: **88/88 candidate rows and 88/88 candidate briefs exist; 88/88 remain pending decomposition/approval, with TBD shape/units and no runtime/OVR authorization**.
- Approved release-family taxonomy: **not established; examples remain example_only**.
- Populated player-season profiles: **not established**.
- Populated manager identities/tenures/season profiles: **not established**.
- Ten verified player photo assets: **not yet assembled for the preview gate; DOC-095 selection baseline exists**.
- Ten-card preview generation: **intentionally deferred**.
- Mass image optimization: **intentionally deferred**.

This status is an inventory finding from the reviewed repository documents, not a claim that no relevant information exists outside the repository. Any external source or owner-provided dataset must be ingested, cited and reconciled before changing these statuses.


## 14. Authority/readiness audit update (DOC-119, 2026-12-24)

DOC-119 is the current repository audit companion and must be read with this plan. It confirms that the repository has substantial draft and synthetic engineering work, but not a complete approved/populated historical football catalog.

Key corrections and operational consequences:
- DOC-050 remains a decision pack awaiting project-owner review; its D-01..D-06 requests are not approved merely because the document exists.
- DOC-059 records DEC-027 Option C: preserve ATTR_TECH_02 and ATTR_BALL_01 unchanged, use a shared research track and hold independent scoring pending evidence.
- AUD-002 has 88 source attribute IDs and 88 candidate briefs, but all 88 registry rows remain pending decomposition/approval; 53 source rows use generic measurement text; only six attributes have the existing pilot validator; empirical validation remains 0/88 at the cited audit baseline.
- DOC-074 inventories 67 W1 scenario rows: 50 executable synthetic slices, 17 typed-draft partial rows and zero design-only rows. This is engineering coverage, not real-player measurement or domain acceptance.
- Season-family examples SS/TOTS/UCL/WC/LEG/EVT remain example-only; manager family codes remain unapproved.
- DOC-015 is a conceptual entity-map baseline, not proof of populated canonical catalogs or production imports.
- DOC-117/PSCIS adapter candidates cannot create complete PR65 Player Season Profiles without authoritative canonical season/team/position/purpose/DNA/evidence enrichment.
- DOC-095 is an existing approved photo-selection baseline; artwork work remains deferred by sequencing, not because the policy is absent.

The next execution sequence is therefore: freeze authority and finite supported scope → obtain unresolved domain/family decisions → populate source-backed canonical catalogs and crosswalks → build claim-level player/manager profiles → resolve attribute measurement contracts and validation → populate variants → run coverage/quality gates → owner acceptance. The ten real previews and all scale optimization remain blocked until that acceptance.


## 15. Approved initial scope clarification — DEC-024 / DEC-025

The authority audit found an already approved finite starting scope in `docs/SO_DANG_KY_QUYET_DINH.md`:
- **DEC-024:** prioritize source verification for the 2026/27 Premier League, La Liga, Bundesliga, Serie A and Ligue 1.
- **DEC-025:** SS 26/27 is the initial season for the card system.

These decisions define the first delivery tranche; they do not mean the league rosters, club records, player statistics, manager profiles or historical claims are already verified. The data team must still define a source cut-off date, official competition/club/player eligibility, promotion/relegation handling, transfer windows, national-team/cup inclusion and manager scope. Do not expand the first tranche to all football history by assumption.


DOC-120 `docs/DOC-120_INITIAL_SEASON_DATA_SCOPE_REGISTER_V1.md` operationalizes this first tranche into an auditable inclusion/exclusion register. It is an implementation-scope draft: exact source cut-off, roster eligibility, transfer intervals, position/role vocabulary and caretaker-manager rules remain explicit unresolved fields and must not be silently defaulted.


DOC-121 `docs/DOC-121_OFFICIAL_SOURCE_REGISTER_2026_27.md` records the official league source discovery anchors for the five DEC-024 competitions. These are dynamic discovery/provenance sources, not a verified roster dataset; every captured claim still requires timestamped evidence and review.


## 16. Parallel and batch execution architecture — DOC-127 (2026-12-25)

DOC-127 supersedes the serial execution assumption for collection and candidate triage, while preserving every evidence, approval and image gate above.

- Execute five independent league workstreams concurrently: Premier League, La Liga, Bundesliga, Serie A and Ligue 1. Arsenal remains a QA pilot, not a blocker for the other four leagues.
- Keep source-specific adapters separate. A shared manifest/run ledger records scope, cutoff, source policy, adapter version, retrieval time, snapshot hash, checkpoint, retry and failure state.
- Preserve immutable raw snapshots separately from normalized candidates and reviewed claims. Parser corrections create new normalized outputs; changed source content creates new snapshots.
- Normalize and deduplicate in bulk. Generate source-native identity crosswalk candidates, but never mint canonical IDs from name matching or an automated confidence score.
- Route batch-review-ready records to sampled/stratified review; route conflicts, ambiguous identities, legal registration claims, source anomalies and material tactical claims to exception review.
- One source failure or source-quality hold must not block unrelated leagues or clubs. Partial coverage must remain explicit; unknown denominators must be reported as UNKNOWN.
- DOC-127's first code artifact is a deterministic JSONL snapshot-to-triage processor. It is not a live crawler and does not establish factual truth. Live source adapters require source-specific endpoint, terms, rate-limit and reproducibility checks.
- DOC-120 unresolved cutoff and eligibility rules remain blockers for affected approval claims.
- No change to OVR, attributes, DNA, traits, gameplay, runtime or physics. The ten genuine preview images remain blocked until data-completion acceptance; mass optimization remains blocked until the user accepts those ten previews.

Implementation references:
- `docs/DOC-127_PARALLEL_BULK_INGESTION_AND_EXCEPTION_REVIEW_PIPELINE_V1.md`
- `tools/card_seasons/triage_bulk_source_records.py`
- `tools/card_seasons/tests/test_bulk_source_triage.py`
