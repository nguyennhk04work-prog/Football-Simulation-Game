# Season Card Design System & Approved Season Register — v0.1

- Project: Pitch's Legends
- Date: 2026-12-30 (UTC+7)
- Status: WORKING DESIGN SPECIFICATION; season register reconciled against the approved workbook decisions
- Owner: Project Control / Season Card Design workstream
- Scope: card visual identity, season/series taxonomy, reusable layout system and approval register
- Exclusions: no final production card art, player likeness, real-world data publication, OVR formula, rarity balance, pack odds or engine implementation is approved here.

## 1. Decision summary

The approved season register currently contains exactly one approved launch card season:

| Season ID (display key) | Display name | Approval source | Status | Notes |
|---|---|---|---|---|
| SS_2026_27 | SS 26/27 | Workbook V2.2, sheet 16_TRANG_THAI_DUYET, DEC-025 | APPROVED — INITIAL CARD SEASON | Launch season baseline; release calendar and detailed series taxonomy still require separate planning |

No other numbered season (including SS 25/26, SS 27/28 or calendar-year variants) is marked approved by the workbook decision register inspected for this specification. Do not infer approval from real-world football season calendars or create additional season IDs without a recorded decision.

## 2. Keep season, card family and card variant separate

- **Season** identifies the time-bounded content/data season (for example SS 26/27).
- **Card family / series** identifies why a card exists (for example Season, TOTS, TOTY, POTM, UCL).
- **Card variant** identifies a specific issued card linked to exactly one source profile.
- **PlayerSeasonProfile** is the season baseline for a player; a competition profile is created only when needed and stores differences from the season profile.
- **ManagerSeasonProfile** is separate and must not use player attributes.
- Card rarity is presentation/collection metadata; rarity does not imply higher football ability.

This follows workbook sheets 02_DINH_DANH, 03_MUA_THE and approved decisions Q-001, Q-006, DEC-016 and DEC-025. The shared CardVariant model retains XOR ownership: exactly one PlayerSeasonProfile or ManagerSeasonProfile source.

## 3. Approved card-family taxonomy from workbook V2.2

The following are approved as catalogue families/types in sheet 03_MUA_THE. Their existence does not mean every family has a launch date, a published campaign, a final art treatment or approved player selections.

### Player card families
| Code | Family | Meaning / mandatory provenance |
|---|---|---|
| CARD_SS | Season | Main player season profile; data must be frozen by date/revision |
| CARD_TOTS | Team of the Season | Outstanding season performance; voting scope and criteria required |
| CARD_TOTY | Team of the Year | Year-based recognition; not automatically stronger than every other card |
| CARD_POTM | Player of the Month | Must identify month, competition and season |
| CARD_UCL | UEFA Champions League | Must identify campaign season and campaign performance |
| CARD_UEL | UEFA Europa League | Must identify campaign season and campaign performance |
| CARD_UECL | UEFA Conference League | Must identify campaign season and campaign performance |
| CARD_EURO | UEFA European Championship | Must identify tournament edition |
| CARD_WC | World Cup | Must identify World Cup edition |
| CARD_COPA | Copa América | Must identify tournament edition |
| CARD_NT | National Team | Must identify call-up window or national-team campaign; do not infer club form |
| CARD_IC | Icon | Must identify the career period being represented |
| CARD_LEG | Legend | Historical source material is mandatory |
| CARD_ICON | Special Icon | Special collection family; rarity does not imply strength |
| CARD_EVT | Event | Must be tied to an in-game event without distorting player identity |
| CARD_CLUB | Club | Must identify the club season or historical period |

### Manager card families
| Code | Family | Meaning / mandatory provenance |
|---|---|---|
| MGR_SS | Manager Season | Manager season/tenure profile |
| MGR_EVT | Manager Event | Event-linked manager profile; philosophy and behavior require evidence |

## 4. Season Card design principles

1. **One recognizable franchise system:** the base season card must be identifiable at a glance across the full roster.
2. **Player identity first:** portrait/silhouette, name and core identity must remain legible; decoration must not overwhelm the player.
3. **Season identity is explicit:** show the season label (SS 26/27) and a controlled season motif; never let a campaign badge masquerade as a different season.
4. **Series identity is modular:** TOTS, POTM, UCL and other families use a bounded visual module layered over the shared card grammar, not a wholly unrelated UI each time.
5. **Information hierarchy is stable:** player name, role/position, club/nationality identifiers, OVR when approved for the specific data, and series/season metadata have predictable placement.
6. **No visual pay-to-win:** rarity and ornamentation communicate collection status, not hidden gameplay advantage.
7. **Respect likeness and rights:** portraits, club crests, competition marks, sponsor marks and fonts require provenance/licensing/approval. A generated or sourced portrait is not automatically production-approved.
8. **Readable at gameplay inventory sizes:** typography, contrast, safe areas and key data must survive small-card display and localization.
9. **Motion is progressive enhancement:** the static card remains complete and readable; animation cannot carry essential information.
10. **Data drives the card:** the rendered card must derive from a versioned CardVariant and its source profile, not manually typed duplicate player stats.

## 5. Shared card anatomy — proposed layout zones

- **A — Portrait / player identity:** portrait window with controlled crop, fallback silhouette and rights state.
- **B — Rating / primary role:** OVR and position, only when the underlying value is approved and available.
- **C — Nameplate:** canonical display name, truncation and localization rules.
- **D — Club / nation identity:** approved crest/flag/icon assets and season-correct affiliation.
- **E — Season / series marker:** explicit SS 26/27 label plus optional family badge.
- **F — Collection metadata:** rarity/frame treatment as a separate layer; never alter player ability.
- **G — Data provenance / version (internal):** asset and data revision available in inspector/debug views, not necessarily on player-facing art.

The exact placement, typography, aspect ratio, dimensions, palette and frame materials remain to be tested in visual explorations. No pixel measurements are frozen by v0.1.

## 6. Visual system and component architecture

Build the card from reusable layers:
- Base card silhouette and background.
- Season skin (SS 26/27).
- Family/series overlay.
- Portrait mask and image treatment.
- Identity data block.
- Rating/position block.
- Club/nationality insignia.
- Rarity/collection frame.
- Optional event accent and motion layer.

A series may override only explicitly permitted layers. It must not silently change the shared information hierarchy, card dimensions or meaning of data fields.

## 7. Data and governance constraints

- Preserve immutable opaque IDs; display codes are not primary keys.
- A CardVariant must reference exactly one PlayerSeasonProfile or ManagerSeasonProfile.
- The base PlayerSeasonProfile is one per Player/Season; competition-specific profiles are created only when needed and retain a reference to the season baseline.
- Season data is time-stamped and revisioned; the card must identify which frozen profile revision it represents.
- A card update creates a new revision/variant or governed correction; it must not rewrite an already issued historical card silently.
- Missing, unknown and zero values must remain distinct.
- Do not infer attributes, club affiliation, nationality, appearance, OVR or achievements.
- Player DNA and simulation attributes are not modified by cosmetic card treatments.
- DEC-016: OVR range 40–99 is approved, but formula/weights/distribution remain pending simulation.
- DEC-017: free-to-play/no pay-to-win; no Team Color; Mini Color +3. Card rarity cannot grant ability bonuses or bypass these rules.
- DEC-014: product pillars draw from PES + FC 25 + FO3 at a conceptual level; do not copy protected artwork, UI, names or other exclusive content.

## 8. Workstream stages and deliverables

1. **Season register freeze:** maintain the approved-season register and decision provenance. Current approved launch season: SS 26/27 only.
2. **Visual exploration:** produce multiple static SS 26/27 base-card directions with fictional/sample identity data.
3. **Design review:** evaluate hierarchy, distinctiveness, legibility, roster scalability, localization and production feasibility.
4. **Component specification:** define reusable card layers, typography, spacing, crop behavior, rarity treatment and responsive sizes.
5. **Series adaptation:** test one family overlay at a time (for example TOTS or POTM) without conflating series with season.
6. **Data binding contract:** map approved CardVariant/profile fields and missing-data behavior.
7. **Asset production:** create final artwork only after rights/provenance and visual approvals.
8. **Validation:** inspect small-size readability, localization, contrast, portrait fallback, stale affiliations, historical revision behavior and rendering performance.

Every completed stage must be committed to GitHub, linked to a PR or an approved direct documentation commit according to project policy, and reported with exact status and evidence. Do not report a design as complete merely because a specification exists.

## 9. Approval register and open decisions

### Approved
- SS 26/27 is the initial card season (DEC-025).
- Season profile is the base; competition profile is created only when necessary and stores differences (Q-001).
- Shared CardVariant with XOR player/manager profile ownership (Q-006).
- OVR 40–99 range; rarity does not mean strength (DEC-016).
- Free-to-play/no pay-to-win, no Team Color, Mini Color +3 (DEC-017).
- Player DNA has nine groups (DEC-019); approved catalogue structure does not imply all values are empirically calibrated.
- Product pillars PES + FC 25 + FO3 without copying protected content (DEC-014).

### Not approved / still pending
- Any additional numbered season beyond SS 26/27.
- Season launch calendar, content cadence and end-of-season transition.
- Final card aspect ratio, pixel dimensions, typography, palette and materials.
- Final rarity names, rarity distribution, frame effects and animation behavior.
- OVR formula, weights, distribution and any automatic card-rating calculation.
- Exact player selection, player images, club/competition marks and real-person likeness approvals.
- Pack pool, odds, pity thresholds, duplicate conversion and economy pacing.
- Production-ready data-binding schema and inventory rendering integration.

## 10. Acceptance criteria for a season card design milestone

A milestone can be marked complete only when:
- the season ID is present in the approved register;
- family/series and source profile are unambiguous;
- all displayed data has a source, timestamp/revision and approval state;
- the visual hierarchy is consistent and readable at target sizes;
- rarity is cosmetic/collection metadata only;
- rights and provenance are documented for every external visual asset;
- the base card and one family variation pass review without breaking the shared system;
- GitHub contains the completed artifact/spec and the progress report records evidence and remaining gates.

## 11. Explicit non-decisions

This document does not approve any new season, card artwork, player likeness, final art direction, OVR calculation, rarity economy, pack probabilities, production asset, or runtime integration. It does not authorize Unreal work while the Unreal technical HOLD remains active.
