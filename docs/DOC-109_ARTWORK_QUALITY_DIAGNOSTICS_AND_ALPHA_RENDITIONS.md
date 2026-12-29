# DOC-109 — Artwork Quality Diagnostics and Alpha-Preserving Renditions

- **Version:** 1.0.0
- **Status:** IMPLEMENTED CANDIDATE — CI #51542191448 PASS (67/67 TESTS); REAL-PHOTO QA PENDING
- **Depends on:** DOC-095, DOC-097, DOC-099, DOC-100, DOC-102, DOC-107, DOC-108.

## 1. Quality diagnostics

`tools/card_seasons/analyze_artwork_quality.py` decodes local photographs and emits deterministic diagnostics for resolution, mean brightness, global contrast, edge strength, saturation, near-black/near-white clipping, and alpha coverage. It accepts a metadata sidecar and preserves asset, subject, season-profile, Card Variant, and composition-mode identifiers in its report.

Warnings are heuristic review prompts, not pass/fail artwork scores. The tool does not detect or verify a player's identity, historical moment, pose, anatomical correctness, visual dominance, or rights status. It never approves an asset.

## 2. Rendition alpha policy

`generate_artwork_renditions.py` now preserves RGBA pixels for `isolated_cutout` assets and writes PNG renditions with transparency. `contextual_group` and ordinary opaque photographs remain RGB JPEG renditions. Master files remain untouched. Rendition manifests record the actual output format and checksum.

Both modes continue to use the manually reviewed normalized crop rectangle and focal point. No automatic crop is treated as a verified subject crop.

## 3. Run

```bash
python tools/card_seasons/analyze_artwork_quality.py \
  --metadata ./artwork_assets/inbox/example/metadata.json \
  --asset-root ./artwork_assets \
  --output ./artwork_assets/review/example-quality.json

python tools/card_seasons/generate_artwork_renditions.py \
  --metadata ./artwork_assets/inbox/example/metadata.json \
  --asset-root ./artwork_assets
```

## 4. Review boundary

Quality diagnostics can prioritize human review, but must not override DOC-095 selection order. A high diagnostic score cannot compensate for an incorrect player or moment. Contextual-group dominance/relevance and isolated-cutout anatomy/edge quality remain human-review decisions.
