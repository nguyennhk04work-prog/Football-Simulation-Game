# DOC-042 — AUD-002 OVL-007 Endurance, Fatigue Resistance, Recovery and Running Economy Boundary Proposal

- **Document ID:** DOC-042
- **Version:** 0.1.0
- **Date:** 2026-12-22
- **Status:** DOMAIN-REVIEW CANDIDATE — NO MEASURE CONTRACT APPROVED
- **Source basis:** Workbook V2.1 sheets 04, 19, 25 and 27; OVL-007 membership cross-checked against `data/measurement_contract/overlap_review.csv`.
- **Related cluster:** OVL-007 — ATTR_PHY_07, ATTR_PHY_11, ATTR_MOVE_06, ATTR_COND_02.

## 1. Source-defined intent and candidate boundaries

| Attribute | Source-defined construct | Candidate task window | Boundary to preserve |
|---|---|---|---|
| ATTR_PHY_07 — Thể lực | Sustain a defined workload over a match-like period and resist performance decline caused by accumulated fatigue; evaluate repeated workload and late-block performance | Multi-intensity workload sequence with early/late matched probes | Long-duration work capacity and performance maintenance; not recovery speed after a rest interval and not the current fatigue state |
| ATTR_PHY_11 — Khả năng hồi phục | Recover locomotor capacity after an exertion bout and repeat high-intensity efforts after a specified rest; evaluate recovery of performance and return toward baseline | Standardized repeated sprint bouts with fixed recovery intervals and post-load recovery probes | Recovery kinetics / return to readiness after load; not total sustained workload capacity |
| ATTR_MOVE_06 — Hiệu quả chạy | Convert effort into displacement efficiently under normalized speed, distance and workload conditions; include energy/fatigue cost per unit work and running mechanics | Standardized running work across speed bands with effort/cost and mechanics observations | Running economy / movement cost per unit work; not raw distance, top speed, endurance duration or fatigue resistance alone |
| ATTR_COND_02 — Chống chịu mệt mỏi | Baseline ability to limit performance deterioration as fatigue accumulates under increasing/repeated load | Progressive or repeated-load sequence with matched performance probes | Fatigue-resistance trait: slope/shape of performance decrement under load; distinct from the current fatigue state and from recovery after load |

The source sheet 19 explicitly separates PHY_07 from PHY_11. Sheet 25 explicitly separates MOVE_06 from maximum speed, endurance and fatigue resistance. The key unresolved overlap is PHY_07 versus COND_02: both may capture sustained performance under accumulated load. Their distinction must be demonstrated rather than assumed from naming.

## 2. Four constructs, four questions

1. **PHY_07 — How much work can be sustained over a match-like period?** Focus on workload completion and maintaining useful performance over a longer horizon.
2. **COND_02 — How quickly does performance deteriorate as load accumulates?** Focus on the response curve/slope under a controlled load progression, not merely the final output.
3. **PHY_11 — How quickly does readiness return after a defined bout and rest?** Focus on recovery kinetics and repeatability after rest.
4. **MOVE_06 — How much effort/cost is required to produce a given amount of running work?** Focus on efficiency at matched speed, distance and load.

These are candidate construct questions, not approved scalar definitions. A single distance-run, repeated-sprint score or end-of-match distance cannot validly represent all four.

## 3. Candidate task protocols

### A. Sustained work capacity — ATTR_PHY_07
- Use a match-like sequence with pre-registered duration, speed/intensity distribution and work-rest pattern.
- Record workload completed, availability of high-intensity actions, and matched performance probes at early/middle/late stages.
- Compare late-stage performance with baseline while retaining workload and opportunity context.
- Use more than total distance: distinguish low-intensity movement, high-intensity running, acceleration and action quality.
- Avoid interpreting late-stage decline as pure endurance without separating fatigue resistance and recovery between bouts.

### B. Fatigue resistance — ATTR_COND_02
- Use a progressive or repeated-load protocol with identical probe actions at pre-defined load points.
- Estimate the performance-decrement curve across accumulated load, including onset and slope/shape rather than a single terminal score.
- Hold recovery intervals and task demands constant within a protocol; vary load progression only as designed.
- Separate performance decline from the amount of work completed and from post-load recovery.
- Do not equate this baseline trait with the instantaneous fatigue-state variable used by gameplay.

### C. Recovery kinetics — ATTR_PHY_11
- Apply standardized exertion bouts followed by fixed, documented recovery intervals.
- Measure return of velocity/power or task performance toward each player's baseline across multiple post-bout observations.
- Include repeated bouts to test readiness to reproduce high-intensity effort.
- Record recent workload, rest, sleep/recovery context and injury/availability as state/context covariates where legitimately available; do not embed these transient states into the player's permanent baseline trait.
- Distinguish physiological recovery proxy from actual performance recovery; they may have different time courses.

### D. Running economy — ATTR_MOVE_06
- Run standardized distances or durations at matched speed bands and controlled external load.
- Estimate effort/energy cost per unit work and characterize running mechanics/consistency.
- Include multiple speed bands because economy may not be constant across intensity.
- Separate energy cost from fatigue-induced deterioration by matching fresh-state and fatigued-state trials or modeling state explicitly.
- Do not infer economy from raw distance covered, sprint count or maximum speed.

## 4. Pairwise separation tests

| Pair | Controlled contrast | Evidence needed |
|---|---|---|
| PHY_07 vs COND_02 | Same progressive-load protocol; compare total sustained work/match-like performance with the decrement curve across matched probes | Determine whether COND_02 captures a stable fatigue-resistance slope beyond overall work capacity, or is a duplicate/profile of PHY_07 |
| PHY_07 vs PHY_11 | Same total workload but vary rest intervals and post-bout probes | Sustained capacity and recovery kinetics respond differently to rest manipulation |
| PHY_07 vs MOVE_06 | Match completed work and speed bands; compare cost per unit work with ability to sustain the sequence | Economy contributes incremental information beyond work capacity |
| COND_02 vs PHY_11 | Hold exertion bouts constant; vary recovery interval and measure both within-load decline and between-bout restoration | Resistance to decline and speed of recovery are separable response dimensions |
| COND_02 vs MOVE_06 | Compare fatigue-decrement curves at matched work rates and economy/cost observations | Fatigue resistance is not reducible to energy cost per unit distance |
| PHY_11 vs MOVE_06 | Match work and recovery opportunity; compare return-to-baseline with effort cost during the work bout | Recovery kinetics and running economy provide distinct information |

These are proposals only. No empirical separation or reliability has been demonstrated.

## 5. Trait, state and context separation

The cluster is especially vulnerable to mixing stable ability with transient condition:

- **Baseline trait candidates:** PHY_07, PHY_11, MOVE_06, COND_02 as currently classified in the source workbook.
- **Transient state:** current fatigue, current recovery/readiness, accumulated recent load and short-term condition.
- **Context:** match duration, role, tactical instructions, weather/surface, schedule density, opponent pressure and opportunity distribution.

A player with high recovery capacity may still be currently fatigued after an unusually dense schedule. A player with strong fatigue resistance may still show a performance decline under sufficiently high load. Runtime systems must represent current state separately from baseline attributes; this document does not authorize any state variable or runtime binding.

## 6. Confounds and controls

- External workload: distance, speed bands, acceleration/deceleration count, work-rest schedule and mechanical load.
- Internal-effort proxies and their validity; avoid assuming that a game-only proxy is equivalent to physiological measurement.
- Position, role, tactical style and opportunity exposure; total distance is not directly comparable across roles.
- Surface, weather, temperature, footwear/traction and environmental conditions.
- Starting fitness/condition, body size, age/development, injury status and recent training load.
- Sleep, travel and schedule density as transient recovery context, not permanent player ability.
- Trial order, learning, pacing strategy, motivation and voluntary effort.
- Measurement sampling, sensor drift, missing data and speed-band classification.
- Distinguish within-bout fatigue decline from between-bout recovery and from movement cost at matched output.
- Avoid using post-match ratings or aggregate distance as ground truth for a single construct.

## 7. Candidate review posture

| Attribute | Provisional posture | Reason |
|---|---|---|
| ATTR_PHY_07 | KEEP DISTINCT — pending evidence | Match-like sustained work capacity |
| ATTR_PHY_11 | KEEP DISTINCT — pending evidence | Recovery kinetics after defined exertion/rest |
| ATTR_MOVE_06 | KEEP DISTINCT — pending evidence | Running economy / cost per unit work |
| ATTR_COND_02 | MERGE CANDIDATE / CHILD-PROFILE CANDIDATE with PHY_07 — pending evidence | Both may describe performance maintenance under accumulated load; must prove incremental fatigue-resistance information |

No merge is authorized. If PHY_07 and COND_02 cannot be separated reliably, domain owners should decide whether COND_02 becomes a fatigue-response profile under PHY_07 or whether PHY_07 is redefined as a broader work-capacity parent. Do not change the registry based on semantic review alone.

## 8. Open domain-review decisions

1. What is the intended distinction between sustained work capacity (PHY_07) and fatigue resistance (COND_02) if both are observed in the same workload sequence?
2. Should fatigue resistance be represented as a curve/profile rather than one scalar?
3. Which game-simulation observables can credibly represent effort/energy cost for MOVE_06 without claiming physiological equivalence?
4. Which recovery time horizon is intended for PHY_11: between repeated efforts, between training sessions, or both as separate profiles?
5. How should baseline recovery ability be separated from temporary readiness and accumulated load?
6. Which role-adjustment and opportunity-exposure rules are required for match-derived workload data?

## 9. Explicit non-decisions

No measure IDs, units, numerator/denominator, thresholds, scoring formula, 0–99 anchors, OVR weights, runtime bindings, merge decisions or empirical validation are approved. No fatigue-state lifecycle, recovery-state update rule or production telemetry schema is created by this proposal.

## 10. Source coverage limitation

Sheets 19 and 25 provide detailed operational definitions for PHY_07, PHY_11 and MOVE_06. Sheet 27 provides proposed measurement quantities and scenarios for all four OVL-007 members. The dictionary sheet 04 uses a generic measurement definition for these IDs, so the detailed boundary relies on the specialized sheets. No dedicated runtime interaction/event mapping is established by this review; gameplay state variables and locomotion/condition subsystem contracts require a separate design and approval pass.
