# DOC-020 — AUD-002 Candidate Decomposition Briefs: Technical Attributes

- **Document ID:** DOC-020
- **Version:** 0.1.0
- **Date:** 2026-12-22
- **Status:** PROPOSAL — NOT APPROVED MEASUREMENT CONTRACTS
- **Scope:** Ten technical attributes whose source measurement rows use the repeated generic template.

## 1. How to read this document

The candidate dimensions below are derived from each attribute's existing operational definition, distinction, and scenario in workbook V2.1. They are decomposition prompts for review, not finalized measure components. No measure IDs, units, numerator/denominator, protocols, weights, or validator rules are assigned here.

Each candidate must pass three checks before it becomes a component:
- It measures the named attribute rather than a neighboring attribute.
- The observable can be captured reliably in a controlled scenario.
- Its context/opportunity controls and uncertainty can be specified.

## 2. Candidate decomposition table

| Attribute | Candidate observable dimensions (no component IDs yet) | Boundary / control that must be preserved | Open questions |
|---|---|---|---|
| ATTR_TECH_02 — Chạm bước một | Ball position/distance after the first contact; directional deviation from the intended next-action zone; conditional success of the next action | Only the first touch after reception; control pass speed, spin, height, arrival direction and available next action | Define the target zone relative to the next action; separate touch quality from teammate/opponent context |
| ATTR_TECH_03 — Khống chế bóng gần | Ball-to-player operating distance during close control; deviation during direction changes; corrective-touch frequency; possession-loss events | Tight-space repeated contacts; do not absorb general possession retention or successful take-ons | Define eligible control intervals and what counts as a corrective touch or unforced loss |
| ATTR_TECH_05 — Che chắn bóng | Retention duration under legal contact; ball displacement from protected zone; successful release/pass after shielding | Opponent pressure direction/intensity and body orientation must be controlled; do not turn this into a strength score | Separate shielding execution from referee foul decisions and teammate availability |
| ATTR_TECH_08 — Chọc khe | Pass trajectory/arrival error relative to the receiver's run corridor; arrival timing relative to the receiving window; conditional receiver access | Freeze or record receiver run and defensive-line movement; do not score the receiver's run skill as passer skill | Define the passable corridor and receiving window without hindsight leakage |
| ATTR_TECH_09 — Tạt bóng | Landing-point error; height/trajectory profile; spin/curve profile; conditional delivery into a defined contest zone | Record delivery location, ball state and target/contest configuration; exclude the decision of when/where to cross | Define whether delivery accuracy and contest advantage are separate components |
| ATTR_TECH_11 — Dứt điểm | Shot placement error; contact/strike consistency; conditional execution quality given a defined shot opportunity | Separate execution after choosing to shoot from shot selection and opportunity quality; control body posture, foot and pressure | Decide whether keeper response is a control variable or a separately modeled outcome |
| ATTR_TECH_14 — Vô-lê | Contact consistency while ball is airborne; shot-direction/target error; stability across ball heights and incoming trajectories | Ball must not contact ground before strike; distinguish from heading and ordinary grounded finishing | Define airborne contact window and comparable incoming-ball difficulty |
| ATTR_TECH_16 — Độ xoáy | Ball angular velocity; spin-axis deviation; resulting trajectory curvature/deviation under controlled launch conditions | Measure spin as a ball-flight property; do not duplicate total pass/shot accuracy | Establish sensor/telemetry feasibility and whether spin axis is stable enough for a component |
| ATTR_TECH_17 — Đá phạt | For direct shots: target/trajectory error; for lofted delivery: landing-point and target-zone error | Preserve the source distinction between direct free kick and lofted delivery; keep penalty kicks separate | Decide whether the two free-kick task types need separate components or a task-type covariate |
| ATTR_TECH_18 — Phạt đền | Shot target deviation; placement repeatability across attempts; execution consistency under a defined pressure condition | Control target zones and attempt conditions; do not use raw goals scored as the sole ground truth or absorb goalkeeper psychology | Define pressure manipulation and goalkeeper-quality adjustment without hindsight |

## 3. Shared protocol requirements

For every eventual component, the contract author must specify:
- the unit and physical dimension (currently TBD);
- raw value type and raw direction (currently TBD);
- eligible opportunity and exclusion rules;
- numerator/denominator if a rate is selected;
- controlled scenario and protocol version;
- source, timestamp, calibration and provenance;
- uncertainty and minimum evidence;
- missingness and status semantics;
- acceptance tests and double-counting guard.

## 4. Explicit non-decisions

- No measure_id is minted in this document.
- No candidate is promoted to an approved component.
- No unit is inferred from the generic template.
- No component is assigned an OVR weight or gameplay effect.
- No runtime binding is authorized.
- Existing attribute IDs and taxonomy are unchanged.

## 5. Next review gate

Review the ten briefs against DOC-016 operational definitions and the corresponding workbook rows. After domain review, convert only accepted dimensions into component-level registry entries; keep rejected or unresolved dimensions as TBD. Then add positive/negative fixtures before validator expansion.
