# DỰ ÁN HỒI SINH – FOOTBALL SIMULATION GAME
# BẢN BÀN GIAO KỸ THUẬT ĐẦY ĐỦ
## ARTWORK AUTOMATION PIPELINE – PERSISTENT REGISTRY MILESTONE
**Ngày:** 24/12/2026
**Phạm vi:** PR #63, tiếp tục từ PR #62 và chuỗi artwork automation V4–V9.

---

## 1. MỤC TIÊU KHÔNG THAY ĐỔI

Xây dựng pipeline tự động hóa có thể quản lý và sản xuất hàng trăm nghìn ảnh mùa thẻ cầu thủ. Không dừng ở một renderer, một batch 10 ảnh hoặc script chạy tuần tự.

Pipeline cuối cùng phải điều phối:
1. Source discovery.
2. Binary acquisition và xác minh file.
3. Player identity / event verification.
4. Taxonomy mapping.
5. Subject detection, crop, segmentation và background removal.
6. Quality diagnostics.
7. Rendition generation.
8. Template selection và card rendering.
9. QA + manual-review routing.
10. Asset registry, provenance và version history.
11. Durable queue, workers, retry, checkpoint, resume, idempotency.
12. Metrics, throughput benchmark và scale validation.

Tự động hóa không có nghĩa tự động duyệt ảnh. Identity/event không chắc chắn phải chuyển manual review. Không được hy sinh độ chính xác để tăng số lượng.

---

## 2. REPOSITORY / BRANCH / PR

Repository:
https://github.com/nguyennhk04work-prog/Football-Simulation-Game

PR #63:
https://github.com/nguyennhk04work-prog/Football-Simulation-Game/pull/63

Branch:
`feat/player-card-batch-preview-v1`

Base:
`feat/artwork-binary-ingestion-runner-v9`

Base SHA:
`cf9a086412365cfe35e90115980e0c07bde8c650`

Latest verified HEAD:
`694ec0a14638b05df18a37e36433a2e46eb33edb`

PR #63:
- OPEN.
- DRAFT.
- NOT MERGED.
- Mergeable at last PR metadata check.
- Do not merge without explicit user instruction.

PR #62:
https://github.com/nguyennhk04work-prog/Football-Simulation-Game/pull/62
Branch `feat/artwork-binary-ingestion-runner-v9`
OPEN / DRAFT / NOT MERGED at previous check.

---

## 3. PR #63 – FILES CHANGED IN THIS MILESTONE

New:
- `tools/card_seasons/artwork_pipeline_registry.py`
- `tools/card_seasons/tests/test_artwork_pipeline_registry.py`

Updated:
- `tools/card_seasons/README.md`
- `.github/workflows/card-seasons-artwork.yml`

Earlier PR #63 files retained:
- `tools/card_seasons/render_player_card_batch.py`
- `tools/card_seasons/tests/test_render_player_card_batch.py`
- `artwork/batches/player-card-batch-001/batch_manifest.json`
- `docs/HANDOFF_PLAYER_CARD_BATCH_PREVIEW_2026-12-24.md`

---

## 4. PERSISTENT REGISTRY / WORK QUEUE ADDED

Module:
`tools/card_seasons/artwork_pipeline_registry.py`

Backend:
SQLite, Python standard library.

Implemented:
- WAL journal mode.
- FULL synchronous durability.
- Foreign-key enforcement and busy timeout.
- Persistent asset registry.
- Unique source SHA-256 constraint.
- Asset ID cannot silently switch to a different source binary.
- Deterministic UUID5 job IDs.
- Idempotent job enqueue keyed by asset + stage + input fingerprint.
- Atomic worker claim using BEGIN IMMEDIATE.
- Worker lease owner and expiry.
- Expired lease recovery.
- Retry with delay/backoff.
- Max-attempt limit and terminal failure.
- Worker ownership enforcement on completion.
- Output JSON and error persistence.
- Status summary.

API:
- `initialize(database)`
- `register_asset(database, asset_id, source_sha256, metadata)`
- `enqueue_job(database, asset_id, stage, input_fingerprint, max_attempts=5)`
- `claim_job(database, worker_id, lease_seconds=300, now=None)`
- `recover_expired_leases(database, now=None)`
- `finish_job(database, job_id, worker_id, status, ...)`
- `summary(database)`

CLI:
```bash
python tools/card_seasons/artwork_pipeline_registry.py \
  --db ./artwork_assets/registry.sqlite3 init

python tools/card_seasons/artwork_pipeline_registry.py \
  --db ./artwork_assets/registry.sqlite3 status
```

Critical limitation:
This is the first durable orchestration primitive, not yet a full multi-host queue or end-to-end worker system. It does not download photos, verify player identity, segment images, select taxonomy or render cards by itself. Existing modules must be wired to these stage jobs.

Fingerprint rule:
The input fingerprint must include immutable source checksum and all processing/model/template/font/config versions that can affect output. If any dependency changes, enqueue a new job fingerprint rather than silently reusing an old output.

Scale boundary:
SQLite WAL is a single-host starting point. Multi-host worker scaling requires load tests; migrate the same job/asset contracts to a server database/durable queue if SQLite writer contention or operational requirements demand it. Do not claim 100k throughput without benchmark evidence.

---

## 5. REGISTRY TESTS

Test file:
`tools/card_seasons/tests/test_artwork_pipeline_registry.py`

Seven tests:
1. Asset registration idempotency and checksum uniqueness.
2. Same asset ID cannot change source checksum.
3. Job enqueue idempotency and exclusive claim.
4. Expired worker lease recovery and retry.
5. Retry backoff and attempt limit.
6. Only lease owner may finish a job.
7. Registry does not automatically promote review status.

A first CI run exposed three test-fixture clock errors: tests supplied synthetic timestamps earlier than enqueue's persisted wall-clock timestamp. The production queue was not the cause. Tests were corrected to use a base timestamp later than enqueue time.

---

## 6. CI – EXACT VERIFIED RESULT

Latest HEAD:
`694ec0a14638b05df18a37e36433a2e46eb33edb`

GitHub Actions workflow:
Card Seasons Artwork Validation

Run:
`51557063808`

Run URL:
https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51557063808

Final job conclusions:
- artwork-validator: SUCCESS.
- card-preview-render: SUCCESS.
- messi-card-layout-studies: SUCCESS.
- msn-candidate-binary-probe: SKIPPED intentionally.

Validator job:
- Python compileall: PASS.
- Artwork JSON Schema validation: PASS.
- Unit tests: 89 tests, SUCCESS.
- New registry tests: 7/7 PASS.

Artifacts:
1. `card-seasons-artwork-test-diagnostics`
   - ID: `17756112835`
   - Size: 2,806 bytes.
   - SHA-256 digest: `7b48dc653def0a0b08cf955fbc6ca8fa4807cf52783983ef6ab55644b8845f70`
   - Retention through 31/12/2026.

2. `messi-player-card-layout-studies-v2`
   - ID: `17755704982`
   - Size: 3,471,290 bytes.
   - SHA-256 digest: `1a3e7008d2e4781eb94446d947fe6efd163bf4695a0d9c7957a6e62bdcf979c4`
   - Contains contextual and focal Messi layout studies.

3. `msn-moment-player-card-preview`
   - ID: `17755029007`
   - Size: 1,382,488 bytes.
   - SHA-256 digest: `aecd556b865dc5f95327c70fc92914b047a7f303a0869a750da15d7e9fac4db6`

Workflow correction:
- The original workflow restricted preview render jobs to the V9 ingestion branch, causing them to be skipped on PR #63.
- Conditions were updated so `card-preview-render` and `messi-card-layout-studies` run on both V9 and the player-card batch branch.
- The binary ingestion probe remains restricted to V9 to avoid re-running/pushing the candidate-ingestion process from the downstream batch PR.
- Latest run proves both preview jobs now execute and succeed on PR #63.

---

## 7. EXISTING PIPELINE FOUNDATION – DO NOT REBUILD

The artwork PR stack contains these modules:

PR #56 – V4:
- `discover_artwork.py`
- `rank_artwork_candidates.py`
- `build_artwork_contact_sheet.py`
- `benchmark_artwork_masks.py`
- DOC-106 / DOC-107.
- Candidate ranking and mask benchmark are diagnostic/review aids, not identity approval.

PR #57 – V5:
- `run_artwork_pipeline.py`
- One-command candidate-library orchestration.
- Wikimedia Commons and optional Openverse discovery.
- Candidate staging, contact sheet, catalog and report.
- DOC-108.
- All assets remain candidates.

PR #58 – V6:
- `analyze_artwork_quality.py`
- `generate_artwork_renditions.py`
- Quality diagnostics and alpha-safe renditions.
- DOC-109.
- Quality warnings are heuristic, not identity/anatomy approval.

PR #59 – V7:
- `discover_artwork_batch.py`
- `build_artwork_source_register.py`
- Incremental checkpoint, resume, delay/rate limit and per-target failure isolation.
- Provenance register.
- DOC-110.
- CI was reported as run #51543172292, 75/75 tests PASS in PR description.
- Real-photo library population remains pending.

PR #62 – V9:
- Binary ingestion and Git LFS bridge.
- Candidate MSN binary renditions, SHA-256 and remote retrieval verification.
- Duplicate scanner.
- Preview/layout studies.
- DOC-112.
- Earlier full CI run #51554443403 passed four jobs on code-equivalent prior commit; do not conflate that with latest PR #62 HEAD.

PR #63:
- Generic ten-layout batch renderer.
- Ten player-slot manifest.
- Persistent SQLite registry/work queue primitive added in this milestone.

PR #55:
- Separate artwork discovery-quality V3 branch.
- Do not assume it is included in PR #63 without checking dependency/merge ancestry.

PR #56–59, #62 and #63 are a stacked development line; keep base/head dependencies intact. No automatic merge.

---

## 8. ARTWORK STANDARD – DOC-095

Must follow:
- Real photographs only.
- Verify player and moment.
- Prefer half/full body; avoid tight headshots.
- Crop, cutout, background removal, color/brightness and non-distorting effects allowed.
- Never alter identity, anatomy, real pose/moment, kit or reconstruct occluded regions.
- Normally one main subject.
- Iconic group exception: teammates may remain when target player is visually dominant and others provide context.
- Isolated cutout requires actual transparent alpha, clean edges, no background residue and no lost anatomy.
- Overlapping subjects that cannot be cleanly separated go to manual review/reject.
- Immutable source master.
- Derivatives linked to source with checksum and provenance.
- No automatic approval from technical validators.
- `approved_for_prototype` requires manual visual QA.
- Priority: correct identity/moment > iconic image > pose > aesthetics.

---

## 9. VERIFIED MSN CANDIDATE

Candidate ID:
`msn-2015-atletico-arm-in-arm-fcbarcelona`

Source:
https://www.fcbarcelona.com/en/football/first-team/noticies/1103799/surez-neymar-and-messi-in-an-iconic-photograph

Event:
Barcelona 3–1 Atlético Madrid, 11 January 2015.

Players:
Suárez, Neymar, Messi.

1200px:
- JPEG RGB, 1200×750, 135,223 bytes.
- SHA-256: `77a66aa656a0dcc5d6dffd17b549d1ce520f1555c1f1d3aef032de7fdb2cd6ba`.

3200px:
- JPEG RGB, 3200×2000, 768,117 bytes.
- SHA-256: `9fde69ea20aa903ef4f4370d67761753a043f67f35768cf95fe7efaab13df8b2`.
- Official resized distribution rendition, not verified camera original.

Status remains:
`candidate_not_approved`.

Do not promote without DOC-095 review.

---

## 10. WHAT IS STILL NOT COMPLETE

- Persistent registry exists but is not yet wired into every existing pipeline stage.
- No distributed multi-host worker service.
- No measured SQLite concurrency/100k workload.
- No full end-to-end contract connecting target -> discovery -> binary -> verify -> processing -> rendition -> taxonomy/template -> render -> QA -> registry.
- No proven automated player identity and historical-event verification. Search relevance is not identity proof.
- No live batch of ten verified independent player photographs.
- No ten-player final preview batch.
- No verified production template/season taxonomy mapping for every card family.
- No scale benchmark at 100, 1,000, 10,000 or 100,000 assets.
- No cost/throughput/storage report.
- No production deployment or Unreal integration.

Do not describe the pipeline as complete or scale-ready yet.

---

## 11. NEXT IMPLEMENTATION ORDER

1. Wire the new registry to the existing V7 batch discovery and V9 binary acquisition stages.
2. Define one versioned job contract and state transitions per asset/stage.
3. Ensure a worker can safely claim, heartbeat/renew, complete, retry, or route a job to manual review. Add lease renewal before long-running processing.
4. Connect source checksum + metadata + model/processor/template version into stable fingerprints.
5. Make the pipeline resumable after runner/process termination; avoid duplicate binary downloads and rerenders.
6. Add a bounded local worker runner first; only then decide whether a remote queue/server database is necessary.
7. Add end-to-end tests using fixtures and mocked source providers.
8. Run real discovery for ten distinct players, acquire full binaries, verify metadata and render ten real previews.
9. Add representative real-photo segmentation benchmark and DOC-095 visual review.
10. Run 100/1k/10k scale tests, then 100k only after throughput/resource measurements.

Do not create another planning-only milestone. Continue implementing the next dependency.

---

## 12. USER WORKING AGREEMENT

- User says “kê” to continue; continue without re-asking settled requirements.
- Do not ask the user to find or upload player photos.
- Do not report trivial actions as milestones.
- Do not invent metadata, season taxonomy, OVR, attributes, player positions or rarity.
- Do not claim tests pass unless exact-head CI proves it.
- Do not claim images are approved without manual DOC-095 review.
- Do not claim 100k capacity without measured scale results.
- Do not merge PRs without explicit user instruction.
- After every substantial milestone, provide the complete handoff text in chat, not merely a GitHub link.

---

## 13. EXACT CURRENT STATUS

| Item | Status |
|---|---|
| PR #63 | OPEN / DRAFT / NOT MERGED |
| Branch | feat/player-card-batch-preview-v1 |
| HEAD | 694ec0a14638b05df18a37e36433a2e46eb33edb |
| CI run #51557063808 | SUCCESS: 3 jobs; binary probe intentionally skipped |
| Unit tests | 89/89 PASS |
| New SQLite registry | Implemented and tested |
| Preview jobs on PR #63 | Enabled and successful |
| MSN source candidate | Acquired, candidate_not_approved |
| Ten independent player assets | Not yet acquired |
| Ten real player previews | Not yet rendered |
| End-to-end registry integration | Pending |
| 100k scale benchmark | Pending |

**NEXT ACTION:** integrate the persistent registry with the existing discovery/resume/binary acquisition stages, then run the first complete ten-player asset batch. Keep the pipeline candidate-only until identity/event and DOC-095 review gates are satisfied.


---

## 14. ADDENDUM – DISCOVERY-TO-REGISTRY INTAKE (24/12/2026)

This addendum supersedes the earlier pending statement for registry intake integration.

New files:
- `tools/card_seasons/register_discovered_candidates.py`
- `tools/card_seasons/tests/test_register_discovered_candidates.py`

Integration behavior:
- Reads the resumable batch discovery report produced by V7.
- Enumerates staged candidate sidecars.
- Enforces metadata and source paths remain inside the configured asset root.
- Verifies sidecar asset ID matches the discovery report.
- Recomputes SHA-256 from the actual downloaded source binary.
- Rejects missing binary, checksum mismatch, path traversal and non-candidate/approved status.
- Registers each valid source master in the persistent SQLite registry.
- Enqueues only `candidate_intake_validation` and `identity_event_manual_review`.
- Does not enqueue production rendering and does not grant approval.

CLI:
```bash
python tools/card_seasons/register_discovered_candidates.py \
  --asset-root ./artwork_assets \
  --db ./artwork_assets/registry.sqlite3 \
  --report ./artwork_assets/batch_discovery_report.json
```

Four additional tests:
- Valid binary registers and enqueues the two safe initial stages only.
- Tampered binary checksum is rejected.
- Path escape is rejected.
- Already-approved sidecar is rejected by discovery intake.

Exact code/workflow commit validated:
`0dfa150396d4dc09d8b9592822c41444f68e9304`

CI run:
`51557394600`
https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51557394600

Final results:
- artwork-validator: SUCCESS.
- card-preview-render: SUCCESS.
- messi-card-layout-studies: SUCCESS.
- msn-candidate-binary-probe: SKIPPED intentionally.
- Unit tests: 93/93 PASS.
- compileall: PASS.
- artwork JSON Schema: PASS.

Artifacts from run #51557394600:
- Diagnostics ID `17756292932`, SHA-256 `7aa49b59388b22942018d214baa378a82e7190eba04927ca2036987393e04bb6`.
- Messi layout studies ID `17756007127`, SHA-256 `0e7f204d95bc67685df20e5ed0db5b99f1c922c01b17af93d8f38faa35fce1cb`.
- MSN preview ID `17754494747`, SHA-256 `9a132b4c746bb204e7131d60b9d26a0823058f28e4730bb61f94a5a3732bf02f`.

Latest code/workflow HEAD at validation:
`0dfa150396d4dc09d8b9592822c41444f68e9304`.

Latest handoff document commit:
`b45f4f8193b6566ba0a3a87330e356fadf20a74f`.

PR #63 remains OPEN / DRAFT / NOT MERGED.

Updated remaining work:
1. Add lease renewal/heartbeat for long-running worker stages.
2. Add a bounded worker runner that claims jobs and dispatches existing technical validation/quality/rendition tasks.
3. Add explicit human review completion/audit contract; never infer identity/event approval from discovery score.
4. After human identity/event acceptance, enqueue versioned processing/rendition/render jobs with fingerprints covering source checksum and processor/model/template versions.
5. Integrate the taxonomy/template mapping from the actual repository source of truth.
6. Populate and visually review ten independent real player assets; current MSN asset is only one candidate.
7. Add real-photo mask benchmark data and DOC-095 visual review.
8. Benchmark SQLite and pipeline at 100/1k/10k, then 100k only with measured throughput/resource limits.

Important boundary:
The discovery-to-registry intake is now integrated and CI-tested, but the end-to-end production pipeline is still incomplete. The adapter creates safe initial jobs; it does not yet run workers or verify player identity/moment. No 10-player preview batch or 100k scale claim is made.


---

## 15. ADDENDUM – BOUNDED WORKER + LEASE RENEWAL (24/12/2026)

New files:
- `tools/card_seasons/run_artwork_registry_worker.py`
- `tools/card_seasons/tests/test_artwork_registry_worker.py`

Updated:
- `tools/card_seasons/artwork_pipeline_registry.py`: `renew_lease(...)`.
- `tools/card_seasons/tests/test_artwork_pipeline_registry.py`: lease renewal ownership/expiry test.
- `tools/card_seasons/README.md`: bounded worker usage.

Worker behavior:
- Claims jobs transactionally from the SQLite queue.
- `candidate_intake_validation`: verifies asset-root path containment, recomputes source SHA-256, performs full image decode and compares dimensions against sidecar metadata. Technical success completes only the intake job; it does not approve the asset.
- `identity_event_manual_review`: moves the job to `manual_review` with an explicit checklist for player identity, team, match/event, exact moment and DOC-095 review. It does not claim to perform those checks.
- Unknown stages fail closed.
- CLI is bounded by `--max-jobs`; workers can run as separate local processes.
- Lease renewal is available for future long-running stage handlers and rejects expired or non-owner renewals.

Worker CLI:
```bash
python tools/card_seasons/run_artwork_registry_worker.py \
  --db ./artwork_assets/registry.sqlite3 \
  --asset-root ./artwork_assets \
  --worker-id local-worker-01 \
  --max-jobs 100 \
  --idle-sleep 2
```

New worker tests:
- Valid image technical intake completes with approvalGranted=false.
- Binary tampering is rejected.
- Identity/event stage is routed to manual_review, not auto-approved.
- Registry lease renewal succeeds only for its current unexpired owner.

Exact code commit validated:
`9bcc63fc3fc2c8070557c4e7faca2b168487dc2d`

CI run:
`51557656237`
https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51557656237

Results:
- artwork-validator: SUCCESS.
- card-preview-render: SUCCESS.
- messi-card-layout-studies: SUCCESS.
- msn-candidate-binary-probe: SKIPPED intentionally.
- compileall: PASS.
- artwork JSON Schema: PASS.
- unit tests: 97/97 PASS.

Artifacts:
- MSN preview ID `17756790548`, SHA-256 `9cda68921d51e8127c87bf1d27361c0a4c7a433f8eeeacb442511ca572df2f9c`.
- Test diagnostics ID `17755063711`, SHA-256 `24ef04fc776e6db5e02d248e5e00498e79622d72f05a9c6c5d9f524ad05a3e5d`.
- Messi layout studies ID `17754749558`, SHA-256 `d8bb1a0fab52221e9e14816c9d4c36018100fe847861c4512d46297f1ccd2dc3`.

Latest code HEAD validated:
`9bcc63fc3fc2c8070557c4e7faca2b168487dc2d`.

Documentation-only README commit after that validation:
`2576041a968ffdc7797cb5a55651d05f48c0c83c`.

This does not yet prove large-batch throughput. The worker supports only the two safe initial stages; image processing, segmentation, rendition generation, template mapping, card rendering and QA still need worker handlers and dependency gates. There is no live ten-player batch yet.


---

## 16. ADDENDUM – QUALITY DIAGNOSTICS WORKER STAGE (24/12/2026)

Integrated existing `analyze_artwork_quality.py` into the bounded registry worker.

Updated:
- `tools/card_seasons/run_artwork_registry_worker.py`
- `tools/card_seasons/register_discovered_candidates.py`
- `tools/card_seasons/tests/test_artwork_registry_worker.py`
- `tools/card_seasons/tests/test_register_discovered_candidates.py`
- `tools/card_seasons/README.md`

Behavior:
- Discovery intake now enqueues three jobs per valid source candidate:
  1. `candidate_intake_validation`
  2. `quality_diagnostics`
  3. `identity_event_manual_review`
- `quality_diagnostics` rechecks the source checksum, runs the existing deterministic photographic metrics, and stores the report as the job output.
- The report records dimensions, brightness, contrast, edge detail, saturation, near-black/near-white ratios and transparency observations.
- It explicitly preserves `reviewRequired=true`, `identityVerified=false`, `momentVerified=false`, and `approvalGranted=false`.
- Quality metrics are heuristic; they are not subject detection, player identity, exact-moment verification, cutout QA or approval.
- The stage does not yet select crop/focal point, segment a player, generate renditions or render cards.

New regression coverage:
- Valid candidate intake now expects all three initial jobs.
- Quality diagnostics worker returns dimensions/metrics and does not approve.
- Existing binary tamper and manual review routing tests remain.

A first CI attempt exposed literal escaped newline characters in the two edited Python files. Those syntax errors were fixed; the final exact-head CI below is green.

Exact final code commit:
`12c413ac517c6d9f91de9ec0552f6f2a28adfd5e`

GitHub Actions run:
`51558317222`
https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51558317222

Results:
- artwork-validator: SUCCESS.
- Python compileall: PASS.
- Artwork JSON Schema: PASS.
- Unit tests: 98/98 PASS.
- card-preview-render: SUCCESS.
- messi-card-layout-studies: SUCCESS.
- msn-candidate-binary-probe: SKIPPED intentionally.

Artifacts:
- Test diagnostics: ID `17756737385`, SHA-256 `3965eaef027f1b29330728ed820d585528e2f037ed098513d1d24a2525808c30`.
- Messi studies: ID `17755888446`, SHA-256 `e54ee6cf1b83425007bf9c6d449afe40b4710fd89a690b92e318d9157e5c95b6`.
- MSN preview: ID `17755827734`, SHA-256 `3f93e2f599ddca6132d2f1309f55c7ae57ece9a8b3614d6e32cd4b040c7d8cd0`.

Latest validated code HEAD:
`12c413ac517c6d9f91de9ec0552f6f2a28adfd5e`.

Current PR #63 remains OPEN / DRAFT / NOT MERGED.

Remaining:
- Identity/event manual-review completion and signed/audited approval state.
- Versioned rendition worker with approval gate.
- Subject detection/segmentation and crop/focal-point proposal.
- Card rendering worker with repository taxonomy/template source-of-truth mapping.
- Final visual QA and prototype approval.
- Ten independent verified player assets/previews.
- 100/1k/10k/100k throughput, storage, memory and cost benchmarks.


---

## 17. ADDENDUM – AUDITABLE HUMAN REVIEW AND APPROVAL GATE

Implementation added after the quality-diagnostics milestone.

Files:
- `tools/card_seasons/artwork_pipeline_registry.py`
- `tools/card_seasons/tests/test_artwork_pipeline_registry.py`

Registry schema version:
2

New table:
`review_decisions`

Each review record captures:
- Reviewer identifier.
- Review timestamp.
- Evidence references (JSON).
- Explicit checklist (JSON).
- Decision: approved / rejected / needs_changes.
- Rationale.
- Policy version.
- Creation timestamp.

New functions:
- `submit_review(...)`
- `review_history(database, asset_id)`

Approval checklist requires explicit boolean values for:
- player_identity
- club_or_national_team
- match_or_event
- exact_moment
- doc095_visual_quality
- source_integrity

An approved decision is refused unless all six checks are true and evidence,
reviewer, timestamp, rationale and policy version are present.

Production-gated stages:
- rendition_generation
- production_card_render
- final_visual_qa

Both enqueue and worker claim enforce the current asset state
`approved_for_prototype`. If an asset is moved back to `needs_changes` or
`rejected`, queued gated jobs cannot be claimed. The audit history is retained.

Important:
- The code records a human decision; it cannot establish whether a human actually
  inspected the source evidence.
- Never fabricate reviewer identities, evidence or checklist values.
- This gate is not a replacement for DOC-095 or the human visual review.
- Technical quality diagnostics never count as identity/event approval.

Regression tests cover:
- Production stage denied before approval.
- Incomplete approval checklist rejected.
- Successful review stored with evidence and policy version.
- Production job allowed after explicit approval.
- Worker claim rechecks current approval after a later needs_changes decision.

## 18. MANDATORY USER TEST GATE BEFORE SCALE OPTIMIZATION

The user explicitly requires a test milestone immediately BEFORE beginning
optimization for automated processing at hundreds-of-thousands scale.

Do not begin that scale-optimization phase until this milestone is completed:

1. Generate 10 actual player-card images.
2. Select 10 random player/season combinations from valid repository-supported
   player and season taxonomy; do not invent season labels or player attributes.
3. Use real, verified player photographs and DOC-095-compliant artwork.
4. Produce 10 distinct rendered card images, not layout-only mockups or ten
   recolors of one player.
5. Present all 10 previews to the user for visual testing and feedback.
6. Record which images pass/fail, requested corrections and accepted standards.
7. Use that feedback to lock the production template and QA acceptance criteria.

This is a hard sequencing gate:
finish the 10-image user test FIRST; only then start 100k-scale optimization,
throughput engineering and large-batch performance benchmarks.

Do not mistake existing Messi/MSN layout studies for these 10 deliverables.
Do not claim the milestone complete until ten actual player-card image files
exist and have been shown to the user.


## 19. VALIDATION – REVIEW AUDIT AND GATE

Code commit:
`564011f3d20f098495052cb2a659052115b3c601`

GitHub Actions:
`51558939254`
https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51558939254

Exact code commit results:
- compileall: PASS
- Artwork JSON Schema: PASS
- Unit tests: 101/101 PASS
- artwork-validator: SUCCESS
- card-preview-render: SUCCESS
- messi-card-layout-studies: SUCCESS
- msn-candidate-binary-probe: SKIPPED intentionally

Documentation commits followed the validated code and do not alter Python behavior.
Latest branch HEAD after documentation:
`8b55d9dfa165b63e3dc27d70309d3e898636c0bb`.

PR #63 remains OPEN / DRAFT / NOT MERGED.

## 20. NEXT REQUIRED MILESTONE ORDER

1. Continue completing the pipeline's human-review integration and safe processing stages.
2. Before any work whose purpose is optimization for hundreds of thousands of cards, STOP.
3. Generate ten distinct actual player-card images from random valid player/season combinations.
4. Show the ten images to the user and obtain visual test feedback.
5. Only after that test milestone is completed may scale optimization begin.


## 21. APPROVAL-GATED RENDITION WORKER

Integrated the existing deterministic rendition generator into the registry worker.

Files:
- `tools/card_seasons/run_artwork_registry_worker.py`
- `tools/card_seasons/artwork_pipeline_registry.py`
- `tools/card_seasons/generate_artwork_renditions.py`
- `tools/card_seasons/tests/test_artwork_registry_worker.py`

Behavior:
- A successful explicit human approval transaction automatically enqueues one deterministic `rendition_generation` job.
- Fingerprint includes source SHA-256, composition/crop metadata, processor name/version and rendition preset list.
- Worker rechecks current `approved_for_prototype` state and recomputes the master SHA-256 against both registry and metadata before processing.
- Calls the existing non-destructive generator.
- Writes thumbnail (320x480), card (900x1350) and hero (1600x2400) renditions plus `rendition_manifest.json`.
- Preserves the source master and records each output checksum/path/dimensions.
- Isolated cutouts retain PNG alpha; contextual group artwork uses JPEG.
- If review is revoked before claim, the production gate prevents the job from running.

This stage only creates image renditions. It does not perform player segmentation, infer focal points, create missing transparent cutouts, render card UI, or pass final visual QA. The existing generator rejects isolated-cutout sources without alpha.

Validation exact code commit:
`a1b380a7bdc5ffb63e2eed3eaa81b9dfd9779442`

GitHub Actions run:
`51559286112`
https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51559286112

Results:
- compileall PASS.
- Artwork JSON Schema PASS.
- Unit tests: 102/102 PASS.
- artwork-validator SUCCESS.
- card-preview-render SUCCESS.
- messi-card-layout-studies SUCCESS.
- msn-candidate-binary-probe SKIPPED intentionally.

PR #63 remains OPEN / DRAFT / NOT MERGED.

## 22. REMAINING BEFORE THE TEN-IMAGE TEST

- Integrate taxonomy-backed real player/season selection.
- Implement or connect segmentation/cutout review; do not fabricate transparent alpha.
- Build card-render worker using the actual repository taxonomy and the existing batch renderer.
- Implement final visual QA and ensure its evidence is tied to source/rendition/render fingerprints.
- Acquire ten distinct verified real-photo candidates and complete ten player-card outputs.
- Present the ten images to the user and collect acceptance feedback.

The ten-image user test remains a hard stop before scale optimization.


## 23. HANDOFF SNAPSHOT AFTER RENDITION WORKER

Validated implementation commit:
`a1b380a7bdc5ffb63e2eed3eaa81b9dfd9779442`

Validation run:
`51559286112` – SUCCESS, 102/102 unit tests.

Documentation commits after code validation:
- DOC-113 rendition handoff: `0fa334febbab79276ec90d6b8cae8284be2fb55b`
- README rendition documentation: `509ed3a28da50d71093874c5114fd6334314aa7f`

Latest PR head:
`509ed3a28da50d71093874c5114fd6334314aa7f`

PR #63 remains OPEN / DRAFT / NOT MERGED.

Next engineering work must continue integrating approved stages, segmentation/crop review and taxonomy-backed card rendering. Do not start scale optimization before the mandatory ten-image user test.
