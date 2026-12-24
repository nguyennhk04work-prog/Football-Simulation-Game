# DOC-116 — TEN-PLAYER CARD PREVIEW EVIDENCE GATE

- Version: 1.0.0
- Date: 2026-12-24
- Status: IMPLEMENTED CANDIDATE — CODE CI PASSED
- Parent: DOC-095, DOC-113, DOC-115

## Finding: no authoritative player/season catalog in the current repository

A recursive repository inventory found artwork pipeline tooling, card presentation tokens, DOC-096 UX specification and the existing ten-slot layout batch manifest. It did not find a source-of-truth player catalog, Player Season Profile dataset, or authoritative mapping from players to season/card variants.

The design token keys `ss2627`, `tots`, `leg`, `futureStars`, and `ucl` are presentation themes only. DOC-096 explicitly states it is a UX/UI baseline, not backend/domain implementation. Neither is valid evidence for selecting random player-season combinations.

Therefore the ten sample records cannot yet be populated honestly. The batch remains blocked instead of fabricating taxonomy.

## New validator

Files:
- `tools/card_seasons/validate_player_card_batch.py`
- `tools/card_seasons/tests/test_validate_player_card_batch.py`
- `artwork/batches/player-card-batch-001/batch_manifest.json`
- `tools/card_seasons/README.md`

The gate requires exactly ten entries covering player-01 through player-10 and validates:
- Ten distinct player IDs.
- Ten distinct source artwork SHA-256 values.
- Player identity and season profile IDs/labels.
- HTTPS source URLs for season, photograph and event evidence.
- Exact event label.
- Actual artwork file inside repository root.
- Matching binary SHA-256.
- Decodable image with at least 320 pixels on each axis.
- Approved identity, moment and DOC-095 review states.
- Presentation layout and palette.

It rejects missing entries, placeholders, duplicate identities/source binaries, unapproved review state, path traversal, checksum mismatch and invalid image files.

## Current batch state

`PLAYER-CARD-BATCH-001` remains:
`blocked_waiting_for_ten_verified_player_season_assets`

`entries=[]` intentionally. The ten layout/palette pairs are still presentation variations, not ten acquired player images.

Run gate:

```bash
python tools/card_seasons/validate_player_card_batch.py \
  --manifest artwork/batches/player-card-batch-001/batch_manifest.json \
  --repository-root .
```

It is expected to fail until all ten evidence-backed entries are acquired and approved.

## Validation

Code/test commit: `18f3640f0522ec9acac0dcf70928d9fe62578b73`.

Workflow run `51560733702`: SUCCESS. The artwork-validator job ran **110 tests, all PASS**; card-preview-render and messi-card-layout-studies also SUCCESS; binary probe SKIPPED intentionally. Run: https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51560733702

Later documentation-only commits are tracked by their own workflow runs. The validator test fixtures are generated JPEGs solely for software tests, not player sample assets. The unit fixtures use generated decodable JPEGs solely to test checksum, path, uniqueness and approval gate logic; they are not player sample assets.

## Next dependency

A genuine source-of-truth player/season dataset or an explicit user-approved list of target players and seasons is required before populating entries. Once available, the pipeline can acquire distinct real photos, verify exact event/player identity, run DOC-095 review and then render ten actual cards.

Scale optimization remains prohibited until the user has inspected the ten finished cards.
