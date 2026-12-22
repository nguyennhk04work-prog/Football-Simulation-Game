# DOC-021 — AUD-002 Candidate Decomposition Briefs: Physical Attributes

- **Document ID:** DOC-021
- **Version:** 0.1.0
- **Date:** 2026-12-22
- **Status:** PROPOSAL — NOT APPROVED MEASUREMENT CONTRACTS
- **Scope:** Five physical attributes whose source measurement rows use the repeated generic template.

## 1. Interpretation

The candidate observables are derived from the workbook's existing scenarios and control variables. They are not approved measures. Do not assign units, thresholds, component IDs, normalization, OVR weights or gameplay effects from this document alone.

## 2. Candidate decomposition

| Attribute | Candidate observable dimensions | Boundary / controls | Open questions |
|---|---|---|---|
| ATTR_PHY_01 — Tăng tốc | Time-to-distance from controlled start; velocity-time curve; initial acceleration profile over the defined sprint segment | Same surface, footwear class, start posture, signal, direction and load; separate maximum-speed phase from initial acceleration | Which segment(s) define the attribute; how to model reaction-to-signal separately from movement onset |
| ATTR_PHY_03 — Nhanh nhẹn | Completion time for prescribed 45°/90°/180° cuts; path deviation; braking-to-reacceleration transition quality; balance/error on exit | Match approach speed, cut angle, distance, cue timing, surface and dominant/non-dominant turn direction | Separate pre-planned change-of-direction from reactive agility; avoid double counting acceleration and top speed |
| ATTR_PHY_04 — Thăng bằng | Post-contact/post-rotation center-of-mass or trunk deviation; time to regain stable posture; support-loss/extra-step events | Standardize contact impulse/direction, base of support, movement speed and landing task; distinguish static from dynamic balance | Define acceptable stability state and whether contact tolerance is a separate physical trait |
| ATTR_PHY_09 — Phối hợp cơ thể | Sequence-order errors; inter-segment timing offsets; movement synchronization; repeatability of a prescribed multi-segment pattern | Use the same movement sequence, cadence/cue and task complexity; record body-segment coordination without scoring technical ball skill | Which body segments and coordination patterns are essential; how to avoid overlap with general motor control |
| ATTR_PHY_10 — Độ linh hoạt | Active range of motion in task-relevant joints; functional movement restriction/compensation; side-to-side asymmetry where relevant | Record joint, movement plane, active/passive condition, warm-up and measurement method; do not reward extreme range without functional relevance | Which joints are relevant to football actions; how to distinguish mobility from flexibility and pathological hypermobility |

## 3. Cross-attribute separation

- **Acceleration vs agility:** acceleration is straight-line speed development from a defined start; agility requires a direction-change task and may include reactive cue processing.
- **Balance vs coordination:** balance is stability and recovery of posture; coordination is temporal/spatial organization of multi-segment movement.
- **Flexibility vs performance:** range of motion is not automatically better; only task-relevant range and functional limitation are potentially meaningful.
- Avoid using one raw outcome (e.g. total drill time) as a proxy for multiple attributes without an explicit decomposition and ablation plan.

## 4. Required contract fields before approval

Each eventual component still needs: raw type, physical unit/dimension, raw direction, task eligibility, protocol and version, equipment/calibration, environmental controls, source/provenance, uncertainty, missingness, reliability target, validity evidence and acceptance tests. All remain TBD until supported by a reviewed protocol.

## 5. Explicit non-decisions

- No measure_id is minted.
- No unit or threshold is assigned.
- No 0–99 anchor, OVR weight or gameplay effect is approved.
- No runtime binding is authorized.
- Existing attribute IDs and taxonomy remain unchanged.
- No empirical validation is claimed.

## 6. Review gate

Review against DOC-016 operational definitions and workbook sheets 19 and 27. Accept or reject each candidate dimension before converting it into a component-level registry entry. Keep unresolved dimensions pending.
