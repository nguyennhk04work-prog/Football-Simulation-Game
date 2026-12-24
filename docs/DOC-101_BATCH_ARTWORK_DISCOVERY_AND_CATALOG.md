# DOC-101 — Batch Artwork Discovery and Catalog Read Model

- **Version:** 1.0.0
- **Status:** IMPLEMENTED CANDIDATE — CI RUN #35 SUCCESS, 31/31 TESTS PASS
- **Depends on:** DOC-095, DOC-098, DOC-099, DOC-100 and PSCIS.

## Batch discovery

`discover_artwork_batch.py` consumes a JSON array of Player/Manager targets. Each target carries subjectType, subjectName, subjectId, moment and optional seasonProfileId/cardVariantId/seasonLabel. Each target is processed independently; invalid targets are reported without aborting valid targets. Results remain candidates and require DOC-095 review.

## Catalog

`build_artwork_catalog.py` indexes metadata records into a deterministic JSON read model:
- assetId and revision;
- Player/Manager identity;
- Season Profile and Card Variant mapping;
- review status;
- master file availability;
- rendition declarations;
- source label.

Duplicate asset IDs and malformed metadata are reported as catalog errors. The catalog is read-only and does not mutate source metadata.

## Exact-match resolver

A runtime-facing resolver returns an asset only when:
- subject ID matches exactly;
- requested Season Profile and Card Variant match exactly when supplied;
- status is approved_for_prototype or imported;
- master file is present.

Candidate, rejected, unavailable and missing-file assets never resolve. There is no fallback to another player or unrelated card variant. Missing artwork is represented as unavailable for a neutral presentation fallback at the UI layer.

## Limits

This is a filesystem-backed prototype read model. It is not yet wired to a production PSCIS database, game runtime, Unreal asset registry or live Card Variant API.
