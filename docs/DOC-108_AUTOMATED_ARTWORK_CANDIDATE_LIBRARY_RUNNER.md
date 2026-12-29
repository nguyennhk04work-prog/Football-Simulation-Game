# DOC-108 — Automated Artwork Candidate Library Runner

- **Version:** 1.0.0
- **Status:** IMPLEMENTED CANDIDATE — CI RUN #51541289046 PASS (61/61 TESTS); LIVE REAL-PHOTO LIBRARY POPULATION PENDING
- **Depends on:** DOC-095, DOC-099, DOC-101, DOC-102, DOC-103, DOC-106, DOC-107.

## Purpose

Provide one repeatable command to turn a canonical player/manager target list into a local, searchable candidate library. It orchestrates the existing Wikimedia Commons and optional Openverse discovery providers, image downloads, metadata mapping, contact sheet generation, and catalog indexing.

## Inputs

JSON array entries require `subjectName`, `subjectId`, and `moment`. Optional fields: `subjectType` (player/manager), `seasonLabel`, `seasonProfileId`, and `cardVariantId`. Duplicate canonical subject identities in one batch are rejected.

Wikimedia Commons is the default provider. Openverse is automatically added only when both `OPENVERSE_CLIENT_ID` and `OPENVERSE_CLIENT_SECRET` are configured, or may be explicitly selected. No credentials are embedded in source.

## Run

```bash
python tools/card_seasons/run_artwork_pipeline.py \
  --targets ./artwork_targets.json \
  --asset-root ./artwork_assets \
  --limit 20
```

The runner writes:
- per-target discovery reports under `inbox/<subject-id>/`;
- candidate images and metadata sidecars;
- `review/contact-sheet.jpg` and its JSON manifest;
- `artwork_catalog.json`;
- `pipeline_report.json`.

## Safety and review

All discovered images remain `candidate`. The runner does not approve assets, verify identity or historical moment, produce masks, or generate final renditions. It does not silently fall back to another player or Card Variant. Exact PSCIS IDs supplied by the target manifest are preserved on each sidecar. Human review under DOC-095 and composition review under DOC-102 remain mandatory.

## Scope

This is an automated candidate-library builder, not a populated production library. A representative real-photo dataset, actual candidate selection, mask benchmark, and final artwork approval remain separate tasks.
