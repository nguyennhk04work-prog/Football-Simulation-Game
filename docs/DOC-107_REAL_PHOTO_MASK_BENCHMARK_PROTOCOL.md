# DOC-107 — Real-Photo Mask Benchmark Protocol

- **Version:** 1.0.0
- **Status:** IMPLEMENTED CANDIDATE — CI RUN #51540773223 PASS (57/57 TESTS); REAL-PHOTO DATASET NOT YET POPULATED
- **Depends on:** DOC-095, DOC-099, DOC-102, DOC-103, DOC-104, DOC-105, DOC-106.

## Purpose

Provide a repeatable, local-only way to measure a proposed segmentation mask against an independently reviewed reference matte. This protocol measures mask agreement; it does not certify the photograph, player identity, historical moment, pose, or final artwork.

## Dataset design

Each JSONL row contains:
- `assetId`: stable sample identifier.
- `predictedMask`: relative path to a model-proposed or operator-refined grayscale mask.
- `referenceMask`: relative path to a separately reviewed reference matte.
- `category`: one or more controlled challenge labels, e.g. hair, limbs, kit_edges, shadows, overlap, contextual_group, low_light, motion_blur.

Use real football photographs selected across varied players, kits, skin tones, lighting, camera angles, action poses, and isolated/group compositions. Keep source photographs and masks local. Never use a model proposal as its own ground truth. Reference mattes must be independently reviewed.

## Metrics

- Pixel IoU, precision, recall and F1.
- Boundary F1 with configurable pixel tolerance.
- Foreground area ratio.
- Per-category aggregation and per-sample metrics.

Do not rely on a single overall average. Inspect category failures and difficult boundaries manually. A good global IoU can conceal unacceptable hair, hand, boot, kit or overlap defects.

## Run

```bash
python tools/card_seasons/benchmark_artwork_masks.py \
  --asset-root ./artwork_assets/benchmark \
  --manifest manifest.jsonl \
  --output benchmark-report.json \
  --boundary-tolerance 2
```

All manifest paths must remain inside the asset root. The report is local JSON and explicitly records that approval was not granted.

## Acceptance and limitations

No numeric production threshold is frozen in this protocol. Establish thresholds only after assembling a representative, human-reviewed real-photo dataset and reviewing category-level failure modes. Metrics are a triage signal, not a substitute for visual review. The benchmark never changes asset status or metadata approval flags.
