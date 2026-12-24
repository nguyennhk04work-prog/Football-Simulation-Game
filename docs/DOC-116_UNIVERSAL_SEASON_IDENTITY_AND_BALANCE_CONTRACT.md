# DOC-116 — Universal Season Identity, Gameplay Differentiation and Balance Contract

- **Document ID:** DOC-116
- **Version:** 1.0.0
- **Date:** 2026-12-24
- **Status:** DESIGN SPECIFICATION — USER-DIRECTED PRINCIPLES; SERIES TAXONOMY AND NUMERICAL BALANCE REMAIN SUBJECT TO EXISTING APPROVAL GATES
- **Scope:** Applies to every Player Card season/series and every Manager Card season/profile. This is not an SS-only rule.
- **Parent contracts:** DOC-004, DOC-011, DOC-012, DOC-096, DOC-097, DOC-098, DOC-099, DOC-095; QLDA-002 DEC-016, DEC-018, DEC-019, DEC-020, DEC-021, DEC-025.

## 1. Purpose

Every season card must represent a meaningful, recognizable football version or managerial context. A new card season is not automatically a stronger card, a higher OVR, a higher rarity tier, or a replacement for older cards.

The system must let a player experience a specific football era/season through the card's football identity, gameplay behavior, animation presentation, signature actions, celebrations, historical kit/equipment and context — while preserving the game's already-approved OVR ceiling, attribute semantics, physical constraints, simulation rules and balance limits.

**Core principle: ONE IDENTITY. A SPECIFIC SEASON CONTEXT. A DISTINCT PURPOSE. NO AUTOMATIC POWER CREEP.**

This contract applies equally to:
- SS06, SS07, SS08, SS09 and later SS seasons;
- every other existing or future player-card series/season family;
- Manager Cards and Manager Season Profiles, using the manager-specific dimensions described below.

The family names and complete release taxonomy remain governed by the season-design owner and existing project decisions. This document does not silently approve or rename a card family.

## 2. Binding project invariants

1. **PSCIS four-layer separation remains authoritative:** Player → Player Season Profile → Card Variant → Card Inventory. A new card never creates a new Player identity.
2. **Season Profile is the source of seasonal sporting identity.** Card Variant is a release/presentation variant; it must not invent sporting ability.
3. **OVR ceiling remains DEC-016:** OVR range 40–99; 99 is extremely rare. The OVR formula, position weights and distributions remain subject to the existing simulation/approval gate. This document does not change them.
4. **No attribute, physical, movement, collision, fatigue, stamina, acceleration, strength, jump, speed or action limit may be exceeded because a card is newer, rarer, more expensive, premium, iconic or visually prestigious.** Existing gameplay contracts and runtime constraints remain authoritative. This document introduces no new numeric physics constants.
5. **No superhumanization:** a player profile must remain plausible for the verified player, season and role. Do not combine the best trait from every career period into one fictional player.
6. **Player DNA taxonomy remains the approved nine-group taxonomy** in DOC-011. Sub-attributes, measurements, gameplay bindings and formulas must use their approved/versioned definitions; do not create duplicate attributes to express a season identity.
7. **Specialty/hidden-trait tiers are contextual**, not automatic OVR bonuses. Their trigger, scope and magnitude must obey DEC-020 and approved gameplay contracts.
8. **Simulation is the source of truth.** Animation, signature presentation, celebrations, kits and card visuals communicate the simulated player/state; they do not decide or override match outcomes.
9. **Presentation tier is not gameplay strength.** Gold foil, rarity, effects, frame, release order, price, acquisition difficulty or newer year do not imply superior attributes or match effectiveness.
10. Historical data, artwork, likeness, kit, logo and asset rights must follow the relevant evidence and artwork standards, including DOC-095 and DOC-099.

## 3. Universal Season Identity Profile

Every Player Season Profile / Card Variant combination must resolve to a versioned Season Identity Profile (SIP) or equivalent authoritative domain read model. Do not store authoritative sporting facts only in artwork metadata or UI.

### 3.1 Identity and season provenance
- Stable player_id and player_season_profile_id.
- season_id and explicit season label (for example SS08 = 2007–08).
- club/team and competition context applicable to the profile.
- valid-from/to or season scope; distinguish calendar year from football season.
- evidence references, source dates, confidence and reviewer status.
- data_version, schema_version and provenance for each material field.

### 3.2 Sporting performance and attributes
- Season-specific attribute values sourced from verified evidence.
- Position/role and role distribution for that season.
- Strengths, limitations and trade-offs that made the version distinct.
- Form versus underlying ability kept separate; temporary match state must not overwrite a season baseline.
- OVR provided by the authoritative rating/domain service under existing DEC-016 rules. UI and card renderer must not calculate or inflate OVR.

### 3.3 Football DNA and playstyle
Use the nine approved Player DNA groups:
- Technical;
- Physical;
- Cognitive;
- Attacking;
- Defensive;
- Goalkeeping;
- Ball interaction;
- Movement;
- Form.

Record season-specific profile values and supported behavioral tendencies within existing attribute semantics. The profile must explain what the player tends to do, when, where and under what conditions — not just list ratings.

### 3.4 Animation and movement presentation
Map supported season-appropriate animation families where evidence and assets exist:
- locomotion cadence, gait and running posture;
- acceleration/deceleration and turning style;
- idle, scan, body orientation and preparation;
- first touch, ball carrying and close control;
- passing, shooting, heading, tackling and goalkeeper actions as applicable;
- balance, contact recovery and fall/recovery presentation.

Animation selection must remain compatible with the actual simulation state, movement constraints and contact results. No animation may teleport a player, extend reach, ignore collision, add speed/force or guarantee a successful action.

### 3.5 Signature actions
Record evidence-backed signatures, each with:
- action/signature ID and version;
- historical/season relevance;
- triggering context and preconditions;
- gameplay effect (if any) separately from presentation;
- animation mapping and fallback;
- frequency/eligibility limits;
- QA status.

A signature animation is not a free stat boost. If a signature has a gameplay effect, that effect must be implemented through approved attributes, action mechanics and contextual rules, not an unbounded special-case multiplier.

### 3.6 Celebration and personality presentation
- Season-appropriate celebration set and eligibility.
- Body language, gestures and presentation traits where supported.
- Celebration triggers only after authoritative match events; celebrations cannot change score, clock, possession or player state.
- Avoid assigning a signature celebration to every season if it was not used or representative in that period.

### 3.7 Historical kit and equipment
- Club/national-team kit matching the profile's season/context.
- Correct kit era, colors, sponsor/crest treatment subject to rights and approved visual standards.
- Boots, socks, accessories and other visible equipment only where evidence supports them.
- Kit is cosmetic/presentation context; it must not alter player physical dimensions, collision, speed, stamina or ratings.

### 3.8 AI tendencies and role behavior
- Season-specific positioning, run selection, width/depth, pressing, risk appetite, preferred actions and decision tendencies.
- AI remains perception-limited and context-sensitive under DEC-021/DOC-012.
- Do not encode hindsight or perfect knowledge. Tendencies change decision preference, not physical possibility or guaranteed outcomes.

## 4. Distinct purpose for every card season

Every season/series family must have a written **Season Purpose Statement** answering:

1. Which exact sporting version, event, competition, period or managerial context does it represent?
2. Why does this version deserve a distinct card rather than a cosmetic reissue?
3. What gameplay role, tactical use or collection/history purpose does it serve?
4. Which strengths does it express?
5. Which limitations or trade-offs remain?
6. Which other versions could it be confused with, and how is it distinguished?
7. What evidence supports the profile and its visual identity?

A card season is invalid for release if its only justification is “new season”, “higher OVR”, “more rare”, “better frame” or “more powerful”.

A season's purpose may be:
- a specific historical season (e.g. SS08);
- a distinct phase/era of a career;
- a national-team tournament/period;
- a verified breakthrough, peak, veteran or iconic context;
- a special role or tactical interpretation with clear provenance;
- a manager's specific season/tenure and tactical identity.

These are purpose categories, not a mandate to create all categories or to release every player in every family. Final family names and taxonomy remain under the season-design owner.

## 5. SS season-year mapping

SS year suffix denotes the ending year of the football season:
- SS06 = 2005–06;
- SS07 = 2006–07;
- SS08 = 2007–08;
- SS09 = 2008–09;
- SS10 = 2009–10;
- and so on.

The mapping must be global and consistent. A given SS code must not mean different seasons for different players or clubs. For leagues with different season calendars or exceptional competitions, the profile must store the actual competition/season dates and disclose any mapping exception; do not silently force a false equivalence.

SS is a season-series convention, not a strength ladder. SS17 is not inherently stronger than SS08. A player may be present in selected seasons only when there is sufficient verified evidence and a meaningful distinct profile.

## 6. Non-linear power and card utility model

### 6.1 No automatic progression
- Newer release date does not imply higher OVR or better attributes.
- Rarity, acquisition difficulty, visual effects, price and collection status do not imply match strength.
- Two cards can have equal OVR but materially different attribute distributions, DNA, role behavior, animations and tactical use.
- An older card may be more effective in a particular formation, match plan, opponent matchup or user playstyle.
- A lower-OVR card can have a useful niche without hidden universal bonuses.

### 6.2 Utility is contextual, not a single ranking
Card utility should emerge from:
- player attributes and limitations;
- position/role fit;
- tactical system and instructions;
- teammate interactions;
- opponent behavior;
- match state, space, pressure, fatigue and physical context;
- user execution and decision-making.

Do not define a universal power ranking that makes every newer season strictly dominate older versions.

### 6.3 Preserve trade-offs
Examples (illustrative, not player ratings):
- a faster wide dribbler may offer more 1v1 progression but less box positioning or aerial presence;
- a later penalty-box forward may offer superior movement/finishing in tight spaces but less wide creation;
- a technically gifted creator may improve chance creation without becoming the best sprinter or strongest duelist;
- a veteran profile may read space and choose actions well while having lower repeat-sprint output than an earlier version.

These trade-offs must be evidence-backed for the player/season, not assigned by stereotype.

### 6.4 Balance validation
Before release, compare candidate profiles against:
- same-player other seasons;
- same-position peers;
- different tactical systems;
- multiple match states and opponent styles;
- fatigue and repeated-action scenarios;
- existing OVR and physical/runtime ceilings.

Use scenario-based simulation and telemetry. A single overall rating or one match is insufficient evidence. Do not tune a card above the approved ceiling to make it feel unique; improve identity through role, behavior, trade-offs and presentation.

## 7. Manager Season Identity

Manager Cards use the same “specific season, distinct purpose, no automatic power creep” philosophy, but must not copy player attributes or animation requirements.

Each Manager Season Profile should capture, where verified:
- club/national-team/competition and tenure context;
- tactical philosophy and preferred formations;
- build-up, pressing, defensive block and transition;
- role assignment, width/depth, line behavior and team organization;
- adaptation tendencies and decision preferences;
- strengths, limitations and situational fit.

A later manager card is not automatically better. Different manager seasons may suit different squads, opponents and tactical preferences. Tactical impact is applied through the approved team-AI/domain contract, not by adding fictitious player OVR or physical attributes.

## 8. Animation, signature and presentation integrity

- The simulation determines the action outcome; animation is selected to faithfully present it.
- Animation variation may express era-specific gait, technique or posture, but must stay within the same validated movement/contact envelope.
- Root motion, motion matching and animation warping must not bypass velocity, acceleration, collision, stamina, reach or contact constraints.
- Signature actions require valid state/context, correct foot/body orientation, available space and action capability.
- Celebration starts only from valid events and must respect match flow and control locks.
- Historical kits/equipment are visual assets; no hidden gameplay modifiers.
- When an authentic asset/animation is unavailable, use a documented neutral fallback rather than inventing a false signature.

## 9. Evidence, confidence and missing data

Each material identity claim must carry:
- source reference and source type;
- season/event date;
- player/manager identity confidence;
- profile-field confidence;
- reviewer and review timestamp;
- asset/animation rights and availability status where relevant.

Use explicit states such as verified, supported, provisional, unavailable and rejected. Missing data is not zero and is not permission to invent. If the evidence does not support a distinct version, do not release that version yet.

## 10. Universal acceptance gates

A Player Card season may be approved only when:
1. Player identity and season/context are verified.
2. Purpose statement explains why this card exists.
3. Season profile is distinct and evidence-backed.
4. Attribute semantics and OVR comply with DOC-011 and DEC-016.
5. No attribute or physical/runtime ceiling is bypassed.
6. DNA/playstyle/AI differences are observable and scenario-tested.
7. Animation and signatures are valid, state-compatible and non-exploitative.
8. Celebration is event-gated.
9. Kit/equipment matches the season and rights/asset policy.
10. Visual artwork complies with DOC-095/DOC-099.
11. It has a real tactical/collection use case and meaningful trade-offs.
12. It does not automatically dominate older or other cards.
13. Regression tests cover same-player seasons, peer players and edge cases.
14. All unsupported fields have explicit fallback/status.

A Manager Card season additionally requires verified tenure/context, tactical profile evidence, fit/limitation statement and scenario validation of team-AI behavior.

## 11. CR7 example — season contrast, not final ratings

Illustrative design study:
- **CR7 SS08 (2007–08):** Manchester United-era wide attacker profile; investigate and verify his wide 1v1, acceleration, dribbling, crossing/cutting-in, shooting and set-piece behaviors for that season.
- **CR7 SS17 (2016–17):** Real Madrid-era more central/penalty-area threat profile; investigate and verify positioning, off-ball movement, aerial threat and finishing patterns for that season.

These labels are hypotheses to guide evidence collection, not pre-approved ratings, animation lists or exact gameplay values. Final profiles must be sourced from match footage/data and expert review. Neither version is declared universally stronger.

## 12. Data and implementation boundaries

- Extend the approved Player Season Profile / Manager Season Profile and Card Variant contracts through versioned fields or linked profile documents; do not create a competing identity model.
- Keep historical season profile immutable/versioned. Corrections create a new revision with provenance.
- Card artwork pipeline consumes approved profile references; it must not infer the season from an image.
- Presentation consumes authoritative view models; it must not compute OVR, attributes or tactical effects (DOC-096/098).
- Gameplay consumes approved profile values through domain/application contracts; UI, renderer and animation system cannot author gameplay ratings.
- No new runtime code, numeric constants, physics changes, OVR formula changes, card economy changes or release taxonomy are authorized by this design document alone.

## 13. Required companion workbook

The companion workbook design/card_seasons/UNIVERSAL_SEASON_IDENTITY_SPEC_V1.xlsx is a structured review and planning artifact. It contains:
- universal principles and existing constraints;
- season-purpose matrix;
- SS year mapping;
- Season Identity Profile field matrix;
- player DNA / playstyle / animation / signature / celebration / kit checklist;
- non-linear utility and balance validation;
- manager season profile checklist;
- CR7 SS08 vs SS17 illustrative contrast;
- acceptance gates and decision/status tracking.

Workbook values are design guidance and review fields, not authoritative production player data or final numerical balance values.

## 14. Change control

This document does not amend existing approved decisions. If future work proposes changing OVR range, physical constraints, attribute definitions, gameplay formulas, AI perception rules, animation physics boundaries or economy, it must raise a separate decision/review and preserve backward traceability.

The season-design owner must reconcile final card family names, eligibility and release cadence with this universal contract before production taxonomy is frozen.
