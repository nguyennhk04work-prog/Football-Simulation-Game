# DOC-105 — INTERACTIVE SUBJECT MASK REVIEW & CANDIDATE SIDECAR

- Version: 1.1.0
- Status: IMPLEMENTED CANDIDATE — CI #60 PASS (47/47 TESTS); REAL-PHOTO QA PENDING

## Purpose

Provide an offline operator workflow to select the intended player in a real photograph and refine a binary foreground matte without facial recognition, identity inference, generative reconstruction or cloud upload.

## Interactive reviewer

`tools/card_seasons/subject_mask_review.html` is a standalone browser file. The operator opens it locally, loads a source photograph and optionally loads a grayscale model proposal. Available operations:

- Draw a target bounding box as a visual guide only.
- Paint foreground/keep and background/remove strokes.
- Undo recent strokes and clear the matte.
- Inspect the source and mask overlay.
- Export a grayscale PNG mask at the original source dimensions.
- Export a JSON review audit containing source dimensions, reviewer field, target box and explicit non-approval flags.

The bounding box does not run segmentation. The operator must paint/refine the matte. The edge-softness control applies a blur at export; inspect the result carefully because feathering can spill across tight overlaps.

## Candidate metadata sidecar

`write_artwork_sidecar.py` creates a schema-shaped metadata sidecar from an existing derivative. It calculates the derivative checksum and dimensions, records composition mode and subject mapping, and always writes status `candidate` with all human review gates false. It never approves an asset. Source notes are optional.

Example:

```bash
python tools/card_seasons/write_artwork_sidecar.py --asset-root ./assets --image derivatives/player.png --asset-id player-season-001 --subject-type player --subject-id player-001 --mode isolated_cutout
```

Validate the generated metadata with the existing schema and semantic validator. For an isolated cutout, the reviewed mask must still match the source master dimensions and pass all strict cutout provenance/QA gates before approval. For contextual groups, use the crop workflow and manually attest subject dominance and supporting-person relevance.

## Limitations

- No automatic target-player identification.
- No automatic segmentation from the box tool.
- No facial recognition or identity matching.
- No reconstruction of occluded anatomy.
- No automatic approval or final-card rendering.
- The reviewer is a lightweight manual mask editor, not a replacement for professional matte painting.
- CI and real-photo quality benchmarking remain separate acceptance gates.


## Verification record

- GitHub Actions workflow: Card Seasons Artwork Validation, run #60.
- Result: SUCCESS; 47/47 unit tests passed.
- Compileall: SUCCESS.
- JSON Schema Draft 2020-12 validation: SUCCESS.
- Generated sidecars are tested against the project schema in both `isolated_cutout` and `contextual_group` modes.
- This CI result validates code paths and synthetic fixtures only. It does not certify segmentation quality on real football photographs, player identity, historical moment, anatomy edges or final artwork approval.
