# DỰ ÁN HỒI SINH – FOOTBALL SIMULATION GAME
# BẢN BÀN GIAO KỸ THUẬT ĐẦY ĐỦ
## ARTWORK AUTOMATION PIPELINE – PLAYER CARD BATCH
**Ngày:** 24/12/2026

---

## 1. MỤC TIÊU DỰ ÁN

Xây dựng pipeline tự động hóa sản xuất hàng trăm nghìn ảnh mùa thẻ, không phải quy trình tạo thủ công từng ảnh.

Pipeline đích phải bao gồm:
1. Source discovery từ nguồn ảnh công khai, ưu tiên nguồn chính thức.
2. Binary acquisition và xác minh file ảnh.
3. Identity/event verification.
4. Phân loại cầu thủ, CLB, trận đấu, mùa giải, sự kiện và taxonomy mùa thẻ.
5. Subject detection, crop/focal selection, background removal khi phù hợp.
6. Template selection và card rendering.
7. Quality assurance, manual-review routing.
8. Asset registry, provenance, checksum, versioning.
9. Batch orchestration, queue/worker, retry, checkpoint, resume, idempotency.
10. Scale tests và throughput/cost reporting.

Không được đánh đổi độ chính xác danh tính/khoảnh khắc để lấy số lượng. Tự động hóa không đồng nghĩa tự động phê duyệt ảnh không chắc chắn.

## 2. REPOSITORY / PR

- Repository: https://github.com/nguyennhk04work-prog/Football-Simulation-Game
- PR #63: https://github.com/nguyennhk04work-prog/Football-Simulation-Game/pull/63
- Branch: `feat/player-card-batch-preview-v1`
- Base: `feat/artwork-binary-ingestion-runner-v9`
- Base commit: `cf9a086412365cfe35e90115980e0c07bde8c650`
- PR #63 status at latest check: OPEN / DRAFT / NOT MERGED.
- Latest branch commit at this handoff: `253dfe66c42f09aeb9830fc86c8a525df9560100`.
- Latest commit message: `Fix batch renderer layout test iteration`.
- Do not merge without explicit user instruction.

## 3. CI – VERIFIED FACTS

Previous CI run on PR #63 head `3c72ba69b44ba8ab251a397aa86c385b99c3a4db`:
- Run ID: `51555879620`
- Conclusion: FAILURE.
- 82 tests ran: 81 passed, 1 errored.
- Failing test: `test_all_ten_layouts_render_portrait_and_preserve_source`.
- Root cause: test attempted `for layout, palette in RENDERER.LAYOUTS` although `LAYOUTS` is a dictionary keyed by layout names, causing `ValueError: too many values to unpack (expected 2)`.
- The artwork-validator job failed; dependent MSN binary probe, card preview render, and Messi layout jobs were skipped.
- Failure log job ID: `159338908439`.
- Diagnostics artifact ID: `17756015326`.

Fix committed:
- Commit: `253dfe66c42f09aeb9830fc86c8a525df9560100`.
- File changed: `tools/card_seasons/tests/test_render_player_card_batch.py`.
- Test now iterates the ten layout keys, selects palette keys by index, and asserts ten layouts exist and sufficient palettes are available.
- CI for the fix commit: NOT YET OBSERVED at handoff time. Do not claim pass until a new Actions run completes successfully.

## 4. CURRENT PR DELIVERABLES

### 4.1 Renderer
File: `tools/card_seasons/render_player_card_batch.py`
- Data-driven renderer for 1200×1800 PNG card layout studies.
- Ten layouts: hero, editorial, minimal, frame, immersive, classic, stateless, cinematic, poster, gallery.
- Ten palettes.
- Requires player identity; rejects unknown layout/palette.
- Does not fabricate OVR, attributes, position, rarity, or season taxonomy.
- Uses supplied real photo; does not generate or reconstruct player identity/artwork.
- It is a layout-study renderer, not yet a production template engine.

### 4.2 Unit tests
File: `tools/card_seasons/tests/test_render_player_card_batch.py`
- Tests all ten layouts.
- Checks output size and PNG format.
- Checks source master bytes are unchanged.
- Checks invalid layout and missing identity fail closed.
- Earlier test iteration bug fixed in commit `253dfe66...`; rerun pending.

### 4.3 Batch manifest
File: `artwork/batches/player-card-batch-001/batch_manifest.json`
- Ten player slots.
- Ten layout/palette pairings.
- Requires player name, artwork source, source URL and event label.
- Candidate approval gate is explicit.
- No ten verified player photos have been populated yet.

## 5. ARTWORK RULES – DOC-095

- Real photographs only; verify correct player and real moment.
- Prefer half/full-body; avoid portrait closeups.
- Cropping, cutout, background removal, brightness/color and background effects allowed.
- Never alter identity, anatomy, real pose/moment, clothing or reconstruct occluded regions.
- Normally one primary subject. Iconic group photos (e.g. MSN Big Time) may retain teammates if target player is visually dominant and others are contextual support.
- Isolated cutouts require real alpha transparency, clean edges, no leftover background and no lost anatomy.
- If overlap prevents clean extraction, reject or route to manual review.
- Preserve immutable source master; derivatives require source backlink and checksum.
- `approved_for_prototype` only after required manual visual QA.
- Priority: correct player/moment > iconic photo > pose > aesthetics.

## 6. VERIFIED EXISTING ASSET

Candidate ID: `msn-2015-atletico-arm-in-arm-fcbarcelona`
Folder: `artwork/candidates/msn-2015-atletico-arm-in-arm-fcbarcelona/`

- 1200px JPEG RGB, 1200×750, 135,223 bytes.
- SHA256: `77a66aa656a0dcc5d6dffd17b549d1ce520f1555c1f1d3aef032de7fdb2cd6ba`.
- 3200px JPEG RGB, 3200×2000, 768,117 bytes.
- SHA256: `9fde69ea20aa903ef4f4370d67761753a043f67f35768cf95fe7efaab13df8b2`.
- Official FC Barcelona source: https://www.fcbarcelona.com/en/football/first-team/noticies/1103799/surez-neymar-and-messi-in-an-iconic-photograph
- Shows Suárez, Neymar and Messi celebrating after Messi's goal vs Atlético Madrid, 11 January 2015.
- 3200px is an official resized distribution image, not camera original.
- Status remains `candidate_not_approved`. Do not promote automatically.

Messi layout study artifacts from earlier CI:
- Artifact `17754177942`, digest `ea55717c938a52ffb7675d297c032d699fea033ac5d4bef06b7ec5b555e6e178`.
- Artifact `17754828749`, digest `b109f4c104d6d8e5f451d1d896573e079b6255db4103493929158391c1d6892a`.
- These are layout studies, not approved production art.

## 7. PIPELINE CAPABILITIES ALREADY PRESENT IN BASE PR #62

PR #62: https://github.com/nguyennhk04work-prog/Football-Simulation-Game/pull/62
- Branch: `feat/artwork-binary-ingestion-runner-v9`.
- At previous handoff: OPEN / DRAFT / NOT MERGED; base HEAD `cf9a086412365cfe35e90115980e0c07bde8c650`.
- Earlier CI run `51554443403` passed jobs: artwork-validator, msn-candidate-binary-probe, card-preview-render, messi-card-layout-studies (on code-equivalent prior commit, not proof of latest docs-only commit).
- Existing test modules visible in PR #63 validation run include discovery, batch discovery/resume, source register, rendition generation, duplicate scanning, candidate ranking, quality analysis, mask benchmark, processing, schema/asset validation, and pipeline orchestration. Reuse and integrate these; do not duplicate them.

DOC-112:
`docs/DOC-112_ARTWORK_BINARY_INGESTION_HANDOFF_V9.md`
Previously reported version v1.12.0.

## 8. OUTSTANDING WORK – ORDERED BY DEPENDENCY

1. Verify a new CI run for commit `253dfe66...`; fix any further failures in the same PR.
2. Read actual card-season taxonomy and source rules from repository. Do not invent season names.
3. Inspect and reuse existing discovery/batch/resume/binary ingestion tools from PR #62.
4. Integrate a single end-to-end manifest contract: query/target -> candidate -> binary master -> verified metadata -> derivative -> template -> render -> QA -> registry.
5. Complete ten real, independently sourced player assets. Do not use search thumbnails as master binaries. Record source URL, source/credit, event/date, dimensions, format, checksum and retrieval provenance.
6. Verify identity and event. Reject duplicates, inaccessible files, ambiguous identity and wrong moments; continue discovery automatically.
7. Render ten previews with ten layout variants, collect artifacts, inspect outputs, and keep all unapproved assets as candidates.
8. Add durable orchestration features: per-asset state machine, checkpoint, resume, idempotency keyed by source+metadata+processor/template versions, bounded concurrency, retry/backoff, dead-letter handling, structured logs, cancellation and resource limits.
9. Add scale tests at 100, 1,000, 10,000; report throughput, failure rate, manual-review rate, storage and cost before claiming capacity for 100,000+.
10. Keep PRs draft until quality and validation evidence support readiness. Never merge automatically.

## 9. ACCEPTANCE CRITERIA FOR 100K+ SCALE

- Reproducible manifest input and immutable source masters.
- Asset-level state and checkpoint after each stage.
- Resume after process/runner interruption without losing completed work.
- Idempotent acquisition and rendering; no repeat work when inputs/versions are unchanged.
- Parallel workers with bounded concurrency and storage/resource budgets.
- Retry/backoff and dead-letter/manual-review queues.
- Duplicate detection by exact checksum and perceptual similarity.
- Versioned model, processing configuration, fonts, templates and renderer.
- Full provenance and output lineage.
- Automated technical QA plus human approval gates for identity/event/artwork.
- Metrics: throughput, latency, pass/fail/manual-review ratio, retries, cost and storage.
- Deterministic or explicitly versioned rendering so outputs can be reproduced.

## 10. USER WORKING AGREEMENT

- User says “kê” to continue; continue implementation without re-asking established requirements.
- Do not ask user to manually find photos.
- Do not report trivial steps as milestones.
- Do not claim a test, preview, binary acquisition, approval or scale capacity without evidence.
- Do not merge PRs without explicit instruction.
- After every substantial milestone, provide the COMPLETE handoff text in the chat, not only a GitHub link.
- Handoff must include repo, PR, branch, exact commit, CI status, changed files, deliverables, tests, artifact IDs, completed/pending work, rules and next execution step.

## 11. EXACT STATUS AT THIS HANDOFF

| Item | Status |
|---|---|
| DOC-095 artwork rules | Existing |
| PR #62 ingestion/discovery foundation | Existing; integrate and extend |
| MSN photo candidate | Acquired; not approved |
| Messi layout studies | Existing; not production-approved |
| PR #63 generic batch renderer | Added |
| Ten layout variants/palettes | Added |
| Ten-slot manifest | Added |
| PR #63 CI at commit 3c72ba69 | Failed: 81 passed, 1 test error |
| Test fix commit 253dfe66 | Committed; CI rerun pending |
| Ten verified player binaries | Not acquired |
| Ten real previews | Not rendered |
| End-to-end automated pipeline | Not complete |
| Scale tests 100–100,000 | Not run |

**Next concrete execution:** verify CI for `253dfe66...`; then integrate the existing discovery + batch-resume + binary-ingestion modules from PR #62 into one end-to-end player-card batch path. Do not create another planning-only milestone.
