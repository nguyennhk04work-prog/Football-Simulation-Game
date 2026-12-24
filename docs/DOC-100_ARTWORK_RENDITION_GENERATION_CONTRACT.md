# DOC-100 — Artwork Rendition Generation Contract

- **Version:** 1.0.0
- **Status:** IMPLEMENTED — CI RUN #28 SUCCESS, 25/25 TESTS PASS
- **Depends on:** DOC-095, DOC-097, DOC-099.

## Purpose

Define deterministic presentation renditions for Card Seasons master artwork. The generator must preserve the master and must not synthesize or alter a player's identity, body, or pose.

## Presets

| Rendition | Maximum bounds |
|---|---:|
| thumbnail | 320 × 480 |
| card | 900 × 1350 |
| hero | 1600 × 2400 |

The output is JPEG with configurable quality (70–100; default 92). The image is cropped to the target 2:3 composition using normalized cropRect and focalPoint. Aspect ratio is preserved, and the generator never upscales beyond source pixels.

## Invariants

- Master source bytes are never modified.
- Input path must remain inside the configured asset root.
- Crop and focal-point values must be normalized and valid.
- No face/body/pose synthesis or geometry warping.
- Repeated runs with identical source, metadata, Pillow version and quality produce identical output bytes.
- Each rendition receives a SHA-256 checksum and exact dimensions.
- A rendition manifest records source checksum, crop/focal values and output details.
- Review state and validation flags are not changed by rendition generation.

## Runtime

CLI:
`python tools/card_seasons/generate_artwork_renditions.py --metadata <metadata.json> --asset-root <asset-root>`

Output:
`<output-root>/<assetId>/{thumbnail,card,hero}.jpg` and `rendition_manifest.json`.

## Limits

This generator does not decide identity, historical moment, DOC-095 acceptance, or artwork approval. It does not implement Unreal import or runtime texture streaming.
