# Card Seasons Artwork Validator

Standard-library validation tool for artwork metadata.

## Run

```bash
python tools/card_seasons/validate_artwork_asset.py path/to/asset.json --asset-root path/to/assets
python -m unittest discover -s tools/card_seasons/tests -v
```

The validator checks metadata semantics, asset path containment, file presence, supported extension, PNG dimensions, crop/focal-point bounds, subject-kind consistency and review gates for `approved_for_prototype` / `imported`.

Source metadata absence is a warning, not a blocker for the personal prototype. This tool does not perform image authenticity detection, JPEG/WebP dimension decoding, perceptual duplicate detection, rendition generation or Unreal import. Those remain separate pipeline stages.
