# Base Head Blockout Candidate Generator — v0.1

## Deliverable

`Design/Characters/generate_base_head_blockout.py` is a Blender Python generator for an engine-independent, neutral head-and-neck proportion blockout. It creates:
- one deterministic, closed, quad-dominant loft mesh using authored cranial/jaw/neck profile rings;
- separate proxy volumes for eye sockets, brows, nose, mouth and ears;
- a dedicated candidate collection that can be regenerated without modifying the rest of the Blender scene.

The front of the head is -Y. The profile rings cover neck base, neck transition, jaw/chin, jaw angle, cheek/midface, temple, forehead and crown.

## Important limitations

- This is a silhouette/proportion blockout, not production facial topology.
- Separate facial proxy volumes are not integrated into the head surface.
- No eyelid, nostril, lip-opening, oral cavity, ear cartilage or deformation loops are claimed.
- No UVs, textures, skin shader, hair modules, rig, corrective shapes, LODs or final vertex budget are supplied.
- The script does not save or export automatically. Review and save a candidate explicitly in Blender.
- Unreal remains HOLD; no engine integration or build is part of this deliverable.

## Validation

The pure mesh generator can be tested without Blender:
`python -m unittest discover -s Design/Characters -p 'test_base_head_blockout.py' -v`

Tests verify deterministic vertices/faces, closed manifold edge incidence, quad side loops and rejection of malformed profile rings. The Blender scene assembly function itself requires Blender's `bpy` runtime and is not executed by the Python-only CI.
