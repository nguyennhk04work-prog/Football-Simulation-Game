# Character Visual Bible — v0.1

- Project: Pitch's Legends
- Status: WORKING STANDARD — derived from approved Hybrid Character Visual Direction
- Date: 2026-12-30 (UTC+7)
- Parent decision: `docs/CHARACTER_VISUAL_DIRECTION_HYBRID_2026-12-30.md`
- Scope: visual language and asset-production criteria; not an approved final model or engine implementation.

## 1. Visual identity

Pitch's Legends uses a grounded, premium football-simulation look:
- Human anatomy, athletic proportions, believable weight and silhouette.
- Artist-directed realism rather than scan-dependent photorealism.
- Faces should feel individually authored, not like a small set of interchangeable templates.
- Materials should read naturally under stadium, daylight, tunnel and neutral review lighting.
- Avoid exaggerated cartoon proportions, plastic skin, over-sharpened pores, waxy specular response and uncanny facial features.

The target is a coherent roster, not maximum polygon or texture density on every character.

## 2. Character quality tiers

These are production tiers, not gameplay/player-importance ratings.

### Tier A — Hero / close-camera quality
For selected players and close-up presentation:
- Highest approved face sculpt and material detail.
- Carefully authored hairline, brows, eyes, ears, lips and facial silhouette.
- More detailed skin breakup and facial microstructure where it survives the intended camera distance.
- Dedicated QA for facial expression and deformation.

### Tier B — Standard roster quality
The scalable default:
- Strong facial identity and believable anatomy at normal gameplay camera distances.
- Controlled procedural variation from approved archetypes.
- Optimized material and hair complexity.
- LODs preserve silhouette and facial readability.

### Tier C — Background / distant quality
For players rarely seen close:
- Preserve body silhouette, skin/hair color family and broad facial identity cues.
- Simplify geometry, materials and hair transparencies aggressively but cleanly.
- No obvious silhouette collapse, color popping or sudden face changes across LOD transitions.

The final population mix and exact budgets remain unapproved until representative assets are profiled.

## 3. Body and proportion language

- Use anatomically plausible adult-athlete proportions with variation across height, limb length, torso, shoulder/hip breadth and muscle distribution.
- Avoid a single exaggerated “ideal footballer” body.
- Body variation must remain compatible with one shared rig and predictable animation deformation.
- Separate visible body shape from gameplay attributes. Cosmetic body sliders must not silently change speed, strength, stamina, collision dimensions or Player DNA.
- Any simulation-relevant dimensions must be explicit, separately specified and validated by Simulation/Architecture.

## 4. Face system

### 4.1 Artist-authored foundations
Create a curated set of high-quality base head sculpts and facial archetypes. Each archetype must be reviewed for anatomy, silhouette, age presentation and deformation suitability.

### 4.2 Procedural variation
Use bounded, correlated parameter groups rather than independent random sliders:
- Craniofacial proportions: head length/width, forehead, cheek and jaw relationships.
- Mid/lower face: cheek projection, nose bridge/tip/width, philtrum, mouth width and chin.
- Eye region: orbital shape, spacing, eyelid form, brow ridge and brow shape.
- Ear: size, angle and projection.
- Soft-tissue variation: subtle asymmetry and age-appropriate folds.

Parameters must have safe ranges and compatibility constraints. Avoid combinations that produce anatomically implausible faces. Variation must be deterministic from stable seeds when used for generated roster content.

### 4.3 Morph targets
- Use morph targets for controlled facial-shape variation and required expression/deformation support.
- Define a consistent naming convention, neutral reference pose and range semantics.
- Test combinations, not only each morph in isolation.
- Do not assume every facial parameter needs a separate morph; prefer a compact, art-directed control set.

### 4.4 Identity and diversity QA
- Compare generated faces as a contact sheet under neutral lighting.
- Detect near-duplicates using both parameter distance and visual review; parameter difference alone is insufficient.
- Review across skin tones, age presentations and hair styles to ensure the face system does not collapse diversity into superficial texture changes.
- Never use protected real-person likeness as a procedural target without documented rights and approval.

## 5. Skin, eyes, hair and facial detail

### Skin
- Physically plausible roughness/specular response with restrained subsurface contribution.
- Texture variation should support skin tone and natural variation without relying on excessive pore contrast.
- Validate across a representative range of skin tones and lighting environments.

### Eyes
- Separate geometry/material treatment for cornea/iris/sclera as supported by the chosen rendering pipeline.
- Prevent dead-eye appearance, excessive wetness, incorrect gaze and clipping.
- Eye direction and eyelid behavior must remain credible through animation.

### Hair and facial hair
- Modular, reusable hairstyles with controlled silhouette variation.
- Scalp/hairline fit must be checked for every supported head archetype.
- Beard, moustache and stubble must integrate with face shape and skin shading.
- Hair cards/strands/geometry strategy is a later pipeline decision informed by target hardware and camera distance; no technique is mandated here.

### Detail
- Use geometry where silhouette or deformation requires it; use textures/material response for detail that does not affect silhouette.
- Avoid adding high-frequency detail that aliases or disappears at gameplay camera distance.

## 6. Clothing and modularity

- Separate body, kit, socks, boots, gloves and goalkeeper-specific equipment where modularity provides real production value.
- Kit fit must respect body variation without visible clipping or floating.
- Cloth folds should support movement and contact without turning presentation into a physics authority.
- Team identity, badges, sponsor marks and real-world kit likeness require separate rights/provenance approval.
- Generic prototype kit assets may be used for pipeline validation but must be labeled as samples.

## 7. Rigging and deformation readiness

This document defines requirements, not a final skeleton:
- A common body rig must support running, sprinting, acceleration/deceleration, turning, planting, kicking, jumping, landing, shielding and contact poses.
- Shoulder, hip, knee, ankle, wrist, neck and facial deformation require pose-based review.
- Skinning must avoid collapsing joints, volume loss and visible twisting in high-stress football poses.
- Facial rig scope should prioritize eye aim, blinks, brows, jaw and a restrained set of expression controls.
- Presentation animation remains non-authoritative: it must not alter simulation outcomes.

## 8. Asset data and provenance

Every production candidate should carry:
- Stable asset identifier and version.
- Source/author and creation method.
- Rights/license and likeness status.
- Archetype and procedural seed (where applicable).
- Mesh, UV, material and texture set references.
- Rig/skeleton compatibility.
- Quality tier and LOD set.
- Review state: candidate, approved, rejected or superseded.

Candidate status is not production approval. Real-player identity/likeness and licensed club assets require explicit rights and approval evidence.

## 9. Performance and validation

Do not invent budgets before measuring representative assets. The pipeline must report:
- Triangle/vertex counts by LOD.
- Texture dimensions and memory footprint.
- Material/section count.
- Hair geometry and transparency cost.
- Animation/skinning cost where measurable.
- Render cost at agreed camera distances and representative crowd/player counts.
- LOD transition behavior and memory residency.

Test a representative matrix:
- Tier A/B/C characters.
- Diverse face/body archetypes and skin tones.
- Stadium/daylight/tunnel lighting.
- Neutral pose plus sprint, turn, kick, jump and contact poses.
- Close, gameplay and distant camera distances.

Acceptance requires visual review plus measured performance. A good still render alone is insufficient.

## 10. Current non-decisions

Not approved by v0.1:
- Final engine/rendering implementation or Unreal integration.
- Exact triangle, texture, memory, draw-call or frame-time budgets.
- Final skeleton, facial rig, hair technology or shader model.
- Final count of head archetypes, morph targets or hairstyles.
- Final player population mix across quality tiers.
- Any specific real-player likeness, licensed kit or production asset.

Unreal technical HOLD remains absolute. This visual bible can guide standalone modeling and asset-pipeline planning but does not authorize Unreal source/project/config changes, engine builds, Play sessions or runtime tests.
