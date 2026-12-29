# DOC-100 — Artwork Rendition Generation Contract

- **Version:** 1.1.0 (proposed)
- **Status:** PROTOTYPE IMPLEMENTATION UPDATE — PR #121 OPEN / DRAFT / NOT MERGED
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
- Source file paths must resolve inside the configured asset root.
- Crop and focal-point values must be finite, normalized and valid.
- No face/body/pose synthesis or geometry warping.
- Repeated runs with identical source, metadata, Pillow version and quality produce identical output bytes, provided the target revision directory does not already exist.
- Each rendition receives a SHA-256 checksum and exact dimensions.
- A rendition manifest records asset ID, revision, source checksum, crop/focal values and output details.
- Review state and validation flags are not changed by rendition generation.
- A published revision is immutable to this generator: rerunning the same asset ID/revision fails rather than overwriting existing outputs.
- Generation is staged in a unique temporary directory. The complete revision directory is published only after all rendition files and the manifest have been written; failed generation cleans its staging directory and does not expose a partial revision directory.

## Runtime

CLI:

`python tools/card_seasons/generate_artwork_renditions.py --metadata <metadata.json> --asset-root <asset-root>`

The optional `--output-root` selects the rendition root; by default it is `<asset-root>/renditions`.

Output layout:

`<output-root>/<assetId>/revision-<revision>/{thumbnail,card,hero}.jpg`

and:

`<output-root>/<assetId>/revision-<revision>/rendition_manifest.json`

The revision defaults to 1 when the metadata omits it. Revision must be a positive integer. Asset IDs must be a single safe path component. Existing revision output is never replaced; publish a new metadata revision to generate a new output directory.

## Catalog integration boundary

The generator writes a standalone rendition manifest and does not rewrite the source metadata sidecar. The current catalog reads the sidecar's `presentation.renditions` field; it does not discover or validate rendition manifests from the generator output root. Therefore, generated files are not automatically catalog-linked by this contract revision. A canonical rendition-root/catalog linkage and resolver behavior require a separate owner-reviewed contract decision; do not infer or implement an implicit path convention.

## Limits

This generator does not decide identity, historical moment, DOC-095 acceptance, or artwork approval. It does not implement Unreal import or runtime texture streaming. CI validates repository code and fixtures only; it does not establish artwork identity, rights, human approval, production readiness, or product acceptance.
