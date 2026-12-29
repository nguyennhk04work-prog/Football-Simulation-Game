# Season Identity Schema and Data Boundary v1

- Date: 2026-12-24
- Status: **IMPLEMENTATION-READY JSON CONTRACT DRAFT — NOT PHYSICAL DB APPROVAL**
- Authority: DOC-004, DOC-011, DOC-015, DOC-016, DOC-116 Universal Season Identity Contract, Q-001 and DEC-018/019/020.
- CI: .github/workflows/card-seasons-artwork.yml

## 1. What this package provides

Versioned JSON Schema contracts for:
- Player Season Profile;
- Manager Season Profile;
- season identity Evidence Record;
- Card Family Registry entry.

The existing artwork asset schema remains separate. Artwork evidence is not sporting identity evidence.

## 2. Player profile scope — Q-001 compliance

DOC-015 Q-001 is authoritative:
- one PlayerSeasonProfile with scope=season is the baseline for a player and season;
- a competition-specific profile is optional, not automatically created for every competition;
- scope=competition must reference both competitionSeasonId and parentSeasonProfileId;
- the competition profile is a sparse delta/override layer: the schema requires a non-empty `overrides` object and rejects duplicated top-level `identity`, `purpose` and `dnaMappings` fields; each override section is optional and only the changed section is stored;
- the parent must belong to the same player and season, and the competition season must belong to that season. JSON Schema can validate field presence, but cross-record identity/FK checks belong to the later repository/database validator.

A season-scope profile cannot carry competitionSeasonId or parentSeasonProfileId.

## 3. Approved DNA taxonomy boundary

The schema allows only the nine DOC-011 / DEC-019 keys:
- technical — Kỹ thuật
- physical — Thể chất
- cognitive — Tư duy
- attacking — Tấn công
- defensive — Phòng ngự
- goalkeeping — Thủ môn
- ball_interaction — Tương tác bóng
- movement — Chuyển động
- form — Phong độ

The labels in AUD-002 are under review and are not a replacement taxonomy. The approvedAttributeKeys array must remain empty or contain only keys from a separately approved attribute catalog version. This schema does not authorize unreviewed attribute names, 0–99 ratings, OVR weights, or gameplay bindings.

## 4. Evidence boundary

Every material identity claim must reference an Evidence Record and carry a confidence state:
verified, supported, provisional, unavailable or rejected.

The record captures source type, publisher, locator, event/publication date, access time and scope. Confidence is not a numeric rating and does not automatically promote a profile to approved.

## 5. Manager profile boundary

Manager Season Profile references Manager, Season, Manager Tenure and Team. Tactical identity is descriptive/evidence-backed. It does not define numeric tactical sliders, formation bonuses, AI multipliers or scripted match outcomes.

## 6. Card family governance

Family entries can remain example_only or proposed_for_review. approved_for_release requires ownerApproved=true and a non-empty decisionReference. All families use gameplayEffectPolicy=profile_identity_only_no_family_bonus. A family cannot grant a generic gameplay bonus.

## 7. Validation implementation

- JSON Schema draft 2020-12.
- Existing CI dependency jsonschema==4.23.0 is reused.
- validate_season_identity_schemas.py checks schema meta-validity and all example fixtures.
- validate_season_identity_bundle.py checks cross-record links in a five-file JSON export bundle.
- Unit tests cover schema compilation; valid player and manager profiles; evidence and family fixtures; explicit family-release approval; valid sparse competition override; rejection of empty/duplicated overrides; manager scope constraints; competition-parent requirement; forbidden competition fields on season profiles; rejection of unknown DNA group keys; same-player/same-season parent linkage; competition-season membership; dangling evidence references and required bundle files.
- The CI workflow runs schema validation, cross-record bundle validation and unittest discovery.

CI passing proves schema/fixture validation and cross-record consistency against the supplied JSON export bundle only. It does not prove SQL constraints, migration, database FK enforcement, evidence truth, scientific validity, rating correctness or runtime integration.

## 8. Next physical-data gates

1. Replace synthetic identity-bundle fixtures with a source-backed export from the approved canonical catalog.
2. Approve canonical Player, Manager, Club/NationalTeam, Season, CompetitionSeason and ManagerTenure IDs.
3. Attribute catalog coverage review for all 88 AUD-002 draft entries; no binding until approved.
4. DB engine decision, DDL, unique/FK/check constraints and migration tests.
5. Import and rollback tests with immutable version snapshots.
6. Runtime integration only after separate explicit gameplay/OVR approvals.

## 9. Change log

- v1 (2026-12-24): Adds schema/CI implementation boundary, explicitly encodes Q-001 profile inheritance and protects approved DNA taxonomy.
