# Facial Deformation Topology Contract v0.1

Date: 2026-12-30

## Scope

Define engine-independent requirements for progressing from the neutral base-head blockout to a reviewable facial topology candidate. The existing Blender blockout and morph manifest are inputs, not proof of deformation-ready geometry.

## Topology regions

The candidate MUST provide continuous, inspectable edge flow around: eye socket and eyelid opening; brow/orbicularis transition; nasolabial and cheek transition; lip perimeter and mouth opening; nostril wings and nose base; jawline and chin; ear attachment; neck transition. Critical loops must not terminate at high-deformation corners without an authored transition.

## Separation of controls

Identity-shape controls and expression/deformation controls remain separate parameter groups. Identity controls describe stable proportions; expression controls describe pose/action deformation. Neither group may encode nationality, ethnicity, demographic inference, real-person identity, Player DNA, ability, OVR or gameplay attributes.

## Required candidate metadata

Record candidate ID/revision, generator/tool version, source blockout hash, topology region coverage, vertex/face counts, manifold status, non-manifold edge list, boundary edge list, degenerate face count, normal consistency, landmark references, morph target IDs, compatibility group, provenance and review disposition.

## Validation

Automated checks: deterministic generation where applicable; no unintended boundary/non-manifold edges; no zero-area faces; consistent winding; region landmark coverage; unique morph IDs; valid identity/expression group references; compatible vertex counts and topology hashes for every morph target. Automated topology checks do not replace deformation review.

## Deformation review set

Review neutral, blink, squint, brow raise/lower, smile, frown, jaw open, lip pucker, cheek raise and nostril flare. Capture front, 3/4 and profile under neutral clay and controlled lighting. Inspect eyelid closure, lip seal, pinching, volume loss, self-intersection and silhouette stability.

## Disposition

Use ACCEPT_FOR_NEXT_REVIEW, REVISE, REJECT or HOLD_FOR_EVIDENCE. No candidate is production-approved solely by schema or manifold tests.

## Constraints

No facial scan dependency; no Unreal Engine build or runtime test while engine work is on HOLD.