# DOC-115 — APPROVAL-GATED PRODUCTION CARD RENDER AND FINAL QA WORKERS

- Version: 1.0.0
- Date: 2026-12-24
- Status: IMPLEMENTED CANDIDATE — CODE CI PASSED
- Parent: DOC-095, DOC-113, DOC-114

## Scope

Connect the approved-artwork rendition stage to a deterministic production card renderer and a final automated file/profile QA stage. This closes the registry worker chain for a card image, while retaining human review as the final visual/identity authority.

## Schema contract

The artwork metadata schema now permits optional `presentation` fields:
- `playerName` and `seriesLabel` (both required to enqueue production rendering)
- `clubLabel`, `subtitle`, `eventLabel`, `dateLabel`
- Renderer-controlled `layout` and `palette` enums

These are descriptive presentation fields, not values inferred by the renderer. Operators must supply verified player and season/series labels. Missing required labels cause the render job to stop in `manual_review`; the worker does not substitute an asset ID or invent a season name.

## Job chain

1. A successful audited DOC-095 approval queues `rendition_generation`.
2. Rendition worker verifies the current approval and source master checksum, then creates thumbnail/card/hero renditions.
3. If verified `presentation.playerName` and `presentation.seriesLabel` exist, the rendition worker queues `production_card_render` with a deterministic fingerprint.
4. Card renderer consumes the card rendition and creates `cards/<asset-id>/player-card.png` at 1200×1800.
5. Renderer output checksum is calculated. The worker queues `final_visual_qa` with a fingerprint bound to source and rendered-card hashes.
6. Final QA decodes the image, checks exact 1200×1800 RGB PNG profile, computes image diagnostics, and records checksums/metrics.
7. Automated QA completion explicitly leaves `humanVisualReviewRequired=true` and `approvalGranted=false`.

Both production stages are guarded at enqueue and claim by the registry's `approved_for_prototype` gate. Revoking approval prevents queued production work from being claimed.

## Files changed

- `tools/card_seasons/run_artwork_registry_worker.py`
- `schemas/card_seasons/artwork_asset.schema.json`
- `tools/card_seasons/tests/test_artwork_registry_worker.py`

## Validation

A new worker integration test registers a test image and verified presentation metadata, submits an audited approval, then executes rendition generation, production card rendering and final visual QA through the real registry worker functions. It checks the produced card image, stage statuses, QA metrics, human-review requirement and non-approval flag.

Exact-head CI:
https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51560348606

Final result: SUCCESS. The validator job ran 104 unit tests and all passed. Artwork schema validation, card-preview-render and messi-card-layout-studies also succeeded; binary probe was skipped intentionally. Documentation-only commits after this code commit are validated in their own workflow runs. The test run validates the worker chain on controlled fixtures, not real-photo identity or artwork quality. CI tests validate code paths and fixtures; they do not certify real-photo player identity, event accuracy, composition quality or real segmentation quality.

## Limitations

- No player/season taxonomy is inferred. Metadata must be populated from verified source-of-truth records.
- No ratings, positions, attributes, rarity, or season names are fabricated.
- Renderer remains a layout engine, not a final design approval system.
- Final visual QA is automated technical/profile diagnostics only.
- Human visual review remains required after rendering.
- Ten real player/season sample cards have not yet been assembled or shown.
- No scale optimization or 100k benchmark has begun.
