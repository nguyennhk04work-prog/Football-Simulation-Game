# Card Seasons Artwork Validator

Artwork metadata and decoded-image validation for the personal Card Seasons prototype.

## Install

    python -m pip install -r tools/card_seasons/requirements-ci.txt

## Run

    python tools/card_seasons/validate_artwork_schema.py schemas/card_seasons/artwork_asset.schema.json
    python tools/card_seasons/validate_artwork_schema.py schemas/card_seasons/artwork_asset.schema.json path/to/asset.json
    python tools/card_seasons/validate_artwork_asset.py path/to/asset.json --asset-root path/to/assets
    python -m unittest discover -s tools/card_seasons/tests -v

The JSON Schema stage checks Draft 2020-12 structure, required fields, types, enums, identifiers, and declared formats. The semantic validator additionally checks path containment, file presence, extension/declared format/binary format agreement, full image decoding, dimensions, alpha/transparency, ICC-profile presence, crop/focal-point bounds, subject-kind consistency, SHA-256 and review gates for approved_for_prototype / imported.

Composition modes:
- `isolated_cutout` (default when omitted): one isolated target subject; transparent cutout workflow.
- `contextual_group`: an iconic multi-person composition may retain teammates and relevant photographic context. The target player must remain visually dominant. Approved/imported contextual_group assets additionally require `validation.primarySubjectDominant=true` and `validation.supportingPeopleRelevant=true`; these are explicit human-review attestations, not automated computer-vision claims.

Example metadata:
```json
{
  "composition": {
    "mode": "contextual_group",
    "focalPoint": {"x": 0.5, "y": 0.45},
    "cropRect": {"x": 0.1, "y": 0.0, "width": 0.8, "height": 1.0}
  },
  "validation": {
    "sourceIdentityReviewed": true,
    "momentReviewed": true,
    "doc095Reviewed": true,
    "visualQaPassed": true,
    "primarySubjectDominant": true,
    "supportingPeopleRelevant": true
  }
}
```

A missing ICC profile and transparency are warnings, not automatic failures. The declared colorSpace remains metadata and is not falsely inferred from an image without an embedded profile. Source metadata absence is also a warning, not a blocker for the personal prototype.

Supported decoded formats: PNG, JPEG, WebP and TIFF. This stage does not perform perceptual duplicate detection, rendition generation, visual identity recognition or Unreal import.


## Duplicate scan

    python tools/card_seasons/scan_artwork_duplicates.py path/to/assets
    python tools/card_seasons/scan_artwork_duplicates.py path/to/assets --threshold 6 --fail-on-exact

The scanner reports byte-identical files using streaming SHA-256 and visually similar candidates using a 64-bit difference hash (dHash). Perceptual matches are review candidates, not automatic deletion or proof that two images depict the same moment. Exact and perceptual results are kept separate. The scanner never modifies source artwork.


## Automatic online artwork discovery

Search and stage real-photo candidates:

    python tools/card_seasons/discover_artwork.py --subject "Lionel Messi" --subject-id "player-messi" --moment "2011 Champions League final" --season-label "LEG" --asset-root artwork_assets --limit 20

Providers:
- Wikimedia Commons: works without API credentials. Download host is restricted to Wikimedia's image CDN.
- Openverse: set OPENVERSE_CLIENT_ID and OPENVERSE_CLIENT_SECRET to enable its image index. Its image CDN hosts may need to be added to CARD_SEASONS_ALLOWED_IMAGE_HOSTS (comma-separated) if not already allowlisted.

The discovery tool searches provider metadata, ranks candidates heuristically, downloads image files into an inbox, checks HTTPS/host/content type/size and fully decodes each image, then writes metadata conforming to the artwork asset schema. It deduplicates repeated result URLs within a search and records source page, photographer/license label when available, provider, query and score.

IMPORTANT: ranking is not identity recognition. It cannot prove the depicted person or exact match moment. All results remain status=candidate with review flags false; they must pass DOC-095 human review before approval. No candidate is automatically promoted or imported. The tool does not scrape search-engine result pages and does not bypass provider authentication.


## Non-destructive rendition generation

Generate thumbnail/card/hero JPEGs from an approved or candidate master without modifying the source:

    python tools/card_seasons/generate_artwork_renditions.py --metadata artwork_assets/inbox/player-messi/<candidate-id>/metadata.json --asset-root artwork_assets

Default bounds are 320×480, 900×1350 and 1600×2400. Cropping honors normalized cropRect and focalPoint; images are never stretched and are never upscaled beyond available source pixels. Outputs are deterministic for the same source, metadata, Pillow version and quality setting. A rendition_manifest.json records source/output SHA-256, dimensions and crop parameters. Master files and review status are not modified. This is a presentation transform only; it does not alter or synthesize a player's face, body or pose.


## Batch discovery from card targets

Prepare a JSON array, for example:

    [
      {"subjectType":"player","subjectName":"Lionel Messi","subjectId":"player-messi","seasonProfileId":"messi-2011","cardVariantId":"leg-2011","moment":"2011 Champions League final","seasonLabel":"LEG"},
      {"subjectType":"manager","subjectName":"Pep Guardiola","subjectId":"manager-guardiola","seasonProfileId":"pep-2009","cardVariantId":"manager-legacy-2009","moment":"Barcelona 2009 treble"}
    ]

Run:

    python tools/card_seasons/discover_artwork_batch.py --targets card_targets.json --asset-root artwork_assets

Each target is processed independently and included in batch_discovery_report.json. Missing/invalid target fields are recorded without aborting valid targets.

## Artwork catalog and exact-match resolution

Build a read-only index:

    python tools/card_seasons/build_artwork_catalog.py --asset-root artwork_assets --output artwork_assets/artwork_catalog.json

Filter:
    
    python tools/card_seasons/build_artwork_catalog.py --asset-root artwork_assets --subject-id player-messi --variant-id leg-2011

The catalog indexes PSCIS subject/profile/variant mapping and file availability. Runtime resolution returns only exact-mapped assets in approved_for_prototype/imported state. Candidate/rejected/unavailable assets and missing files never resolve. It never substitutes another player's artwork or an unrelated variant.
