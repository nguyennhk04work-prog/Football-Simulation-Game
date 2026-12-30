# Character Visual Direction — Hybrid

- Project: Pitch's Legends / Football Simulation Game
- Status: APPROVED VISUAL DIRECTION
- Decision date: 2026-12-30 (UTC+7)
- Scope: character visual direction and production principles
- Approval: explicit Project Owner approval in Session 01 on 2026-12-30

## 1. Approved direction

Pitch's Legends adopts **Hybrid Character Visual Direction**, targeting a deliberate balance between visual quality and runtime performance.

Hybrid is defined as:
- Realistic human anatomy, body proportions, silhouette and athletic movement.
- Artist-crafted facial identity; the pipeline must not depend on facial scanning or access to scanned likeness datasets.
- Procedural face variation and morph targets layered over carefully authored base meshes.
- High-quality, physically based skin, eye, hair and clothing materials, with scalable rendering cost.
- Selective handcrafted refinement for important or distinctive player identities.
- LOD-aware geometry, materials, hair and facial detail so the system scales to a large roster.

This is not a photoreal-scan requirement and not an exaggerated cartoon/stylized direction.

## 2. Facial production without facial scans

The production pipeline must be viable without facial-scan hardware, datasets or licenses. The intended methods are:
1. Artist-authored base head meshes and sculpted facial archetypes.
2. Procedural parameters for controlled variation of facial proportions and features.
3. Morph targets / blend shapes for supported facial-shape variation.
4. Artist-authored texture sets and material variation for skin tone, roughness, age cues and surface detail.
5. Handcrafted refinement for selected high-priority identities where justified by scope and rights.

Procedural generation must preserve anatomical plausibility and avoid obvious repeated-face patterns. Random parameter noise alone is not an acceptable diversity strategy.

## 3. Quality and performance principles

- Establish a representative hero-quality sample and scalable roster-quality sample before committing to production budgets.
- Define measurable budgets for triangle count, texture memory, material slots, hair complexity, shader cost and LOD transitions during the asset-pipeline specification.
- Use LODs and scalable material/detail tiers; do not globally lower face quality to solve a performance problem without profiling.
- Validate visual quality across varied lighting, skin tones, camera distances and animation poses.
- Avoid uncanny facial deformation, eye shading defects, hair clipping and visible LOD popping.
- No numerical budgets are approved by this decision; they require platform profiling and sample-asset evidence.

## 4. Character system boundaries

- Visual body profile and player gameplay attributes are separate data domains.
- Appearance does not automatically change Player DNA, OVR, physical capability or match simulation parameters.
- Any gameplay-relevant body dimensions must be explicit, separately defined, sourced and validated; they must not be inferred from cosmetic sliders.
- Character identity, likeness, artwork rights and approval status must be tracked. Candidate assets are not canonical or production-approved by default.
- Do not reproduce a real player's likeness without the required rights and approval.

## 5. Production workstream

The Character Design & Player Visual Production workstream may proceed independently of Unreal integration:
1. Visual bible: proportions, face language, silhouette, skin/hair/material standards and quality tiers.
2. Base character: neutral adult athlete sample with a documented topology and material structure.
3. Face system: archetypes, procedural controls, morph-target compatibility and diversity QA.
4. Body and kit modularity: body variation, kit interfaces, boots, goalkeeper variants and position-neutral base assets.
5. Rigging readiness: skeleton/deformation requirements for locomotion, turns, kicking, contact and facial presentation.
6. Asset validation: naming, scale, topology, UV, texture, LOD, rights/provenance and review checklist.

## 6. Unreal restriction

The existing Unreal technical HOLD remains absolute. This approval does not authorize Unreal source/project/config changes, engine integration, builds, Play sessions or runtime tests. Asset specifications, standalone concepts and engine-independent production planning may proceed without touching Unreal.

## 7. Acceptance gates

The direction is approved, but production acceptance requires:
- A visual bible and documented quality tiers.
- At least one representative base character and a set of visibly distinct facial variations.
- Review of anatomy, facial identity, materials, hair, deformation readiness and roster diversity.
- Measured performance/memory data for representative quality tiers on the agreed target hardware.
- Rights/provenance and approval records for any real-person likeness or external source asset.

No specific character model, face, likeness, numeric performance budget or production asset is approved by this direction document.
