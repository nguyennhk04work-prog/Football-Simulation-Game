# Universal Season Identity Profile v1

- Date: 2026-12-24
- Status: **DOMAIN DESIGN DRAFT — NO NEW NUMERICAL RATINGS OR RUNTIME CONTRACT**
- Authority: DOC-011, DOC-116 Universal Season Identity and Balance Contract
- Companion: SEASON_FAMILY_REGISTRY_V1.md, SEASON_PURPOSE_MATRIX_V1.md

## 1. Responsibility and boundaries

The Universal Season Identity Profile (USIP) is the versioned, evidence-backed read model that explains one specific football or managerial identity.

For players, it belongs to the Player Season Profile layer. It is not a new Player identity, Card Variant, Inventory item, artwork record, or rating formula. Card Variants point to an existing profile and may add release/presentation metadata only.

For managers, use a separate Manager Season Profile schema in MANAGER_SEASON_REGISTRY_V1.md. Do not force manager tactics into player DNA fields.

## 2. Player profile identity envelope

Required identity fields:
- profile_id: immutable internal identifier.
- player_id: stable identity key from Player layer.
- season_id: canonical season/edition identifier.
- season_label: explicit human-readable label, e.g. 2007–08.
- scope_type: club_season | national_team_tournament | competition_edition | career_phase (only if approved).
- team_id / team_label and competition_id / competition_label, where applicable.
- valid_from and valid_to when supported by reliable evidence.
- primary_position and role_labels, using approved position/role vocabulary.
- profile_status: draft | evidence_review | approved | rejected | superseded.
- schema_version, data_version, created_at, updated_at.
- provenance_bundle_id and reviewer record.

Do not use player name, shirt number, club name, OVR or card artwork as a primary key.

## 3. Sporting identity sections

### 3.1 Season context
- season/edition, team, competition and match scope.
- transfer/mid-season changes and whether one profile or segmented profiles are used.
- role and tactical responsibility, with dates or match samples.

### 3.2 Attribute evidence
For each attribute that the approved attribute catalog supports:
- attribute_key and catalog_version.
- observed_value or evidence-derived assessment only where the authoritative rating/data pipeline permits it.
- unit/scale reference; never invent a scale.
- evidence_refs, sample_window, confidence and reviewer.
- distinction between observed fact, analytical estimate and unresolved claim.

No new sub-attributes, numerical scales, OVR weights or rating overrides are created here. Until the approved attribute catalog is available, profile data must store evidence and qualitative notes rather than fabricate numbers.

### 3.3 Player DNA mapping
Map identity to the nine approved top-level DNA groups only: Technical, Physical, Cognitive, Attacking, Defensive, Goalkeeping, Ball Interaction, Movement and Form.
Each mapping records:
- dna_group_key and taxonomy_version.
- relevant approved attribute keys (if defined).
- behavior hypothesis and match context.
- strengths, limitations and counter-context.
- evidence_refs, confidence and review status.

DNA mapping is explanatory and traceable. It does not itself grant a hidden trait, OVR uplift or new simulation action.

### 3.4 Playstyle and tactical role
- role description in football language.
- preferred zones, movement patterns and decisions, if evidence-backed.
- on-ball and off-ball contribution.
- defensive contribution and transition behavior.
- situational dependencies: space, pressure, teammates, opponent, match state, fatigue and execution.

### 3.5 Distinctiveness and trade-offs
Every profile must identify:
- at least one meaningful differentiator from its nearest comparison profile;
- strengths grounded in the season;
- limitations/trade-offs grounded in the same season;
- contexts where the profile is less effective;
- counterplay and tactical requirements.

Do not require a fixed count of strengths or numerical deltas until the attribute catalog and test protocol are approved.

## 4. Evidence and confidence

Allowed confidence labels:
- verified: directly supported by authoritative primary evidence.
- supported: multiple reliable sources agree.
- provisional: plausible but evidence is incomplete or interpretation-dependent.
- unavailable: no adequate evidence found.
- rejected: claim contradicted or source invalid.

Each evidence item records source_id, source_type, source_uri or archival locator, publisher, publication/event date, access date, claim supported, scope, confidence and reviewer. A single source must not be stretched beyond its scope.

## 5. Card Variant linkage

Card Variant record references:
- card_variant_id
- profile_id
- family_code and family_registry_version
- release_id / event_id where applicable
- presentation_theme_id and visual_asset_manifest_id
- rights_status
- variant_status and approval record

A Card Variant may not overwrite profile sporting facts. If the variant is cosmetic/event-only, it must be marked presentation_only and resolve to the same approved profile as its sporting source.

## 6. Lifecycle and immutability

- Draft profiles may be edited with full audit history.
- Approved profiles are versioned; corrections create a new data version and preserve prior approved snapshots.
- Rejected profiles cannot be referenced by production variants.
- Superseded profiles remain readable for historical inventory and replay determinism.
- Evidence changes trigger review of dependent profile claims and variants.
- Never silently rewrite a historical season because a newer source or card release appears.

## 7. Acceptance gate

A profile is approvable only when identity, season/team scope, role, material claims, evidence/confidence, strengths, limitations, nearest-profile comparison, DNA mapping boundaries, rights dependencies and reviewer sign-off are complete. OVR is resolved by the approved rating service under DEC-016; no manual rating is accepted in this document.

## 8. Open dependencies

- Canonical Player/Season/Competition catalog export.
- Approved attribute catalog with units/scales and provenance policy.
- Approved role vocabulary and profile segmentation policy.
- Source/evidence service and rights registry.
- Explicit family registry decisions and card variant linkage contract.

## 9. Change log

- v1 (2026-12-24): Defines evidence-first identity envelope and lifecycle without inventing numerical attributes or runtime behavior.
