# PROJECT HANDOFF — 2026-12-25

Repository: https://github.com/nguyennhk04work-prog/Football-Simulation-Game

Purpose: this is the consolidated handoff for the next ChatGPT session. Read this file first, then inspect the linked PRs and controlling project documents before changing code.

## 1. Current verified repository state

All PRs listed below were checked on 2026-12-25. They are OPEN, DRAFT, and UNMERGED unless stated otherwise. Do not merge any PR without explicit owner approval.

| PR | Scope | Exact head | Status |
|---|---|---|---|
| [#66](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/pull/66) | Season data completion plan, scope, official source register, club/personnel candidate intake, roster-source discovery | `323383bd71b576a5b335fd19da99131dcc703861` | OPEN / DRAFT / UNMERGED; foundational data branch |
| [#87](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/pull/87) | UFDIS crash-safe finalization | `0a736a883c5aa0545cf9e52e7c58d2365f13f3fc` | OPEN / DRAFT / UNMERGED |
| [#88](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/pull/88) | UFDIS end-to-end process-crash recovery validation | `2605b052ec471cd07d22be792d6f94cdbe408d11` | OPEN / DRAFT / UNMERGED |
| [#89](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/pull/89) | UFDIS human-review event idempotency | `bd9aff88b3d69f8b9b659814da83fe531c95d013` | OPEN / DRAFT / UNMERGED |
| [#90](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/pull/90) | UFDIS review idempotency after review completion | `d636761f00e7a572c3c099220f831af231ab5f1b` | OPEN / DRAFT / UNMERGED |
| [#91](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/pull/91) | UFDIS run-ledger finalization idempotency | `f52307b91d1837a07bcb3e85b0e0e5c972d286a3` | OPEN / DRAFT / UNMERGED |
| [#92](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/pull/92) | UFDIS finalized-event projection consistency | `289da72ae248dc227547fac127d0a228ed00a06d` | OPEN / DRAFT / UNMERGED |
| [#93](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/pull/93) | UFDIS run-outcome validation | `c7aa72fbe5d3893296afd628ef154a4207f89d89` | OPEN / DRAFT / UNMERGED |
| [#94](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/pull/94) | Player identity crosswalk candidate validator (this handoff document is being added to this branch) | Previous code head: `62277edda222ecd1f72dc2e2c49319b37233a833` | OPEN / DRAFT / UNMERGED; CI passed on the previous exact head |

Important dependency facts:
- PR #66 is stacked on PR #65 and is not merged.
- PR #94 is stacked on PR #66's head `323383bd71b576a5b335fd19da99131dcc703861`.
- UFDIS PRs #87–#93 form a sequential branch/PR chain. Inspect their base/head relationships before any integration.
- A successful CI run on a previous head does not validate a later documentation commit. Re-check CI against the latest exact head after this handoff file is committed.

## 2. Latest CI evidence before this handoff commit

PR #94 workflow run #445:
- Run ID: `51749435713`
- Workflow: Card Seasons Artwork Validation
- Event: pull_request
- Exact tested head at that time: `62277edda222ecd1f72dc2e2c49319b37233a833`
- Conclusion: SUCCESS
- Job: `artwork-validator`, completed successfully.
- Successful steps included Python compile, artwork JSON Schema, club candidate intake, personnel candidate intake, Arsenal player identity crosswalk validation, season identity schemas/fixtures, cross-record bundle validation, full artwork/season identity/PSCIS adapter unit tests, and diagnostics preservation.
- This run is evidence for that exact head only. The handoff-doc commit changes the head, so check the new PR head's run before claiming current-head CI PASS.

Other recorded CI evidence in PR #66:
- Run #390 success on `ec792b0c802c25df3af919233058ad23d82bd704`; full test discovery 79/79.
- Run #406 success on `e6cbab081ef5e1653abd4f9aa13abbfce8dae203`; full test discovery 84/84.
- Run #419 success on `e397d1b69c1a25a89293ca60c8f8583e161cf534`; full test discovery 84/84.
- Run #424 success on `e34b16d2577d56fcd9e5a9aade23a75f20f706df`; full test discovery 84/84.
These are historical exact-head results, not proof that later heads passed.

PR #88 recorded CI #290 success on `8ea656f620ca98a9da8dc73d3c53081841894e09` and CI #291 success on `e8b89e61fb24715cb702913b3a6c3a798100a85d`; a docs-only correction followed, and the exact latest head must be checked independently.

## 3. Season data / player-card system — what exists

### Approved product architecture
Four strictly separated layers:
1. Player
2. Player Season Profile
3. Card Variant
4. Card Inventory

Do not collapse identity, season performance/profile, card design/variant, and inventory/release state into one record.

### Approved card families
- SS: every season from SS06 to the current season; suffix uses season-ending year (SS08 = 2007–08).
- TOTY: annual editions.
- TOTS: annual editions.
- UCL: annual editions.
- WC: only actual World Cup tournament years.
- LEG: independent Legends line.
- EVT was removed. Campaigns/promotions belong in release/campaign metadata unless the owner explicitly approves a new family.

Family taxonomy approval is not approval of player eligibility, evidence, images, individual card records, or releases.

### Initial season scope
DEC-024/025, as reflected in PR #66:
- 2026/27: Premier League, La Liga, Bundesliga, Serie A, Ligue 1.
- Initial card-system season: SS 26/27.

### Work completed in PR #66 and its document history
- Added the season data completion master plan and authority/readiness audit (DOC-119).
- Added initial season scope register (DOC-120).
- Added official source register for the five leagues (DOC-121).
- Added player registration and manager tenure intake rules (DOC-122).
- Added player roster source discovery (DOC-123).
- Added source-quality anomaly review and Premier League squad candidate pilot (DOC-124/125 per repository history).
- Added Arsenal player identity crosswalk review (DOC-126).
- Added parallel bulk-ingestion / exception-review plan (DOC-127).
- Added a candidate-only crosswalk validator (DOC-128; PR #94).
- Added 78 club display-name candidates: Premier League 20, La Liga 20, Bundesliga 18, Serie A 20. Ligue 1 currently has zero club candidates in this intake because the inspected official 2026/27 standings endpoint returned no data.
- Added 40 manager/club source-date candidates: Premier League 20 and Serie A 20. They are source-date candidates, not assertions of current incumbency.
- Added player registration intake CSV as a header-only template. This is intentional; no bulk player roster rows have been ingested into this intake.
- Identified official roster-source families for Premier League, La Liga, Bundesliga and Serie A; Ligue 1 evidence is partial. Statistical player counts or individual club pages do not equal a complete registration roster.
- Added provenance, snapshot/retrieval timestamp, source record kind, squad category and eligibility-basis requirements.
- Added structural validators and CI for club candidates, personnel candidates, season identity schemas/fixtures, cross-record bundles, and the Arsenal player crosswalk.
- Existing 22-row Arsenal / Premier League 2026/27 crosswalk remains candidate-only. Provider IDs are not internal canonical IDs.

### What is NOT complete
- No complete, source-backed player registration dataset across all five leagues.
- No fully verified player identity crosswalk across all leagues/clubs.
- No complete player-season profiles with source-backed statistics and claim-level evidence.
- No approved attribute measurement decomposition or runtime binding. The 88-row attribute registry remains `PENDING_DECOMPOSITION`; do not treat draft briefs as approved definitions.
- No completed DNA evidence/profile population.
- No complete manager tenure/tactical profile dataset.
- No complete Card Variant or Card Inventory generation pipeline.
- No owner-approved set of ten genuine player-card image previews.
- No mass image optimization.

Structural/schema/unit CI is not historical fact verification, source approval, identity approval, eligibility approval, empirical validation, or PSCIS acceptance.

## 4. UFDIS processing/recovery work — PRs #87–#93

The recent UFDIS series strengthened processing lifecycle reliability:
- Lease-fenced base-run finalization and durable lifecycle/terminal-event update within a SQLite transaction.
- Review-completed gate before finalizing acquisition-completed runs.
- Idempotent finalization and terminal-event verification.
- Run Ledger projection reconciliation after durable lifecycle commit, with retry after simulated crash.
- Synthetic end-to-end process-crash recovery across persisted snapshot replay, lease-fenced artifact publication, review queue, human review, finalization and ledger reconciliation.
- Expired lease generation fencing against a newer owner.
- Human-review event idempotency using stable keys, same-transaction replay lookup/payload comparison/insert; exact replay returns original event; conflicting key reuse fails closed.
- Replay remains idempotent when acknowledgement was lost and review stage has since completed; new post-completion decisions remain rejected.
- Run Ledger finalization preserves first successful `finished_at`, treats finalized rows as immutable, repairs only missing manifest projection fields, and rejects contradictory finalized values.
- Finalized event projection consistency checks for missing/duplicate/contradictory terminal events and runOutcome mismatch.
- Run outcome constrained to `completed`, `partial`, or `failed`; invalid persisted outcomes fail closed.

Explicit UFDIS limitations:
- SQLite coordination is single-host/shared-file only; no multi-host/distributed transaction guarantee.
- Process-crash tests are not power-loss validation and do not cover every instruction or SQLite statement boundary.
- The separate Run Ledger projection is not part of a distributed atomic transaction; reconciliation is retryable.
- Low-level legacy review storage APIs remain outside the lease-managed idempotency guarantee.
- Review dispositions are triage-only: `needs_more_evidence`, `conflict_escalated`, `not_actionable`.
- Completing human review is not source/claim/entity approval, canonicalization, merge, or PSCIS export.
- No live source acquisition was performed by these PRs.

Do not continue creating tiny UFDIS PRs unless a real data-integrity/recovery blocker is found. Shift priority to end-to-end card data completion.

## 5. Player model and gameplay constraints

- Preserve the nine approved DNA groups: Technical, Physical, Cognitive, Attacking, Defensive, Goalkeeping, Ball Interaction, Movement, Form.
- OVR range 40–99; OVR 99 must remain extremely rare (DEC-016). Do not change the approved OVR formula, weights or limits.
- Specialty/hidden traits use Bronze/Silver/Gold governance (DEC-020), are contextual and do not automatically add OVR.
- No power creep. Newer, rarer or premium cards are not automatically stronger.
- Simulation is the source of truth; animations, signature moves and celebrations cannot override match outcomes.
- Manager cards need manager-specific identity and evidence, not copied player profiles.

## 6. Image policy and deferred work

Follow `DOC-095_PLAYER_IMAGE_SELECTION_STANDARD.md`:
- Correct player and historical moment outrank aesthetics.
- Prefer half/full-body images; avoid close-ups.
- Allowed edits: crop/cutout, brightness, color and background treatment only.
- Do not reconstruct faces, bodies, poses, clothing or occluded areas; no generative fill.
- Preserve source/derivative traceability and perform QA.
- The owner requires ten genuine, distinct real player-card image previews from valid random player/season combinations before mass image optimization. The owner must review/approve those previews first.
- Existing test JPEGs and isolated player studies do not count as the ten real previews.
- Do not optimize hundreds of thousands of images before approval.

## 7. Local development environment notes (not repository validation)

From the setup conversation on 2026-12-25:
- Project is being opened/built with Unreal Engine and Visual Studio 2026.
- Windows SDK reported: `10.0.26100.9457`.
- MSVC Build Tools x64/x86 v14.50 was selected/installed; ARM64/ARM64EC components were also visible in the installer.
- The user completed the installer steps and opened the solution. Visual Studio showed an external-modification/reload prompt; user cancelled an older compatibility conversion prompt.
- Unreal configuration tooling showed an initial “some issues detected” status; later the user reported only “Ready to install v2.8”. Do not infer the environment is fully clean without a fresh build/configuration check.
- A build was started for `FootballSimEditor Win64 Development`; inspect the latest build log in the active chat or rerun a controlled build before claiming compile success.
- Explain IDE actions one step at a time; user is not a programmer and prefers concrete UI guidance.
- Unreal Engine Naming Convention Checker was asked about, but do not install/configure it without confirming compatibility and necessity.

## 8. Global rules for the next session

1. Read this handoff and inspect current PR heads, branches, workflow runs, and controlling docs before editing.
2. Never claim a test, build, CI run, source check or merge succeeded without direct evidence.
3. Always state the exact commit SHA that was tested. A later commit invalidates the old exact-head claim.
4. Keep PRs Draft until owner approval. Never merge without explicit approval.
5. Do not perform live external data acquisition unless the owner explicitly authorizes it.
6. Never invent player, manager, roster, transfer, appearance, rating, attribute, DNA or source evidence.
7. Candidate records are not canonical records. Keep internal canonical IDs blank until the approved identity process is complete.
8. No source/claim/entity approval, canonicalization, merge or PSCIS export from a triage/review completion event.
9. Do not change OVR formula, DNA taxonomy, gameplay runtime, physics or match simulation as part of data-ingestion work.
10. No mass image optimization before ten real previews are reviewed and approved.
11. Distinguish verified facts, candidate evidence, structural validation, unresolved gaps and owner decisions.
12. Prefer meaningful vertical slices over many micro-PRs; keep quality gates but avoid non-blocking polishing that delays the end-to-end pipeline.

## 9. Recommended next execution plan

Priority A — stabilize and reconcile current PR stack:
- Verify PR #94's new exact-head CI after this document commit.
- Confirm PR #66 and PR #94 dependency order; do not merge #94 before #66.
- Inspect exact-head CI for PRs #87–#93 and record any pending/failed checks; do not assume all historical PR notes remain current.
- Keep all PRs Draft/unmerged until the owner explicitly decides.

Priority B — complete reusable season-data ingestion:
- Build one deterministic bulk candidate-ingestion pipeline around immutable source snapshots, retrieval timestamps, content hashes, source locators and provenance.
- Normalize deterministically without silently canonicalizing.
- Generate candidate crosswalks and detect duplicate/conflicting identities.
- Route exceptions to a review queue; produce reproducible coverage and exception reports.
- Start with the five approved leagues and close Ligue 1 club-source coverage gap.
- Capture official club squad/registration sources systematically; do not confuse statistical leaderboards with legal registration.

Priority C — create source-backed Player Season Profiles:
- Define required claim/evidence fields and season/competition/statistic semantics.
- Populate only from traceable sources and preserve conflicting claims.
- Validate coverage and completeness; leave unsupported fields explicitly unknown.
- Keep identity, profile, card variant and inventory as separate layers.

Priority D — generate card variants and validate end-to-end:
- Implement the six approved families without altering eligibility rules.
- Trace every generated field back to a profile claim/evidence record.
- Build an end-to-end test from source snapshot through profile and card variant to inventory.
- Only after data completion and owner acceptance, prepare the ten genuine image previews.

## 10. Handoff instruction

The next ChatGPT session should begin by opening this file and then checking the live GitHub state. Treat this handoff as a snapshot dated 2026-12-25, not as a substitute for verifying current branches, PRs, CI, or repository contents. Continue from the highest-value incomplete milestone: reproducible bulk season-data ingestion and source-backed Player Season Profiles.
