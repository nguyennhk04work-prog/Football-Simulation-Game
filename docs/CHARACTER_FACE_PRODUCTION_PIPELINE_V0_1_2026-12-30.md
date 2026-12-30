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


## 13. Correlated generation and validation matrix — production detail

The parameter groups above are not independent random sliders. Generation must use a constrained, art-authored dependency model so that a plausible variation in one region does not create anatomically unrelated combinations elsewhere.

### 13.1 Dependency graph and sampling order

Use the following dependency order as the default authoring model; an archetype may refine it, but must document the refinement:

1. **Head foundation:** cranial width/length, crown profile, forehead slope and rear skull establish the global volume envelope.
2. **Facial placement:** orbital spacing, eye-line height, nose root and mouth-line position are resolved relative to that envelope.
3. **Midface relationships:** cheek breadth/projection, nose bridge/base and midface length are sampled as a compatible group.
4. **Lower-face relationships:** jaw width/angle, chin projection, mouth width and lower-face length are sampled together against the midface and cranial envelope.
5. **Soft tissue:** eyelid, cheek, lip and fold parameters are constrained by the underlying structural geometry.
6. **Asymmetry:** small local deviations are applied last, with a bounded total asymmetry budget and explicit left/right validation.
7. **Presentation layers:** skin detail, hairline, hairstyle and facial hair are attached only after structural face validation.

This is a dependency order for authoring and validation, not a claim that every character must be generated by a single procedural algorithm.

### 13.2 Required compatibility relationships

| Parameter relationship | Required validation | Failure to reject |
|---|---|---|
| Cranial width × orbital spacing | Eye placement remains anatomically plausible and within the authored skull envelope | Eyes drift toward the sides or compress unnaturally |
| Forehead slope × brow/orbit depth | Brow transition remains coherent in profile and three-quarter views | Brow floats, clips or creates a broken forehead plane |
| Nose bridge × nose base × midface length | Bridge transition and nostril/base placement remain continuous | Pinched bridge, detached base or implausible projection |
| Cheek projection × orbital depth × nose projection | Midface planes remain coherent across all three views | Cheek/eye intersections, flat or overbuilt midface |
| Jaw width × jaw angle × chin projection | Mandible and chin form one continuous lower-face structure | Detached-looking chin, abrupt jaw break or extreme taper |
| Mouth width × lip volume × jaw width | Mouth remains seated on the lower face and deforms cleanly | Lip corners leave the facial plane or mouth exceeds support geometry |
| Eyelid fullness × eye shape × gaze | Blink and gaze preserve eye contact and prevent lid/eyeball intersection | Dead-eye appearance, clipping or exposed gaps |
| Asymmetry × all structural groups | Asymmetry remains subtle, intentional and stable from both sides | Accidental distortion or a different identity after mirroring |

### 13.3 Generation-batch test matrix

Every candidate generator revision must be exercised against a fixed, versioned test matrix:

- **Archetype coverage:** each supported archetype, including low/mid/high parameter regions and boundaries. Do not infer demographic identity from archetype labels.
- **Seed reproducibility:** same seed + same generator version + same archetype + same resolved constraints must produce the same parameter record and geometry output within the declared pipeline tolerance.
- **Boundary rejection:** deliberately invalid cross-group combinations must be rejected with a recorded reason, not silently clamped into an untraceable face.
- **Pairwise morphs:** each morph against neutral and its documented incompatible/compatible partners.
- **Multi-morph stress cases:** representative eye/brow/cheek, nose/midface, mouth/jaw and expression combinations, including simultaneous blink, gaze, jaw opening and brow movement.
- **View coverage:** frontal, three-quarter and profile; neutral and expression poses.
- **Presentation coverage:** neutral review lighting, daylight and stadium lighting; with and without hair/facial-hair overlays.
- **LOD continuity:** compare identity cues and silhouette across intended LOD transitions once target platform budgets are established.

### 13.4 Batch review evidence

Each batch report must retain:
- generator and archetype revisions, seeds and resolved parameter records;
- number of generated, rejected, manually reviewed and approved candidates;
- rejection counts grouped by constraint family;
- near-duplicate candidates flagged by parameter screening and final human review;
- annotated contact sheets with consistent views and lighting;
- morph/deformation failure cases with the exact parameter and morph combination;
- material/lighting failures and corrective actions;
- reviewer decisions and asset provenance links.

Do not set pass-rate, near-duplicate or visual-diversity numeric thresholds until a representative artist-reviewed baseline exists. Establish the baseline first, then propose thresholds for owner approval.


## 14. Review execution protocol and failure taxonomy

A batch review must use the same capture protocol for every candidate so that apparent diversity is not caused by camera, pose, lighting or expression changes.

### 14.1 Canonical capture set

For each candidate, capture:
- frontal, three-quarter-left, three-quarter-right and profile views;
- neutral expression plus blink, gaze-left/right, jaw-open and brow movement;
- neutral clay/material view and final skin/material view;
- neutral review lighting, daylight and stadium lighting;
- bald/neutral hair presentation and at least one compatible hairstyle; facial hair is a separate overlay review;
- the same framing, focal length, head scale and background across candidates.

The capture set is a review standard, not a final in-game camera or engine mandate.

### 14.2 Failure taxonomy

Record each failed candidate against one primary category and any secondary categories:

| Category | Examples | Required disposition |
|---|---|---|
| Structural anatomy | broken cranial envelope, jaw discontinuity, detached chin | reject parameter combination or return to sculpt author |
| Feature placement | orbital drift, nose/mouth misalignment, cheek-eye intersection | reject with parameter dependency trace |
| Deformation | blink clipping, lip separation, jaw collapse, gaze intersection | reject morph combination; revise compatibility constraints |
| Surface/material | waxy skin, excessive specular, pore noise, tone inconsistency | material iteration; do not hide structural defects |
| Modular compatibility | hairline gap, facial-hair clipping, scalp intersection | reject affected module/archetype pairing |
| Identity/variation | near-duplicate outputs, accidental extreme asymmetry | flag for artist review; do not auto-approve by seed count |
| LOD/presentation | silhouette pop, loss of eye/nose/jaw cues | record distance/LOD and defer numeric budget until target profile |

### 14.3 Candidate disposition record

Every reviewed candidate receives exactly one disposition:
- `ACCEPT_FOR_NEXT_REVIEW`: passes the current gate but is not a production asset.
- `REVISE`: potentially valid after a named sculpt, parameter, morph or material correction.
- `REJECT`: violates a structural, rights, provenance or compatibility rule.
- `HOLD_FOR_EVIDENCE`: cannot be judged because required views, provenance or target-platform evidence is missing.

The record must include candidate ID, generator/archetype revision, seed, resolved parameters, morph set, reviewer, failed categories, correction owner and next review revision. No candidate advances by default when evidence is missing.

### 14.4 Diversity review without demographic inference

Reviewers should compare measurable geometric variation and visual similarity, not assign ethnicity, nationality or demographic labels from generated geometry. Archetype names are production geometry groupings only. The system must not encode Player DNA, ability, nationality or real-person identity into face-generation parameters.


## 15. Procedural archetype parameter contract

- Added `docs/PROCEDURAL_FACE_ARCHETYPE_PARAMETER_CONTRACT_V0_1_2026-12-30.md`.
- Establishes normalized morph-target parameter groups, six non-demographic shape archetype seeds, deterministic generation provenance, mesh/deformation acceptance gates and candidate record requirements.
- This remains a data/production contract. No morph-target rig, DCC validator, generated face mesh or Unreal asset is claimed. Unreal HOLD remains active.


## 16. Candidate manifest schema

- Added `Design/Characters/procedural_face_candidate.schema.json` as a strict JSON Schema for the candidate identity, generator/base-mesh revisions, archetype, seed, normalized parameter vector, morph/material revisions, provenance and disposition.
- Unknown fields are rejected; parameter offsets are constrained to [-1, +1]. The schema deliberately contains no demographic, nationality, real-person identity, Player DNA or ability fields.
- Schema validity does not prove mesh validity. A DCC validator and deformation/capture evidence are still required.


## 17. Candidate manifest validation tooling

- `Design/Characters/validate_procedural_face_candidate.py` validates a candidate JSON manifest against `procedural_face_candidate.schema.json` using JSON Schema Draft 2020-12, including date-time format checking.
- Install the optional validator dependency with `python -m pip install jsonschema`, then run from the repository root:
  - `python Design/Characters/validate_procedural_face_candidate.py path/to/candidate.json`
  - `python -m unittest discover -s Design/Characters -p 'test_validate_procedural_face_candidate.py'`
- The unit cases cover a valid manifest, out-of-range morph offset, unknown demographic field and unknown parameter key.
- This validates data shape and declared bounds only. It does not validate morph-target existence, anatomical plausibility, mesh intersections, topology, rig deformation, rights or visual acceptance. Those remain separate gates.


## 18. Automated contract CI

- Added `.github/workflows/character-face-contract.yml` to compile the character-design tooling, validate the Draft 2020-12 schema itself, and run the candidate-manifest unit tests on Python 3.12.
- Pinned the validator dependency in `Design/Characters/requirements.txt` (`jsonschema==4.23.0`).
- CI verifies manifest structure and declared parameter bounds only. It does not establish mesh topology, deformation quality, facial likeness, rig compatibility, or production acceptance.


## 19. Base anatomy and morph-target compatibility contract

The companion specification `docs/BASE_FACE_ANATOMY_AND_MORPH_TARGET_COMPATIBILITY_V0_1_2026-12-30.md` defines the base-head neutral reference, anatomical edge-flow zones, landmark semantics, identity-vs-expression control separation, morph compatibility matrix and rejection conditions.

Apply the documents together:
- This pipeline owns the generation, reproducibility, material, modular compatibility and roster-diversity workflow.
- The companion contract owns base mesh/topology readiness, landmark conventions and deformation compatibility evidence.
- A candidate cannot pass the pipeline's acceptance gate until its neutral anatomy, topology, identity morphs, expression controls and combined deformation states pass the companion contract.
- Do not infer demographic labels from the archetype or morph vector; the six existing archetype IDs remain structural art-direction seeds only.
- No numerical mesh, texture, shader or runtime budget is introduced by the companion contract.
- Unreal technical HOLD remains absolute.
