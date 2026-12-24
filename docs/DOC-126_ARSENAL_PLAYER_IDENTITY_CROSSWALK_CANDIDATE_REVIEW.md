# DOC-126 — Arsenal 2026/27 Player Identity Crosswalk Candidate Review

- Date: 2026-12-24
- Version: 1.1.0
- Status: **PROVIDER-NATIVE IDENTITY CROSSWALK CANDIDATES — NOT CANONICAL / INDEPENDENT CLUB REVIEW OPEN**
- Scope: 22 Arsenal first-team display-name candidates already captured by DOC-125.
- Related: DOC-120, DOC-121, DOC-122, DOC-125.
- Candidate crosswalk: `data/season_scope/arsenal_player_identity_crosswalk_candidates_2026_27.csv`

## 1. Review outcome

All 22 source display-name rows in the DOC-125 Arsenal pilot can be mapped to a corresponding player label and linked player profile on the official Premier League Arsenal 2026/27 squad page. The official Premier League 2026/27 squad-number article independently confirms the Arsenal section and shirt numbers. The source display names, profile display labels, profile URLs and shirt-number candidates are preserved in the candidate crosswalk.

This is a **Premier League provider-native identity mapping**, not an independent club-publisher corroboration. The roster article, squad page and linked player profiles are all published/served by the Premier League. It therefore improves identity resolution and gives provider player IDs, but does not satisfy the stronger independent Arsenal-club-source review requested by the pilot.

## 2. Source evidence

1. Original official PL submitted squad list, published 2026-09-03:
   `https://www.premierleague.com/en/news/4706139`
2. Official PL Arsenal 2026/27 squad page:
   `https://www.premierleague.com/en/clubs/3/arsenal/squad`
   - Arsenal club page path uses club key `3`.
   - Page lists the 2026/27 roster across goalkeeper, defender, midfielder and forward categories.
3. Official PL 2026/27 squad-number article, published 2026-09-22:
   `https://www.premierleague.com/en/news/4725682`
   - Article says squad numbers were confirmed after the summer window.
   - Arsenal section includes all 22 DOC-125 candidate names and gives shirt numbers.
4. Linked individual PL profile pages expose provider-native numeric player IDs, captured in the candidate CSV.
5. **Independent Arsenal publisher evidence for William Saliba's first-team usage**:
   `https://www.arsenal.com/news/team-news-saliba-starts-carabao-cup-semi-final-aWpu50I03tdJ`
   - Arsenal's official matchday team-news article explicitly places Saliba in the men's first-team starting XI, alongside Kepa, Ben White, Jurrien Timber, Gabriel, Declan Rice, Martin Zubimendi, Martin Odegaard, Bukayo Saka and Viktor Gyokeres.
   - This independently establishes senior men's first-team selection/use in that match context. It does **not**, by itself, prove a legal registration interval or settle every provider taxonomy field.
6. Additional Arsenal official evidence:
   `https://www.arsenal.com/news/team-news-eze-starts-chelsea-semi-final-aLNWC4M57K9e`
   - Official team news lists Saliba in the men's first-team starting XI with the other named senior squad players.
   `https://www.arsenal.com/news/team-news-mosquera-starts-away-to-brighton-asdwb5r948zU`
   - Official team news describes Mosquera replacing Saliba and provides the Arsenal line-up, independently supporting first-team squad context for both players.

## 3. Mapping and normalization rules

- Match on source-native full name plus PL squad label, not surname alone.
- Preserve original source strings and HGP asterisks in DOC-125's intake CSV; do not copy the asterisk into identity/name fields.
- Preserve diacritics where the provider profile/squad page exposes them.
- Store PL numeric IDs only in `pl_source_player_id_candidate` fields. They are not internal canonical Player IDs.
- Keep canonical Player ID and canonical Club ID blank pending the game's cross-source identity policy and human review.
- Shirt numbers are dated source evidence, not identity keys.
- Position/category labels are source classifications, not game position/role approval.

## 4. Exceptions and review flags

- **William Saliba:** the linked PL profile page title currently labels him as an Arsenal U21 defender, while the PL Arsenal squad page and squad-number article place him in the senior squad context. Independent Arsenal.com matchday team-news pages also select him in men's first-team starting XIs. Therefore the evidence supports senior first-team usage and makes the PL profile title an apparent provider display-taxonomy inconsistency; do not interpret that title as proof that he is only U21. Legal registration dates/category remain a separate unresolved claim and must not be inferred from match selection.
- Source-native full names and shorter profile labels differ in form (for example, surname-first legal/display strings vs familiar display labels). These are candidate aliases only; do not erase the original strings.

## 5. Acceptance gates still open

1. Capture independent Arsenal.com first-team player/profile or matchday evidence for the remaining candidates where available, with retrieval timestamp and exact locator. Current evidence is partial and does not independently corroborate all 22.
2. Keep Saliba's PL profile-title taxonomy discrepancy flagged; the Arsenal first-team matchday evidence resolves first-team usage, not legal registration status.
3. Approve source alias and canonical identity crosswalk policy before assigning internal IDs.
4. Keep registration eligibility and temporal interval as separate claims requiring explicit evidence.
5. Update the pilot coverage only after human review.

## 6. Explicit non-effects

No internal canonical Player IDs or Club IDs are assigned. No player-season profiles, OVR, attribute measurements, DNA, specialty traits, manager links, gameplay behavior, physics, season-family release policy or artwork authorization are changed. This review does not authorize the ten real-player previews or mass image optimization.
