# DOC-038 — AUD-002 OVL-003 Passing Execution and Perception Boundary Proposal

- **Document ID:** DOC-038
- **Version:** 0.1.0
- **Date:** 2026-12-22
- **Status:** DOMAIN-REVIEW CANDIDATE — NO MEASURE CONTRACT APPROVED
- **Source basis:** Workbook V2.1 sheets 18, 20, 27 and 04.
- **Related cluster:** OVL-003 in DOC-035.

## 1. Scope and source-defined intent

| Attribute | Source-defined construct | Candidate task window | Boundary to preserve |
|---|---|---|---|
| ATTR_TECH_06 — Chuyền ngắn | Accuracy and consistency of short/medium ground or low passes under defined conditions | Execution after a short-pass target is specified | Delivery accuracy, force and repeatability; not option discovery |
| ATTR_TECH_07 — Chuyền dài | Accuracy, force and consistency of delivery to a distant target, including switches/line-breaking distribution | Execution to a specified distant target | Long-range delivery mechanics; not deciding whether a switch is tactically appropriate |
| ATTR_TECH_08 — Chọc khe | Execution of a pass into space ahead/behind a defensive line with suitable force, direction and timing | Delivery into a moving receiver's interception window | Through-ball delivery quality; receiver run quality is a separate factor |
| ATTR_TECH_09 — Tạt bóng | Delivery from wide areas into a dangerous area with controlled direction, height, spin and landing point | Cross delivery from a specified origin/phase | Cross execution; not deciding whether/when to cross or the receiver's finishing |
| ATTR_TECH_10 — Tầm nhìn chuyền bóng | Detect and evaluate feasible passing options, including distant/obscured options, before acting | Perception/option-evaluation window before pass choice | Recognition of feasible options, not the accuracy of the selected pass |
| ATTR_MENTAL_05 — Nhận thức | Detect, classify and update meaningful environmental signals | General signal-detection window | Broader perception across ball, players, movement, space and phase changes; passing vision is task-specific |
| ATTR_MENTAL_03 — Ra quyết định | Select the most suitable action among feasible options given goals, tactics, risk, time and available information | Choice point after options are available | Choice quality, not whether an option was detected or whether the pass was executed accurately |

## 2. Candidate processing stages

For an auditable pass sequence, preserve the following conceptual stages:

1. **Signal availability:** which teammates, opponents, lanes and moving targets are observable from the player's viewpoint.
2. **Option detection:** which feasible passing options the player identifies (TECH_10; broader signal detection may relate to MENTAL_05).
3. **Option evaluation and choice:** which action is selected from the detected feasible set (MENTAL_03; risk and tactical context may also matter).
4. **Pass execution:** force, direction, trajectory, spin and release timing after the target/action is fixed (TECH_06..09).
5. **Reception outcome:** receiver control and subsequent play. Do not assign all reception failure to the passer; receiver movement, defender intervention and pass feasibility matter.

The stages may overlap in real play. They are a measurement decomposition proposal, not a claim that the game AI must implement five separate runtime modules.

## 3. Execution task families

### A. Short pass — TECH_06
Specify a target and pass class before execution. Record endpoint error, trajectory class, arrival speed and repeatability. Stratify distance, pressure, foot and target movement. Do not score whether a better option existed.

### B. Long pass — TECH_07
Specify the distant target/zone and intended trajectory class. Record landing-point error, arrival time and receiver-playability under matched conditions. Separate range-related execution difficulty from tactical choice to switch play.

### C. Through ball — TECH_08
Specify receiver path and defensive-line geometry. Evaluate the delivered ball against a pre-defined feasible interception corridor and timing window. Keep receiver run timing and acceleration as controlled covariates or separate outcomes.

### D. Cross — TECH_09
Specify crossing origin, target zone and delivery type. Record landing-point/trajectory error and whether the ball enters the intended contest/finish zone. Do not use goal/assist as the sole execution label.

### E. Passing vision — TECH_10
Present controlled tactical snapshots with a set of feasible and infeasible passing options. Record:
- options actually visible from the player's viewpoint;
- feasible options under opponent reach/time constraints;
- options detected before the decision deadline;
- false-positive and missed-option rates;
- occlusion and scan opportunity.

A pass made successfully does not prove that all other viable options were perceived. Conversely, not selecting an option does not prove it was unseen.

## 4. Pairwise separation tests

| Pair | Controlled contrast | Evidence needed |
|---|---|---|
| TECH_06 vs TECH_07 | Same target certainty, vary pass distance/trajectory class | Distinct execution profiles beyond simple distance scaling |
| TECH_06/07 vs TECH_08 | Fixed target vs moving receiver and defensive-line window | Through-ball timing/space delivery adds information not captured by generic pass accuracy |
| TECH_07 vs TECH_09 | Long target distribution vs wide-origin cross into defined danger zone | Crossing-specific trajectory/landing skill remains incremental after controlling distance |
| TECH_10 vs TECH_06..09 | Fix the target after explicitly revealing it, then test execution; separately test option detection without requiring execution | Vision score is not just pass success or technical skill |
| TECH_10 vs MENTAL_05 | Passing-option search vs broader signal-detection tasks across non-passing cues | Task-specific passing vision has incremental validity, or should be modeled as a profile of broader perception |
| TECH_10 vs MENTAL_03 | Provide a known option set and separately assess detection and final choice | Detection and choice labels can be independently reliable |
| TECH_08 vs ATTACK_04 | Hold receiver run timing constant while varying pass delivery, then hold delivery constant while varying run timing | Pass execution and run synchronization remain distinguishable |

These are proposed contrasts, not completed experiments.

## 5. Confounds and controls

- Player viewpoint, head/body orientation, occlusion, camera/vision model and scan frequency.
- Teammate movement quality, receiver acceleration and run timing.
- Opponent pressure, lane reach, defensive line movement and interception radius.
- Pass distance, target size, ball state, foot, body posture, balance and fatigue.
- Tactical instructions, role, match state and the risk cost of attempting a pass.
- Animation, input latency, assist settings and physics version.
- Opportunity denominator: an unavailable/blocked lane is not a missed viable option.
- Avoid temporal leakage: labels for what was perceived must use only information available before the decision point.

## 6. Candidate review posture

| Attribute | Provisional posture | Reason |
|---|---|---|
| ATTR_TECH_06 | KEEP DISTINCT — pending evidence | Short/medium delivery execution |
| ATTR_TECH_07 | KEEP DISTINCT — pending evidence | Long-range delivery execution |
| ATTR_TECH_08 | KEEP DISTINCT — pending evidence | Delivery into a moving receiver's defensive-line window |
| ATTR_TECH_09 | KEEP DISTINCT — pending evidence | Wide-area cross trajectory/landing execution |
| ATTR_TECH_10 | KEEP DISTINCT — pending evidence | Passing-option perception before choice |
| ATTR_MENTAL_05 | CONDITIONAL — pending evidence | Broader signal perception may subsume some passing-vision observations |
| ATTR_MENTAL_03 | KEEP DISTINCT — pending evidence | Final action selection among feasible options |

No merge is proposed among TECH_06..09 merely because all use passing telemetry. TECH_10's boundary with general perception and decision-making requires an explicit task battery and discriminant-validity evidence.

## 7. Open domain-review decisions

1. Are TECH_06 and TECH_07 separate skill constructs or one passing-execution construct with distance/trajectory profiles?
2. Should TECH_08 and TECH_09 remain distinct action families, or be profiles under a broader delivery skill?
3. Is TECH_10 intended as a standalone passing-specific perception attribute or a domain-specific profile of MENTAL_05?
4. Which feasible-option definition and visibility model will be used without hindsight?
5. How will receiver movement, pass quality and teammate tactical behavior be separated in outcome attribution?

## 8. Explicit non-decisions

No measure IDs, units, numerator/denominator, thresholds, scoring formula, 0–99 anchors, OVR weights, runtime bindings, merge decisions or empirical validation are approved.
