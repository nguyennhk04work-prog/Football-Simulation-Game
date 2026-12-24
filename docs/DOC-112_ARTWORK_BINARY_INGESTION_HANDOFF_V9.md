# DOC-112 — Artwork binary ingestion handoff (V9)

- **Document ID:** DOC-112
- **Version:** 1.3.0
- **Date:** 2026-12-24
- **Status:** 3200PX OFFICIAL RENDITION INGESTED AND REMOTE LFS VERIFIED — CANDIDATE ONLY
- **Branch:** `feat/artwork-binary-ingestion-runner-v9`
- **PR:** #62 — https://github.com/nguyennhk04work-prog/Football-Simulation-Game/pull/62
- **Baseline:** PR #60 / DOC-111
- **Scope:** Acquire and stage the first MSN photo candidate, obtain a substantially larger official FC Barcelona delivery, and verify both image objects can be fetched again from remote Git LFS.

## 1. Verified baseline

- PR #60 remains separate and unmerged.
- DOC-111 records three distinct MSN candidates:
  - A: FC Barcelona official arm-in-arm trio image.
  - B: Albert Gea / Reuters image listed by AS.
  - C: Josep Lago / AFP image listed by Getty.
- The V8 baseline had no candidate binary in the repository.
- The local container could not resolve external hosts; GitHub Actions was used as the network-capable acquisition runner.

## 2. Candidate A — source and contextual verification

Official FC Barcelona article:
https://www.fcbarcelona.com/en/football/first-team/noticies/1103799/surez-neymar-and-messi-in-an-iconic-photograph

The article describes Messi's 3-1 goal against Atlético Madrid at Camp Nou on 11 January 2015 and identifies the iconic celebration as Suárez, Neymar and Messi running arm in arm toward the main stand. This confirms that Candidate A represents the intended MSN moment.

Original source asset endpoint:
https://www.fcbarcelona.com/photo-resources/2019/03/13/5c882168-e50b-4fda-a2b6-6287312fc385/VpEMnXlt.jpg

The bare endpoint returned HTTP 400. The official image delivery endpoint accepts explicit resize parameters, and two larger renditions were successfully retrieved.

## 3. Actual binary renditions

### 3.1 Existing 1200px delivery

Repository path:
`artwork/candidates/msn-2015-atletico-arm-in-arm-fcbarcelona/msn-2015-atletico-arm-in-arm-fcbarcelona.jpg`

- JPEG, RGB
- 1200 × 750
- 135,223 bytes
- SHA-256: `77a66aa656a0dcc5d6dffd17b549d1ce520f1555c1f1d3aef032de7fdb2cd6ba`
- Full decode and remote Git LFS retrieval: passed.

### 3.2 New 3200px delivery — preferred current candidate rendition

Repository path:
`artwork/candidates/msn-2015-atletico-arm-in-arm-fcbarcelona/msn-2015-atletico-arm-in-arm-fcbarcelona-3200px.jpg`

Source URL:
https://www.fcbarcelona.com/photo-resources/2019/03/13/5c882168-e50b-4fda-a2b6-6287312fc385/VpEMnXlt.jpg?height=2000&width=3200

- JPEG, RGB
- 3200 × 2000
- 768,117 bytes
- SHA-256: `9fde69ea20aa903ef4f4370d67761753a043f67f35768cf95fe7efaab13df8b2`
- Full image verification and pixel decode: passed.
- Visual inspection: Suárez, Neymar and Messi all clearly visible; arm-linked running celebration, faces, kits and broad upper/lower body composition are legible. The players dominate the frame, with stadium, advertising boards and goal context retained. Feet are clipped by the lower frame edge, but this does not remove the defining group pose.
- This is a 3200px resized delivery from the official source asset, **not verified as the camera-original file**.

Machine-readable manifest:
`artwork/candidates/msn-2015-atletico-arm-in-arm-fcbarcelona/rendition_3200px_manifest.json`

The manifest is valid JSON and records the exact source URL, rendition dimensions, byte count, checksum and candidate-not-approved status.

## 4. Remote Git LFS verification

Workflow run:
https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51548706125

- `msn-candidate-binary-probe`: success.
- `artwork-validator`: success.
- The runner fetched the source artifacts, verified both image payloads, staged them in the candidate folder and pushed the LFS objects.
- The final verification step removed both matching local LFS cache objects, fetched both paths from the remote branch, checked them out and recomputed SHA-256.
- Both remote objects matched their expected checksums:
  - 1200px: `77a66aa656a0dcc5d6dffd17b549d1ce520f1555c1f1d3aef032de7fdb2cd6ba`
  - 3200px: `9fde69ea20aa903ef4f4370d67761753a043f67f35768cf95fe7efaab13df8b2`

This proves both binary objects are stored in remote Git LFS and independently retrievable.

## 5. Getty alternatives — acquisition result

Two Lluís Gene / AFP Getty editorial records were confirmed as the same Barcelona vs Atlético match on 11 January 2015:
- https://www.gettyimages.co.uk/detail/news-photo/barcelonas-argentinian-forward-lionel-messi-barcelonas-news-photo/461347806
- https://www.gettyimages.co.uk/detail/news-photo/barcelonas-argentinian-forward-lionel-messi-barcelonas-news-photo/461347786

Getty's public page lists 4928 × 3280 px maximum file size for both records, and identifies Messi, Neymar and Suárez in the caption. However:
- The public media preview URLs returned HTTP 400 to the runner.
- No Getty binary was acquired.
- The advertised maximum dimensions are catalog metadata, not proof that a 4928 × 3280 file was downloaded.
- No visual comparison against these two Getty frames has been completed.

## 6. DOC-095 and metadata constraints

Both FC Barcelona renditions remain one candidate family:
- Candidate ID: `msn-2015-atletico-arm-in-arm-fcbarcelona`
- Composition: `contextual_group`
- Status: `candidate`, not approved.
- The 3200px rendition is the preferred current working rendition because it has substantially more pixels than the 1200px copy.
- Preserve both source deliveries; do not overwrite or discard either.
- No generative synthesis, repositioning or reconstruction of people/anatomy.
- No crop/focal values, photographer, color profile or PSCIS ID is invented.
- No formal DOC-095 human approval or PSCIS mapping has been recorded.

## 7. Current PR and CI state

- PR #62: OPEN / DRAFT / mergeable; not merged.
- Latest verified successful workflow run: 51548706125.
- Artwork validator, schema validation and unit tests: passed in that run.
- PR #60 remains separate and unmerged.
- Unreal integration has not started.

## 8. Next milestone

1. Continue searching for other public, retrievable high-resolution sources for the same iconic pose; do not infer Getty's advertised maximum file is available without actually acquiring and validating it.
2. Build a contact sheet from the verified 3200px candidate and any genuinely acquired alternatives.
3. Complete DOC-095 human visual review, decide the final crop/composition and only then create the formal artwork sidecar and PSCIS mapping.
4. Keep the candidate unapproved until those steps are complete.
