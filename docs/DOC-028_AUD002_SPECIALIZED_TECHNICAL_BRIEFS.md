# DOC-028 — AUD-002 Candidate Decomposition Briefs: Specialized Technical Attributes

- **Document ID:** DOC-028
- **Version:** 0.1.0
- **Date:** 2026-12-22
- **Status:** PROPOSAL — NOT APPROVED MEASUREMENT CONTRACTS
- **Scope:** Nine technical attributes with more specific measurement proposals in workbook V2.1.

## 1. Candidate decomposition

| Attribute | Candidate observable dimensions | Boundary / controls | Open questions |
|---|---|---|---|
| ATTR_TECH_01 — Kiểm soát bóng | Conditional possession retention in a defined control task; ball-position error relative to playable control envelope | Control pressure, ball speed/direction/spin, role and opportunity; distinguish control from close dribbling and shielding | Define whether retention and spatial error are separate components or one task-level outcome |
| ATTR_TECH_04 — Rê bóng | Conditional successful progression past a defender while retaining control; path/ball deviation relative to intended route | Stratify 1v1 approach angle, defender behavior, space and foot; exclude pass/shot quality after the dribble | Define success endpoint and how to account for defender skill and tactical support |
| ATTR_TECH_06 — Chuyền ngắn | Arrival-position error; angular deviation; probability of reaching a pre-defined target zone | Control pass distance, target movement, pressure, foot, ball state and available lane; report raw error and opportunity-adjusted outcome separately | Define target zone geometry and whether pass force/arrival timing are distinct |
| ATTR_TECH_07 — Chuyền dài | Long-pass landing error and angular deviation; target-zone probability; flight/arrival profile where telemetry supports it | Stratify distance, height, wind/ball conditions, target movement and pressure; distinguish lofted switch from driven pass | Define long-pass task taxonomy and how to normalize difficulty |
| ATTR_TECH_10 — Tầm nhìn chuyền bóng | Detection of viable passing options before execution; option-set coverage; selection of a viable target under a frozen state | Freeze game state and available information; separate identifying options from technical pass execution and decision value | Clarify construct overlap with awareness, spatial awareness and decision-making |
| ATTR_TECH_12 — Sút xa | Shot placement error and target-zone probability from defined outside-box zones; conditional execution quality | Control distance, angle, body posture, pressure, foot and ball state; separate shot selection and goalkeeper response | Define distance/angle bands and whether shot power is a control or a separate attribute |
| ATTR_TECH_13 — Lực sút | Ball exit speed/kinetic output under standardized strike conditions; repeatability across comparable strikes | Control ball, contact location, approach, foot, body posture and measurement distance; do not infer from goal outcome | Decide whether peak ball speed or effective power at target is intended; define sensor feasibility |
| ATTR_TECH_15 — Đánh đầu | Head-contact location error; direction/placement error; controlled contact quality across incoming trajectories | Control ball height/speed/spin, approach, jump/position and opponent pressure; separate aerial duel success from heading execution | Define attacking vs defensive heading tasks and whether they need distinct components |
| ATTR_TECH_19 — Khả năng dùng chân không thuận | Non-dominant-foot task success and spatial execution error across matched technical tasks; dominant/non-dominant gap as a separate descriptive comparison | Match task difficulty, body orientation, incoming ball and pressure between feet; foot dominance provenance required | Decide whether this attribute represents absolute weak-foot skill, asymmetry, or both |

## 2. Construct separation safeguards

- **Ball control vs dribbling:** control concerns maintaining a playable ball state; dribbling concerns progression/manipulation against an opponent.
- **Passing vision vs decision-making:** vision concerns identifying viable options; decision-making concerns selecting among them in context.
- **Shot power vs shot accuracy:** exit speed/output and placement are distinct observables; goal/no-goal is not a substitute for either.
- **Heading execution vs aerial duel:** contact execution must be separated from jumping, positioning and opponent contest.
- **Weak-foot proficiency vs asymmetry:** absolute non-dominant performance and inter-foot difference must not be collapsed without an approved construct definition.

## 3. Contract requirements still pending

Every eventual component needs task taxonomy, raw type/unit, reference frame, eligible opportunities, target-zone definition, difficulty controls, raw direction, protocol version, provenance, uncertainty, missingness, reliability and validity evidence. All remain TBD.

## 4. Explicit non-decisions

No measure_id, unit_code, thresholds, 0–99 anchors, OVR weights or gameplay effects are approved. No runtime binding is authorized. No empirical validation is claimed.
