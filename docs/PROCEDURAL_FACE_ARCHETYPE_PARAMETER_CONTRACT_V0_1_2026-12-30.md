# Procedural Face Archetype Parameter Contract v0.1

- Date: 2026-12-30
- Status: production research specification; not a shipped generator or approved character asset.
- Parent: scan-independent Hybrid Character Visual Direction and face production pipeline.

## 1. Scope

Define a controllable, artist-reviewable parameter layer for producing plausible human face variation without facial scans. The system must be usable with a shared base topology and compatible morph targets, with hero-player refinement remaining possible.

This contract does not claim that a morph-target rig, mesh, shader, or runtime generator already exists. It defines the data contract and review gates needed before implementation.

## 2. Coordinate and normalization contract

All shape parameters are dimensionless offsets from a versioned neutral reference head, not absolute centimetres and not player attributes.

- `0.0` means the neutral reference shape.
- `-1.0` and `+1.0` are the validated negative/positive limits for that specific morph target, not universal anatomical extremes.
- A parameter range narrower than [-1, +1] is allowed when a target has a smaller safe deformation envelope.
- Parameters must be finite; out-of-range values are rejected or explicitly clamped by an offline authoring tool. Runtime silent clamping is prohibited.
- The neutral reference mesh, topology revision, morph-target revision and unit convention must be pinned in every generated candidate record.

## 3. Parameter groups

| Group | Parameters | Main visual effect | Required guardrail |
|---|---|---|---|
| Cranial mass | cranialWidth, cranialHeight, foreheadSlope, occipitalDepth | Overall head silhouette | Preserve plausible skull volume and scalp clearance |
| Midface | cheekProjection, cheekWidth, midfaceHeight, zygomaticDefinition | Cheek and midface structure | Avoid pinching, hollow intersections and abrupt planes |
| Jaw and chin | jawWidth, jawAngle, chinWidth, chinProjection, chinHeight | Lower-face silhouette | Preserve mouth/jaw closure and neck transition |
| Brow and eyes | browDepth, browHeight, eyeSpacing, eyeSocketDepth, upperLidVolume, lowerLidVolume | Eye region and expression range | Keep eyeballs seated; prevent eyelid penetration and asymmetry drift |
| Nose | bridgeWidth, bridgeDepth, noseLength, tipProjection, alarWidth | Nose bridge, tip and base | Preserve nostril openings and facial intersection |
| Mouth | mouthWidth, upperLipVolume, lowerLipVolume, philtrumLength, mouthProjection | Lip shape and lower midface | Preserve lip closure, phoneme deformation and dental clearance |
| Ears | earSize, earProtrusion, earRotation | Ear silhouette | Preserve attachment and head/hair compatibility |
| Surface detail | poreScale, wrinkleIntensity, roughnessVariation | Material-level age/detail cues | Must not encode nationality, ethnicity, identity or Player DNA |

Parameters are independent controls at the data layer, but the generator may use a versioned compatibility model to prevent anatomically invalid combinations. Any coupling must be inspectable and reproducible.

## 4. Archetype seeds

Archetypes are broad shape starting points, not demographic categories, identities, nationalities or personality types. Each archetype stores a parameter vector and permitted variation envelope. Names below are production labels only:

1. **Balanced** — near-neutral proportions with moderate variation headroom.
2. **Broad lower face** — increased jaw/chin envelope, balanced by cheek and neck transition.
3. **Long midface** — increased midface/cranial vertical envelope with eye/nose/mouth alignment checks.
4. **Compact midface** — reduced midface envelope while preserving airway/nose and mouth clearances.
5. **Prominent cheek structure** — increased zygomatic/cheek envelope with controlled under-eye transition.
6. **Soft contour** — reduced angular definition and smoother jaw/cheek transitions.

No archetype may be mapped to a real person, demographic class, nationality, ethnicity, role, position, ability, rating, or Player DNA field. Avoid deterministic face-to-stat associations.

## 5. Variation and reproducibility

- Candidate generation is deterministic for the tuple (generatorVersion, baseMeshRevision, archetypeId, seed, parameterEnvelopeRevision).
- Store the seed and resolved parameter vector; never rely on a seed alone for archival reproduction.
- Correlated variation is allowed only through an explicit, versioned covariance/constraint model reviewed by artists.
- Do not generate random independent values across every parameter; that produces incoherent faces and deformation artifacts.
- Symmetry is the default for primary anatomy. Small authored asymmetry may be introduced through a separate, bounded layer with explicit review.
- Hair, facial hair, skin material and expression variation are separate modules and must not alter the underlying identity parameter record.

## 6. Mesh and deformation acceptance

Every archetype and parameter-envelope revision must pass:
- frontal, 3/4-left, 3/4-right and profile captures;
- neutral expression plus representative speech/smile/frown extremes;
- neutral clay and final material under controlled lighting;
- eye, eyelid, nostril, lip, ear and jaw intersection checks;
- hairline, facial-hair and headgear compatibility;
- LOD silhouette and deformation review;
- no collapsed topology, flipped normals, non-manifold geometry or visible morph seams;
- comparison at full, gameplay and thumbnail presentation scales.

A failed combination must be rejected with a failure code; do not silently repair the vector and call it accepted.

## 7. Candidate record

Each candidate must persist:
- candidateId, generatorVersion, baseMeshRevision, topologyRevision;
- archetypeId, seed, resolved parameter vector, constraintModelRevision;
- morphTargetSetRevision, materialSetRevision and hair/facial-hair module revisions;
- capture-set references and automated validation results;
- reviewer, review timestamp, disposition and failure taxonomy;
- source/rights provenance for any authored reference material.

Disposition values remain: `ACCEPT_FOR_NEXT_REVIEW`, `REVISE`, `REJECT`, `HOLD_FOR_EVIDENCE`. Acceptance at this stage means only eligible for the next production review, not canonical or release-ready.

## 8. Implementation boundary

The next implementation stage is a DCC-side parameter validator and deterministic candidate manifest, followed by a small artist-authored morph-target proof. Do not start Unreal integration while the project-wide Unreal HOLD is active. Do not fabricate mesh assets or claim visual quality from parameter documentation alone.
