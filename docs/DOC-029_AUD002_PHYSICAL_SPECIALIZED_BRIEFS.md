# DOC-029 — AUD-002 Specialized Physical Measurement Briefs

- **Document ID:** DOC-029
- **Version:** 0.1.0
- **Date:** 2026-12-22
- **Status:** PROPOSAL — NOT APPROVED CONTRACTS
- **Scope:** ATTR_PHY_02, ATTR_PHY_05, ATTR_PHY_06, ATTR_PHY_07, ATTR_PHY_08, ATTR_PHY_11.

## Candidate decomposition

| Attribute | Candidate observables | Boundaries and controls | Open questions |
|---|---|---|---|
| ATTR_PHY_02 — Tốc độ tối đa | Peak velocity in a defined segment; velocity profile across the sprint; repeatability across trials | Standardize run-up, distance, surface, footwear, wind, timing gates/tracking and fatigue; separate acceleration phase | Define minimum run-up and valid peak-velocity window; do not substitute total sprint time for peak speed |
| ATTR_PHY_05 — Sức mạnh | Force-time profile under standardized resisted/contact tasks; impulse; ability to maintain force under controlled displacement | Define task-specific direction, joint/body position, resistance and contact legality; distinguish force capacity from body mass and technique | Which tasks represent football-relevant strength; whether normalized and absolute force are separate outputs |
| ATTR_PHY_06 — Sức bật | Jump height/reach; take-off impulse or power profile; landing stability and repeatability | Separate standing vs approach jump; standardize arm use, surface, approach and landing; do not infer from aerial duel wins | Decide whether jump height, take-off output and landing control belong to separate constructs |
| ATTR_PHY_07 — Thể lực | Sustained workload completion; velocity/quality decay over repeated efforts; recovery between standardized bouts | Define effort pattern, work-rest ratio, total duration and task intensity; separate aerobic capacity, repeat-sprint ability and fatigue resistance | Which protocol best represents match demands without conflating distinct energy-system constructs |
| ATTR_PHY_08 — Sức bùng nổ | Rate of force development; peak power in a defined movement; early impulse over a specified time window | Standardize movement, load, countermovement and measurement system; distinguish from maximal strength and jump outcome | Define task and time window; do not combine N, W, W/kg and meters into one raw component |
| ATTR_PHY_11 — Khả năng hồi phục | Recovery trajectory of repeated-sprint velocity/power; time to return to a defined baseline band; residual performance decrement | Fix effort protocol, recovery interval, preceding load, hydration/environment and measurement timing | Distinguish recovery kinetics from general endurance and fatigue resistance; define baseline and recovery endpoint |

## Separation safeguards

- Maximum speed is not acceleration or first-step speed.
- Strength is not power; power is not rate of force development unless the task and time window are defined.
- Endurance, fatigue resistance and recovery are related but not interchangeable.
- Jump height alone does not establish force or power.
- Absolute and body-mass-normalized outputs must remain separately reported until construct review.

## Contract fields still pending

Protocol version, eligible task, raw type/unit, coordinate/time basis, equipment calibration, environment, provenance, uncertainty, missingness, reliability and validity evidence are TBD.

## Non-decisions

No measure_id, unit_code, threshold, 0–99 anchor, OVR weight or gameplay effect is approved. No runtime binding or empirical validation is claimed.