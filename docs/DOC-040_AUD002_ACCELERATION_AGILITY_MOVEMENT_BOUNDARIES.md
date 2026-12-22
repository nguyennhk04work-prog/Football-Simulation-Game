# DOC-040 — AUD-002 OVL-005 Acceleration, Agility and Movement Boundary Proposal

- **Document ID:** DOC-040
- **Version:** 0.1.0
- **Date:** 2026-12-22
- **Status:** DOMAIN-REVIEW CANDIDATE — NO MEASURE CONTRACT APPROVED
- **Source basis:** Workbook V2.1 sheets 04, 19, 25, 27 and OVL-005 membership in `data/measurement_contract/overlap_review.csv`.
- **Related cluster:** OVL-005 — ATTR_PHY_01, ATTR_PHY_03, ATTR_MOVE_01, ATTR_MOVE_03, ATTR_MOVE_04.

## 1. Source-defined intent and candidate boundaries

| Attribute | Source-defined construct | Candidate event/task window | Boundary to preserve |
|---|---|---|---|
| ATTR_PHY_01 — Tăng tốc | Increase running velocity during the start and short acceleration phase; source task uses 5 m/10 m from rest | Standardized start from rest through short-distance acceleration | Whole-body running acceleration over a defined interval; not initial-step response alone, maximum velocity or explosive force in unrelated actions |
| ATTR_PHY_03 — Nhanh nhẹn | Decelerate, change direction and re-accelerate under control, considering completion time and path accuracy | Planned and reactive change-of-direction tasks | Integrated agility task; source explicitly says reaction to unexpected cues must be recorded separately to avoid mixing cognitive response speed |
| ATTR_MOVE_01 — Bán kính xoay người | Change trajectory while moving, represented by radius/distance needed to complete a target turn at a fixed input velocity | Turn from a controlled incoming velocity through a specified angle | Turn geometry and retained velocity at matched entry speed; lower physical radius is not automatically better in every tactical context |
| ATTR_MOVE_03 — Đổi hướng | Change the velocity vector to a new direction within a defined time, considering angle, retained velocity and path cost | Direction-change event triggered at a known point, with controlled entry speed and angle | Change-of-direction execution after cue/trigger; distinguish pre-planned from reactive cue conditions and specify with-ball/without-ball strata |
| ATTR_MOVE_04 — Tốc độ bước đầu | Create effective displacement in the first few steps after starting or restarting from near rest | Initial-step interval from a standardized near-stationary state | First-step/early-step displacement; does not extend into the full 5–10 m acceleration profile or maximum-speed phase |

The source workbook already differentiates several concepts, but the OVL-005 cluster still contains a substantial overlap risk: ATTR_PHY_03 and ATTR_MOVE_03 both describe direction-change capability. This is the most important boundary to resolve.

## 2. Conceptual decomposition

Do not treat the five attributes as five synonyms for "quickness". A candidate movement sequence can be decomposed as follows:

1. **Initial impulse / first steps:** effective displacement immediately after a near-stationary start (MOVE_04).
2. **Short-distance acceleration:** velocity build-up across a defined running interval (PHY_01).
3. **Braking and reorientation:** deceleration, turn geometry and direction-change execution (PHY_03, MOVE_01, MOVE_03).
4. **Re-acceleration:** velocity regained after the direction change; may contribute to an agility/COD task but should not be counted twice without a declared model.
5. **Cue processing:** detect and interpret an external signal before initiating a reactive movement. This is a cognitive/reaction component, not pure movement execution.

The sequence is a conceptual decomposition, not a required runtime architecture. The same physical movement can produce several raw observations, but one event must not be counted repeatedly as independent evidence for multiple attributes without a pre-registered multi-label model.

## 3. Candidate task protocols

### A. Initial-step speed — ATTR_MOVE_04
- Standardize starting posture, foot position, stance, initial velocity and start instruction.
- Measure displacement and time over a short first-step window; record left/right or lead-foot strata where relevant.
- End the primary window before the test becomes a conventional longer-distance acceleration test.
- Record slip, false start and animation/input delay separately.
- Do not infer first-step skill from total 10 m time alone.

### B. Short-distance acceleration — ATTR_PHY_01
- Use standing-start 5 m and 10 m trials on the same surface/traction condition.
- Capture velocity-time curve and distance splits, not only a single finish time.
- Standardize posture, start cue, footwear/traction, fatigue and direction.
- Analyze the early-step segment separately to determine whether MOVE_04 contributes incremental information.
- Keep maximum velocity outside the construct; use a separate task if top speed is later reviewed.

### C. Agility — ATTR_PHY_03
- Use planned and reactive task families as separate strata.
- Planned tasks: fixed 45°, 90° and 180° patterns with standardized path and entry speed.
- Reactive tasks: introduce an external cue, but separately timestamp cue presentation, cue recognition proxy and movement onset.
- Measure total completion time, path error, braking quality, re-acceleration and balance/control.
- Do not label cue-to-finish time as pure physical agility if cue interpretation latency is included.

### D. Turn radius — ATTR_MOVE_01
- Enter the turn at controlled speed and follow a specified angular target.
- Measure path radius/arc distance, achieved angle, heading error and retained exit velocity.
- Test multiple entry speeds and turn angles as distinct difficulty strata.
- Evaluate a context-fit curve rather than assuming the smallest radius is always best; an overly tight turn may sacrifice speed or stability.

### E. Change of direction — ATTR_MOVE_03
- Standardize approach velocity, trigger point, target vector and target angle.
- Capture braking onset, direction-change time, path cost, heading error and exit velocity.
- Run planned and reactive variants separately; if a reactive cue is used, report cue latency separately.
- Define with-ball and without-ball variants explicitly. Do not silently combine them.
- Compare its incremental information against PHY_03; this attribute may be a lower-level movement execution profile rather than an independent baseline scalar.

## 4. Pairwise separation tests

| Pair | Controlled contrast | Evidence needed |
|---|---|---|
| MOVE_04 vs PHY_01 | Same start state; compare first-step window against full 5 m/10 m acceleration curve | MOVE_04 predicts early displacement independently, while PHY_01 captures velocity build-up beyond the first steps |
| PHY_01 vs MOVE_03 | Compare straight-line acceleration with direction-change trials at matched entry speeds | Acceleration and vector-change execution show distinct, reliable contributions |
| PHY_03 vs MOVE_03 | Run the same planned and reactive COD battery; compare integrated task outcome with lower-level vector-change execution | Determine whether MOVE_03 adds incremental validity or is simply a duplicate/child measure of agility |
| MOVE_01 vs MOVE_03 | Fix incoming speed and angle; compare geometric radius/arc against time, path cost and exit velocity | Turn geometry provides stable information not reducible to general COD performance |
| PHY_03 vs MOVE_04 | Hold initial steps constant, then introduce braking and direction-change demands | Agility remains distinguishable from first-step acceleration |
| PHY_03 vs MOVE_01 | Same turn task; assess multi-directional braking/re-acceleration versus radius-specific geometry | Integrated agility is not reducible to one turn-radius characteristic |

These contrasts are proposals. No test data or discriminant-validity result is available.

## 5. Confounds and mandatory controls

- Entry velocity and velocity profile; comparing turns at unmatched speed is invalid.
- Start posture, stance, lead foot, cue type and anticipation of the cue.
- Surface friction, footwear/traction, weather/surface condition and collision/animation model.
- Body mass, body proportions, strength/power, balance, joint mobility and fatigue.
- Planned vs reactive task; separate cue presentation and movement onset.
- Path length, target angle, turn direction, available space and boundary proximity.
- With-ball vs without-ball movement, ball proximity and touch requirements.
- Tactical role and opportunity exposure in match telemetry; a player may not receive comparable open-space acceleration or turn opportunities.
- Input latency, animation lock, movement assistance and simulation tick rate.
- Repeated-trial learning, fatigue/order effects and measurement noise.

## 6. Candidate review posture

| Attribute | Provisional posture | Reason |
|---|---|---|
| ATTR_PHY_01 | KEEP DISTINCT — pending evidence | Short-distance whole-body acceleration profile |
| ATTR_PHY_03 | KEEP DISTINCT as an integrated agility candidate — pending evidence | Includes braking, direction change and re-acceleration; planned/reactive strata required |
| ATTR_MOVE_01 | CONDITIONAL — pending evidence | Turn geometry may be a distinct profile, but radius must be interpreted with entry/exit speed and context |
| ATTR_MOVE_03 | MERGE CANDIDATE / CHILD-PROFILE CANDIDATE with PHY_03 — pending evidence | Strong semantic overlap: both concern direction-change execution; source distinction needs empirical incremental validity |
| ATTR_MOVE_04 | KEEP DISTINCT — pending evidence | First-step interval may contain information not captured by full acceleration profile |

No merge is authorized. In particular, the candidate relationship between PHY_03 and MOVE_03 must be resolved by the same-task comparison and domain-owner review before either definition is changed.

## 7. Open domain-review decisions

1. Is ATTR_MOVE_03 a standalone ability, a lower-level execution measure under ATTR_PHY_03, or a duplicate?
2. Should ATTR_PHY_03 represent planned agility only, with reactive cue latency reported separately?
3. What exact time/distance boundary defines "first steps" for MOVE_04 without overlapping the PHY_01 acceleration window?
4. Is MOVE_01 a scalar skill or a context-dependent movement profile where smaller radius can trade off with exit velocity/stability?
5. Should with-ball and without-ball direction-change tests be separate profiles?
6. Which movement telemetry is available at sufficient temporal/spatial resolution to distinguish braking, turn geometry and re-acceleration?

## 8. Explicit non-decisions

No measure IDs, units, numerator/denominator, thresholds, scoring formula, 0–99 anchors, OVR weights, runtime bindings, merge decisions or empirical validation are approved. This proposal does not change the 88-attribute registry or authorize a locomotion subsystem implementation.

## 9. Source coverage limitation

Sheets 19 and 25 contain the operational definitions and candidate task boundaries for all five attributes. Sheet 27 contains generic measurement-contract proposals and standardized scenario descriptions. Sheets 18 and 24 do not contain dedicated rows for this physical/movement cluster. Therefore this document does not infer any technical-skill or ball-interaction binding. Production movement events, telemetry names and subsystem contracts remain unapproved and require a separate interaction/locomotion design pass.
