# DOC-112 — Artwork binary ingestion handoff (V9)

- **Document ID:** DOC-112
- **Version:** 1.2.0
- **Date:** 2026-12-24
- **Status:** CANDIDATE BINARY INGESTED — REMOTE GIT LFS OBJECT VERIFIED — NOT APPROVED
- **Branch:** `feat/artwork-binary-ingestion-runner-v9`
- **PR:** #62 — https://github.com/nguyennhk04work-prog/Football-Simulation-Game/pull/62
- **Baseline:** PR #60 / DOC-111
- **Scope:** Acquire and stage the first MSN photo candidate through a network-capable GitHub runner, then verify the stored Git LFS object can be fetched independently.

## 1. Verified baseline

- PR #60 remains OPEN / DRAFT / not merged.
- DOC-111 records three distinct MSN candidates:
  - A: FC Barcelona official arm-in-arm trio image.
  - B: Albert Gea / Reuters image listed by AS.
  - C: Josep Lago / AFP image listed by Getty.
- At the V8 baseline no candidate binary had been ingested into the repository.
- The local container could not resolve external hosts, so direct download attempts failed before image bytes were obtained.

## 2. V9 runner implementation

Updated `.github/workflows/card-seasons-artwork.yml` with a narrowly gated job:

- Runs only for a pull-request event whose head branch is `feat/artwork-binary-ingestion-runner-v9`.
- Downloads only the known FC Barcelona Candidate A URL in the first probe.
- Checks the final URL against the official FC Barcelona host.
- Requires JPEG content type.
- Enforces a 15 MiB maximum and a 10,000-byte minimum.
- Fully verifies and decodes the image with Pillow.
- Requires JPEG format and at least 1000 × 600 pixels.
- Calculates actual byte count and SHA-256.
- Writes a machine-readable manifest and publishes the raw JPG plus manifest as a short-lived GitHub Actions artifact.
- Transfers the artifact into the repository through a subsequent job.
- Explicitly publishes the Git LFS object and then verifies a fresh remote fetch.

Successful workflow runs:
- Run 51546783261: initial binary download, decode and artifact upload — success.
- Run 51547511745: artifact re-download, byte/manifest verification and candidate intake commit — success.
- Run 51547675694: artifact re-verification, Git LFS push, remote Git LFS fetch and full artwork validator job — success.
- In run 51547675694, both `msn-candidate-binary-probe` and `artwork-validator` completed successfully.

## 3. Actual binary acquisition and local verification

The GitHub artifact connector downloaded the ZIP to the working container and the JPG was extracted. This was an actual binary file, not a browser preview or URL reference.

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
- This is a strong `contextual_group` candidate for the documented MSN moment.
- Visual inspection does not constitute final DOC-095 approval.

## 4. Repository ingestion — verified

The candidate source master and intake manifest are stored at:

`artwork/candidates/msn-2015-atletico-arm-in-arm-fcbarcelona/`

Files:
- `msn-2015-atletico-arm-in-arm-fcbarcelona.jpg`
- `source_manifest.json`

Storage verification:
- The JPG is tracked by the repository's existing Git LFS rules.
- GitHub Contents API displays the expected small LFS pointer file; this is not the binary payload itself.
- The workflow explicitly ran `git lfs push` for the V9 branch.
- To prove remote storage, the verification step removed the matching local LFS cache object, fetched the object again from the remote branch, checked it out, and recalculated SHA-256.
- The freshly fetched remote LFS object matched:
  `77a66aa656a0dcc5d6dffd17b549d1ce520f1555c1f1d3aef032de7fdb2cd6ba`
- Therefore the binary object is present in remote Git LFS and retrievable from the V9 branch.

The source intake manifest records only facts verified from the actual binary. It is not the formal artwork schema sidecar.

## 5. DOC-095 and metadata constraints

The ingested image remains an unapproved candidate:
- Status: `candidate`.
- Composition: `contextual_group`.
- Preserve the original source master; do not synthesize, move, replace, or reconstruct people/anatomy.
- All human review booleans remain false until the relevant review is actually completed.
- Do not invent crop/focal values, photographer, color profile, or PSCIS IDs.
- No PSCIS mapping is created by this intake.
- A technical decode is not DOC-095 approval.

A formal schema sidecar is deferred until the target card/subject mapping and composition values can be set without fabricating data.

## 6. Current limitations

- The source delivered by the official URL is 1200 × 750; this is a resized delivery, not a verified camera/original master.
- No alternate Candidate B/C binary has been acquired.
- No contact sheet or production rendition has been generated.
- No approved artwork asset exists yet.
- PR #60 remains separate, OPEN / DRAFT / not merged.
- PR #62 remains OPEN / DRAFT / not merged.
- No branch has been merged.

## 7. Next milestone

Acquire and compare a higher-resolution source for the same iconic moment, especially the Getty Lluís Gene leads, against the ingested 1200 × 750 candidate. Keep this candidate in the intake library until a production master is chosen. Complete the DOC-095 human review, composition values and PSCIS mapping only after the target card scope is explicit.
