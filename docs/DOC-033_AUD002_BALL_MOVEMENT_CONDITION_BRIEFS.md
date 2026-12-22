# DOC-033 — AUD-002 Specialized Ball, Movement and Condition Measurement Briefs

- **Document ID:** DOC-033
- **Version:** 0.1.0
- **Date:** 2026-12-22
- **Status:** PROPOSAL — NOT APPROVED CONTRACTS
- **Scope:** ATTR_BALL_02, ATTR_MOVE_01, ATTR_MOVE_03, ATTR_MOVE_04, ATTR_MOVE_06, ATTR_MOVE_07, ATTR_COND_02.

## Candidate decomposition

| Attribute | Candidate observables | Boundaries and controls | Open questions |
|---|---|---|---|
| ATTR_BALL_02 — Hướng đỡ bóng | Angular deviation between intended and actual first-touch redirection; resulting ball travel vector; playable-space direction error | Control incoming ball vector, body orientation, target space and pressure; separate redirection direction from touch distance/quality | Define intended direction without hindsight and distinguish deliberate layoff from protective touch |
| ATTR_MOVE_01 — Bán kính xoay người | Turning radius/path curvature; angular velocity profile; speed retained through turn | Fix entry speed, turn angle, surface and cue; distinguish planned turn from reactive change of direction | Decide whether radius or curvature is primary and define body/center-of-mass tracking point |
| ATTR_MOVE_03 — Đổi hướng | Direction-change latency; path/angle error; speed loss and re-acceleration profile | Standardize trigger, approach velocity, angle and route; separate pre-planned change of direction from reactive agility | Define event start/end and avoid duplicate scoring with acceleration/deceleration |
| ATTR_MOVE_04 — Tốc độ bước đầu | Time/distance over first defined steps; early velocity-time profile | Standardize start posture, cue, surface, footwear and step-count/distance window; distinguish reaction latency from movement speed | Define step count or distance window and how to treat first-step variability |
| ATTR_MOVE_06 — Hiệu quả chạy | External work/output relative to energy/effort proxy; speed maintenance at matched workload; movement economy across task bands | Require a defensible energy/effort measure or clearly label proxy; control speed, distance, load, surface, body mass and environment | What energy proxy is feasible and valid in the game/telemetry environment; avoid equating lower heart rate with superior efficiency |
| ATTR_MOVE_07 — Hướng thân người | Trunk/pelvis orientation relative to movement direction, ball, opponent and target; reorientation latency; orientation error in task context | Define body segment and coordinate frame; control task phase, movement direction and visual target; distinguish orientation from facing/positioning choices | Which segment (trunk, pelvis, head) is canonical and when orientation is functionally appropriate |
| ATTR_COND_02 — Chống chịu mệt mỏi | Performance decrement across repeated standardized workloads; slope of speed/quality decline; recovery-adjusted residual performance | Fix workload, rest intervals, task sequence and environment; separate fatigue resistance from general endurance and recovery speed | Define whether target is physical output, technical quality under fatigue, or both as separate components |

## Separation safeguards

- Ball redirection direction is not the same as first-touch quality or subsequent pass accuracy.
- Turning radius, direction change and agility overlap but require distinct event definitions.
- First-step speed must not include reaction time unless explicitly modeled as a separate component.
- Running economy requires a validated energy proxy; do not infer metabolic cost from movement telemetry alone.
- Fatigue resistance is not recovery kinetics or general endurance.

## Contract fields still pending

Coordinate frame, event boundaries, raw type/unit, measurement method, protocol version, environmental controls, source/provenance, uncertainty, missingness, reliability and validity evidence remain TBD.

## Non-decisions

No measure_id, threshold, 0–99 anchor, OVR weight, gameplay effect or runtime binding is approved. No empirical validation is claimed.