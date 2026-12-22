# DOC-025 — AUD-002 Candidate Decomposition Briefs: Movement and Condition

- **Document ID:** DOC-025
- **Version:** 0.1.0
- **Date:** 2026-12-22
- **Status:** PROPOSAL — NOT APPROVED MEASUREMENT CONTRACTS
- **Scope:** Three remaining attributes using the repeated generic measurement template.

## 1. Candidate decomposition

| Attribute | Candidate observable dimensions | Boundary / controls | Open questions |
|---|---|---|---|
| ATTR_MOVE_02 — Giảm tốc | Braking distance from a defined initial velocity; time to reach a stable target speed/stop; overshoot error relative to target point; post-braking stability | Control initial speed, approach direction, surface, footwear, body load and stopping instruction; separate planned stop from reactive stop | Which initial velocity bands and stopping tasks represent football movement; avoid overlap with agility and balance |
| ATTR_MOVE_08 — Điều phối chuyển động | Inter-segment timing and trajectory alignment across run–stop–turn–jump–landing sequence; sequence error; repeatability under matched cues | Predefine sequence and cue timing; control fatigue and task complexity; separate coordination from raw speed, jump height and technical ball skill | Which sub-actions belong in the canonical sequence and whether task families need separate components |
| ATTR_COND_01 — Độ ổn định phong độ | Within-player residual performance variance across comparable opportunities; sensitivity of residual performance to context shifts; repeatability across sessions | Adjust for opportunity quality, minutes, opponent, role, tactics, injury, fatigue and environmental conditions; distinguish stable ability from state fluctuation | Define observation window, minimum exposure, missing-data model and separation from temporary form, fatigue and injury state |

## 2. Construct separation safeguards

- **Deceleration vs agility:** deceleration is controlled reduction of velocity; agility includes direction change and may include reactive information.
- **Movement coordination vs general coordination:** ATTR_MOVE_08 concerns organization of locomotor sequences; ATTR_PHY_09 concerns broader body coordination. Review overlap before either is finalized.
- **Performance stability vs current form:** stability is dispersion over a defined period after context adjustment; a single form/state value is not stability.
- **Trait vs state:** condition attributes may be profile/state variables rather than permanent baseline ability. Their lifecycle and time window must be explicit.

## 3. Required contract fields before approval

Specify the task/observation window, eligibility, context adjustment, raw type/unit, direction, protocol/version, source/provenance, uncertainty, missingness, reliability and validation evidence. These remain TBD.

## 4. Explicit non-decisions

No measure_id, unit, threshold, 0–99 anchor, OVR weight or gameplay effect is approved. No runtime binding is authorized. Existing attribute IDs remain unchanged. No empirical validation is claimed.

## 5. Review gate

Review against DOC-016 operational definitions and workbook sheets 25 and 27. In particular, resolve the overlap between ATTR_MOVE_08 and ATTR_PHY_09, and define the temporal profile semantics for ATTR_COND_01 before component decomposition.
