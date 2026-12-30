# Base Face Anatomy and Morph-Target Compatibility Contract — v0.1

- Status: WORKING PRODUCTION SPECIFICATION — no mesh or face asset is approved
- Date: 2026-12-30 (UTC+7)
- Parent: Hybrid Character Visual Direction, Character Visual Bible v0.1 and Face Production Pipeline v0.1
- Scope: scan-independent base head topology, neutral reference, morph grouping and deformation evidence
- Engine status: engine-independent authoring only; Unreal remains HOLD

## 1. Purpose

Define a repeatable anatomy/topology and morph-compatibility target for artist-authored base head sculpts. The goal is a high-quality fictional footballer roster with believable individual faces, not a procedural likeness of real people. The system must not depend on facial scanning.

## 2. Base-head master requirements

Every base-head revision must declare:
- stable base mesh ID and revision;
- topology revision and coordinate/unit convention;
- neutral head pose and neutral expression reference;
- facial landmark set revision;
- UV layout and texture-set revision;
- supported identity morph set and expression-control set;
- supported hairline, ear and facial-hair attachment zones;
- deformation review status and author/provenance record.

The neutral master is the reference for all identity offsets and deformation comparisons. Do not use an expression pose as the identity baseline.

## 3. Topology and edge-flow contract

### 3.1 Required anatomical flow zones

The sculpt must provide controllable, continuous edge flow around:
1. Orbital rim and eyelid opening, including inner/outer canthus support.
2. Brow ridge and forehead transition.
3. Nose root, bridge, alar base, nostril and tip transition.
4. Cheek/zygomatic plane and nasolabial transition.
5. Mouth opening, lip borders, corners and philtrum.
6. Mandible, jaw angle, chin and lower-face transition.
7. Ear attachment and visible outer ear structure.
8. Neck transition and under-jaw volume.

The topology should support deformation with clean loops and predictable surface flow. Quad-dominant topology is preferred in deforming facial regions; triangles/poles may be used in low-deformation or carefully validated zones. This is a quality requirement, not a fixed polygon-count rule.

### 3.2 Structural failure conditions

Reject or revise a base sculpt when:
- eye/mouth openings cannot deform without pinching, tearing or silhouette collapse;
- eyelid loops intersect the eyeball through supported blink/gaze states;
- mouth corners detach from the facial surface during jaw/lip motion;
- nose base/nostril geometry collapses under expression;
- jaw/chin transitions produce obvious discontinuities in profile or three-quarter views;
- ear, hairline or neck attachments create gaps, clipping or unsupported topology;
- the neutral mesh hides major defects behind hair, beard, texture or lighting.

## 4. Landmark and measurement semantics

Use a versioned, artist-authored landmark set for consistent comparison. Landmarks describe geometric relationships, not demographic identity.

Required landmark groups:
- cranial envelope: crown, forehead, occipital extremum, left/right widest cranial points;
- eye region: inner/outer canthi, pupil centers in neutral gaze, brow apex, orbital rim references;
- nose: nasion/root, bridge centerline, tip, subnasale and alar extremes;
- midface: left/right zygomatic points and cheek-plane references;
- mouth: philtrum endpoints, cupid's bow, mouth corners and lower-lip center;
- lower face: left/right gonial points, chin extremum and mandibular contour;
- ears: attachment top/base and helix extremum;
- neck: jaw/neck transition and neck centerline.

Measurements must state whether they are linear, angular, normalized to head height/width, or surface/plane references. Do not mix coordinate spaces or compare raw measurements across differently scaled meshes.

## 5. Morph and control taxonomy

Keep identity-shape variation separate from expression/animation controls.

### 5.1 Identity-shape morph groups

- Cranial: width, height, length, crown and occipital depth.
- Forehead/brow structure: slope, brow depth and brow height.
- Orbital: eye spacing, socket depth and supported lid-volume shape.
- Midface: cheek width/projection, zygomatic definition and midface height.
- Nose: bridge width/depth, nose length, tip projection and alar width.
- Lower face: jaw width/angle, chin width/projection/height.
- Mouth structure: mouth width, philtrum length and neutral lip-volume relationships.
- Ears: size, protrusion and rotation.
- Bounded asymmetry: small left/right deviations with an explicit aggregate limit.

Identity morphs are evaluated in neutral expression first. They must not be used as substitutes for facial animation controls.

### 5.2 Expression and animation controls

Keep these as a separate control namespace:
- blink and eye closure;
- eye aim/gaze;
- brow raise/furrow;
- jaw open/close and lateral jaw motion;
- lip seal, smile/frown, funnel/pucker and cheek response;
- optional restrained expression combinations.

Do not add every control as an identity parameter. Eye aim may be a rig/control rather than a vertex morph. The chosen implementation must be documented and validated.

## 6. Compatibility matrix

Each morph target must declare:
- canonical name and stable ID;
- owning group and neutral reference;
- allowed range and units;
- compatible and incompatible groups;
- whether it is identity-shape or expression/animation;
- required corrective support, if any;
- supported archetype/base-mesh revisions;
- validation status.

Mandatory combination tests:
- orbital spacing × socket depth × upper/lower lid volume;
- brow depth × forehead slope × eye aim;
- cheek projection × nose projection × midface height;
- nose bridge × alar width × tip projection;
- jaw width × jaw angle × chin projection;
- mouth width × lip volume × jaw open;
- ear protrusion × head width × hairline module;
- asymmetry × all major bilateral structures;
- simultaneous blink, gaze, brow and jaw movement.

A single-morph pass does not imply pairwise or multi-morph compatibility. Add corrective shapes only after a repeatable failure is demonstrated and recorded.

## 7. Neutral and expression capture set

For every base mesh and candidate morph set, capture consistent:
- frontal, 3/4 left, 3/4 right and both profiles;
- neutral expression and neutral gaze;
- blink closed/open;
- gaze left/right/up/down;
- brow raised/furrowed;
- jaw closed/open;
- one combined expression stress pose.

Use the same camera focal length, scale, neutral review lighting and background across comparisons. Add daylight/stadium lighting only after geometry/deformation review.

## 8. Validation and disposition

Each candidate report must include:
- base mesh/topology/landmark revisions;
- morph set and generator revisions;
- all tested single, pairwise and multi-morph combinations;
- annotated failures and affected landmarks;
- frontal/three-quarter/profile capture set;
- deformation and silhouette notes;
- candidate provenance and author;
- disposition: ACCEPT_FOR_NEXT_REVIEW, REVISE, REJECT or HOLD_FOR_EVIDENCE.

Acceptance sequence:
1. Neutral anatomy and silhouette.
2. Topology/edge-flow readiness.
3. Single identity morphs.
4. Pairwise and multi-morph identity combinations.
5. Expression controls and simultaneous stress poses.
6. Hair/ear/facial-hair compatibility.
7. Materials under representative lighting.
8. LOD identity continuity and target-platform profiling.

No candidate advances by hiding a geometry defect with texture, hair, facial hair, lighting or a lower LOD.

## 9. Non-decisions and safeguards

- No facial scan, scan-derived dataset or real-person likeness is required or assumed.
- No demographic, ethnicity, nationality or protected-identity labels are inferred from archetype or morph values.
- No base sculpt, mesh, morph set or generated face is approved by this contract.
- No fixed vertex count, triangle budget, texture resolution, shader, hair technique or runtime budget is invented.
- Cosmetic morphology must not alter Player DNA, OVR, physical ability, simulation collision dimensions or match outcomes.
- No Unreal source/project/config edits, engine builds, Play sessions or runtime tests are authorized.

## 10. Next production artifact

The next evidence-bearing deliverable is an artist-authored neutral base-head blockout with frontal/three-quarter/profile views, a topology-flow overlay and landmark annotation. It remains a candidate until the gates above pass.


## 11. Machine-readable candidate manifest

The companion schema `Design/Characters/base_face_morph_set.schema.json` and validator `Design/Characters/validate_base_face_morph_set.py` define a strict metadata contract for candidate base meshes, neutral references, normalized landmarks, identity morphs, expression/rig controls, compatibility references, capture sets and provenance.

The schema/validator can verify manifest consistency, but cannot inspect mesh topology, surface continuity, actual vertex deformation, corrective shapes, skinning or visual quality. Passing the manifest tests is not a base-head acceptance decision. All geometry and deformation gates in this specification remain mandatory.
