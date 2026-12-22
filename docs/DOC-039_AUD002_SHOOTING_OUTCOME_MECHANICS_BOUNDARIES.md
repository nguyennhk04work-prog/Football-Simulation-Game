# DOC-039 — AUD-002 OVL-004 Shooting Outcome and Mechanics Boundary Proposal

- **Document ID:** DOC-039
- **Version:** 0.1.0
- **Date:** 2026-12-22
- **Status:** DOMAIN-REVIEW CANDIDATE — NO MEASURE CONTRACT APPROVED
- **Source basis:** Workbook V2.1 sheets 18, 27 and 04; OVL-004 membership cross-checked against `data/measurement_contract/overlap_review.csv`.
- **Related cluster:** OVL-004 — ATTR_TECH_11 through ATTR_TECH_16.

## 1. Scope and source-defined intent

| Attribute | Source-defined construct | Candidate event window | Boundary to preserve |
|---|---|---|---|
| ATTR_TECH_11 — Dứt điểm | Execute an ordinary shot toward goal, focusing on accuracy and contact quality after the shot has been selected | Standard finishing attempt, with ordinary grounded/settled-ball and defined in-box scenarios | General shot execution; not whether to shoot, long-shot specialization, maximal ball speed, volley, header or spin generation |
| ATTR_TECH_12 — Sút xa | Execute a shot from outside the penalty area with suitable accuracy and trajectory | Shot attempt from explicitly defined outside-box distance/angle bands | Distance-specific shot execution; not raw shot power and not the decision to attempt a long shot |
| ATTR_TECH_13 — Lực sút | Generate initial ball velocity under comparable technique, posture and contact conditions | Standardized strike task with target/trajectory instruction held constant | Ball-speed generation; high speed is not equivalent to accuracy, shot quality or good decision-making |
| ATTR_TECH_14 — Vô-lê | Execute a shot while the ball remains airborne after a pass, rebound or aerial delivery | Aerial-ball strike before the ball touches the ground | Contact/strike execution in an airborne-ball state; not choosing the position or reading the ball's landing point |
| ATTR_TECH_15 — Đánh đầu | Intentionally contact and direct the ball with the head for a shot, pass or clearance | Header contact episode with controlled delivery and approach conditions | Head-contact execution and direction; not jumping capacity, aerial positioning or anticipation |
| ATTR_TECH_16 — Độ xoáy | Generate and control ball spin axis/rate through a kick, affecting the resulting trajectory | Standardized strike with a specified spin objective | Spin generation/control; not generic shot or pass accuracy |

The workbook defines these as candidate baseline abilities with higher-is-better ability direction, but does not approve a calibrated 0–99 score. Raw measures may have different directions and units; do not reverse or combine them without an approved measurement model.

## 2. Decompose the shot sequence

For analysis, distinguish:

1. **Opportunity and context:** ball state, location, angle, defensive pressure, goalkeeper position, body posture and available options.
2. **Perception and choice:** whether a shot is appropriate and which target/action is selected. This is not TECH_11..16 execution.
3. **Contact mechanics:** foot/head surface, contact point, timing, body configuration and strike impulse.
4. **Ball flight:** initial velocity, direction, spin, trajectory and aerodynamic response.
5. **Goal outcome:** whether the ball crosses the line, is saved, blocked or misses.

A goal is a downstream outcome jointly determined by execution, opportunity, goalkeeper, defenders and stochastic variation. It is not a clean standalone label for any one shooting attribute.

## 3. Candidate task decomposition

### A. General finishing — ATTR_TECH_11
Use a defined set of ordinary finishing situations, primarily inside the penalty area. Freeze or record the selected target and shot type. Capture:
- target/endpoint error and angular error;
- contact quality and ball trajectory;
- shot outcome as a secondary, context-adjusted measure;
- incoming ball state, body posture, foot, pressure and goalkeeper context.

Exclude dedicated long-shot, volley, header and set-piece tasks from the baseline finishing test, or label them as separate strata. Do not score shot selection as execution quality.

### B. Long-shot execution — ATTR_TECH_12
Use outside-box distance and angle bands defined before data collection. Capture endpoint/angular error, trajectory class and target-zone attainment. Stratify by distance, angle, foot, pressure and ball state. Do not let raw distance or goal rate dominate the score; difficulty and goalkeeper/defender context must be modeled.

### C. Strike power — ATTR_TECH_13
Measure initial ball velocity after contact in standardized strikes. Hold target instruction, approach, ball state, contact type and posture as constant as practical. Report velocity distribution and uncertainty separately from target error. Do not treat a faster ball as a better shot when it misses the intended target.

### D. Volley execution — ATTR_TECH_14
Control delivery height, speed, lateral direction, spin and timing window. Record contact timing, contact stability, target error and resulting trajectory. Separate the quality of the delivery from the player's strike response; use matched delivery feeds or model delivery difficulty explicitly.

### E. Header execution — ATTR_TECH_15
Control the incoming aerial delivery and characterize opponent/contact conditions. Measure head-contact direction, velocity transfer and target error. Record jump height, take-off timing, body position and opponent challenge as covariates or separate constructs; do not credit all aerial success to header technique.

### F. Spin generation — ATTR_TECH_16
Specify intended spin axis/direction and target trajectory. Measure angular velocity/spin axis and resulting trajectory deviation under controlled strike conditions. Separate intentional bend from unwanted spin/dispersion. Test both foot and strike-surface/technique strata where supported.

## 4. Pairwise separation tests

| Pair | Controlled contrast | Evidence needed |
|---|---|---|
| TECH_11 vs TECH_12 | Matched target/pressure conditions across in-box vs outside-box distance bands | Distance-specific execution adds reliable information beyond general finishing after difficulty adjustment |
| TECH_11 vs TECH_13 | Same target task, independently vary power instruction and assess target error vs initial velocity | Power and accuracy show separable response profiles; no assumption that one is a proxy for the other |
| TECH_11 vs TECH_14 | Same target objective with settled/grounded ball vs airborne ball | Airborne contact skill adds incremental validity beyond ordinary finishing |
| TECH_11 vs TECH_15 | Compare foot strike and header contact under matched target/ball-arrival conditions | Header-specific contact execution remains distinct after controlling jump and aerial positioning |
| TECH_11/12 vs TECH_16 | Same shot target with neutral-spin vs specified-spin task | Spin control predicts trajectory shaping independently of generic target accuracy |
| TECH_12 vs TECH_13 | Outside-box shots with target and distance fixed, measure velocity and target error independently | Long-shot accuracy is not reducible to strike velocity |
| TECH_14 vs TECH_15 | Matched aerial feeds with foot volley vs deliberate head contact | Different contact mechanics and task outcomes are reliable and non-interchangeable |

All contrasts are proposed tests. They have not been run and do not establish discriminant validity.

## 5. Cross-cluster boundaries and confounds

- **ATTR_MENTAL_01 — Bình tĩnh:** pressure-related performance change may affect all shot tasks. Treat calmness as a contextual moderator/candidate construct, not as an execution label. Match or model pressure and avoid counting the same pressure decrement in both attributes without an explicit model.
- **ATTR_ATTACK_03 — Di chuyển trong vòng cấm:** arrival position and run choice affect the quality of the shooting opportunity. Freeze the receiving/arrival position in execution tests or model it separately.
- **ATTR_TECH_17 — Đá phạt and ATTR_TECH_18 — Phạt đền:** separate set-piece task families outside OVL-004 membership. They may reuse strike telemetry but have distinct setup, target, wall/keeper and pressure constraints; do not silently fold them into general finishing.
- Goalkeeper skill and starting position, defender blocks, shot lane and goalkeeper visibility.
- Ball mass/pressure/condition, spin on arrival, bounce, pass speed and height.
- Foot, body orientation, approach speed, balance, fatigue and animation/input assistance.
- Distance, angle, target size, pressure, match state and tactical instruction.
- Shot opportunity selection and no-shot decisions; these are not failed execution attempts.
- Outcome attribution and survivorship: goals-only samples omit misses/blocks/saves and create severe selection bias.

## 6. Candidate review posture

| Attribute | Provisional posture | Reason |
|---|---|---|
| ATTR_TECH_11 | KEEP DISTINCT — pending evidence | General shot execution after choice |
| ATTR_TECH_12 | KEEP DISTINCT — pending evidence | Outside-box distance/angle-specific execution |
| ATTR_TECH_13 | KEEP DISTINCT — pending evidence | Initial ball-speed generation, separate from accuracy |
| ATTR_TECH_14 | KEEP DISTINCT — pending evidence | Strike execution with airborne ball |
| ATTR_TECH_15 | KEEP DISTINCT — pending evidence | Deliberate head-contact execution |
| ATTR_TECH_16 | KEEP DISTINCT — pending evidence | Spin-axis/rate generation and control |

No merge is recommended solely because the six attributes share shot/ball telemetry. Shared fields do not establish a shared construct. A future parent/child profile design may be considered only after evidence demonstrates whether specialized skills add stable incremental information over general finishing.

## 7. Open domain-review decisions

1. What exact distance/angle bands define a long shot, and should those bands vary by test protocol?
2. Which grounded/settled-ball situations belong in general finishing, and which should be excluded as specialized contacts?
3. Should TECH_14 and TECH_15 remain separate scalar candidates or be represented as specialized contact profiles under a broader aerial-strike family?
4. Which spin variables are reliably observable in the game simulation and how will intended spin be distinguished from accidental spin?
5. How will shot difficulty and goalkeeper/defender context be adjusted without using goal outcome as ground truth for execution?
6. Should all six attributes eventually be scalar abilities, or should some remain multi-dimensional profiles if the evidence does not support a single direction?

## 8. Explicit non-decisions

No measure IDs, units, numerator/denominator, thresholds, scoring formula, 0–99 anchors, OVR weights, runtime bindings, merge decisions or empirical validation are approved. No production telemetry schema or gameplay subsystem binding is created by this proposal.


## 9. Source coverage limitation

Workbook sheet `24_AUD002_TUONG_TAC_BONG` currently contains no dedicated interaction rows for the six OVL-004 shooting attributes. Therefore this proposal uses the attribute definitions and candidate measurement scenarios from sheets 18 and 27, cross-checked against dictionary sheet 04. The event windows in this document are conceptual test proposals only; they are not mapped to approved interaction/event IDs, runtime subsystem contracts or production telemetry. A later interaction-design pass must define and review those events before implementation.
