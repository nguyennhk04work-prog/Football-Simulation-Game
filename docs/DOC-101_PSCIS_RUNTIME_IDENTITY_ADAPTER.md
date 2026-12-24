# PSCIS Runtime Identity Adapter Contract

- Document: DOC-101
- Version: 0.1.0
- Status: implementation contract draft; no production identity feed is currently present in this repository.
- Scope: mapping canonical PSCIS Player identities into the Unreal presentation/runtime boundary without changing deterministic Simulation Core state.

## 1. Repository audit

The current Unreal bootstrap creates 22 `MatchPlayerState` records with transient simulation IDs 1–22. `MatchPlayerState` currently contains simulation ID, team ID, motion, movement configuration, physical collision parameters, card state and dismissal state. It does not contain a canonical PSCIS player ID, name, shirt number or playing position.

The Unreal pawn stores `SimulationPlayerId` only. The checked-in PSCIS document defines the four-layer Player / Player Season Profile / Card Variant / Card Inventory model, but this branch contains no authoritative player identity roster or identity mapping dataset. AUD-002 synthetic fixtures are measurement-contract test fixtures and MUST NOT be treated as real player identities.

## 2. Ownership boundary

- PSCIS owns canonical identity and stable player IDs.
- Season Profile owns season-scoped sporting data; it is not the identity key.
- Card Variant and Card Inventory are not identity sources.
- Simulation Core owns match-local simulation IDs and deterministic match state.
- Unreal presentation owns display labels, shirt-number rendering and optional visual metadata.

Never put display names, card OVR, card season, club branding or image references into deterministic physics/match state solely for presentation.

## 3. Required mapping record

The adapter record is keyed by `simulation_player_id` for the lifetime of a match and references a canonical `psc_is_player_id` (field name to be aligned with the authoritative PSCIS schema before implementation).

Required:
- `simulation_player_id`: positive integer, unique within the match.
- `psc_is_player_id`: non-empty canonical stable ID, unique among distinct players in the roster.
- `display_name`: non-empty verified display label, with provenance.

Optional, only when supplied by an authoritative source:
- `shirt_number`: integer 1–99; uniqueness is checked per team, not globally.
- `position_code`: canonical position code from the source taxonomy.
- `short_name`: verified short display label.
- `source_record_version` and `source_ref`: provenance/version information.

Do not infer identity from name, shirt number, club, OVR, card art or row order. Do not synthesize a canonical PSCIS ID.

## 4. Validation and failure policy

Reject an incoming roster mapping atomically if:
- a simulation ID is missing, zero, duplicated or does not exist in the current match roster;
- a canonical PSCIS ID is missing, malformed or duplicated;
- a required display name is blank;
- a supplied shirt number is outside 1–99 or duplicated within the same team;
- the source version/provenance is required by the selected feed contract but absent.

Never partially apply a malformed roster. Log a structured diagnostic identifying the record and validation reason without exposing unrelated personal data.

If no verified mapping exists, display a neutral fallback such as `PLAYER #<simulation id>`. This fallback is a UI label only and must never be written back as a canonical identity.

## 5. Runtime integration sequence

1. Load/validate authoritative PSCIS identity records outside Simulation Core.
2. Build a match-scoped mapping from SimulationPlayerId to canonical identity.
3. Confirm every active match player has exactly one mapping before enabling identity-rich HUD elements.
4. Pass presentation-only metadata to the Unreal subsystem/pawns.
5. Keep player switching, pass targeting, event IDs and physics keyed by SimulationPlayerId.
6. Resolve display labels at the HUD/presentation boundary.
7. Retain a fallback label if an optional field (shirt number or position) is absent.

## 6. Data privacy and licensing

Only ingest fields required for match presentation and gameplay identity. Treat face likeness, photographs, club marks, kit marks and image assets as separately licensed presentation assets. This contract does not grant rights to any player likeness or third-party marks.

## 7. Acceptance criteria

- Two different PSCIS IDs cannot map to one simulation player.
- One PSCIS ID cannot appear twice in one match roster unless an explicit future rule supports it.
- Reordering source records does not change simulation IDs or identity mapping.
- Missing optional metadata does not block a match.
- Invalid required identity data rejects the mapping atomically.
- Simulation Core deterministic state and replay output are unchanged by identity metadata.
- No fabricated player identity is displayed as verified data.

## 8. Open dependency

Before implementing the live adapter, obtain the authoritative PSCIS Player schema and roster feed, including the exact canonical ID field, source versioning and provenance requirements. This branch does not currently contain that feed. Do not substitute synthetic AUD-002 fixtures.
