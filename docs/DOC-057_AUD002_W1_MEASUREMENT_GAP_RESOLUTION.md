# DOC-057 — AUD-002 W1 Measurement Gap Resolution (Candidate Operational Protocols)

- **Document ID:** DOC-057
- **Version:** 0.1.0
- **Date:** 2026-12-22
- **Status:** CANDIDATE GAP-RESOLUTION — DOMAIN/MEASUREMENT REVIEW REQUIRED
- **Parent:** DOC-052, DOC-053, DOC-054, DOC-056
- **Source baseline:** AUD-002 V2.1 measurement matrix, with the two approved corrections recorded in DOC-056 / V2.2
- **Scope:** Operational clarification for the 14 W1 rows still classified as generic or underspecified by DOC-054.

## 1. Executive result

DOC-054 identified 16 generic/underspecified rows, including two construct-to-measure mismatches. DOC-056 records the approved V2.2 correction of ATTR_PHY_02 and ATTR_ATTACK_04. This document therefore addresses the remaining **14** rows:

- Technical/ball: ATTR_TECH_02, ATTR_TECH_03, ATTR_TECH_04, ATTR_TECH_08, ATTR_TECH_09, ATTR_TECH_11, ATTR_BALL_01, ATTR_BALL_03.
- Physical: ATTR_PHY_03.
- Attacking: ATTR_ATTACK_01, ATTR_ATTACK_02, ATTR_ATTACK_05.
- Defence: ATTR_DEF_01.
- Goalkeeping: ATTR_GK_03.

The purpose is to replace generic measurement prompts with candidate observable variables, event boundaries, opportunity rules, controls and construct-separation rules. These are **candidate operational protocols**, not empirically validated measures or approved scoring formulas.

## 2. Non-negotiable governance

1. Preserve all source attribute IDs, names, definitions, data classes, taxonomy and value directions.
2. Do not create formal measure IDs, universal thresholds, 0–99 anchors, OVR weights or G10 formulas in this document.
3. Keep raw observations separate from normalized ability estimates.
4. A rate must expose its eligible-opportunity numerator and denominator. No eligible opportunity is NOT_ASSESSED / NOT_APPLICABLE, never zero or failure.
5. Record source, definition, protocol, method and pipeline versions; timestamp precision; uncertainty; exclusions; and scenario context.
6. A successful team outcome is not automatically an individual ability label. Do not use future outcome information unavailable to the actor for perception/decision labels.
7. Keep invalid tracking, unplayable inputs, blocked opportunities and censoring distinguishable from genuine poor execution.
8. Candidate protocols must be tested with positive, negative, boundary and confound fixtures before validator implementation. Scientific validation remains a separate gate.

## 3. Candidate operational protocols

### 3.1 ATTR_TECH_02 — Chạm bước một

**Construct:** quality of the first receiving contact and immediate controllable ball state. It is not the next pass/shot outcome.

- **Primary observations:** (a) post-contact ball displacement from a target/playable region declared before contact (m); (b) post-contact ball velocity/direction error relative to the predeclared intended exit vector (m/s and degrees, retained as separate scalars); (c) uncontrolled excursion beyond a preregistered playable envelope (m or duration, with envelope version).
- **Event window:** valid incoming-ball state immediately before first contact through the first stable post-contact state or the first subsequent intentional touch. Fix the post-contact horizon and sampling rate per protocol.
- **Eligible opportunity:** a reception where the ball trajectory enters a preregistered reachable envelope and the player has a valid chance to make first contact.
- **Exclude / classify separately:** unplayable delivery, opponent deflection before player contact, no-touch by tactical choice, collision that prevents contact, and tracking/animation telemetry failure.
- **Controls:** incoming speed, height, spin, angle, receiving surface/foot, player speed and body pose, pressure distance/angle, target direction, assistance, animation/input latency and ball-physics version.
- **Fixtures:** clean contact with poor exit direction; imperfect contact with useful exit direction; matched incoming balls at different speeds; pressure vs no pressure; unplayable reception.
- **Boundary:** BALL_01 owns contact cleanliness where independently observable; BALL_02 owns directional usefulness. Do not use next-action success as a substitute for first-touch execution.

### 3.2 ATTR_TECH_03 — Khống chế bóng gần

**Construct:** maintaining a controllable ball-player relationship across a multi-touch movement sequence in tight space.

- **Primary observations:** ball-to-player distance distribution during the sequence (m; report median and upper quantiles); time/distance outside the playable envelope; corrective-touch count; uncontrolled-loss events.
- **Secondary outcome:** sequence continuation/retention rate only over eligible tight-space sequences with explicit numerator and denominator.
- **Event window:** entry into a defined close-control corridor/task region through exit, loss of control, task abort or a fixed censoring horizon.
- **Eligible opportunity:** controlled route and speed band with the player in possession and a feasible tight-space control task. Treat the sequence, not each touch, as the independent sampling unit.
- **Exclude / classify separately:** opponent tackle before a control challenge exists, unplayable ball state, deliberate release/pass, invalid tracking and aborted test.
- **Controls:** route width/curvature, movement speed, turn angle, ball speed/spin, foot, surface, opponent distance/approach, fatigue, balance and assistance.
- **Fixtures:** low touch count with loss vs high touch count with stable control; same route at multiple speeds; pressure/no-pressure matched trials; deliberate pass; no valid task.
- **Boundary:** TECH_04 owns take-on execution; BALL_03 owns shielding under physical pressure. Do not infer close control from dribble-win rate alone.

### 3.3 ATTR_TECH_04 — Rê bóng

**Construct:** execution of an attempted take-on against an active opponent while retaining usable ball control.

- **Primary observations:** take-on outcome category; post-action ball-control status; player/ball progression past the defender (m); residual separation from defender (m); forced retreat or loss-of-control event.
- **Rate:** successful take-ons / eligible attempted take-ons. Publish the complete outcome taxonomy and denominator; do not include non-attempts.
- **Event window:** a defender becomes an active obstacle and a viable take-on lane exists, through bypass, retained possession, loss, retreat or abandonment.
- **Eligible opportunity:** active 1v1 with defender able to contest and a viable dribble lane under the preregistered reachability rule.
- **Exclude / classify separately:** pass selected instead of dribble, no viable lane, defender not active, foul before execution, teammate intervention and telemetry failure.
- **Controls:** defender orientation, speed and distance; lane width; support positions; player/ball velocity; foot; body contact; role; risk instruction and starting space.
- **Fixtures:** defender approach-angle variants; defender beaten but ball lost; feint with retained control; pass choice; no viable lane.
- **Boundary:** decision to attempt is not execution quality. Separate close-control mechanics (TECH_03) and shielding/contact resistance (BALL_03).

### 3.4 ATTR_TECH_08 — Chọc khe

**Construct:** execution of a selected through pass into a feasible moving-receiver corridor.

- **Primary observations:** ball trajectory deviation from the predeclared target corridor (m); arrival-time offset relative to the receiver's feasible control window (ms); lateral/longitudinal arrival error (m); pass trajectory feasibility at release.
- **Event window:** pass release through first receiver opportunity, interception, out-of-play or a fixed pass-resolution horizon.
- **Eligible opportunity:** a declared through-pass target and a feasible corridor at release, with receiver and defender states observable. Record target before outcome.
- **Exclude / classify separately:** no viable receiver corridor, receiver did not initiate a run, pass not attempted, blocked release, unrelated deflection and tracking failure.
- **Controls:** passer/receiver/defender positions and velocities, receiver run timing, line height, corridor width, pass distance, foot, ball state, pressure, assistance and latency.
- **Fixtures:** same target corridor with varied release timing; correct lane but wrong pace; accurate delivery into a closed corridor; no feasible pass option.
- **Boundary:** separate passer execution from receiver movement timing (ATTACK_04), tactical opportunity recognition and defender interception. Do not label every intercepted pass as inaccurate.

### 3.5 ATTR_TECH_09 — Tạt bóng

**Construct:** execution of a cross toward a declared target/contest corridor from a wide delivery location.

- **Primary observations:** landing-point error relative to the declared target region (m); trajectory/height error against the preregistered delivery specification; arrival-time compatibility with the target player's feasible contest window (ms).
- **Secondary observations:** target-corridor entry and delivery outcome categories, reported with eligible-delivery denominators.
- **Event window:** ball release through landing, first contest/contact, interception or end of the delivery horizon.
- **Eligible opportunity:** a declared target zone and valid delivery lane exist at release. Distinguish open-play, set-piece and cut-back deliveries as separate strata.
- **Exclude / classify separately:** no target declared, blocked cross before release, no feasible receiving/contest corridor, deliberate recycle/pass and invalid ball tracking.
- **Controls:** delivery location/angle, foot, ball speed/spin, pressure, target movement, defender positions, goalkeeper position, weather/surface and ball-physics version.
- **Fixtures:** same target with varied height/pace; accurate landing but impossible target run; delivery error despite valid target; blocked lane/no opportunity.
- **Boundary:** do not score header execution, receiver strength, aerial duel success or goalkeeper action as crossing accuracy.

### 3.6 ATTR_TECH_11 — Dứt điểm

**Construct:** execution quality after a shot action is selected and initiated; distinct from shot selection and chance quality.

- **Primary observations:** shot-direction error against the predeclared intended target (degrees and/or target-plane displacement in m); shot-speed at a defined measurement plane (m/s); trajectory deviation from the intended path (m); contact/strike-state classification.
- **Event window:** immediately before foot/head contact through ball crossing the target plane, goalkeeper contact, block or a defined shot-resolution horizon.
- **Eligible opportunity:** a valid shot attempt with identifiable shooter, contact and target-plane tracking. Record body part and shot type as strata.
- **Exclude / classify separately:** pass/cross not intended as a shot, blocked before contact, accidental deflection, invalid target declaration and tracking dropout.
- **Controls:** ball state, distance/angle, body pose, foot/body part, pressure/contact, surface, shot type, assistance, keeper state and target declaration.
- **Fixtures:** accurate execution saved by goalkeeper; inaccurate execution scores due to keeper error; same target under varied pressure; no valid strike observation.
- **Boundary:** goals and saves are outcomes, not direct execution labels. Separate shot choice/chance quality, goalkeeper response and defender block.

### 3.7 ATTR_PHY_03 — Nhanh nhẹn

**Construct:** controlled deceleration, direction change, re-acceleration and stabilization. Preplanned and reactive protocols must not be pooled.

- **Primary observations:** course completion time (s); route deviation (m); exit velocity after turn (m/s); stabilization error or time to stable movement (m or ms).
- **Protocol strata:** preplanned 45°, 90° and 180° change-of-direction trials; a separate reactive-cue protocol may record cue-to-movement latency (ms).
- **Event window:** approach at a target speed band through deceleration, turn, re-acceleration and stabilization.
- **Eligible opportunity:** valid trial meeting start-speed, route, surface and tracking quality criteria.
- **Exclude / classify separately:** invalid approach speed, missed/unclear cue, slip unrelated to the intended task, insufficient tracking and aborted trial.
- **Controls:** approach velocity, turn angle, side/foot, route, surface, footwear, cue visibility/timing, fatigue, ball condition and tracking method.
- **Fixtures:** fast but inaccurate vs slower accurate route; left/right asymmetry; preplanned vs reactive; invalid start speed.
- **Boundary:** PHY_01 owns initial acceleration; PHY_02 owns maximum straight-line velocity. Do not merge cognition/reaction latency into preplanned motor execution.

### 3.8 ATTR_ATTACK_01 — Chọn vị trí tấn công

**Construct:** tactical quality of the player's occupied position at a defined attacking decision snapshot, conditional on role and instruction.

- **Primary observations:** deviation from a preregistered role/phase target region (m or zone/angle error); passing-lane availability; support-angle geometry (degrees); teammate-spacing/interference rubric with versioned annotation.
- **Event window:** sample at predefined phase/decision snapshots before the next material action changes the tactical state. Do not treat every frame as an independent sample.
- **Eligible opportunity:** the player has a meaningful positioning responsibility and at least two feasible position/action options under the scenario.
- **Exclude / classify separately:** transition freeze, set-piece role with fixed location, no feasible movement option, camera/tracking occlusion and ambiguous tactical instruction.
- **Controls:** role, formation, team instruction, phase, ball location, teammate/opponent shape, score/time context and feasible options.
- **Fixtures:** same final position reached by different paths; correct zone but blocked support lane; useful support angle; no feasible positioning choice.
- **Boundary:** evaluate occupied position, not path speed/distance (ATTACK_02), run timing (ATTACK_04), or whether a teammate ultimately completed the pass.

### 3.9 ATTR_ATTACK_02 — Di chuyển không bóng

**Construct:** utility of off-ball movement in creating/maintaining feasible team options, not raw distance covered.

- **Primary observations:** change in number/quality of feasible passing lanes or support options attributable to the movement; space opened for teammate (m² or a versioned spatial metric); defender displacement attributable to the run (m); structure/interference penalty from a preregistered rubric.
- **Event window:** a valid off-ball support window opens through movement completion, window closure, possession change or a fixed horizon.
- **Eligible opportunity:** player is off-ball, has a meaningful movement choice and at least one feasible support/space-creation action.
- **Exclude / classify separately:** forced displacement, no feasible movement option, ball possession by the evaluated player, set-piece fixed assignment and tracking failure.
- **Controls:** role, formation, ball carrier state, teammate/opponent positions and velocities, available space, instruction, phase and defensive shape.
- **Fixtures:** long run with no added option vs short run opening a lane; decoy run displacing defender; run causing teammate interference; no valid support window.
- **Boundary:** separate static position quality (ATTACK_01), run initiation synchronization (ATTACK_04), and space-window recognition/exploitation (ATTACK_05). Distance alone is not a quality score.

### 3.10 ATTR_ATTACK_05 — Khai thác khoảng trống

**Construct:** recognizing and exploiting a temporarily available attacking space window with a feasible action.

- **Primary observations:** detection/commitment offset from objectively annotated window onset (ms); selected action feasibility at decision time; spatial entry error relative to the available corridor (m); time-to-entry relative to window closure (ms).
- **Event window:** a space window becomes available through closure or the actor's first committed action. Store window onset/closure and decision timestamp independently.
- **Eligible opportunity:** an observable, reachable space window exists and at least one feasible action is available to the actor at decision time.
- **Exclude / classify separately:** no actionable window, information occluded/unavailable to actor, teammate already occupying the corridor, and invalid tracking.
- **Controls:** line spacing, defender orientation/velocity, corridor size, actor speed/position, ball carrier options, role, instruction and actor-visible information.
- **Fixtures:** early detection with infeasible action; feasible action after window closes; correct exploitation; no available window.
- **Boundary:** distinguish perception/recognition from movement execution, pass delivery and the eventual team outcome. No hindsight labels based on future goals.

### 3.11 ATTR_DEF_01 — Nhận thức phòng ngự

**Construct:** detecting and correctly identifying an attacking threat from information available to the defending actor at the time.

- **Primary observations:** cue-onset-to-detection latency (ms); threat-identification category accuracy; missed-threat and false-alarm counts/rates with eligible cue denominators.
- **Event window:** first actor-visible informative cue through declared detection/identification response or timeout.
- **Eligible opportunity:** a threat cue is present, observable to the actor under the visibility model, and has a ground-truth identity/urgency annotation.
- **Exclude / classify separately:** occluded or unavailable cue, ambiguous ground truth, communication-only cue not delivered to actor and sensor/telemetry failure.
- **Controls:** visual occlusion, cue salience, distance, threat speed, number of simultaneous threats, actor orientation, camera/field of view and role.
- **Fixtures:** visible threat detected late; occluded threat not detected; false alarm with no threat; two simultaneous threats with priority labels.
- **Boundary:** do not use tackle success, interception, positional correction or future opponent action as the perception label. The actor must not be judged on unavailable information.

### 3.12 ATTR_GK_03 — Bắt bóng

**Construct:** goalkeeper's execution of a catch when the incoming ball lies inside a preregistered catchable envelope. Decision to catch vs punch is separate.

- **Primary observations:** clean-catch / controlled-catch / parry / spill / drop / miss outcome taxonomy; ball-control retention after contact (ms); post-contact ball displacement from a safe-control region (m).
- **Rate:** clean or controlled catches / eligible catchable attempts, with the exact success grouping declared before evaluation.
- **Event window:** ball enters catchable envelope through secure control, spill/drop, parry, miss or a fixed resolution horizon.
- **Eligible opportunity:** ball trajectory, speed, height, spin and goalkeeper reach state satisfy the versioned catchability protocol; record catchable envelope and uncertainty.
- **Exclude / classify separately:** punch-appropriate or non-catchable delivery, teammate/opponent contact before keeper action, blocked line of sight, invalid tracking and deliberate parry instruction.
- **Controls:** ball trajectory/speed/spin, height, keeper position/momentum, hand/body contact, pressure, surface/weather and gloves/animation/physics version where represented.
- **Fixtures:** catchable ball cleanly caught; catchable ball spilled; non-catchable ball correctly parried; punch-appropriate ball; uncertain envelope.
- **Boundary:** do not penalize a correct punch or parry as a failed catch. Separate high-ball command/claim decision and aerial reach/flight from hand-contact execution.

### 3.13 ATTR_BALL_01 — Chất lượng tiếp xúc bóng đầu tiên

**Construct:** physical/technical quality of the first ball contact itself, separate from intended exit direction and subsequent action.

- **Primary observations:** contact-state deviation from a preregistered ideal contact envelope (m/s, degrees or normalized contact-state components kept separate); post-contact unwanted velocity change (m/s); contact consistency across matched trials.
- **Event window:** ball/player state immediately before contact through the first post-contact state. Define contact frame, coordinate system and sampling precision.
- **Eligible opportunity:** valid intentional or receiving contact with identifiable contact actor/body surface and reliable pre/post ball states.
- **Exclude / classify separately:** non-contact, opponent deflection, collision before intended contact, unplayable input and tracking/physics failure.
- **Controls:** incoming ball speed/height/spin, contact body part, foot, player pose/velocity, surface, pressure, animation and ball-physics version.
- **Fixtures:** clean contact with poor exit direction; noisy contact with useful exit direction; same contact under different incoming states; no-touch.
- **Boundary:** TECH_02 owns first-touch controllable outcome; BALL_02 owns intended directional usefulness. Do not double-credit one post-contact outcome in both constructs without an approved ablation.

### 3.14 ATTR_BALL_03 — Bảo vệ bóng

**Construct:** maintaining possession/control by using body position and shielding geometry under an active physical pressure event.

- **Primary observations:** ball-to-opponent reach margin (m); body-ball-opponent shielding geometry (degrees/relative position); time maintaining protected control under pressure (s); forced-loss/retention outcome.
- **Rate:** protected-control retention / eligible pressure episodes, with pressure onset and minimum contest criteria versioned.
- **Event window:** opponent enters the preregistered pressure/contest envelope through pressure release, ball release, foul, turnover or censoring horizon.
- **Eligible opportunity:** player has controllable possession and an opponent can physically contest from a defined approach sector.
- **Exclude / classify separately:** no active pressure, loose-ball race, deliberate pass/shot before contest, foul stoppage before a valid shielding action and tracking failure.
- **Controls:** opponent mass/strength proxy if represented, approach direction/speed, distance, player stance/pose, ball position, surface, fatigue, role and contact/physics version.
- **Fixtures:** same pressure from front/side/rear; retained possession with poor body orientation; ball lost despite valid shield; no pressure episode.
- **Boundary:** distinguish close-control touch mechanics (TECH_03), take-on execution (TECH_04), and general balance/strength attributes. Do not use possession duration without a pressure-opportunity denominator.

## 4. Cross-contract acceptance checklist

Before any of these candidates is promoted to a formal registry/validator contract, reviewers must confirm:

- [ ] Primary observation(s), scalar/vector shape and canonical unit are unambiguous.
- [ ] Event start/end, coordinate frame, timestamp precision and sampling method are versioned.
- [ ] Eligible opportunity and exclusions are observable and reproducible.
- [ ] Rate numerator/denominator and success taxonomy are fixed where applicable.
- [ ] Context controls and scenario strata are sufficient to prevent obvious confounding.
- [ ] Actor-information constraints and no-hindsight rules are explicit for cognitive/tactical labels.
- [ ] Missingness, invalid trials, censoring, uncertainty and duplicate-event rules are specified.
- [ ] Positive, negative, boundary and confound fixtures exist.
- [ ] Pairwise construct separation is checked against DOC-036..049.
- [ ] Data provenance, source rights and annotation quality are documented.

## 5. What this document does not authorize

- No formal measure IDs or registry schema changes.
- No change to source definitions, taxonomy, data classes or attribute direction.
- No empirical validity, reliability, calibration or predictive-validity claim.
- No 0–99 scoring, OVR/G10 contribution or runtime/gameplay binding.
- No production database, telemetry ingestion or player-data import.

## 6. Next work

1. Domain-review the 14 candidate protocols and resolve terminology/unit choices.
2. Reconcile any accepted changes against the authoritative workbook source and issue a new versioned copy; never overwrite V2.1/V2.2.
3. Only after approval, assign formal measure IDs and implement W1 validators/fixtures in staged batches.
4. Keep empirical validation and DB/runtime gates separate.
