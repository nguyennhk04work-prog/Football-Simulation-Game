# DOC-112 — Artwork binary ingestion handoff (V9)

- **Document ID:** DOC-112
- **Version:** 1.1.0
- **Date:** 2026-12-24
- **Status:** BINARY RETRIEVED AND LOCALLY VERIFIED — REPOSITORY COMMIT PENDING
- **Branch:** `feat/artwork-binary-ingestion-runner-v9`
- **PR:** #62 — https://github.com/nguyennhk04work-prog/Football-Simulation-Game/pull/62
- **Baseline:** PR #60 / DOC-111
- **Scope:** Establish a network-capable, verifiable path for acquiring the first MSN photo candidate without relying on the local container's unavailable DNS/network egress.

## 1. Verified baseline

- PR #60 remains OPEN / DRAFT / not merged.
- DOC-111 records three distinct MSN candidates:
  - A: FC Barcelona official arm-in-arm trio image.
  - B: Albert Gea / Reuters image listed by AS.
  - C: Josep Lago / AFP image listed by Getty.
- No candidate binary had been ingested into the repository at the V8 baseline.
- The local container could not resolve external hosts, so direct download attempts failed before image bytes were obtained.

## 2. V9 runner implementation

Updated `.github/workflows/card-seasons-artwork.yml` with a narrowly gated job:

- Runs only for a pull-request event whose head branch is `feat/artwork-binary-ingestion-runner-v9`.
- Downloads only the known FC Barcelona Candidate A URL.
- Checks the final URL against the official FC Barcelona host.
- Requires JPEG content type.
- Enforces a 15 MiB maximum and a 10,000-byte minimum.
- Fully verifies and decodes the image with Pillow.
- Requires JPEG format and at least 1000 × 600 pixels.
- Calculates actual byte count and SHA-256.
- Writes a machine-readable manifest and publishes the raw JPG plus manifest as a short-lived GitHub Actions artifact.

The first run of the runner succeeded:
- Workflow run: 51546783261
- Binary probe job: 159308796908 — success
- Artwork validator job: 159308797349 — success
- Candidate artifact ID: 17750549909
- Artifact size: 135,903 bytes (ZIP containing the 135,223-byte JPG and manifest)

## 3. Actual binary acquisition and local verification

The GitHub artifact connector downloaded the ZIP to the working container and the JPG was extracted. This is an actual binary file, not a browser preview or URL reference.

Verified facts from the extracted binary:
- File: `msn-2015-atletico-arm-in-arm-fcbarcelona.jpg`
- Source URL: https://www.fcbarcelona.com/photo-resources/2019/03/13/5c882168-e50b-4fda-a2b6-6287312fc385/VpEMnXlt.jpg?height=750&width=1200
- MIME: `image/jpeg`
- Format: JPEG
- Dimensions: 1200 × 750
- Mode: RGB
- Size: 135,223 bytes
- SHA-256: `77a66aa656a0dcc5d6dffd17b549d1ce520f1555c1f1d3aef032de7fdb2cd6ba`
- Full image verification and pixel decode: passed
- ICC profile: absent; colorSpace remains unconfirmed.

Local visual inspection:
- Suárez, Neymar and Messi are all visible together in the Barcelona 2014/15 kit.
- The frame shows the running, arm-linked trio celebration with stadium/goal context.
- Broad body coverage is present; lower legs/feet are partly clipped by the bottom edge.
- This is a strong contextual-group candidate for the documented MSN moment.
- Visual inspection does not constitute final DOC-095 approval.

## 4. Repository ingestion change

The workflow has now been extended to:
- Check out the PR head branch rather than the synthetic merge ref.
- Grant `contents: write` only to the narrowly gated candidate-ingestion job.
- Copy the validated JPG and manifest to:
  `artwork/candidates/msn-2015-atletico-arm-in-arm-fcbarcelona/`
- Commit and push that candidate intake folder to the V9 branch.

This automation change was committed to the branch after the first successful artifact transfer. A second workflow run is required to verify that the commit-back step succeeds. Until the branch file is fetched and verified, do not claim repository ingestion has completed.

## 5. DOC-095 and metadata constraints

Even after repository ingestion:
- Status remains `candidate`.
- Composition is `contextual_group`.
- Preserve the original source master; do not synthesize, move, replace, or reconstruct people/anatomy.
- All human review booleans remain false until the relevant review is actually completed.
- Do not invent crop/focal values, photographer, color profile, or PSCIS IDs.
- No PSCIS mapping is created by this intake.
- A technical decode is not DOC-095 approval.

A formal schema sidecar is deferred until the target card/subject mapping and composition values can be set without fabricating data. The source intake manifest records only facts verified from the actual binary.

## 6. Current limitations

- The source delivered by the official URL is 1200 × 750; this is a resized delivery, not a verified camera/original master.
- No alternate Candidate B/C binary has been acquired.
- No contact sheet or production rendition has been generated.
- No approved artwork asset exists yet.
- PR #60 remains separate and unmerged.
- PR #62 remains OPEN / DRAFT / not merged.
- No branch has been merged.

## 7. Next milestone

Verify the second workflow run and confirm the actual JPG plus source manifest exist on the V9 branch with the exact checksum above. Then compare higher-resolution alternatives (especially the Getty Lluís Gene leads) before choosing a production master. Complete the DOC-095 human review and PSCIS mapping only after the target card scope is explicit.
