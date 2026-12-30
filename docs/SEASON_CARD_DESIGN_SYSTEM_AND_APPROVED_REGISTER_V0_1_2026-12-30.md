# Season Card Design System & Approved Season Register — v0.1

- Project: Pitch's Legends
- Date: 2026-12-30 (UTC+7)
- Status: WORKING DESIGN SPECIFICATION; all current and future season editions approved by explicit Project Owner decision on 2026-12-30; catalogue remains extensible
- Owner: Project Control / Season Card Design workstream
- Scope: card visual identity, season/series taxonomy, reusable layout system and approval register
- Exclusions: no final production card art, player likeness, real-world data publication, OVR formula, rarity balance, pack odds or engine implementation is approved here.

## 1. Decision summary

Project Owner decision (2026-12-30): **all season editions in the Pitch's Legends season-card catalogue are approved as a product scope**, not only SS 26/27. This is a blanket approval to create and maintain season-card editions across the catalogue; it is not a claim that every season's real-world data, player roster, assets, release date or campaign content has already been verified.

| Season ID / display key | Approval source | Status | Notes |
|---|---|---|---|
| SS_2026_27 | Workbook V2.2, sheet 16_TRANG_THAI_DUYET, DEC-025 | APPROVED — INITIAL SEASON | Initial baseline season |
| All other season editions (past, current and future) | Explicit Project Owner decision in Project Control conversation, 2026-12-30 | APPROVED — CATALOGUE SCOPE | Each edition still requires its own canonical ID, season boundaries, data snapshot, provenance, rights checks and release readiness validation |

The blanket approval is extensible: additional seasons may be added in the future without reopening the product-scope decision. A new season record must still be registered with an unambiguous ID, display label, date range/timezone policy, source-data revision and status. Do not fabricate real-world player/club data or mark unverified assets as production-ready.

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
3. **Season identity is explicit:** show the relevant season label and a controlled season motif; never let a campaign badge masquerade as a different season.
4. **Series identity is modular:** TOTS, POTM, UCL and other families use a bounded visual module layered over the shared card grammar, not a wholly unrelated UI each time.
5. **Information hierarchy is stable:** player name, role/position, club/nationality identifiers, OVR when approved for the specific data, and series/season metadata have predictable placement.
6. **No visual pay-to-win:** rarity and ornamentation communicate collection status, not hidden gameplay advantage.
7. **Respect likeness and rights:** portraits, club crests, competition marks, sponsor marks and fonts require provenance/licensing/approval. A generated or sourced portrait is not automatically production-approved.
8. **Readable at gameplay inventory sizes:** typography, contrast, safe areas and key data must survive small-card display and localization.
9. **Motion is progressive enhancement:** the static card remains complete and readable; animation cannot carry essential information.
10. **Data drives the card:** the rendered card must derive from a versioned CardVariant and its source profile, not manually typed duplicate player stats.

## 4A. First visual exploration — SS 26/27 (2026-12-30)

Three visual territories were explored with fictional sample identity data only:

| Direction | Visual language | Strength | Risk / intended use |
|---|---|---|---|
| A — Modern | Deep navy, restrained silver geometry, clean portrait and typography | Strongest everyday readability and roster scalability | Must avoid feeling too generic; recommended foundation for the base Season card |
| B — Stadium | Electric blue light, high-energy facets, gold accents | Strong event energy and immediate shelf impact | High visual noise at small sizes; better as a bounded premium/event overlay, not the default base |
| C — Heritage | Charcoal, ivory, antique gold, laurel and engraved detailing | Strong historic prestige and distinct identity | Can imply status/strength through ornament; reserve for Icon/Legend-style historical families and keep rarity cosmetic |

**Working recommendation (not final art approval):** use A — Modern as the SS base-card foundation; borrow B's controlled lighting/accent language for selected event-series overlays; reserve C's heritage language for historical/Icon/Legend families. Keep portrait scale, rating/position, nameplate, affiliation and season marker in the same fixed information hierarchy across all three. Reduce ornament and protect legibility at inventory thumbnail size.

**Sample-data warning:** “Alex Rivera”, 92 OVR, CM, flag, crests and portrait are fictional placeholders used only to test hierarchy. They do not represent a real player, canonical player record, approved OVR, club, nationality, rights-cleared likeness or production asset.

**Status:** visual exploration completed; direction A is the recommended baseline for the next design iteration, not yet a final production approval. Next review should compare thumbnail readability, silhouette/crop behavior, typography/localization and one series overlay against the same base card.

## 4B. SS base-card layout refinement — proposal for prototype validation

This is a design-system proposal, not a frozen pixel specification. Use normalized proportions so the system can be tested at multiple aspect ratios and localized safely.

### Information hierarchy
1. **Primary identity:** player portrait/silhouette and display name.
2. **Football identity:** position and approved OVR, visually grouped but semantically distinct.
3. **Affiliation:** club and nationality/competition identifiers, only when sourced and rights-cleared.
4. **Season identity:** season label, always explicit and not hidden inside a campaign badge.
5. **Collection layer:** family, rarity and cosmetic finish; never presented as a gameplay bonus.

### Normalized layout zones (initial test ranges)
| Zone | Approximate card height share | Rules |
|---|---:|---|
| Rating / position header | 16–20% | Keep OVR and position together; reserve space for long position labels |
| Portrait / identity field | 48–55% | Face remains focal; avoid clipping hair/chin; silhouette fallback uses same mask |
| Nameplate | 12–16% | One or two lines; long-name behavior must be deterministic |
| Affiliation / season footer | 12–16% | Club/nation and season remain distinguishable |

Ranges are intentionally overlapping tolerance bands and must be normalized during prototype layout; they are not additive pixel measurements. The portrait region may visually overlap adjacent decorative layers, but text must never overlap the face or one another.

### Responsive and readability rules
- Test at large card view, standard collection tile and compact thumbnail; essential identity must remain readable at all three.
- At compact size, prioritize portrait, short name, position and season marker; secondary affiliation may collapse to a controlled icon/tooltip in an interactive UI, but must remain available in accessible metadata.
- Use a consistent safe inset around all text and insignia; decorative borders may bleed, content may not.
- Define explicit fallback behavior for missing portrait, missing club/nation asset, unknown position, missing OVR and unknown season metadata. Never substitute zero or fabricate an affiliation.
- Typography must support Vietnamese diacritics and long international names. Truncation must not change canonical identity; provide full name in accessible/inspectable metadata.
- Contrast must be checked against every background treatment, including metallic/animated variants. Do not rely on color alone to communicate family or rarity.
- Motion and glow must be disabled/reduced without losing information; static art is the canonical fallback.

### Variant containment
- Base SS card owns the stable information hierarchy, portrait mask, nameplate and season marker.
- TOTS/POTM/UCL and other series may change a bounded accent, badge, background texture or frame treatment only.
- No series overlay may move or obscure OVR, position, player name, portrait identity or season label.
- Icon/Legend heritage treatment may be more ornamental but must preserve the same data semantics and remain readable at compact size.
- Rarity may affect finish/material/ornament only. It cannot alter displayed attributes, source profile or gameplay effect.

### Prototype review checklist
- Compare the same fictional sample identity across A/B/C to isolate visual language from data differences.
- Inspect 1x full view, collection tile and thumbnail; record legibility failures rather than relying on subjective impression.
- Test long and diacritic-rich names, absent portrait, absent insignia, unknown OVR and multiple positions.
- Verify that season and series labels cannot be confused.
- Verify that a cosmetic rarity treatment does not imply a higher OVR or stronger player.
- Record image rights/provenance separately from layout approval.

## 4C. Non-rectangular card silhouette system — Project Owner decision (2026-12-30)

**Mandatory direction:** the basic rectangle card silhouette is removed from the Season Card design system. Do not use a plain rectangular card with only a decorative border, clipped corners or a surface texture as the primary solution. The outer contour itself must carry a controlled visual identity.

### Shape principles
- Use a shared design grammar with distinct silhouette families; variations should be noticeable side-by-side but remain recognizably part of one product.
- Shape changes are structural: contour, shoulder profile, crown, side cut-ins, lower crest/base and controlled asymmetry. Do not rely solely on color, foil, glow or printed ornament.
- Keep a protected inner content field for portrait, OVR/position, player name and season identifier. The silhouette must not force essential content into narrow tips or fragile corners.
- Use vector/mask-driven contours with scalable geometry, consistent stroke/bleed rules and safe-area constraints. Avoid tiny spikes, hairline bridges and fragile cut-outs that disappear at thumbnail size.
- Preserve visual distinction without implying gameplay strength, rarity advantage or player status.
- Each silhouette must support portrait and no-portrait fallback, localization, accessibility metadata and collection-grid alignment.
- A common outer bounding box may be used for inventory layout, but the visible card contour inside it must remain non-rectangular.

### Proposed silhouette families for exploration (not final approvals)
| Family / visual role | Candidate outer contour | Intended use |
|---|---|---|
| Season Core | Sculpted shield with clipped shoulders and a shallow crown | Default SS base card; strong stable identity |
| Performance / TOTS | Forward-leaning winged crest with controlled lateral extensions | High-energy performance series |
| Monthly / POTM | Compact medal-like crest with a notched crown and tapered lower point | Monthly award identity |
| Continental / Tournament | Faceted cup-inspired contour with broad upper shoulders | UCL / UEL / national tournament series |
| Heritage / Icon | Engraved arch with stepped shoulders and a restrained lower medallion | Icon / Legend / historical families |
| Event / Special | Bounded asymmetric crest or split-wing silhouette | Limited events; must remain within shared safe-area system |

These are exploration territories. Do not interpret this table as final assignment of every card family, rarity tier or campaign. Final family mapping follows visual comparison and owner review.

### Geometry and production constraints
- Avoid the plain rectangle, rounded rectangle and generic trading-card slab as the visible outer contour.
- Avoid excessive spikes, thin protrusions, deep notches or narrow bridges; silhouette must survive downscaling and compression.
- Keep a consistent portrait window and text-safe region across families wherever practical; shape-specific framing may vary around that protected field.
- Distinctive contours must not reduce the effective portrait area so much that faces become unreadable at collection size.
- Test contour recognition in monochrome before applying materials or color.
- Test at full view, collection tile and compact thumbnail; inspect both light and dark backgrounds.
- Ensure adjacent cards can align in a grid despite different visible contours; use a shared layout cell and optical alignment rules rather than forcing every contour into a rectangle.
- Motion/lighting effects are optional layers and cannot be required to understand the card family.

### Review gate
Before any silhouette family is frozen, compare at least three materially different non-rectangular contours in monochrome, then test the strongest two with the same fictional player data and the same base palette. Record thumbnail recognition, portrait area, name/OVR legibility, edge robustness and grid alignment. Final selection requires Project Owner approval.

## 4D. First non-rectangular silhouette concept review — 2026-12-30

A six-family concept board was generated to test whether silhouette differentiation reads independently of the card's surface treatment. The board uses one fictional sample player and repeated identity fields to isolate shape differences.

| Concept | Shape read | Initial assessment |
|---|---|---|
| Season Core | Crowned shield with clipped shoulders and a tapered lower point | Strong default identity; balanced portrait field and compact footprint |
| Performance / TOTS | Extended winged crest with sharp upper and lower fins | Highest energy and immediate distinction; outer tips need thumbnail robustness testing |
| POTM | Medal/award crest with crown and laurel-like side framing | Clear award language; ensure ornament does not crowd portrait/name |
| Continental | Broad cup-inspired shoulders and inward-curving sides | Distinct tournament cue; side curvature must not reduce text-safe width |
| Heritage / Icon | Arched frame with stepped shoulders and laurel base | Strong prestige/historical signal; simplify detail for collection-size use |
| Event / Special | Asymmetric split-wing contour with diagonal extensions | Highly distinctive; most fragile silhouette and highest grid-alignment risk |

**Review result:** all six concepts are visibly non-rectangular; the board demonstrates a useful range of contour families rather than six color-only variants. Season Core is the current strongest base candidate. Performance/TOTS and POTM are promising family treatments. Continental and Heritage need small-size ornament reduction. Event/Special should remain a limited-use option until edge robustness and collection-grid alignment are demonstrated.

**Important caveat:** this is a concept exploration, not production artwork or final shape approval. The repeated portrait, 92 OVR, CM label and symbols are fictional placeholders. No real player identity, club/nation, rating, card rarity or gameplay value is being approved. The generated board is a visual discussion artifact; the canonical design rules remain this document.

**Next validation:** redraw the strongest three contours as clean monochrome vector masks, compare at full/collection/thumbnail sizes, measure safe content area and test a common inventory grid. Only then recommend the final silhouette family mapping for owner approval.

## 4E. Annual edition identity within every card family — Project Owner direction (2026-12-30)

**Mandatory direction:** differentiation is required at two independent levels:
1. **Card family identity** (Season Core, TOTS/Performance, POTM, Continental, Heritage/Icon, Event/Special, etc.).
2. **Season-year edition identity inside each family.** Every annual edition must have its own recognizable visual treatment. It is not sufficient to reuse an identical family card and only replace the printed season label or swap one accent color.

### Two-axis design grammar
- Family identity defines the stable visual grammar: silhouette archetype, information hierarchy, portrait window, family mark and structural frame language.
- Annual identity defines the edition-specific expression: season-specific contour refinements, crown/shoulder/base geometry, engraved or embossed motif, background pattern, material/foil treatment, accent palette, season crest and edition typography details.
- Annual differences must be perceptible when two adjacent editions of the same family are placed side by side, including in a reduced-size comparison.
- Annual treatments must remain recognizably inside their family. A Season Core edition must not accidentally read as TOTS, POTM or Icon simply because its ornament changes.
- Do not use color as the only annual differentiator. Each edition needs at least one structural or graphic motif difference plus supporting material/palette changes.
- The base card's essential data zones and safe areas remain stable across years; edition-specific ornament must not obscure portrait, player name, OVR/position, club/nation identifiers or season label.
- No annual visual treatment may imply a gameplay boost, different player ability, hidden OVR adjustment or pay-to-win advantage.

### Annual edition signature
Each season-year edition must register a compact signature before artwork production:
- canonical season ID and display label;
- family ID;
- edition motif/name and short design rationale;
- silhouette delta (what changes from the prior annual edition while preserving family recognition);
- palette and material/finish specification;
- background/engraving pattern;
- season emblem or year mark;
- typography/accent treatment;
- comparison reference to the previous and next edition where available;
- asset provenance, approval state and source revision.

### Example direction — illustrative only
| Family | Annual edition N | Annual edition N+1 | Invariant |
|---|---|---|---|
| Season Core | Deep-blue crystalline shield, angular crown and fine radial engraving | Teal/ice shield, offset crown geometry and flowing pitch-line engraving | Sculpted shield identity and fixed content field |
| Performance / TOTS | Extended wing crest with sharp feather facets | More aerodynamic split-wing contour with layered chevrons | Forward energy and winged silhouette |
| POTM | Compact medal crest with a star crown | Double-tier medal crown and a different lower-point medallion | Award/medal reading |
| Continental | Cup-shoulder contour with faceted side walls | Broader cup crown and interlocking geometric side facets | Tournament/cup inspiration |
| Heritage / Icon | Arched frame with laurel base and engraved metal | Stepped arch, alternate laurel arrangement and antique relief pattern | Historic arch and prestige |
| Event / Special | Split-wing asymmetry with diagonal shards | Offset twin-crest contour with a different shard rhythm | Bounded asymmetric special identity |

The table is a design exploration model, not a committed real-world season palette or final family-to-competition mapping.

### Annual comparison and approval gate
- Compare at least two consecutive year editions for every active family; use three years when the catalogue has them.
- Review same-family cards side by side in monochrome first, then in final candidate materials/palette. The silhouette/motif must still distinguish editions without relying only on color.
- Validate full card, collection tile and compact thumbnail; include long names, localization and missing-asset fallbacks.
- Check that family recognition survives annual changes and that annual recognition survives family-specific overlays.
- Record a visual delta sheet: what changed, what remained invariant, why the change belongs to that season, and how it avoids confusion with other families.
- An annual edition may be product-scope approved but its artwork is not production-approved until the visual, data, rights and asset gates pass.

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
- Season skin (parameterized by the registered season ID and season-specific motif).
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

1. **Season register freeze:** maintain the extensible approved-season register and decision provenance. SS 26/27 remains the initial baseline; all season editions are approved at catalogue-scope level.
2. **Visual exploration:** produce multiple static non-rectangular base-card directions using SS 26/27 as the first reference edition with fictional/sample identity data; plain rectangular silhouettes are prohibited.
3. **Annual identity exploration:** create distinct year-edition treatments within each active card family; do not treat the year as a label-only or color-only change.
3. **Design review:** evaluate hierarchy, distinctiveness, legibility, roster scalability, localization and production feasibility.
4. **Component specification:** define reusable card layers, typography, spacing, crop behavior, rarity treatment and responsive sizes.
5. **Series adaptation:** test one family overlay at a time (for example TOTS or POTM) without conflating series with season.
6. **Data binding contract:** map approved CardVariant/profile fields and missing-data behavior.
7. **Asset production:** create final artwork only after rights/provenance and visual approvals.
8. **Validation:** inspect small-size readability, localization, contrast, portrait fallback, stale affiliations, historical revision behavior and rendering performance.

Every completed stage must be committed to GitHub, linked to a PR or an approved direct documentation commit according to project policy, and reported with exact status and evidence. Do not report a design as complete merely because a specification exists.

## 9. Approval register and open decisions

### Approved
- SS 26/27 is the initial reference season (DEC-025).
- Project Owner decision 2026-12-30: all season editions, including additional past/current/future editions in the catalogue, are approved at product-scope level; future additions are allowed.
- Season profile is the base; competition profile is created only when necessary and stores differences (Q-001).
- Shared CardVariant with XOR player/manager profile ownership (Q-006).
- OVR 40–99 range; rarity does not mean strength (DEC-016).
- Free-to-play/no pay-to-win, no Team Color, Mini Color +3 (DEC-017).
- Player DNA has nine groups (DEC-019); approved catalogue structure does not imply all values are empirically calibrated.
- Product pillars PES + FC 25 + FO3 without copying protected content (DEC-014).

### Still pending (not blocked by season-scope approval)
- Per-season data verification, roster completeness, historical accuracy, season boundaries and source revisions.
- Per-season release dates, campaign cadence and final content publication approval.
- Season launch calendar, content cadence and end-of-season transition.
- Final card aspect ratio, pixel dimensions, typography, palette, materials and selected non-rectangular silhouette families.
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
- at least two annual editions within each active family demonstrate clear, non-color-only visual differentiation while preserving family recognition;
- GitHub contains the completed artifact/spec and the progress report records evidence and remaining gates.

## 11. Explicit non-decisions

This document records blanket approval of season editions as a catalogue/product scope and the mandatory non-rectangular silhouette direction; it does not certify individual season data, rosters, release dates, card artwork, player likeness, final art direction, OVR calculation, rarity economy, pack probabilities, production assets, or runtime integration. It does not authorize Unreal work while the Unreal technical HOLD remains active.

## 4F. Annual edition design register — paired edition prototypes (design-only)

The following paired signatures turn the annual-identity rule into a concrete design brief for the first two adjacent editions. They are original fictional art directions, not final approved artwork, season facts, licensed marks or production palette locks. Each pair deliberately changes geometry and motif, not merely hue.

| Family | SS 26/27 signature | SS 27/28 signature | Family invariant and required side-by-side proof |
|---|---|---|---|
| Season Core | **Apex Facet** — sculpted shield with a shallow three-plane crown, stepped shoulder cuts and radial pitch-grid engraving | **Flowline Crest** — same shield family, but offset crown ridge, asymmetric shoulder bevels and continuous curved touchline engraving | Shield silhouette and calm premium hierarchy remain; crown/shoulder geometry and engraving must distinguish in monochrome |
| TOTS / Performance | **Vector Wing** — forward-swept paired wings with short angular feather facets and a central velocity spine | **Splitstream Wing** — longer split wings with staggered feather channels and a broken double-spine motif | Forward thrust and winged outline remain; wing segmentation and spine rhythm change visibly |
| POTM | **Single Laurel Medal** — compact medal crest, one raised crown point and a tapered lower boss | **Orbit Medal** — double-tier crown, offset side notches and a ringed lower boss | Award/medal reading remains; crown count, side profile and lower boss differ |
| Continental Cup | **Prism Cup** — cup shoulders, narrow faceted side walls and a centered vertical trophy groove | **Interlock Cup** — broader crown, interlocking side facets and a split central trophy groove | Cup-inspired contour remains; crown width and side-wall facet topology differ |
| Heritage / Icon | **Archive Arch** — engraved arch, stepped shoulders and a restrained laurel base | **Dynasty Arch** — deeper stepped arch, interrupted keystone and paired relief bands at the base | Historic arch/medallion prestige remains; arch profile and relief structure differ |
| Event / Special | **Shard Rift** — asymmetric split crest with three short diagonal shards | **Twin Orbit** — offset twin-crest contour with two nested arcs and a separated lower shard | Controlled asymmetry remains; shard count, arc topology and negative-space pattern differ |
| National Team | **Pennant Frame** — shield/pennant hybrid with a vertical central seam and restrained woven-line field | **Banner Fold** — folded-banner shoulders, offset central seam and a crossed-weave field | National-team ceremonial identity remains; contour fold and field pattern differ; no unlicensed flag/crest |
| Manager Season | **Tactical Compass** — angular command shield with four shallow directional notches and a pitch-grid center | **Touchline Ledger** — elongated command crest with paired sideline rails and a segmented tactical board center | Manager/organization identity remains distinct from player awards; notch system and central motif differ |
| Manager Event | **Maestro Seal** — asymmetrical seal with a single diagonal command stroke | **Architect Seal** — offset double-ridge seal with a split formation diagram motif | Manager-event seal language remains; central motif and ridge geometry differ |

### 4F.1 Mandatory comparison sheet

For each row above, produce the following before a family/year signature can pass design review:
1. Two same-family editions at identical scale, first as pure monochrome masks.
2. The same pair with portrait/data zones overlaid to confirm that ornament does not steal safe area.
3. Full-card, collection-tile and thumbnail crops.
4. A family cross-check against at least two other families to detect visual category confusion.
5. A short delta record naming changed geometry, changed motif, preserved family invariant and any legibility regression.

### 4F.2 Design status

- These paired signatures are **design briefs for exploration**, not final art or a commitment that every family launches in every season.
- Family availability, season eligibility and actual roster/data remain separate catalog decisions.
- No real club, national federation, competition trophy, player likeness or protected visual identity may be copied without rights review.
- No OVR, Player DNA, rarity strength or gameplay behavior may be encoded by annual ornament.
- Final selection remains subject to monochrome silhouette, localization, safe-area, asset-rights and production-feasibility review.


## 4G. Editable annual silhouette comparison asset

- Added `Design/SeasonCards/annual_silhouette_comparison_ss2627_ss2728.svg` as an editable monochrome SVG comparison board.
- It contains 18 non-rectangular outer silhouettes across nine families, paired between SS 26/27 and SS 27/28. The board is a geometry exploration artifact, not approved final art.
- The board is intentionally monochrome to test silhouette recognition independently of palette and rarity treatment. Outer contours are the card shapes; the background panel is not a card frame.
- Next review must inspect silhouette uniqueness, visual balance, text/data safe zones, and actual vector scaling. The generic internal guide lines are scaffolding and must be replaced with family-specific motif systems before art approval.

## 4H. Player artwork discovery and selection pipeline integration

Season Card artwork must use the existing Card Seasons discovery pipeline; do not create a parallel image-search implementation inside card rendering.

### Discovery entry points

- `tools/card_seasons/discover_artwork.py` searches real photographs from Wikimedia Commons and Openverse, expands four queries per target (match action/full body, celebration/stadium, iconic photograph, team moment), downloads only supported HTTPS image hosts and stages each result as `candidate`.
- `tools/card_seasons/discover_artwork_batch.py` runs the same process for multiple Player/Manager targets without allowing one malformed target to abort the batch.
- `tools/card_seasons/rank_artwork_candidates.py` provides DOC-095-aware text/frame triage. Scores are not identity or historical-event verification.
- `build_artwork_contact_sheet.py` supports side-by-side human review; `build_artwork_catalog.py` and its exact-match resolver prevent a different player's or unrelated variant's artwork from silently substituting.
- `generate_artwork_renditions.py` creates thumbnail/card/hero derivatives from an immutable master and recorded crop/focal metadata.

Example single-target discovery:

```bash
python tools/card_seasons/discover_artwork.py \
  --subject "Lionel Messi" \
  --subject-id "PSCIS_PLAYER_ID" \
  --moment "2015 UEFA Champions League final" \
  --season-label "Season Card SS 26/27" \
  --season-profile-id "SEASON_PROFILE_ID" \
  --card-variant-id "CARD_VARIANT_ID" \
  --asset-root artwork_assets
```

Use canonical PSCIS/profile/variant IDs; placeholders above are not valid production identifiers. Batch mode consumes a JSON array of targets with the same identity and moment fields.

### Mandatory selection order

DOC-095 remains authoritative and applies in this order:
1. Correct player and correct season-specific moment.
2. Most iconic authentic photograph of that moment.
3. Strongest natural, expressive and readable pose.
4. Overall image quality, lighting, angle, resolution and crop suitability.

The semantic-first ranker correction in PR #221 orders textual player/moment relevance before visual/technical bonuses. It is triage only: a provider title can be wrong or incomplete, aliases may be missing, and neither ranking nor image search authenticates a player or verifies a match. Human review must confirm identity and moment before any candidate can be approved.

### Composition and approval

- Default to `isolated_cutout`: one target subject, manually reviewed segmentation mask, transparent alpha and clean edges.
- Use `contextual_group` only for a genuinely iconic group moment where the target player is visually dominant and supporting people reinforce the same story.
- No generated/replaced face, body, pose, person or occluded anatomy; no generative fill.
- Keep the downloaded master immutable. Store derivative, source reference, checksums, crop/focal metadata and review lineage separately.
- Discovery, ranking, contact sheets and rendition generation never auto-approve. Exact identity, moment, DOC-095, composition and visual QA gates remain human decisions.
- Catalog resolution must match the exact subject/profile/variant and an approved/imported status. Missing artwork must produce neutral unavailable presentation, never another player's photo.

### Automated validation

- `.github/workflows/card-seasons-artwork.yml` now also compiles and runs `Design/SeasonCards/validate_annual_silhouette_svg.py` and its structural tests.
- This checks SVG structure and 18 distinct outer contours; it does not approve artwork, card aesthetics, player identity, moment accuracy or final season content.


## 4I. Owner-confirmed seasonal edition range — SS06 through SS26

**Project Owner clarification (2026-12-30):** all card families that are explicitly season-scoped must cover the catalogue season range from **SS06 through SS26 inclusive**. For this register, SS06 means the 2006/07 season and SS26 means the 2026/27 season: 21 consecutive season slots. This is a catalogue-scope decision, not proof that every real-world competition, award, club campaign, manager tenure, player roster or card release existed in every slot.

### Canonical season sequence

The machine-readable register is `Design/SeasonCards/season_edition_register_ss06_ss26.json`. It defines immutable season IDs and display labels for all 21 slots:

- SS06 = SS 06/07 (`SS_2006_2007`)
- SS07 = SS 07/08 (`SS_2007_2008`)
- SS08 = SS 08/09 (`SS_2008_2009`)
- SS09 = SS 09/10 (`SS_2009_2010`)
- SS10 = SS 10/11 (`SS_2010_2011`)
- SS11 = SS 11/12 (`SS_2011_2012`)
- SS12 = SS 12/13 (`SS_2012_2013`)
- SS13 = SS 13/14 (`SS_2013_2014`)
- SS14 = SS 14/15 (`SS_2014_2015`)
- SS15 = SS 15/16 (`SS_2015_2016`)
- SS16 = SS 16/17 (`SS_2016_2017`)
- SS17 = SS 17/18 (`SS_2017_2018`)
- SS18 = SS 18/19 (`SS_2018_2019`)
- SS19 = SS 19/20 (`SS_2019_2020`)
- SS20 = SS 20/21 (`SS_2020_2021`)
- SS21 = SS 21/22 (`SS_2021_2022`)
- SS22 = SS 22/23 (`SS_2022_2023`)
- SS23 = SS 23/24 (`SS_2023_2024`)
- SS24 = SS 24/25 (`SS_2024_2025`)
- SS25 = SS 25/26 (`SS_2025_2026`)
- SS26 = SS 26/27 (`SS_2026_2027`)

### Family-by-family season applicability

| Family code | Family | SS06–SS26 treatment |
|---|---|---|
| `CARD_SS` | Season | Season-scoped across all 21 slots |
| `CARD_TOTS` | Team of the Season | Season-scoped across all 21 catalogue slots; real award/competition evidence remains mandatory |
| `CARD_POTM` | Player of the Month | Season-scoped across all 21 slots; each issued card must identify month and competition and have evidence |
| `CARD_UCL` | UEFA Champions League | Campaign-season scoped across SS06–SS26; verify the real campaign and data |
| `CARD_UEL` | UEFA Europa League | Catalogue envelope SS06–SS26; use the UEL name only from its actual existence, and do not silently rename earlier UEFA Cup history |
| `CARD_UECL` | UEFA Conference League | Competition applicability starts SS21 (2021/22); SS06–SS20 are not UECL campaigns |
| `CARD_CLUB` | Club | Season-scoped when the card represents a specific club season; register the club/country/competition-specific season boundaries |
| `MGR_SS` | Manager Season | Season/tenure scoped across all 21 slots when a manager's tenure/profile is evidenced |

### Families that must not be forced into the SS range

- `CARD_TOTY` is year-based by default; attach a season only when the authoritative source defines the relationship.
- `CARD_NT` is call-up-window or national-team-campaign based by default; an SS link is optional and evidence-based.
- `CARD_EVT` is event-based by default; an SS link is optional and must come from the event record.
- `CARD_EURO`, `CARD_WC` and `CARD_COPA` use tournament editions, not a continuous annual SS sequence.
- `CARD_IC`, `CARD_LEG` and `CARD_ICON` represent career/historical/special periods; do not force an SS identity where the represented period is not a season.

### Data and history safeguards

1. The 21 season IDs and display labels are catalogue slots; they do not fabricate universal dates. Exact season boundaries must be registered per relevant competition/country and timezone policy.
2. A family slot does not prove that the underlying real-world competition, award or campaign existed in that season. Competition-history and source evidence are required before generating a real card.
3. UECL must not be backfilled into SS06–SS20; UEL must not be used as a retroactive name for UEFA Cup campaigns without an explicit historical alias policy.
4. PlayerSeasonProfile and ManagerSeasonProfile remain distinct. Freeze each profile with its own source-data revision and provenance.
5. Missing, Unknown, Null and Zero remain distinct. No inferred players, clubs, managers, results, awards, OVR or assets.
6. The owner-approved range does not override the annual design gate: each active family/year pair needs a structural or motif delta that survives monochrome and thumbnail review.

**Status:** SS06–SS26 catalogue range is now explicit and machine-readable. Actual per-season campaign coverage, source snapshots, rosters, boundaries, images, rights and release readiness remain separately unverified.


## 4J. GitHub historical confirmation and SS06–SS26 provenance trace

This section separates decisions already present in GitHub before the SS06–SS26 clarification from the new range decision.

### Previously confirmed in GitHub

- **PR #213 discussion / commit `69a00234ac968f36383ba5eb6af8d436c417050`:** Project Owner approved all past, current and future season editions as catalogue product scope. SS 26/27 was explicitly retained as the initial reference season under workbook V2.2 DEC-025. This was a scope approval, not per-season data or release validation.
- **PR #213 annual-identity updates / commit `a16c2751f06b73bd9c7225765c6ac3783e19c4d9`:** every active card family must distinguish adjacent annual editions with structural or motif differences, not just a changed year label or palette. Exploratory concepts included SS 26/27, SS 27/28 and SS 28/29 for Season Core/TOTS; these were design explorations, not a complete season register.
- **PR #218 / merge `38f20973d7bccf84eae63f77bac42a0b1a344f93`:** 18 non-rectangular outer contours were registered across nine visual families, paired for SS 26/27 and SS 27/28. This established a two-edition design comparison, not historical catalogue coverage back to SS06.
- **PR #226 / merge `f497afaf83f76c48f8d83b5185a1c764662a735b`:** nine family-specific motif grammars and safe-area review requirements were documented. It did not establish older season slots.

### New SS06–SS26 clarification

The explicit inclusive range SS06 through SS26 was supplied by the Project Owner on 2026-12-30 and is now represented in `Design/SeasonCards/season_edition_register_ss06_ss26.json`. It contains 21 season labels from SS 06/07 (2006/07) to SS 26/27 (2026/27). This range is not retroactively attributed to PR #213 or any earlier GitHub record.

### Family-level interpretation

The workbook V2.2 family taxonomy remains the source for family existence. The SS06–SS26 register determines catalogue season scope only for families with explicit season semantics. It does not imply that every real-world award, competition, club, manager tenure or player profile existed or is evidenced in every slot. UECL campaign availability starts at SS21; UEFA Cup history must not be silently relabelled UEL; optional season links and tournament/historical edition families retain their distinct semantics.

**Audit rule:** if a future source contradicts an individual family/season slot, preserve the catalogue slot but mark that campaign/content as unavailable or unsupported with provenance; do not fabricate a card to fill a visual grid.


## 7. SS06–SS26 family applicability matrix

The machine-readable register now includes `seasonFamilyApplicability`: 21 season rows × eight season-scoped families. This is a catalogue/applicability matrix, not a list of real issued cards.

- `CARD_SS`, `CARD_TOTS`, `CARD_POTM`, `CARD_UCL` and `MGR_SS` have a catalogue slot in each season from SS06 through SS26, but each actual issue still requires season-specific source evidence.
- `CARD_UEL` preserves predecessor identity: SS06–SS08 are marked as UEFA Cup historical-predecessor review, not silently relabelled UEFA Europa League. SS09 onward is an eligible UEL catalogue slot subject to campaign evidence.
- `CARD_UECL` is explicitly not applicable before SS21 because the competition did not yet exist; SS21–SS26 slots still require campaign evidence.
- `CARD_CLUB` is conditional on a named club and historically accurate club-season period.
- Every matrix row records `realWorldIssuanceStatus=NOT_VERIFIED`. The 21×8 grid must never be interpreted as proof that a real award, campaign, club edition, manager profile or card was issued in each cell.

The validator now checks the full 18-family partition, unique family codes, canonical season year fields, all 21 matrix rows, all eight family slots per season, the UEFA Cup/UEL predecessor distinction and the UECL start boundary. This closes a catalogue integrity gap without fabricating historical content.
