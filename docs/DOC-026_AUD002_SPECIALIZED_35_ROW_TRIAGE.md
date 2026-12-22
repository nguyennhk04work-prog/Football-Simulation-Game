# DOC-026 — AUD-002 Specialized 35-Row Measurement Proposal Triage

- **Document ID:** DOC-026
- **Version:** 0.1.0
- **Date:** 2026-12-22
- **Status:** AUDIT / TRIAGE — NOT APPROVED CONTRACTS
- **Scope:** The 35 rows not using the repeated generic measurement phrase identified in DOC-019.

## 1. Key finding

“More specific than the generic template” does not mean “ready to become a contract.” The 35 rows fall into several proposal families, but most still need attribute-specific definitions, task boundaries, units and validation. Some rows combine distinct physical dimensions; several special data classes must not be forced into ordinary baseline ability.

## 2. Proposal families and IDs

### A. Technical execution / spatial accuracy (9)
- ATTR_TECH_01, ATTR_TECH_04: conditional success and position/distance error.
- ATTR_TECH_06, ATTR_TECH_07, ATTR_TECH_10: pass destination/angle error and target-zone probability.
- ATTR_TECH_12, ATTR_TECH_13, ATTR_TECH_15: shot/strike accuracy or impact-related proposal; must separate placement from power and contact task.
- ATTR_TECH_19: conditional success/error with foot-specific controls.

**Triage:** split opportunity success, spatial error and task-specific trajectory/impact only where operational definitions require them. Do not interpret “power” as accuracy or use goal outcomes as a direct proxy.

### B. Physical output / locomotor efficiency (8)
- ATTR_PHY_02, ATTR_PHY_07, ATTR_PHY_11, ATTR_ATTACK_04, ATTR_MOVE_06, ATTR_COND_02: speed/endurance/fatigue/recovery-related proposal family.
- ATTR_PHY_05, ATTR_PHY_06, ATTR_PHY_08: force, power, body-mass normalization and displacement proposal family.

**Triage:** distinguish peak output, sustained output, fatigue slope and recovery kinetics. Do not collapse N, W, W/kg, distance and time into one score without a predeclared construct model. Define test protocol and recovery interval before comparing players.

### C. Attention, escape, interception and defensive execution (4)
- ATTR_MENTAL_04 — Tập trung
- ATTR_ATTACK_06 — Thoát áp sát
- ATTR_DEF_02 — Cắt đường chuyền
- ATTR_DEF_05 — Tắc bóng đứng

**Triage:** define attention lapse/event taxonomy; separate escape choice from dribble/physical execution; define interception opportunity and line geometry; separate standing-tackle timing, contact quality and foul/missed-tackle cost.

### D. Goalkeeper response, handling and distribution (5)
- ATTR_GK_01, ATTR_GK_03, ATTR_GK_07, ATTR_GK_09 plus the handling/goalkeeper class as described in the source workbook.

**Triage:** reaction latency must specify stimulus and response onset; catching needs catchable-ball eligibility and secure-control definition; aerial command (ATTR_GK_07) is explicitly COMPOSITE_PENDING_ABLATION; distribution requires target/trajectory and decision-vs-execution separation.

### E. Spatial kinematics / movement descriptors (7)
- ATTR_BALL_02
- ATTR_MOVE_01, ATTR_MOVE_03, ATTR_MOVE_04, ATTR_MOVE_05, ATTR_MOVE_07

**Triage:** define coordinate frame, body segment, reference axis and event boundaries. ATTR_MOVE_05 is DESCRIPTIVE: preserve as a descriptive profile and do not impose higher/lower-is-better. Turning radius, change of direction, first-step speed and body orientation are related but distinct constructs.

### F. Special condition/profile classes (3)
- ATTR_COND_03 — RISK_PROFILE
- ATTR_COND_04 — STATE_VALUE
- ATTR_COND_05 — STATE_RESPONSE_PARAMETER

**Triage:** these are not interchangeable baseline abilities. Injury risk requires outcome definition, exposure denominator, prediction horizon, calibration and fairness review. Match sharpness is a time-stamped state, not a permanent player ability. Form sensitivity is a response parameter whose estimation needs repeated state/performance observations and an identified model.

## 3. Special-class safeguards

- **ATTR_GK_07:** retain composite-pending-ablation status until its subconstructs and unique contribution are established.
- **ATTR_MOVE_05:** descriptive-only; no default performance direction or OVR inclusion.
- **ATTR_COND_03:** do not publish individual injury probabilities without validated calibration, uncertainty, appropriate governance and a clear use policy.
- **ATTR_COND_04:** runtime state must have a defined lifecycle, timestamp, reset/decay and consumer contract; current proposal does not authorize runtime binding.
- **ATTR_COND_05:** estimate response slope only after defining state variable, performance outcome, observation window, confounders and uncertainty.

## 4. Readiness conclusion

The 35 rows are more differentiated than the 53 generic-template rows, but none is promoted to an approved component contract by this triage. In particular, units listed in the workbook are proposal hints, not automatically accepted measurement units or protocols.

## 5. Next work package

Create focused attribute-level briefs for the specialized rows, prioritizing:
1. special classes and safety/governance (COND_03/04/05, MOVE_05, GK_07);
2. mixed physical-output families (force/power vs endurance/recovery);
3. technical accuracy families and goalkeeper handling/distribution;
4. remaining defensive/attention/movement descriptors.

Only after domain review should measure IDs, unit codes and validator rules be introduced.
