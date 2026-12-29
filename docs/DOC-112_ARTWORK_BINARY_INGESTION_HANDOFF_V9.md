# DOC-112 — Artwork binary ingestion handoff (V9)

- **Document ID:** DOC-112
- **Version:** 1.12.0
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


## 9. Additional source discovery — AS / Reuters Albert Gea (2026-12-24)

A second, visually distinct MSN celebration frame has been identified in the AS.com match gallery:

- Source page: https://as.com/futbol/2015/01/11/album/1421000290_555002.html
- Gallery caption: “Luis Suárez, Neymar y Messi celebran el 3-1 anotado por Messi.”
- Photographer credit: ALBERT GEA / REUTERS.
- Public preview asset ID: CRFU2MIPHNOHXETI73JW3VEJ6Y.
- Public preview URL observed from the gallery: https://img.asmedia.epimg.net/resizer/v2/CRFU2MIPHNOHXETI73JW3VEJ6Y.jpg?auth=22f65b310835e630f7d559b2110420b1bacad943782955d61589aff91520bc7a&width=360
- The 360px preview was visually inspected and confirms a different frame with all three players running together in Barcelona 2014/15 kits; this is a distinct Reuters/Albert Gea composition, not the FC Barcelona official image already stored.
- The AS gallery and image credit are corroborated by the public gallery page and the independent sports-photo syndication result.

Acquisition state:
- Only the 360px public preview has been observed in this session.
- No high-resolution AS/Reuters binary has been acquired, decoded, hashed, or committed to Git LFS.
- No source-original dimensions or photographer metadata beyond the gallery credit are inferred.
- Candidate ID reserved for tracking: `msn-2015-atletico-arm-in-arm-as-reuters-albert-gea`.
- Review state: `research_candidate_pending_binary_acquisition`; not DOC-095 approved.
- The image may be compared against Candidate A only after an actual higher-resolution delivery is successfully retrieved and validated. Do not use the preview as a production asset.

Source research citations:
- AS gallery: https://as.com/futbol/2015/01/11/album/1421000290_555002.html
- Reuters-captioned syndication record: https://www.sportsmarketing.fr/paris-saint-germain-football-classement-deloitte-sport-business/barcelonas-luis-suarez-neymar-and-lionel-messi-celebrate-a-goal-against-atletico-madrid-during-their-spanish-first-division-soccer-match-at-camp-nou-stadium-in-barcelona/

## 10. PR description synchronization

PR #62 description was corrected to match the actual current repository state:
- Both FC Barcelona 1200px and 3200px binary renditions are already committed through Git LFS.
- Remote LFS retrieval and SHA-256 verification passed in workflow run 51548706125.
- Getty previews remain unavailable (HTTP 400).
- AS/Reuters Albert Gea is a newly discovered comparison candidate; binary acquisition is pending.
- PR remains OPEN / DRAFT / not merged.


## 11. Source identity correction — Reuters / AS / Ahram (2026-12-24)

A follow-up visual comparison establishes that the AS/Reuters preview previously tracked as Candidate B is **not a distinct photographic frame** from Candidate A's currently stored 3200px rendition.

Independent source:
- Ahram Online article: https://english.ahram.org.eg/NewsContentP/6/120076/Sports/Messi-nets-,-sets-up--in-Barcelonas-win-over-Atlet.aspx
- Ahram image delivery: https://english.ahram.org.eg/Media/News/2015/1/12/2015-635566192035531187-553.jpg
- AS gallery image delivery: https://img.asmedia.epimg.net/resizer/v2/CRFU2MIPHNOHXETI73JW3VEJ6Y.jpg?auth=22f65b310835e630f7d559b2110420b1bacad943782955d61589aff91520bc7a&width=360
- Reuters caption / photo code: RTR4KYNS; Albert Gea.

Visual review:
- The Ahram image and AS preview show the same Suarez-left / Neymar-center / Messi-right running celebration, same arm positions, expressions, kit details, goal frame and advertising boards as the stored FC Barcelona 3200px rendition.
- The available preview is consistent with a lower-resolution syndicated delivery of the same Reuters frame; it is not a second angle or alternate moment.
- No pixel-level binary identity claim is made because the Ahram delivery has not been downloaded and hashed in this workflow.
- The 3200px Candidate A remains the only acquired production-sized binary in this comparison set.

Candidate registry correction:
- Do NOT create a second asset folder or ingest a duplicate Candidate B.
- Reclassify `msn-2015-atletico-arm-in-arm-as-reuters-albert-gea` as an alternate source/provenance record for the same visual frame, not a distinct artwork candidate.
- Source credit is ALBERT GEA / REUTERS as explicitly shown by AS and Ahram syndication.
- Candidate A's existing FC Barcelona source delivery and its 3200px checksum remain unchanged.
- Getty preview attempts remain unavailable (HTTP 400).

Research implication:
- Stop spending effort trying to obtain this same Reuters frame as if it were a different composition.
- Next image search should target genuinely different frames from the same iconic 11 Jan 2015 celebration, or other genuinely distinct MSN group photographs. Compare actual visual content before reserving a new candidate ID.


## 12. New distinct comparison lead — AFP / Josep Lago (Getty 461347844)

A genuinely different group-celebration frame from the same 11 January 2015 Barcelona–Atlético match has been identified:

- Getty editorial record: https://www.gettyimages.co.nz/detail/news-photo/barcelonas-argentinian-forward-lionel-messi-is-news-photo/461347844
- Editorial ID: 461347844
- Photographer / credit: JOSEP LAGO / AFP.
- Getty caption describes Messi being congratulated by Luis Suárez and Neymar after scoring.
- Getty metadata lists a maximum file size of 2048 × 1365 px (971 KB); this is catalogue metadata, not a downloaded-binary measurement.
- A Getty image-search preview was visually inspected and shows a distinct celebration frame from the arm-in-arm running photo: Messi, Suárez and Neymar converge in a close celebratory embrace.
- This is a new research lead, not the earlier Lluís Gené records 461347806 / 461347786, and not the Reuters/Albert Gea frame already matching Candidate A.
- Binary acquisition, JPEG decode, exact dimensions and SHA-256 remain pending. Do not create an approved asset or assert file availability based on Getty catalogue metadata.

Research decision:
- Keep Candidate A as the only acquired high-resolution binary.
- Treat Reuters/Albert Gea as alternate provenance for the same visual frame, not another composition.
- Track Getty 461347844 as a genuinely distinct AFP group-celebration comparison lead, pending binary availability and review.
- Existing Getty preview retrieval failure for the Lluís Gené records remains specific to those attempts; do not assume 461347844 has the same failure outcome until tested.


## 13. New distinct comparison lead — Getty Images Sport / Alex Caparrós (461350114)

A second independent Getty record for the exact Messi third-goal celebration has now been verified from its editorial page:

- Getty editorial record: https://www.gettyimages.pt/detail/fotografia-de-not%C3%ADcias/luis-suarez-neymar-santos-jr-and-lionel-messi-fotografia-de-not%C3%ADcias/461350114
- Editorial ID: 461350114.
- Event caption: Luis Suárez, Neymar Santos Jr. and Lionel Messi celebrate after Messi scored Barcelona's third goal against Atlético Madrid at Camp Nou on 11 January 2015.
- Photographer: Alex Caparrós / Getty Images Sport.
- Object name: 83300528.
- Getty catalogue maximum: 3000 × 1998 px, 3 MB. This is catalogue metadata only, not a measured downloaded binary.
- Getty marks the image editorial-use only and rights-managed.
- A public Getty search preview for this event shows a trio-running celebration composition distinct in pose/layout from Candidate A's arm-linked run. The exact preview-to-editorial-record pixel identity has not been independently proven; treat this as a visual comparison lead, not a validated asset.

Acquisition and review state:
- The Getty editorial page and caption were inspected directly.
- No licensed full-resolution binary was acquired, decoded, hashed or committed.
- No attempt was made to bypass licensing, paywall or access controls.
- Do not use the catalogue maximum as evidence of a locally available file.
- Track as research lead getty-461350114-alex-caparros; keep separate from AFP/Josep Lago 461347844 and Lluís Gené 461347806 / 461347786.
- Candidate A remains the only acquired high-resolution binary and remains unapproved under DOC-095.

Research decision:
- Prioritize visual comparison of Alex Caparrós 461350114 and Josep Lago 461347844 against Candidate A if a properly licensed or otherwise authorized binary becomes available.
- Continue searching for openly licensed / official high-resolution alternatives; do not spend time retrying inaccessible paid Getty renditions.
- Keep source provenance, rights status and binary acquisition status as separate fields in the eventual asset registry.

## 14. Perceptual duplicate candidate indexing — implementation update

- Updated `tools/card_seasons/scan_artwork_duplicates.py` to replace unconditional all-pairs dHash comparison with a BK-tree using Hamming distance.
- SHA-256 remains the exact-byte duplicate authority; exact copies are excluded from the perceptual candidate list.
- The index returns only hashes within the configured Hamming radius, then emits candidate pairs for human review. It never deletes or merges files.
- Added a deterministic unit test comparing BK-tree query results with brute-force Hamming results across multiple query values and radii.
- Implementation commits:
  - `ef48b9a473a5777ba56880bd953f00b2fe0a026e` — BK-tree implementation.
  - `bbcb9aa34b63f621c144baf52bda4eac3390e1fa` — BK-tree retrieval test.
- Important limitation: BK-tree pruning is data-distribution dependent and can degrade toward linear traversal in pathological cases. This removes the unconditional O(n²) pair loop, but does not yet prove production-scale throughput for 100k+ images.
- Not yet implemented or verified: persistent on-disk index, incremental resume/checkpoint, bounded batch ingestion, parallel hashing, metrics/benchmark suite, and large-corpus memory profiling.
- Validation status: code and tests committed; no GitHub Actions run has been observed for these commits at handoff time. Do not report tests as passing until a run completes.
- Next gate: obtain a successful CI run, then add persistent incremental indexing and benchmark representative random, clustered, and adversarial hash distributions before declaring the duplicate subsystem scalable.

## 15. First Player Card preview vertical slice

- Added `tools/card_seasons/render_player_card_preview.py`, a deterministic Pillow renderer targeting 1200 × 1800 (2:3).
- The renderer uses a real supplied photograph, preserves the complete wide contextual-group image inside the portrait layout (contain, not destructive crop), and creates a darkened blurred photographic backdrop.
- Display data is external JSON at `artwork/candidates/msn-2015-atletico-arm-in-arm-fcbarcelona/card_preview_data.json`.
- The first test layout is labeled MOMENT EDITION / FC BARCELONA and references Lionel Messi, the Barcelona 3–1 Atlético Madrid match and 11 January 2015.
- No OVR, position, attributes, rarity, gameplay values or inventory state are fabricated or rendered.
- The image remains a candidate, not DOC-095 approved. The output is explicitly marked as a prototype and is not a production card.
- Added `tools/card_seasons/tests/test_render_player_card_preview.py` to verify 2:3 output and that source artwork bytes remain unchanged.
- Added a dedicated `card-preview-render` GitHub Actions job: checkout with Git LFS, install Pillow, render the first preview and upload it as artifact `msn-moment-player-card-preview` for 30 days.
- Workflow run 51551297360 was observed in progress at handoff. Preview generation, artifact upload and test results are pending; do not claim a preview is available until the run succeeds and the artifact is confirmed.
- This is a static visual vertical slice, not Unreal runtime integration. It is intentionally early so the owner can review composition, hierarchy, typography and palette before more card variants are produced.

Next visual iteration should gather owner feedback on: artwork panel size, card border treatment, title/name hierarchy, series identity, and whether the contextual group should be framed as a Player Card moment or a special group card.

## 16. First preview rendered and CI verified

- GitHub Actions run: https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51551297360
- Run ID: `51551297360`; overall conclusion: SUCCESS.
- `card-preview-render`: SUCCESS; real Git LFS artwork was checked out and the first 1200 × 1800 PNG was rendered and uploaded.
- `artwork-validator`: SUCCESS; compileall, artwork JSON Schema validation and unit test suite completed successfully, including the new card-preview renderer test.
- `msn-candidate-binary-probe`: SUCCESS; source and 3200px LFS assets were re-verified and existing probe jobs completed.
- Preview artifact: `msn-moment-player-card-preview`, artifact ID `17752418770`, 1,382,488 bytes, retention through 2027-01-23.
- Downloaded and independently inspected preview PNG: 1200 × 1800, RGB, 1,382,989 bytes; SHA-256 `22541c512f2b54055fe9ff72d700dd56ad6fe949ce0f9eb84e9f5ee0bb6d2c56`.
- Visual review confirms all three players remain visible in the contextual-group image; image is contained in the artwork panel rather than destructively cropped.
- This is an initial static layout prototype only. It is not final art direction, not a DOC-095-approved candidate, and not an Unreal runtime card.
- Owner feedback should guide the next iteration before scaling the template to other players/series.

## 17. Messi-led card composition correction and V2 study pipeline

- Owner clarified that the card is an individual Lionel Messi Player Card, not an MSN group card. The iconic MSN celebration is valid contextual-group source material under DOC-095 §1B, but the final composition must make Messi the clear visual subject; Suárez and Neymar may remain as supporting participants in this specific symbolic moment.
- V1 is retained only as a renderer smoke-test artifact. Its equal-weight full-width trio presentation does not satisfy the required player-led composition review and is not approved artwork.
- Candidate A remains an unapproved source candidate. No crop, derivative, approval state, PSCIS mapping or final artwork is inferred from the V1 render.
- Added `tools/card_seasons/render_player_card_study.py`: data-driven normalized focus-box crop, explicit crop validation, 2:3 output, immutable source handling, and compact layout intended to give the player-led artwork more visual weight.
- Added tests for portrait output, source-master immutability and fail-closed invalid focus boxes.
- Added two draft composition data files:
  - `card_preview_messi_context.json`: retains a wider contextual group crop while biasing composition toward Messi.
  - `card_preview_messi_focus.json`: tighter crop biased toward Messi, with the possibility that some of the supporting group is outside the crop.
- Added GitHub Actions job `messi-card-layout-studies` to render both alternatives from the verified 3200px LFS source and upload artifact `messi-player-card-layout-studies-v2`.
- These are crop/layout studies only. They do not replace DOC-095 visual review or DOC-102 QA, and are not approved for production.
- Validation is pending the workflow run triggered by this commit. Do not report the new renderer/tests/previews as passed or available until the run completes and the artifact is downloaded and visually inspected.
- PR #62 remains OPEN / DRAFT / not merged.


## 18. V2 Messi-led layout studies — CI and visual inspection (2026-12-24)

- Corrected the GitHub Actions shell continuation in commit `f5f2cd18e6e360a26eae4df5e6824cf103e8e950`; the previous V2 attempt had failed before invoking the renderer because command arguments were not passed.
- Successful PR workflow run: [51552582491](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51552582491), head SHA `f5f2cd18e6e360a26eae4df5e6824cf103e8e950`.
- All four jobs passed: `artwork-validator`, `msn-candidate-binary-probe`, `card-preview-render`, and `messi-card-layout-studies`.
- V2 artifact: `messi-player-card-layout-studies-v2`, artifact ID `17753927096`, 3,569,612 bytes, retained through 2027-01-23.
- Downloaded and visually inspected both PNG studies (1200 × 1800):
  - `messi-contextual-group.png`: wide contextual framing preserves all three players at similar prominence. Useful as a group-context reference, but too close to an equal-weight trio composition for an individual Messi Player Card.
  - `messi-focal.png`: tighter framing reduces Suárez's prominence and places Messi more centrally in the artwork panel; Neymar remains a prominent supporting player. This is the better of the two current studies, but still does not establish an unequivocal Messi-only visual hierarchy.
- The V2 studies confirm the renderer and artifact pipeline work; they do **not** establish final crop approval. The normalized focus boxes are provisional and must not be treated as manually verified focal metadata.
- Decision: retain both studies as review artifacts; make a third, more Messi-dominant crop/layout iteration before requesting final composition approval. Preserve Neymar/Suárez only as contextual support where they do not compete with Messi.
- Candidate A remains `candidate_not_approved`. No production derivative, DOC-095 approval, DOC-102 QA approval or PSCIS mapping has been created.
- PR #62 remains OPEN / DRAFT / not merged.


## 19. Messi focal crop iterations — V3 rejection and V4 verified layout study (2026-12-24)

- V3 (commit `0fc9d3f4a4fa7f595125942ba9a9744cc2ce3f87`) used `focus_box=[0.42, 0, 1, 1]`. Visual inspection showed ImageOps.fit trimmed the top of both Messi's and Neymar's heads because the selected crop's aspect ratio did not match the artwork panel. **V3 is rejected** and must not be used as a layout baseline.
- V4 correction committed as `f972926f6520fddb22d982ac3d9c0792b48efbc1`.
- Updated focal crop: normalized `focus_box=[0.42, 0, 1, 0.8065]`. The vertical limit preserves the head/upper-body framing while trimming excess lower-frame content; it corrects the V3 aspect-ratio crop failure.
- Successful validation workflow: [run 51553950288](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51553950288). All four jobs passed:
  - `artwork-validator`
  - `msn-candidate-binary-probe`
  - `card-preview-render`
  - `messi-card-layout-studies`
- Both source renditions were fetched again and verified against their expected SHA-256 values from remote Git LFS in this run.
- V4 layout-study artifact (workflow artifact name remains `messi-player-card-layout-studies-v2`): artifact ID `17754419399`, 3,471,290 bytes; SHA-256 digest `538073bfd8ff0f84c3a40fe0c17c0905e8f780de7a94f60b534a0097c3702687`.
- Downloaded V4 artifact and visually inspected `messi-focal.png` (1200 × 1800): Messi is the clear individual card subject, centered and fully visible with head and upper body intact. Neymar remains visible as a supporting participant; Suárez is outside the tighter crop. The separate contextual-group study preserves the full trio for reference. No identity, pose or anatomy was generated or reconstructed.
- V4 visual result is accepted as the **working layout baseline**, not as approved source/crop metadata. The V3 head-cut failure is recorded explicitly to prevent regression.
- Layout decision: this is the strongest Messi-specific composition study so far and can be used as the working layout baseline. It remains a study image, not approved production artwork.
- Candidate A remains `candidate_not_approved`; DOC-095 manual source/crop approval, DOC-102 final asset QA, derivative provenance and PSCIS mapping are still outstanding.
- PR #62 remains OPEN / DRAFT / not merged.


## 20. Handoff — state at 2026-12-24 after V4

### Repository / PR
- Repository: https://github.com/nguyennhk04work-prog/Football-Simulation-Game
- PR #62: https://github.com/nguyennhk04work-prog/Football-Simulation-Game/pull/62
- Branch: `feat/artwork-binary-ingestion-runner-v9`
- Latest verified HEAD: `f972926f6520fddb22d982ac3d9c0792b48efbc1`
- PR remains OPEN / DRAFT / NOT MERGED. Do not merge without owner instruction.

### Current artwork milestone
- Candidate A is the only acquired production-sized binary in this MSN comparison set: FC Barcelona official 3200 × 2000 rendition, stored in Git LFS and remote-fetch verified.
- V4 Messi focal layout study is the current working composition baseline. V3 is explicitly rejected due to clipped heads.
- V4 CI run 51553950288: all four jobs SUCCESS; layout artifact ID `17754419399`.
- V1 remains renderer smoke test; V2 is an earlier comparison; V3 is rejected; V4 is the current layout baseline.
- No final production artwork has been approved. Candidate A remains `candidate_not_approved`.
- No formal DOC-095 source/crop approval, DOC-102 final QA, production derivative with provenance, or PSCIS mapping has been completed.
- No Unreal integration has started.

### Next work — execute in order
1. Review the V4 contextual-group alternative alongside the V4 focal study; retain V4 focal as working baseline unless a clear DOC-095 issue is found.
2. Record a human review decision against DOC-095 §1, §1A, §1B and priority order §2. Do not silently convert a layout study into approved crop metadata.
3. If accepted, create a separate derivative from the immutable 3200px master, record source path, source SHA-256, derivative SHA-256, crop parameters, renderer version and provenance. Do not overwrite either source rendition.
4. Run DOC-102 QA on the actual derivative: subject identity/dominance, authenticity of moment, crop boundaries, head/limb integrity, edge quality if cutout is attempted, and absence of generated/reconstructed content.
5. Only after the above gates pass, update the asset sidecar/status and map it to the existing Player / Season Profile / Card Variant through PSCIS. Do not create a new player identity.
6. Resume the broader automated artwork pipeline: multi-source image discovery, player/moment candidate ranking, duplicate filtering, bounded batch ingestion, persistent incremental index, parallel hashing, checkpoint/resume and benchmark runs at 10k/50k/100k including pathological hash distributions. Current BK-tree work is not yet proof of 100k-scale readiness.
7. Keep the production objective in view: minimize manual handling across hundreds of thousands of season-card artworks. Human review should be reserved for meaningful approval gates, not per-file repetitive acquisition or bookkeeping.

### Important operating constraints
- Follow DOC-095 exactly, including the iconic group-photo exception: teammates may remain in a special historic group moment, but an individual card must visually prioritize its named player.
- Never use generative fill or reconstruction to invent/repair faces, bodies, poses, kits or occluded anatomy.
- Preserve immutable source masters and traceable derivatives.
- Do not claim a candidate is approved, a Getty binary acquired, or scale readiness proven without corresponding evidence.
- Keep PR #62 open and draft unless the owner explicitly requests merge.


## 21. Handoff refresh — latest PR head and post-handoff CI (2026-12-24 16:21 +07)

### Repository state verified after DOC-112 v1.11.0
- Repository: https://github.com/nguyennhk04work-prog/Football-Simulation-Game
- Branch: `feat/artwork-binary-ingestion-runner-v9`
- PR #62: https://github.com/nguyennhk04work-prog/Football-Simulation-Game/pull/62
- Latest PR head at this verification: `51e6ac707e595edf68d7bb585a9dc7aac8b11222`.
- PR state: OPEN / DRAFT / NOT MERGED; mergeable reported true by GitHub.
- The earlier Section 20 head reference `f972926f6520fddb22d982ac3d9c0792b48efbc1` is now superseded by the documentation-refresh commit above.
- DOC-112 v1.11.0 was fetched from the branch and confirmed to contain Sections 19–20, including the V3 rejection and V4 working-layout decision.

### Latest CI verification on the current PR head
- Workflow run: https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51554443403
- Run ID: `51554443403`; run number 196; conclusion: SUCCESS.
- Head SHA: `51e6ac707e595edf68d7bb585a9dc7aac8b11222`.
- All four jobs passed:
  - `artwork-validator`
  - `msn-candidate-binary-probe`
  - `card-preview-render`
  - `messi-card-layout-studies`
- The binary probe re-downloaded and verified both official FC Barcelona LFS renditions from the remote branch; checksum checks passed.
- Artifact `messi-player-card-layout-studies-v2`: ID `17754177942`, 3,471,290 bytes, SHA-256 digest `ea55717c938a52ffb7675d297c032d699fea033ac5d4bef06b7ec5b555e6e178`, retention through 2027-01-23.
- The artifact was downloaded and `messi-focal.png` visually inspected again. Messi remains the clear individual subject; his head and upper body are intact, Neymar remains a supporting participant, and Suárez is outside the tighter focal crop. This reproduces the V4 working composition on the latest PR head.
- Separate contextual-group study remains available for reference; it is not the selected individual-card composition.
- Latest first-preview artifact: `msn-moment-player-card-preview`, ID `17754828749`, 1,382,488 bytes, SHA-256 digest `b109f4c104d6d8e5f451d1d896573e079b6255db4103493929158391c1d6892a`.
- Getty public-preview comparison artifact: ID `17754622148`; no claim of a newly acquired Getty full-resolution binary is made.

### Current decision and outstanding gates
- V4 remains the working layout baseline; V3 remains rejected due to head clipping.
- Candidate A remains `candidate_not_approved`. The successful latest CI and repeated visual inspection do not constitute owner approval.
- Still outstanding: explicit DOC-095 human source/crop approval, creation of a separate traceable derivative from the immutable 3200px master, DOC-102 QA on that derivative, and PSCIS mapping to the existing player/season/card variant.
- No generated/reconstructed player imagery has been used.
- No Unreal integration has started.
- The duplicate detector's BK-tree implementation is still not proven ready for 100k+ image corpora; persistent indexing, incremental resume, bounded ingestion, parallel hashing and representative benchmarks remain future work.

### Handoff operating instructions
1. Continue from PR #62 at head `51e6ac707e595edf68d7bb585a9dc7aac8b11222`; do not merge without explicit owner instruction.
2. Treat the latest V4 focal study as the composition reference, not as approved production artwork or final crop metadata.
3. Do not redo V1–V4 exploration unless a concrete DOC-095 issue is found. Move to the actual derivative/provenance and QA gates.
4. Keep source masters immutable and record both source and derivative checksums.
5. After the artwork approval gates, return to the automated discovery/ingestion pipeline with the scale target of hundreds of thousands of images. Do not claim scalability until benchmark evidence exists.
6. PR description currently still contains an older DOC-112 v1.7.0 summary; synchronize its description before any review request, while preserving OPEN / DRAFT status.
