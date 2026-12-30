# Season Card Family Motifs and Safe-Area Contract — v0.1

- Project: Pitch's Legends
- Date: 2026-12-30 (UTC+7)
- Status: WORKING DESIGN SPECIFICATION — not final artwork or release approval
- Parent: Season Card Design System & Approved Season Register v0.1
- Scope: family-specific internal motif grammar, information safe zones and visual QA

## 1. Purpose and boundary

The annual silhouette board establishes 18 distinct non-rectangular outer contours across nine families and two adjacent season editions. Its repeated internal guide strokes are scaffolding only. This contract replaces those generic guides with a family-specific motif language while protecting portrait, identity and data legibility.

The outer contour is the card shape. Do not put a rectangular frame around it and call the result non-rectangular. Motifs must remain inside the contour and must not create a second competing silhouette.

This is a design specification, not approval of final vector art, real player images, club marks, competition marks, card data or release content.

## 2. Shared information zones

Every family must preserve the same semantic information hierarchy, even when its motif differs:

1. **Identity zone:** portrait/cutout and face recognition.
2. **Name zone:** player or manager display name with Vietnamese diacritics and long-name fallback.
3. **Primary data zone:** position/role and OVR only when the relevant data gate is approved.
4. **Affiliation zone:** club/national-team or manager affiliation, subject to rights and source validation.
5. **Edition zone:** season, competition/event and card-family identity.
6. **Decorative zone:** family motif and annual signature, never allowed to obscure required information.

Do not assign fixed pixel dimensions before the layout is rendered at the agreed target sizes. Define safe areas in normalized card coordinates and validate them against actual portrait crops, type metrics and long localized strings.

## 3. Family-specific motif grammar

### 3.1 Season Core — Apex Facet / Flowline Crest
- SS 26/27: three-plane crown facet, restrained radial pitch-grid engraving and a central axis.
- SS 27/28: offset crown ridge, asymmetric shoulder bevel cue and a continuous touchline flow motif.
- Invariant: premium everyday season identity; ornament remains quieter than portrait and name.
- Avoid: dense pitch lines, tiny coordinates or a trophy-like central emblem.

### 3.2 TOTS / Performance — Vector Wing / Splitstream Wing
- SS 26/27: short forward-swept vector channels converging toward a velocity spine.
- SS 27/28: staggered splitstream channels with a broken double-spine rhythm.
- Invariant: collective performance and forward motion.
- Avoid: literal feathers, sharp micro-spikes and any implication that the card shape alone encodes OVR.

### 3.3 POTM — Single Laurel Medal / Orbit Medal
- SS 26/27: one restrained laurel arc and a single medal-axis engraving.
- SS 27/28: offset orbit ring with paired medal-axis interruptions.
- Invariant: monthly recognition/medal language.
- Avoid: dense wreaths, realistic medal hardware and ornament that competes with the portrait.

### 3.4 Continental Cup — Prism Cup / Interlock Cup
- SS 26/27: abstract cup-stem geometry expressed as two converging facets and one vertical groove.
- SS 27/28: interlocking side facets and a split central groove.
- Invariant: continental competition prestige without copying a protected trophy.
- Avoid: exact trophy silhouettes, federation/competition marks without rights and excessive cup detail.

### 3.5 Heritage / Icon — Archive Arch / Dynasty Arch
- SS 26/27: restrained archival arch engraving and a small stepped base.
- SS 27/28: deeper arch profile with paired relief bands and interrupted keystone rhythm.
- Invariant: historic depth and crafted engraving.
- Avoid: faux aging over portrait/data, ornate borders and real-world hall-of-fame marks without approval.

### 3.6 Event / Special — Shard Rift / Twin Orbit
- SS 26/27: three controlled diagonal shard cuts with a single negative-space break.
- SS 27/28: two offset orbit arcs and a separated lower shard.
- Invariant: special-event asymmetry and controlled energy.
- Avoid: hairline bridges, deep cutouts that damage thumbnail recognition or random particle noise.

### 3.7 National Team — Pennant Frame / Banner Fold
- SS 26/27: vertical pennant seam with a restrained woven-line field.
- SS 27/28: folded-banner shoulder cue and crossed-weave field.
- Invariant: ceremonial national-team identity.
- Avoid: unlicensed flags, federation crests or colour-only nationality cues. Nationality is data, not a decorative inference.

### 3.8 Manager Season — Tactical Compass / Touchline Ledger
- SS 26/27: four shallow directional cues around a simplified pitch-grid center.
- SS 27/28: paired touchline rails with a segmented tactical-board center.
- Invariant: manager/organization identity, clearly distinct from player award cards.
- Avoid: implying a manager has player attributes or using illegible miniature formations.

### 3.9 Manager Event — Maestro Seal / Architect Seal
- SS 26/27: one diagonal command stroke within an asymmetric seal.
- SS 27/28: offset double ridge with a split formation-diagram cue.
- Invariant: event-linked leadership identity.
- Avoid: literal signatures, real-person handwriting and decorative complexity that resembles a player award family.

## 4. Annual identity test

For each family, compare SS 26/27 and SS 27/28 side by side under identical rendering conditions:

- The outer contour must differ visibly in monochrome.
- The internal motif must differ in topology/rhythm, not merely hue or year text.
- The family invariant must remain recognizable.
- The pair must remain distinguishable with all colour removed.
- The two editions must not be mistaken for two unrelated families.
- No motif may rely on tiny text, micro-lines or colour alone to prove annual distinction.

A family fails if its only visible difference is palette, rarity treatment, player image or season label.

## 5. Safe-area and layout validation

Build overlays for:
- portrait/cutout bounding region and crop tolerance;
- nameplate and longest expected localized name;
- primary data and position/role;
- affiliation and edition markers;
- decorative exclusion region.

Review each family at:
1. Full-card size.
2. Collection/inventory tile.
3. Small thumbnail.
4. Monochrome silhouette mask.
5. High-contrast accessibility treatment.

At each size, verify:
- portrait face and body crop remain readable;
- text never crosses the outer contour or critical motif strokes;
- diacritics, accents and descenders are not clipped;
- long names have deterministic wrapping/truncation rules;
- no decorative line becomes a false border at thumbnail size;
- non-rectangular contour remains recognizable against both light and dark UI surfaces.

## 6. Vector and production constraints

- Use editable vector paths for outer contours and family motifs.
- Keep outer contour paths semantically separate from internal motif paths so automated QA can count and validate them independently.
- Avoid self-intersections, sub-pixel bridges, fragile spikes, deep notches and narrow negative spaces that disappear under downscaling.
- Preserve a clean mask/alpha boundary for portrait compositing.
- Keep the original source vector immutable once a review candidate is submitted; revisions create a new version and retain provenance.
- Do not bake player portrait, stats or licensed marks into the generic family template.

## 7. Review record and acceptance gates

Each family/year candidate must record:
- family ID, season ID and motif revision;
- outer-contour revision and internal-motif revision;
- normalized safe-area overlay revision;
- full/tile/thumbnail review images;
- localization strings tested;
- rights/provenance status for any non-generic mark;
- reviewer disposition: ACCEPT_FOR_NEXT_REVIEW, REVISE, REJECT or HOLD_FOR_EVIDENCE.

Structural SVG tests may validate path counts and geometry uniqueness. They cannot approve aesthetics, legibility, safe areas, rights or final production art. Human visual review remains mandatory.

## 8. Current next step

Produce nine paired family motif boards using the existing 18-contour SVG as the base. Replace generic guide strokes with the family-specific motifs above, add semantic safe-area overlays as a separate review layer, and run the full-card/tile/thumbnail comparison. Keep all outputs as candidates until visual review is complete.
