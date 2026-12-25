# DOC-124 — 2026/27 Squad Source Quality Anomaly Review

- Date: 2026-12-24
- Version: 1.0.0
- Status: **SOURCE-QUALITY HOLD — NO PLAYER IDENTITY OR ELIGIBILITY APPROVAL**
- Scope: Serie A Enilive 2026/27 pilot review of the official Lega Serie A Roma squad page.
- Source: https://en.legaseriea.it/team/ROMA/squad
- Retrieved: 2026-12-24T14:03:08Z
- Related: DOC-120, DOC-121, DOC-122, DOC-123; `data/season_scope/player_registration_candidates_2026_27.csv`.

## 1. Observation

The official Roma squad page was retrieved and rendered with the club heading “Roma”, coach field “Gian Piero Gasperini”, and position-group headings Goalkeeper, Defender, Midfielder and Forward. It displayed 31 player-name rows across those groups, with shirt numbers and nationality codes.

The page is a dynamic source, and the displayed player-name set raised material internal consistency concerns during the initial source-quality review: several names appear inconsistent with the expected Roma-only population and/or are associated with other club contexts. The page itself does not expose a stable player registration identifier or a claim-level registration interval for each row. The observation is therefore not sufficient to establish player identity, Roma affiliation, league registration, first-team eligibility or season-long eligibility.

## 2. Decision for ingestion

- Do **not** copy this page's 31 names into the canonical player registration candidate CSV at this stage.
- Keep the source identified, but mark it `REVIEW_REQUIRED` in the league coverage register.
- Preserve the exact URL, retrieval timestamp, source grouping and raw observation separately if a later source-capture artifact is created.
- Require independent corroboration for each player-to-club association using a second official source or authoritative registration/competition evidence.
- Require a stable source identifier or a reviewed identity crosswalk before assigning any canonical Player ID.
- Do not infer registration start/end dates, contract validity, appearance, match availability, tactical role, DNA, OVR, card eligibility or artwork eligibility from this page.
- Do not treat the displayed coach field as sufficient manager-tenure evidence.

## 3. Why this is a hold, not a rejection

The source is an official league page and remains a useful discovery anchor. The hold concerns the reliability and claim scope of this particular dynamic page snapshot, not the authority of Lega Serie A as a governing-body source. The page may be updated, mis-rendered, stale, or contain data associations requiring correction. No single cause is asserted without further evidence.

## 4. Required resolution

1. Capture the same page again with timestamp and a reproducible raw snapshot.
2. Compare the 31 displayed names against the official club roster pages and official league registration/appearance records.
3. Record each disagreement as a claim-level evidence conflict, not as an automatic identity merge or deletion.
4. Release only individually corroborated rows into the player candidate intake, preserving source-specific IDs and evidence.
5. Repeat source-quality checks for other club pages before scaling extraction across all 20 Serie A clubs.

## 5. Acceptance criteria

This hold can be cleared only when the source snapshot is reproducible, the player-to-club associations are independently corroborated, source identifiers/crosswalks are preserved, and a reviewer signs off. Even after clearance, roster presence alone does not establish the separate eligibility rule required by DOC-120.

## 6. Explicit non-effects

This audit changes no gameplay, physics, OVR formula, attribute definitions, DNA mappings, traits, season-family policy, card release eligibility, image pipeline, or PR merge state. It does not authorize the ten real-player preview batch or mass artwork optimization.
