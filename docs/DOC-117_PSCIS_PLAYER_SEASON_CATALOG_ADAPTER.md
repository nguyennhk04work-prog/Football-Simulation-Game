# DOC-117 — PSCIS PLAYER-SEASON CATALOG ADAPTER

- Version: 1.0.0
- Date: 2026-12-24
- Status: IMPLEMENTED CANDIDATE — CI PENDING
- Depends on: DOC-011, DOC-095, DOC-101, DOC-116

## 1. Domain baseline clarification

DOC-011 already establishes the approved conceptual PSCIS hierarchy:

Player → Player Season Profile → Card Variant → Card Inventory.

This is the correct domain taxonomy and must not be replaced with presentation tokens. What is missing from the repository is a populated, source-backed export of actual Player, Player Season Profile and issued Card Variant records. DOC-116's blocker is therefore a missing populated catalog/export, not a missing conceptual entity model.

## 2. New adapter

- `schemas/card_seasons/pscis_player_season_export.schema.json`
- `tools/card_seasons/select_pscis_preview_targets.py`
- `tools/card_seasons/tests/test_select_pscis_preview_targets.py`

Input collections:
- Players: stable player ID, display name, verified identity status and HTTPS identity evidence.
- Season Profiles: stable profile ID, player foreign key, season label, verified profile status and HTTPS season evidence.
- Card Variants: stable variant ID, profile foreign key, label, verified variant status and HTTPS evidence.

The Python validator checks duplicate IDs, broken foreign keys, missing labels, unverified states and missing/non-HTTPS evidence. Every card variant must also include a specific real-match `artworkMomentBrief` and HTTPS `momentEvidence`; generic inferred moments are rejected. The selector samples ten distinct players reproducibly from a supplied seed, then selects one verified profile/variant for each. It carries exact-moment evidence into each selected target. It never creates IDs, players, seasons, variants, ratings, season mappings or generic placeholder moments.

## 3. Command

```bash
python tools/card_seasons/select_pscis_preview_targets.py \
  --input path/to/pscis_player_season_export.json \
  --output artwork/batches/player-card-batch-001/selected_targets.json \
  --count 10 --seed 20261224
```

The selected target JSON is directly compatible with the existing batch artwork discovery target contract. Discovery candidates remain unapproved and must pass manual identity, exact-moment and DOC-095 review. The separate ten-card batch gate remains mandatory before rendering.

## 4. Validation boundary

Unit fixtures use synthetic records and example.org HTTPS URLs only to test adapter behavior. They are not real player/season evidence and are not committed as a production catalog. No ten-card batch is selected or rendered until a real PSCIS export is provided/assembled and its evidence reviewed.

## 5. Next dependency

Populate the PSCIS export with actual player identity, season-profile and issued-variant records backed by authoritative evidence. Then run the seeded selector, acquire ten distinct real photographs, and complete human artwork QA. Scale optimization remains blocked until the user has inspected all ten rendered cards.
