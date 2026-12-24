# DOC-112 — Artwork binary ingestion handoff (V9)

- **Document ID:** DOC-112
- **Version:** 1.0.0
- **Date:** 2026-12-24
- **Status:** INGESTION BRIDGE IMPLEMENTED — REMOTE EXECUTION / BINARY TRANSFER PENDING
- **Branch:** `feat/artwork-binary-ingestion-runner-v9`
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

## 2. V9 change

Updated `.github/workflows/card-seasons-artwork.yml` with a narrowly gated job:

- Runs only for a pull-request event whose head branch is `feat/artwork-binary-ingestion-runner-v9`.
- Downloads only the known FC Barcelona Candidate A URL.
- Uses a fixed official host allowlist check after redirects.
- Requires an image JPEG content type.
- Enforces a 15 MiB maximum and a 10,000-byte minimum.
- Fully verifies and decodes the image with Pillow.
- Requires JPEG format and at least 1000 × 600 pixels.
- Calculates the actual byte count and SHA-256 from downloaded bytes.
- Writes a machine-readable manifest and publishes the raw JPG plus manifest as a short-lived GitHub Actions artifact.
- Does not commit the image, create an asset sidecar, or mark the candidate approved.

## 3. Why artifact transfer is the next experiment

The runner has outbound network access independently of the local container. The workflow artifact is intended to bridge the downloaded bytes back through the GitHub artifact connector. After the workflow runs:

1. Inspect the run and confirm the gated job ran.
2. Inspect the manifest values and artifact contents.
3. Download the artifact using the GitHub artifact connector.
4. Test whether the returned file reference can be materialized into the working container.
5. If materialization works, inspect the actual JPG, recompute its checksum and dimensions locally, and ingest it as an unapproved candidate.
6. If materialization is unsupported, retain the verified artifact as a documented external transfer boundary and evaluate a safe alternative. Do not claim repository ingestion.

## 4. DOC-095 and metadata constraints

Even if the binary is retrieved successfully:

- Status remains `candidate`.
- `composition.mode` is `contextual_group`.
- The image must remain the original source master; do not synthesize, move, replace, or reconstruct people/anatomy.
- All human review booleans remain false until the relevant review is actually completed.
- Do not invent crop/focal values, photographer, exact source dimensions, color profile, or PSCIS IDs.
- Record the verified SHA-256 and decoded dimensions from the actual binary.
- A technical decode is not visual approval and is not DOC-095 approval.

## 5. Validation and limitations

- The workflow YAML has been added to the V9 branch.
- Remote execution has not yet been confirmed at document authoring time.
- No workflow run, image artifact, local JPG, metadata sidecar, checksum, or new approved asset is claimed by this document.
- PR #60 is unchanged; V9 is a separate continuation branch based on its recorded head.
- No branch has been merged.

## 6. Next milestone

The next meaningful milestone is not another source-list expansion. It is successful acquisition and local verification of Candidate A's actual bytes, followed by the same process for the best alternative source if the first image is too small or unsuitable. Only then should the project create the real asset record, contact-sheet entry, and DOC-095 review package.
