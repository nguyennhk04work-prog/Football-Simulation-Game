# DOC-110 — Resumable Artwork Library Population and Source Register

- **Version:** 1.0.0
- **Status:** IMPLEMENTED CANDIDATE — CI #51542866903 PASS (73/73 TESTS); LIVE LIBRARY POPULATION PENDING
- **Depends on:** DOC-095, DOC-099, DOC-101, DOC-102, DOC-108, DOC-109.

## 1. Resumable batch discovery

`tools/card_seasons/discover_artwork_batch.py` supports sequential batch discovery, configurable pauses between targets, incremental report writes, and `--resume` to skip targets already completed in the prior batch report. A provider failure is recorded per target without discarding completed targets. The batch never changes candidate status into approval.

Recommended command:

```bash
python tools/card_seasons/discover_artwork_batch.py \
  --targets ./artwork_targets.json \
  --asset-root ./artwork_assets \
  --providers commons \
  --limit 20 \
  --delay-seconds 2 \
  --resume
```

Openverse may be included when its credentials are configured. Respect provider terms, rate limits and service availability.

## 2. Source register

`tools/card_seasons/build_artwork_source_register.py` creates a deterministic register of source page, provider, photographer, license label when supplied, local file path, checksum, PSCIS mapping, composition mode and review status.

Missing source fields are surfaced as incomplete provenance records, not silently invented. They are not a new approval gate for the personal prototype. The register never approves or rejects an image.

## 3. Resume semantics

A target is considered completed when its discovery function returns successfully, including when it found zero acceptable candidates. Resume uses a fingerprint of subject name/ID, moment, season label, Season Profile ID, Card Variant ID and subject type; changing the target details triggers a fresh search. Duplicate canonical subject identities in one batch are rejected to prevent overwriting the same target folder. Failed targets are retried on the next `--resume` invocation. The previous batch report is the resume checkpoint; do not delete it before resuming.

## 4. Validation boundary

CI tests exercise deterministic behavior using mocked providers and local fixtures. CI does not fetch real photographs, establish player identity, verify the exact historical moment, or certify a populated artwork library. Real-photo collection and DOC-095 visual review remain outstanding.
