# DỰ ÁN HỒI SINH – FOOTBALL SIMULATION GAME
## HANDOFF – 24/12/2026
## PLAYER CARD BATCH PREVIEW – PR #63

---

## 1. REPOSITORY / PR

- Repository: https://github.com/nguyennhk04work-prog/Football-Simulation-Game
- PR: https://github.com/nguyennhk04work-prog/Football-Simulation-Game/pull/63
- Branch: feat/player-card-batch-preview-v1
- Base: feat/artwork-binary-ingestion-runner-v9
- Base commit: cf9a086412365cfe35e90115980e0c07bde8c650
- Latest branch commit at handoff: 338813d5fcac02abbd35066f93a750df46fea0cb
- PR status: OPEN / DRAFT / NOT MERGED
- CI status: pending verification for this PR head.

## 2. USER REQUEST AND AGREED SCOPE

User requested approximately ten additional previews and confirmed “cả 2”:
- cover ten different players;
- cover ten different design/layout directions;
- total initial batch is ten previews, not one hundred;
- each preview pairs one player with one layout direction.

The user expects the workflow to source images automatically. Do not delegate manual image hunting to the user.

## 3. WHAT WAS ADDED

1. `tools/card_seasons/render_player_card_batch.py`
   - Data-driven renderer; player/event text is supplied by JSON.
   - Ten layout variants: hero, editorial, minimal, frame, immersive, classic, stateless, cinematic, poster, gallery.
   - Ten palettes.
   - Rejects unknown layout/palette and missing player identity.
   - Does not invent player attributes, OVR, positions, rarity, or season names.
   - Uses real source photo only; does not generate or reconstruct player artwork.

2. `tools/card_seasons/tests/test_render_player_card_batch.py`
   - Exercises all ten layouts.
   - Checks 1200×1800 PNG output.
   - Checks source master bytes remain unchanged.
   - Checks invalid layout and missing identity fail closed.

3. `artwork/batches/player-card-batch-001/batch_manifest.json`
   - Defines ten player slots and ten layout/palette pairings.
   - Requires source URL, artwork source, player name, event metadata.
   - Sets candidate approval gate.

## 4. WHAT IS NOT DONE

- Ten actual player previews have NOT yet been rendered.
- Ten independently verified player photo assets have NOT yet been acquired.
- No new photo is approved under DOC-095.
- PR #63 CI has NOT yet been verified.
- No season taxonomy has been invented or assigned. “UNASSIGNED SERIES” is a neutral placeholder until a real repository taxonomy mapping is verified.
- Existing MSN photo remains `candidate_not_approved`; the Messi layout study is not production-approved artwork.

## 5. GOVERNING ARTWORK RULES

Follow DOC-095:
- Real photographs; verify correct player and moment.
- Prefer half/full-body; avoid portrait closeups.
- Cropping, cutout, brightness/color and background effects allowed.
- Do not alter identity, anatomy, real pose/moment, clothing, or reconstruct occluded regions.
- Normally one primary subject. Iconic group images are allowed when the intended player is visually dominant and teammates remain contextual support.
- For isolated cutouts, transparent alpha and clean edges are mandatory; reject/manual review if overlap prevents clean extraction.
- Preserve immutable source master; derivatives must retain source backlink and checksum.
- `approved_for_prototype` requires manual QA for identity, transparency, edges, leftovers, and anatomy.
- Priority: correct player/moment > iconic photo of moment > pose > aesthetics.

## 6. NEXT EXECUTION PLAN – KEEP IT STREAMLINED

Do not create another planning-only sequence. Execute the following as one continuous batch workflow:

1. Verify PR #63 CI and fix renderer/test failures in the same PR.
2. Read the repository's actual season/card taxonomy and source rules before assigning labels.
3. Automatically discover candidate photographs for ten distinct players. Prioritize authoritative club/league/competition sources and record source URL, photographer/credit if available, event/date, and retrieval provenance.
4. Acquire binaries through the repository's reproducible runner; record dimensions, format, checksum, and immutable master path. Do not call a preview “complete” based on a search thumbnail.
5. Validate identity and event against source evidence. Reject inaccessible, ambiguous, duplicate, or wrong-moment candidates; continue searching automatically rather than asking the user to find images.
6. Pair ten verified candidates with the ten layout variants in the manifest and render the batch.
7. Run CI and collect preview artifacts. Inspect outputs for crop, identity, readability, clipping, and source integrity.
8. Mark every image candidate or approved only according to DOC-095. Keep unresolved items explicitly pending.
9. Update this handoff with exact commit, CI run, artifact IDs, and preview count.

## 7. HONEST STATUS

Current completed output is renderer + tests + manifest in an open draft PR. It is NOT the requested ten-preview delivery yet. No merge has been performed. The next milestone is ten real, source-verified previews, not another speculative design discussion.

## 8. COMMUNICATION REQUIREMENT

At every substantial handoff, provide the user a concise updated handoff record: repository, PR/branch, commit, verified CI state, deliverables, outstanding work, and next concrete milestone. Do not make the user repeatedly request a handoff.
