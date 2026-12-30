# Character Face Production Pipeline — v0.1

- Project: Pitch's Legends
- Status: WORKING PRODUCTION SPECIFICATION — derived from the approved Hybrid Character Visual Direction and Character Visual Bible v0.1
- Date: 2026-12-30 (UTC+7)
- Scope: scan-independent face authoring and roster variation; no engine integration or production asset approval.

## 1. Production objective

Create a scalable library of distinct, believable footballer faces without facial scanning. The system combines artist-authored base sculpts, controlled procedural variation, compact morph-target sets and authored materials.

The target is not to procedurally imitate a particular real person. The target is a coherent fictional roster with strong individual identity, anatomical plausibility and controllable production cost.

## 2. Source hierarchy

1. Artist-authored neutral head sculpts are the anatomical and visual-quality source of truth.
2. Face archetypes are curated families of compatible proportions, not rigid demographic labels.
3. Procedural parameters create bounded variation within an archetype.
4. Morph targets support controlled shape variation and facial presentation; they do not replace sound base topology.
5. Textures and materials add surface identity but must not disguise weak geometry or create diversity through skin-color changes alone.

No facial-scan dependency is permitted in the baseline pipeline. Any future scan-derived asset would require a separate rights, consent, provenance and approval path and is not implied here.

## 3. Base sculpt library

Each base sculpt candidate must include:
- neutral frontal, three-quarter and profile review views;
- consistent scale, orientation and neutral facial pose;
- documented topology flow around eyes, mouth, nose, jaw and ears;
- deformation checks for blink, gaze, brow, jaw opening and basic expression poses;
- a provenance record naming author, source method, license/rights status and revision;
- a review state: candidate, approved, rejected or superseded.

Begin with a deliberately small, high-quality set. Expand only after the archetypes prove that they produce meaningfully distinct and anatomically stable variations.

## 4. Parameter model

Use correlated parameter groups with authored constraints. Do not expose every mesh vertex or independent slider to procedural generation.

### 4.1 Structural groups
- Cranial silhouette: head width/length, crown, forehead slope and rear skull profile.
- Midface: cheek breadth/projection, orbital spacing, nose bridge and nose base.
- Lower face: jaw width/angle, chin projection, mouth width and lower-face length.
- Soft tissue: eyelid fullness, cheek volume, lip volume and restrained age-related folds.
- Asymmetry: small, bounded deviations from bilateral symmetry.

### 4.2 Constraint rules
- Parameters must have archetype-specific valid ranges.
- Related parameters must be sampled as a compatible group; for example, jaw width, chin shape and lower-face proportions must not be sampled independently without compatibility checks.
- Extreme combinations must be rejected or clamped by authored rules, never silently repaired into a different identity.
- All generated values must be reproducible from a stable seed plus an explicit generator version.
- A seed alone is not sufficient provenance: store the archetype ID, generator version and resolved parameter values for approved assets.

## 5. Morph-target policy

- Keep the morph set compact and art-directed.
- Define canonical names, neutral reference state, units/ranges and compatibility groups.
- Separate identity-shape morphs from expression/animation morphs.
- Test pairwise and representative multi-morph combinations, especially around eyelids, lips, jaw and cheek volume.
- Avoid corrective-shape explosion; add corrective shapes only where repeatable deformation failures are demonstrated.
- Never assume that a face generated from parameters is automatically compatible with every facial expression or rig state.

## 6. Identity and diversity validation

Every generation batch must produce a review contact sheet under consistent neutral lighting and camera framing.

Review dimensions:
- silhouette distinction in frontal, three-quarter and profile views;
- plausible relationships among facial structures;
- visible identity beyond skin tone, hairstyle or facial hair;
- near-duplicate rate using both parameter-space screening and human visual review;
- stability across supported material and lighting variants;
- absence of broken morph combinations, clipping and obvious asymmetry artifacts.

Parameter distance is only a screening signal. Human visual review remains required before approval.

## 7. Materials and surface identity

- Keep base color, roughness and subsurface response physically plausible and art-directed.
- Skin tone variation must not be treated as a substitute for structural face diversity.
- Freckles, scars, pores, wrinkles and other distinctive details must be authored or generated from approved non-identifying rules.
- Avoid excessive pore contrast, waxy highlights, plastic skin and overdone normal detail.
- Validate the same face under neutral review lighting, daylight and stadium lighting.
- Eye geometry, gaze, eyelids and wetness must be evaluated together; realistic textures cannot compensate for dead-eye presentation.

## 8. Hair and facial-hair compatibility

- Hairline and scalp fit must be checked against every supported head archetype.
- Hairstyles and facial-hair assets are modular but must be reviewed for silhouette, clipping and shading.
- Facial hair must conform to face geometry and must not conceal structural defects during face approval.
- Hair rendering technology remains a target-hardware and camera-distance decision; this specification does not mandate cards, strands or a specific engine feature.

## 9. Quality tiers

- Tier A: individually reviewed face sculpt, material refinement and dedicated expression/deformation QA.
- Tier B: approved archetype plus bounded procedural variation, reviewed for gameplay-camera identity and deformation.
- Tier C: controlled simplification that preserves broad identity cues and avoids visible LOD popping.

Tier assignment is an asset/presentation decision, not a player rating, rarity, position or gameplay-importance value.

## 10. Asset record and reproducibility

Each approved face asset must record:
- stable asset ID and revision;
- base sculpt/archetype ID;
- generator version and seed, if procedural;
- resolved parameter values;
- morph set/version and compatibility status;
- material/texture references;
- author, source method, rights/license and likeness review;
- quality tier and LOD compatibility;
- reviewer and approval state.

Candidate assets must never become canonical roster assets solely because they were generated.

## 11. Acceptance gates

A face-system milestone is accepted only when:
1. Base sculpts pass anatomy, topology and neutral-pose review.
2. Procedural outputs are reproducible and remain inside authored constraints.
3. Contact-sheet review demonstrates meaningful structural diversity.
4. Representative morph combinations pass deformation review.
5. Materials remain plausible across a representative range of lighting and skin tones.
6. Asset provenance and approval state are complete.
7. Representative Tier A/B/C assets are profiled before any numeric performance budget is approved.

No numeric archetype count, slider count, triangle budget, texture budget or roster population mix is approved by this document.

## 12. Explicit non-decisions and restrictions

- No facial scan is required or assumed.
- No real-player likeness is approved.
- No specific base sculpt or generated face is approved for production.
- No final facial rig, shader, hair technology or engine-specific implementation is selected.
- No numeric performance budget is established without representative profiling.
- Unreal technical HOLD remains absolute: this document does not authorize Unreal source/project/config changes, engine builds, Play sessions or runtime tests.
- Cosmetic face/body variation must not alter Player DNA, physical abilities, simulation collision dimensions or match outcomes.
