# DOC-024 — AUD-002 Candidate Decomposition Briefs: Goalkeeping and Ball Interaction

- **Document ID:** DOC-024
- **Version:** 0.1.0
- **Date:** 2026-12-22
- **Status:** PROPOSAL — NOT APPROVED MEASUREMENT CONTRACTS
- **Scope:** Twelve goalkeeper and ball-interaction attributes whose source measurement rows use the repeated generic template.

## 1. Interpretation

Goalkeeper measures must separate perception, positioning, decision, movement and contact execution. Ball-interaction measures must separate first contact, close protection, aerial control and body coordination. These candidate dimensions do not constitute approved contracts.

## 2. Candidate decomposition

| Attribute | Candidate observable dimensions | Boundary / controls | Open questions |
|---|---|---|---|
| ATTR_GK_02 — Bay người | Reach envelope relative to ball trajectory; initiation latency; hand/arm contact quality; landing stability and recovery | Control starting stance, ball speed/height/angle, visibility and dive direction; distinguish reach from reaction/decision | Which dimensions belong to this attribute versus reflexes, positioning and physical power |
| ATTR_GK_04 — Chọn vị trí thủ môn | Goal coverage / open-angle geometry at shot release; positional error from a context-conditioned reference location; adjustment timing | Fix shot origin, ball state, defensive screen and game phase; reference must account for keeper style and tactical instruction | Define the reference-position model without assuming one universal optimal point |
| ATTR_GK_05 — Phán đoán thủ môn | Pre-release prediction of shot direction/trajectory; probabilistic calibration; prediction latency | Freeze evidence at defined pre-release frames; include feints and balanced target prevalence | Separate prediction from reaction after ball release and from visual awareness |
| ATTR_GK_06 — Đối mặt | Quality of hold/advance/close-angle/delay choice; timing and distance of intervention; outcome conditional on striker options | Stratify 1v1 geometry, ball control, defender recovery and keeper starting position; separate choice from execution | Is this a composite ability or should choice and execution be separate attributes/components |
| ATTR_GK_08 — Đấm bóng | Contact-point deviation; punch direction and clearance-zone quality; second-ball danger created | Only include situations where catching is unsafe/unavailable; control ball flight, traffic and contact conditions | Define unsafe-catch eligibility and avoid scoring only by whether the ball leaves the box |
| ATTR_GK_10 — Quyết định băng ra | Go/stay choice quality; intervention timing and intercept-point error; residual goal exposure after action | Control ball-through trajectory, attacker distance/speed, cover defenders and chip threat | Separate decision quality from sprint speed, reach and contact technique |
| ATTR_BALL_01 — Chất lượng tiếp xúc bóng đầu tiên | Ball-state deviation immediately after first contact; control distance; availability of intended next action | Control incoming velocity, direction, spin, height, body orientation and pressure; count first contact only | Define the post-contact measurement instant and separate touch quality from next-action skill |
| ATTR_BALL_03 — Bảo vệ bóng | Ball displacement from protected region; retention under controlled pressure; successful release opportunity | Control pressure direction/intensity, body orientation and legal contact; separate shielding technique from strength | Clarify overlap with ATTR_TECH_05 (che chắn bóng) and ATTR_PHY_05 (sức mạnh) |
| ATTR_BALL_04 — Độ ổn định khi chạm bóng | Within-player variance of contact outcome across matched repetitions; sensitivity to small controlled perturbations | Use repeated matched trials and report dispersion separately from mean quality; adjust for fatigue/learning | Define the number and range of repetitions; distinguish trait consistency from temporary condition |
| ATTR_BALL_05 — Tiếp xúc bóng bằng chân không thuận | Non-dominant-foot contact error and success under matched tasks; within-player dominant/non-dominant gap | Match task, body posture, incoming ball and difficulty between feet; foot dominance source must be known | Is the attribute absolute non-dominant proficiency, asymmetry, or both as separate outputs |
| ATTR_BALL_06 — Khống chế bóng bổng | Post-contact ball-state error; control distance; ability to keep ball in playable zone for next action | Stratify height, speed, spin, drop point, body surface and pressure; separate chest/thigh/foot/head contact types | Define whether different body surfaces require distinct task components |
| ATTR_BALL_07 — Phối hợp thân người với bóng | Temporal/spatial alignment of trunk, hip, support leg and ball; post-contact stability; next-action readiness | Use matched standing/turning/running tasks; control incoming ball and pressure; avoid scoring generic athletic coordination | Define body-segment signals and distinguish from general coordination and first-touch quality |

## 3. Construct separation safeguards

- **Goalkeeper prediction vs reaction:** prediction uses information before ball release; reaction begins after a defined release event.
- **Positioning vs decision to advance:** location quality is distinct from whether to leave the goal.
- **Dive reach vs dive execution:** reachable envelope, initiation and contact/landing quality must not be collapsed without evidence.
- **Ball protection vs shielding:** explicitly review ATTR_BALL_03 against ATTR_TECH_05 before approving either to prevent duplicate constructs.
- **First touch vs aerial control:** aerial control is task-specific; do not count the same first-contact event twice in aggregate scoring.
- **Foot asymmetry vs proficiency:** absolute non-dominant quality and dominant-foot gap answer different questions.

## 4. Required contract fields before approval

Each component requires a defined event boundary, eligible opportunity, body/ball coordinate frame, raw type and unit, direction, task protocol, calibration, provenance, uncertainty, missingness, reliability and construct-validity evidence. All remain TBD.

## 5. Explicit non-decisions

No measure_id, unit, threshold, 0–99 anchor, OVR weight or gameplay effect is approved. No runtime binding is authorized. Existing attribute IDs remain unchanged. No empirical validation is claimed.

## 6. Review gate

Review against DOC-016 operational definitions and workbook sheets 23, 24 and 27. Resolve the explicit overlap questions before promoting candidate dimensions to component records.
