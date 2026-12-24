# Card Seasons Artwork Validator

Artwork metadata validation for the personal Card Seasons prototype.

## Install CI/schema dependency

    python -m pip install -r tools/card_seasons/requirements-ci.txt

## Run

    python tools/card_seasons/validate_artwork_schema.py schemas/card_seasons/artwork_asset.schema.json
    python tools/card_seasons/validate_artwork_schema.py schemas/card_seasons/artwork_asset.schema.json path/to/asset.json
    python tools/card_seasons/validate_artwork_asset.py path/to/asset.json --asset-root path/to/assets
    python -m unittest discover -s tools/card_seasons/tests -v

The JSON Schema stage checks Draft 2020-12 structure, required fields, types, enums, identifiers, and declared formats. The standard-library semantic validator additionally checks asset path containment, file presence, supported extension, PNG dimensions, crop/focal-point bounds, subject-kind consistency, checksums and review gates for approved_for_prototype / imported.

Source metadata absence is a warning, not a blocker for the personal prototype. The current image stage does not yet perform image authenticity detection, complete JPEG/WebP/TIFF dimension decoding, perceptual duplicate detection, rendition generation or Unreal import. Those remain separate pipeline stages.
