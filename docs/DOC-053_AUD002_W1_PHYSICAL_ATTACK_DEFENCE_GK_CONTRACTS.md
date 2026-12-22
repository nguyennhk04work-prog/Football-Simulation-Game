# DOC-053 — AUD-002 W1-B Physical, Attacking, Defensive and Goalkeeper Measurement Contracts

- **Document ID:** DOC-053
- **Version:** 0.1.0
- **Date:** 2026-12-22
- **Status:** MEASUREMENT CONTRACT CANDIDATE — NO MEASURE IDs OR SCORES APPROVED
- **Source basis:** AUD-002 V2.1 sheets 19, 21, 22, 23, 27, 36 and 37; DOC-043..047; DOC-051; DOC-052.
- **Scope:** Remaining ten W1 attributes: PHY_02, PHY_03, ATTACK_01, ATTACK_02, ATTACK_04, ATTACK_05, DEF_01, DEF_02, GK_01 and GK_03.

## 1. Purpose and guardrails

This document completes the W1 candidate-contract design set. It defines what should be observed, when an opportunity exists, which context must be controlled and how neighboring constructs must not receive duplicate credit.

All ten attributes retain the source workbook's data class BASELINE_ABILITY. Candidate measures below are not formal measure IDs. No physical threshold, score anchor, 0–99 transformation, OVR weight or runtime binding is approved. The workbook's generic measurement entries are treated as design prompts, not as precise validated operational definitions.

## 2. Shared contract requirements

Each approved measure must specify:
- immutable attribute and definition version;
- atomic measure ID, shape and unit;
- raw direction separately from ability-score direction;
- event start/end and timestamp precision;
- eligible opportunity and explicit exclusions;
- numerator/denominator when a rate is used;
- scenario, role, instruction, opponent and environmental controls;
- source, annotation, pipeline, method and protocol versions;
- missingness, uncertainty, duplicate and censoring behavior;
- positive, negative, boundary and confound fixtures.

No opportunity is NOT_ASSESSED/NOT_APPLICABLE, never a zero or failure. A successful team outcome is not automatically an individual ability label. Actor-observation constraints apply to all perception/decision constructs: do not score an actor on information unavailable to that actor at decision time.

## 3. Physical movement

### 3.1 ATTR_PHY_02 — Tốc độ tối đa

**Construct ownership:** highest short-duration running velocity attainable after sufficient acceleration runway. The workbook explicitly separates this from acceleration over the initial 0–10 m.

**Candidate raw observations**
- Peak velocity in a predeclared stable tracking window (m/s).
- Time and distance to reach the peak-velocity band (s, m), reported as supporting descriptors rather than a substitute for maximum velocity.
- Repeat-trial variability and ability to sustain the peak band for a predeclared short interval.

**Event window:** standardized standing or rolling start → sufficient runway → stable peak-velocity window → deceleration/finish. Exclude acceleration-only segments from the primary maximum-velocity estimate.

**Opportunity denominator:** valid straight-line trials with adequate runway, stable tracking and declared start protocol. Report failed/invalid trials separately; do not treat them as low maximum speed.

**Controls:** start posture, footwear, surface, slope, wind/environment, fatigue, load, body state, ball/no-ball condition, tracking frame rate and smoothing method.

**Fixtures:** same player across start postures; enough vs insufficient runway; matched trials with and without ball; peak speed vs initial 0–10 m split; tracking dropout.

**Boundary:** ATTR_PHY_01 owns acceleration. ATTR_PHY_02 must not absorb initial acceleration or agility/change-of-direction costs. Use a defined velocity estimate and report raw physical units; do not assign universal 0–99 anchors.

### 3.2 ATTR_PHY_03 — Nhanh nhẹn

**Construct ownership:** controlled deceleration, change of direction and re-acceleration, evaluated by completion time and path accuracy. Cognitive response to an unexpected cue is separate.

**Candidate raw observations**
- Completion time for a preregistered 45°/90°/180° change-of-direction course (s).
- Path deviation from the target route (m or degrees).
- Exit velocity and stabilization error after the turn (m/s, m).
- Optional cue-to-movement latency only in a separate reactive protocol, not pooled with preplanned agility.

**Event window:** approach at target velocity → deceleration → direction change → re-acceleration and stabilization.

**Opportunity denominator:** valid trials at a specified angle, approach velocity and route. Analyze preplanned and reactive trials as separate strata.

**Controls:** approach speed, turn angle, foot/side, body orientation, surface, footwear, cue visibility/timing, fatigue, ball condition and tracking method.

**Fixtures:** same angle at different approach speeds; preplanned vs unexpected cue; low path error with slower time vs fast but inaccurate route; left/right asymmetry; invalid start speed.

**Boundary:** do not conflate with maximum straight-line velocity (PHY_02), initial acceleration (PHY_01), joint flexibility or generic body coordination. Do not blend reaction-to-cue latency into the motor execution score without a separately approved model.

## 4. Attacking movement and spatial behavior

### 4.1 ATTR_ATTACK_01 — Chọn vị trí tấn công

**Construct ownership:** tactical value of the position occupied at a given moment or phase, conditional on role and instructions. This is a state/position-quality evaluation, not the movement path used to reach it.

**Candidate raw observations**
- Position-quality error against a preregistered role/phase target region or tactical reference (m and/or angular/zone deviation).
- Passing-lane availability and support-angle geometry (degrees, metres, lane-open state).
- Spacing and interference with teammate occupation, evaluated against a scenario-specific rubric.
- Opportunity-conditioned rate of occupying a valid support/advantage position when the phase presents one.

**Event window:** sample at predefined decision/phase snapshots (e.g. ball carrier control state or phase transition) → evaluate occupied location before the next material action changes the tactical state.

**Opportunity denominator:** snapshots in which the player has a meaningful positioning responsibility and at least one feasible position choice. Do not score every frame as an independent opportunity.

**Controls:** role, formation, team instruction, phase, ball location, teammate locations, opponent shape, score/time context and available tactical options.

**Fixtures:** same final position reached via different paths; correct location but no support lane; useful support position without receiving the ball; same geometry under different roles/instructions.

**Boundary:** ATTACK_01 owns position quality, ATTACK_02 owns off-ball movement behavior, ATTACK_04 owns run initiation/timing and ATTACK_05 owns recognizing/using exploitable space. Do not reward receiving the pass or scoring as proof of good positioning.

### 4.2 ATTR_ATTACK_02 — Di chuyển không bóng

**Construct ownership:** purposeful movement while not in possession to support the ball carrier, stretch/pin defenders, create passing lanes or preserve attacking structure.

**Candidate raw observations**
- Path/trajectory utility relative to the declared team objective and available support lanes (m, angle or scenario rubric).
- Creation or preservation of a viable passing lane/space window (binary or graded state with annotation rules).
- Timing and duration of useful support/width/depth occupation.
- Unproductive movement and structural interference, separately coded rather than hidden in distance totals.

**Event window:** player enters an off-ball decision state → movement/hold/support action → phase changes, possession changes or the tactical opportunity closes.

**Opportunity denominator:** off-ball windows where the player has a relevant tactical role and at least one feasible movement/support choice. Stationary support can be valid; total distance is not the denominator.

**Controls:** role, instructions, ball carrier state, teammate positions, opponent marking/cover, phase, available space, fatigue and movement constraints.

**Fixtures:** stand still as valid support vs run into occupied lane; width stretch vs unnecessary wide run; decoy movement that pins defender; support movement creating a lane; same path with different team instructions.

**Boundary:** not simply final position (ATTACK_01), run timing on a specific receiving action (ATTACK_04), or recognition/use of a newly open space (ATTACK_05). Do not reward running volume without tactical utility.

### 4.3 ATTR_ATTACK_04 — Canh thời điểm chạy chỗ

**Construct ownership:** timing of run initiation, acceleration or direction change relative to passer readiness, ball release and defensive/offside line movement.

**Candidate raw observations**
- Time offset between run initiation and the preregistered useful run window (ms).
- Spatial/time arrival error relative to a feasible receiving corridor (m, s).
- Onside margin at release and ability to remain accessible to the pass (m or frame/time offset).
- Outcome taxonomy: early/offside, late, synchronized, lane blocked, pass unavailable, correctly timed but delivery error.

**Event window:** pre-run baseline → run initiation → passer release or opportunity closure → receiver arrival/corridor outcome. The pass's technical delivery quality is separately recorded.

**Opportunity denominator:** valid run opportunities with a passer who can plausibly release the ball and a defined target corridor. No pass option or no feasible run means not assessed.

**Controls:** passer possession/body readiness, ball state, defensive line velocity, offside line, receiver starting position/speed, route, communication/visibility, pass assistance and latency.

**Fixtures:** same run with varied pass release timing; correctly timed run with inaccurate pass; accurate pass with mistimed run; defensive line steps up; no viable pass option.

**Boundary:** separate run timing from running speed, starting position quality, space recognition and pass execution (TECH_08). Do not use goal/assist outcome as the label.

### 4.4 ATTR_ATTACK_05 — Khai thác khoảng trống

**Construct ownership:** recognizing a usable space window and selecting a suitable action to exploit it before the window closes. It includes perception/recognition and action selection; it does not own physical arrival speed.

**Candidate raw observations**
- Detection latency from space-window onset to actor's first valid indication/response (ms).
- Correctly identified exploitable zone among feasible alternatives (classification/probability with calibration).
- Action-choice quality conditional on actor's information envelope and the window's remaining lifetime.
- Separate execution/arrival outcome, not merged into the recognition/choice label.

**Event window:** space window becomes observable to the actor → recognition/choice evidence → window closes or player commits to an action. Record physical execution as a downstream outcome.

**Opportunity denominator:** only windows that are observable, reachable in principle and tactically usable for that role. Hidden/unobservable space is not a failed detection.

**Controls:** visibility/occlusion, player orientation, role/instruction, ball and teammate positions, defensive movement, window width/lifetime, available actions and actor-specific observation state.

**Fixtures:** visible vs occluded gap; same gap with different lifetime; correctly recognized gap but insufficient speed to arrive; fast arrival into tactically invalid space; multiple feasible spaces.

**Boundary:** distinguish general spatial representation (MENTAL_06), off-ball movement behavior (ATTACK_02), final occupied position (ATTACK_01), run timing (ATTACK_04) and locomotion execution. No omniscient labels: judge only information available to the actor.

## 5. Defensive perception and interception

### 5.1 ATTR_DEF_01 — Nhận thức phòng ngự

**Construct ownership:** detection and identification of relevant defensive cues/threats, including runners, ball direction, dangerous space and possession changes. It is cue acquisition, not prediction or defensive action execution.

**Candidate raw observations**
- Detection latency from cue availability to first valid detection (ms).
- Threat identification accuracy against a preregistered cue taxonomy.
- Missed/false alarm rates with explicit eligible cue and non-cue denominators.
- Confidence calibration only if the actor/AI emits a probability or confidence estimate before outcome.

**Event window:** cue becomes available within the actor's observation envelope → detection/identification output → cue disappears or becomes stale.

**Opportunity denominator:** observable cue presentations with ground-truth annotation. Occluded or unavailable cues are excluded from the actor's detection denominator and tracked separately.

**Controls:** occlusion, view angle, cue salience, competing cues, player orientation, distance, movement speed, role, tactical instruction and perception update rate.

**Fixtures:** visible runner vs occluded runner; salient vs distractor cue; same cue with different view angle; false alarm without a real threat; delayed cue presentation.

**Boundary:** do not score prediction of future pass/runner path (MENTAL_02), spatial-map quality (MENTAL_06), marking choice or interception execution (DEF_02). Never use omniscient world state as the actor's input ground truth.

### 5.2 ATTR_DEF_02 — Cắt đường chuyền

**Construct ownership:** movement/action execution that places body or foot into the pass trajectory before the ball reaches its intended target, conditional on a genuine interception opportunity.

**Candidate raw observations**
- Distance/angle error from the ball trajectory at the interception plane (m, degrees).
- Time margin: defender arrival vs ball arrival at the candidate interception point (ms).
- Contact/interception success rate among eligible reachable pass lanes.
- Outcome taxonomy: clean interception, deflection, failed reach, lane abandoned, no feasible access.

**Event window:** pass release → defender commits to interception movement → trajectory crossing/contact or the opportunity closes.

**Opportunity denominator:** pass lanes that are observable to the defender, physically reachable under the defined movement envelope and not already invalidated by a prior event. Report reachability strata.

**Controls:** pass speed/curve/height, defender start position/velocity, pass target, route geometry, occlusion, reaction cue, player movement capability, body orientation and teammate cover.

**Fixtures:** same pass with different defender starting positions; reachable vs unreachable lane; correct read but insufficient movement execution; defender contacts ball but deflects to opponent; pass target changes.

**Boundary:** DEF_01 owns threat/cue detection. MENTAL_02 owns future trajectory prediction. DEF_02 owns the physical/action attempt to intercept. Do not count a tackle against the ball carrier as an interception.

## 6. Goalkeeper reaction and catching

### 6.1 ATTR_GK_01 — Phản xạ thủ môn

**Construct ownership:** initiation latency and early movement response after a shot/contact stimulus becomes available. It begins after the stimulus, not before.

**Candidate raw observations**
- Stimulus-to-movement initiation latency (ms).
- Time to first relevant body/hand movement and time to first contact opportunity (ms).
- Contact/save/interference rate conditional on a controlled reachable shot stimulus, reported separately from dive reach and handling.
- Missed/incorrect initial response direction taxonomy.

**Event window:** shot/contact stimulus becomes observable → first detectable purposeful motor response → first contact or response window closes.

**Opportunity denominator:** valid, controlled shot stimuli with defined onset and measurable response window. Unobservable/occluded stimuli and tracking failures are separately coded.

**Controls:** shot speed, direction, distance, occlusion, goalkeeper posture, set position, stimulus visibility, animation/input delay and measurement frame rate.

**Fixtures:** identical starting posture with varied surprise direction/speed; visible vs occluded shot; fast initiation but poor dive reach; correct early movement followed by handling failure.

**Boundary:** GK_05 owns anticipation before shot, GK_04 owns pre-shot positioning and GK_02 owns dive/reach execution. GK_01 must not receive credit solely for a save or be penalized for a shot physically outside the defined reachable envelope.

### 6.2 ATTR_GK_03 — Bắt bóng

**Construct ownership:** contact, force absorption and retention of a ball that is within a predefined catchable envelope. It does not own deciding whether to catch or punch, or reaching the ball.

**Candidate raw observations**
- Secure-catch rate among catch-eligible contacts.
- Post-contact rebound distance/speed and retention duration (m, m/s, s).
- Drop/fumble taxonomy: clean secure catch, controlled spill, uncontrolled rebound, drop, no valid contact.
- Contact/retention quality stratified by ball speed, spin, height and contest pressure.

**Event window:** first hand/body contact with a catchable ball → secure control, spill/drop or control lost. End before subsequent distribution action.

**Opportunity denominator:** only contacts in the preregistered catchable envelope and with a valid catch decision/action. Punch-appropriate and non-catchable balls are not failed catches.

**Controls:** incoming speed, spin, height, trajectory, wetness/surface, glove/contact model, body posture, pressure/contact, opponent interference, hand availability and animation state.

**Fixtures:** same trajectory with varied spin/speed; catchable vs punch-appropriate; secure contact under pressure; correct contact followed by spill; no valid contact because ball is unreachable.

**Boundary:** GK_01 owns post-stimulus reaction, GK_02 owns reach/dive execution, GK_05/GK_10 own anticipation/coming-off-line decision, GK_07 remains a composite pending ablation. Catch success must not be inferred from final possession alone if the ball was immediately parried/controlled by a teammate.

## 7. Cross-attribute attribution matrix

| Pair / boundary | Attribution rule |
|---|---|
| PHY_02 vs PHY_01 | Peak straight-line velocity vs initial acceleration split; separate event windows and sufficient runway |
| PHY_03 vs PHY_02 | Direction-change/deceleration task vs straight-line peak velocity |
| ATTACK_01 vs ATTACK_02 | Quality of occupied position vs purposeful off-ball movement path |
| ATTACK_02 vs ATTACK_04 | General support/decoy movement vs timing of a specific receiving run |
| ATTACK_01 vs ATTACK_05 | Position quality vs detection/choice to exploit a space window |
| ATTACK_04 vs TECH_08 | Receiver run timing vs through-ball delivery execution |
| ATTACK_05 vs MENTAL_05/06 | Threat/space cue detection and spatial representation are component constructs; avoid duplicated outcome labels |
| DEF_01 vs MENTAL_05 | Defensive cue acquisition domain vs general cue detection; require discriminant evidence before independent scoring |
| DEF_02 vs MENTAL_02 | Interception action execution vs future trajectory prediction |
| DEF_02 vs DEF_09 | Intercepting a pass lane vs deciding to challenge/tackle a ball carrier |
| GK_01 vs GK_05 | Response after stimulus vs anticipation before stimulus |
| GK_01 vs GK_02 | Response initiation vs dive/reach motor execution |
| GK_03 vs GK_07/GK_08 | Secure catch execution vs aerial-control composite and punching execution |

Pairs involving broad cognitive constructs require actor-observation constraints and discriminant/ablation evidence. The table is an attribution proposal, not an approved merge/split decision.

## 8. Validator and fixture requirements

- Require stable event/observation IDs, definition/protocol/method versions and timezone-aware timestamps.
- Preserve raw physical units and vector components; do not combine metres, milliseconds, degrees and rates into one scalar without an approved model.
- Record opportunity eligibility and exclusion reason before evaluating outcome.
- Store numerator and denominator separately for rates.
- Separate detection, prediction, decision, movement execution and final outcome.
- Record actor-specific observation envelope for perception and space-exploitation tasks.
- Keep preplanned and reactive agility protocols separate.
- Preserve censored/no-response and tracking-failure states rather than converting them to worst performance.
- Use paired or controlled scenarios to separate ability from role, instruction, opponent, team support and environment.
- Include boundary, missingness, occlusion, unreachable-opportunity, negative-control and duplicate-event tests.

## 9. Unresolved protocol decisions

1. Exact stable-velocity window and minimum runway for PHY_02.
2. Whether PHY_03 preplanned and reactive agility will be separate sub-measures or separate protocols under one attribute.
3. Annotation rubric and reference tactical model for ATTACK_01 and ATTACK_02.
4. Exact definition of a valid space window and actor-visible onset for ATTACK_05.
5. Threat cue taxonomy and detection timestamp for DEF_01.
6. Reachability envelope and trajectory plane for DEF_02.
7. Operational catchable envelope for GK_03, including wet/contested ball conditions.
8. Frame rate and movement-onset definition for GK_01.
9. Pairwise discriminant tests for DEF_01 vs MENTAL_05 and ATTACK_05 vs cognitive components.
10. Whether any candidate measure requires a vector rather than scalar representation.

## 10. Explicit non-decisions

No formal measure IDs, unit schema beyond candidate physical units, thresholds, normalized scores, 0–99 anchors, composite weights, OVR changes, attribute merge/split, production DDL, empirical validity or runtime bindings are approved. All ten attributes retain the source workbook's data classes and existing registry identities. This package completes candidate W1 design coverage only.
