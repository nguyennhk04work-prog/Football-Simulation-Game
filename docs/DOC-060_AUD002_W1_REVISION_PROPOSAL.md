# DOC-060 — DOC-057 W1 Revision Proposal

- **Document ID:** DOC-060
- **Version:** 0.1.0
- **Date:** 2026-12-29
- **Status:** PROPOSED — DOMAIN REVIEW REQUIRED — NOT APPROVED
- **Parent:** DOC-052, DOC-053, DOC-054, DOC-056, DOC-057, DOC-058, DOC-059
- **Canonical baseline:** GitHub branch `docs/project-control-master-handoff-20261226`

## 1. Authority

GitHub-tracked project records on the designated branch are the sole official project record. This proposal is subordinate to current GitHub source definitions, DOC-058, DOC-059 and approved decisions. The uploaded AUD-002 V2.2 workbook is not canonical while its exact binary is absent from this branch; it is a secondary comparison input only. Conflicts must be recorded and resolved through the approval/change process, never silently overwritten.

DOC-056 records the PHY_02 and ATTACK_04 corrections; those IDs are outside this proposal. DOC-059 / DEC-027 Option C controls TECH_02 and BALL_01; preserve both source rows and IDs unchanged, defer construct separation, and keep independent scoring disabled.

## 2. Scope

Included 12 non-blocked IDs:
- Material operational gaps: TECH_08, TECH_09, TECH_11, ATTACK_02, ATTACK_05, GK_03.
- Protocol clarifications: TECH_03, PHY_03, DEF_01.
- Candidates without a blocking documentary contradiction in DOC-058: TECH_04, ATTACK_01, BALL_03.

Excluded: TECH_02/BALL_01 (BLOCKED); PHY_02/ATTACK_04 (DOC-056 corrections); all other attributes and any source-definition, taxonomy, schema, validator, scoring, OVR/G10 or runtime changes.

## 3. Common contract envelope

Before any future contract can be considered for implementation, it must declare:
- unchanged source ID/name and source-definition version/path/blob;
- protocol name/revision (this proposal assigns no formal measure IDs);
- task and independent sampling unit (trial, event, possession, sequence or snapshot);
- observable raw inputs, units, coordinate frame and timestamp convention;
- pre-outcome opportunity/eligibility rule, attempts, exclusions and censoring;
- deterministic event onset/end/timeout;
- task-specific controls, role/instruction, actor-visible information and simulation version;
- outcome taxonomy including ambiguous and invalid states;
- tracking/annotation validity, confidence, uncertainty and missing reason;
- separation of raw observation, inferred intent, execution and team outcome;
- positive, negative, boundary, confound and invalid-data fixtures.

No opportunity/unobservable case is NOT_ASSESSED, not zero. Invalid tracking is INVALID_DATA, not failure. Intent must not be inferred from future goals, saves, interceptions or possession outcomes.

## 4. Candidate protocol revisions

### 4.1 ATTR_TECH_08 — Through-pass
- **Unit/window:** one attempted through-pass, release to receiver control opportunity, interception, out-of-play or censoring.
- **Passer-controlled observations:** release position, initial ball velocity vector, trajectory, release height and spin/curve where available.
- **Conditional compatibility:** receiver reachable control-window, receiver position/velocity/run state, defender interception region and corridor state. Store separately from delivery execution.
- **Eligibility:** actual attempted pass with valid release tracking. Target-corridor error requires target declared before release; ordinary match telemetry without declared intent reports observed delivery only.
- **Controls/exclusions:** pass distance/angle, ball state, foot, pressure, receiver/defender motion, assistance/latency and physics version; classify no attempt, blocked release, absent receiver run, closed corridor, deflection and invalid tracking separately.
- **Boundary:** release execution ≠ ATTACK_04 run synchronization ≠ tactical recognition ≠ interception result.
- **Fixtures:** same release with different receiver runs; varied pace; accurate pass intercepted due to defender state; no feasible corridor; invalid tracking.
- **Open issue:** approve target/corridor annotation source and confidence.

### 4.2 ATTR_TECH_09 — Crossing
- **Unit/window:** one cross from release to landing, first contact, interception, out-of-play or censoring.
- **Delivery observations:** release state, velocity vector, trajectory/height, landing point and spin/curve where available. Compare to target only when predeclared or independently annotated.
- **Mandatory strata:** open-play, set-piece and cut-back; do not pool without evidence.
- **Eligibility:** attempted cross with valid release tracking; receiver failure to arrive is not by itself delivery failure.
- **Controls/exclusions:** release location/angle, foot, ball speed/spin, pressure, delivery type, receiver run, defender/keeper state, surface/weather and physics version; separate blocked-before-release, no attempt, invalid tracking and absent target annotation.
- **Boundary:** delivery geometry ≠ aerial duel/receiver execution ≠ goalkeeper response ≠ goal.
- **Fixtures:** varied height/pace to same target; same delivery/different run; accurate landing/interception; cut-back vs lofted; no target.
- **Open issue:** canonical delivery-type vocabulary and target confidence.

### 4.3 ATTR_TECH_11 — Finishing
- **Unit/window:** one shot from pre-contact through release and target-plane crossing, block, keeper contact or censoring.
- **Observations:** shooter/contact identity, body part, contact state if available, release velocity vector, trajectory, speed at defined plane and target-plane crossing.
- **Intent:** intended-target error only in controlled predeclared-target trials or independently reviewed annotation. Match telemetry reports observed release/trajectory, not hidden intent.
- **Eligibility/exclusions:** valid shot with shooter and contact/release tracking; block-before-contact, pass/cross, deflection, invalid attribution and missing target annotation remain distinct.
- **Controls:** ball state, distance/angle, body pose, pressure, body part, surface, assistance, keeper state and physics version.
- **Boundary:** shot selection/chance quality ≠ strike execution ≠ block ≠ keeper response ≠ goal/save.
- **Fixtures:** same execution/different keeper state; poor placement/keeper error; block-before-contact; valid strike/no target intent.
- **Open issue:** deflected-shot and multi-contact event taxonomy.

### 4.4 ATTR_ATTACK_02 — Off-ball movement
- **Unit/window:** one off-ball movement episode within a possession/support window, ending at movement completion, window closure, possession change or censoring.
- **Observations:** path, support-lane availability, feasible passing options before/after, teammate spacing/interference, defender displacement, decoy/pinning and structure-preservation annotation.
- **Attribution:** use a versioned annotation rubric or matched counterfactual/replay. Do not double-credit shared space creation.
- **Eligibility:** off-ball player has a feasible support, decoy, pinning or structure-preserving choice; otherwise NOT_ASSESSED.
- **Controls/exclusions:** role, formation, instruction, ball-carrier options, teammate/opponent state, phase and available space; exclude forced movement, fixed set-piece assignment, possession by evaluated player, no meaningful option and poor tracking.
- **Boundary:** static position ATTACK_01 ≠ run synchronization ATTACK_04 ≠ space exploitation ATTACK_05 ≠ team outcome.
- **Fixtures:** long run/no added option; short run/opens lane; decoy pins defender; teammate interference; ambiguous shared contribution.
- **Open issue:** choose and validate attribution rubric/counterfactual method.

### 4.5 ATTR_ATTACK_05 — Space-window exploitation
- **Unit/window:** one actionable space-window opportunity; store independently annotated onset, closure and actor-visible state.
- **Perception/selection:** first detectable cue, decision/commitment timestamp where observable, selected action and feasibility at decision time.
- **Execution:** post-commitment path, corridor entry time/point, occupation before closure and path deviation.
- **Eligibility:** reachable window visible to actor with at least one feasible action; labels cannot depend on future success.
- **Controls/exclusions:** corridor size, defender orientation/velocity, line spacing, actor position/speed, ball-carrier options, role/instruction and visibility; exclude occlusion, no feasible action, teammate occupancy, ambiguous window or invalid tracking.
- **Boundary:** recognition/selection ≠ movement execution ≠ ATTACK_04 timing ≠ ATTACK_02 general utility ≠ team outcome.
- **Fixtures:** early detection/infeasible action; action after closure; correct selection/poor path; no decision timestamp; no actionable window.
- **Open issue:** independent onset/closure and actor-visibility annotation.

### 4.6 ATTR_GK_03 — Catching
- **Unit/window:** one handling opportunity from entry into a versioned catchability envelope to secure control, parry, spill/drop, miss or censoring.
- **Envelope:** incoming trajectory, speed, height, spin, keeper initial position/momentum, reach geometry, line-of-sight/occlusion and external interference. Never define catchability from keeper action or result.
- **Taxonomy:** clean catch, controlled catch, parry, spill, drop, miss, punch-appropriate, non-catchable, ambiguous and invalid tracking. Freeze grouping before evaluation.
- **Eligibility:** envelope indicates catchable and a valid catch attempt exists; report eligible opportunities and attempted catches separately.
- **Controls/exclusions:** ball state, keeper initial state, contact, pressure, surface/weather and relevant animation/physics version; classify pre-action contact, blocked sightline, deliberate parry, non-catchable and invalid tracking separately.
- **Boundary:** catch/punch decision ≠ handling execution ≠ rebound ≠ team result.
- **Fixtures:** clean catch; spill; punch-appropriate; borderline uncertainty; same delivery/different initial keeper state.
- **Open issue:** approve envelope variables, uncertainty and taxonomy.

### 4.7 ATTR_TECH_03 — Close control
- **Unit/window:** multi-touch tight-space sequence from task/corridor entry to exit, loss, deliberate release, abort or censoring.
- **Observations:** ball-player distance distribution, time outside versioned controllability envelope, corrective-touch sequence/cadence, uncontrolled excursions and sequence continuity. Distance alone is insufficient.
- **Eligibility:** possession and feasible task under declared route-width/speed bands; record opponent challenge separately.
- **Controls/exclusions:** route, speed, turn, ball state, foot/surface, opponent approach/reach, fatigue, balance and assistance; separate deliberate release, unplayable input, no challenge, abort and invalid tracking.
- **Boundary:** TECH_03 ≠ take-on TECH_04 ≠ shielding BALL_03 ≠ first-touch overlap TECH_02/BALL_01.
- **Fixtures:** few touches/loss; higher cadence/stable control; matched pressure/no-pressure; deliberate pass; no valid task.
- **Open issue:** reproducible controllability envelope and sequence segmentation; no universal thresholds proposed.

### 4.8 ATTR_PHY_03 — Agility
- **Unit/window:** one declared route/angle trial from approach through deceleration, turn, re-acceleration and stabilization.
- **Observations:** completion time, route deviation, exit velocity and stabilization time/error; stabilization requires a declared pose/velocity tolerance sustained for a fixed duration.
- **Strata:** preplanned change-of-direction and reactive-cue trials remain separate; cue-to-movement latency is not part of preplanned execution.
- **Eligibility/controls:** valid start-speed band, route, surface, cue (if reactive) and tracking; control angle, side, footwear, fatigue, cue visibility/timing and tracking method.
- **Boundary:** PHY_01 initial acceleration ≠ PHY_02 max straight-line velocity ≠ agility execution ≠ reaction latency.
- **Fixtures:** fast/inaccurate vs slower/stable; left/right; preplanned/reactive; unsustained stabilization; invalid start.
- **Open issue:** pose/velocity channels, tolerance source, sustain duration and missing-data policy.

### 4.9 ATTR_DEF_01 — Defensive awareness
- **Unit/window:** one actor-visible threat cue from first informative cue to detection/identification response or timeout.
- **Observations:** cue class, visibility/occlusion, onset, actor orientation/FOV, detection timestamp, threat category/priority, misses and false alarms.
- **Eligibility:** ground-truth cue exists and is visible under actor visibility model; labels independent of future outcome.
- **Controls/exclusions:** salience, distance, threat speed, simultaneous cues, orientation, FOV and role; exclude unavailable/occluded cue, ambiguous ground truth, undelivered communication and invalid telemetry.
- **Boundary:** detection ≠ prioritization ≠ positioning ≠ tackle/interception ≠ future opponent outcome.
- **Fixtures:** visible/late detection; occluded cue; false alarm; simultaneous cues; visibility disagreement.
- **Open issue:** cue taxonomy, annotation, visibility model and false-alarm denominator.

### 4.10 ATTR_TECH_04 — Dribbling/take-on
- **Unit/window:** one attempted take-on against an active defender, from contest-capable state/attempt onset to bypass, loss, retreat, abandonment or censoring.
- **Observations:** defender-active/reachability state, viable lane, bypass relative to declared defender plane/space, retained controllable possession, progression and outcome category.
- **Eligibility:** defender can contest under versioned reachability rule and viable lane exists at attempt start; separate attempts from all possible dribble decisions.
- **Controls/exclusions:** defender orientation/speed/distance, lane width, support, player/ball velocity, foot/contact, role and risk instruction; classify pass selected, no lane, inactive defender, foul-before-execution, teammate intervention and invalid tracking separately.
- **Boundary:** attempt choice ≠ execution; TECH_03 close control and BALL_03 shielding remain separate.
- **Fixtures:** defender bypassed/ball lost; feint/retained control; inactive defender; pass selected; no viable lane.
- **Open issue:** bypass plane, retained-control horizon and reachability sensitivity.

### 4.11 ATTR_ATTACK_01 — Attacking positioning
- **Unit/window:** predefined attacking phase/decision snapshot; adjacent frames are not independent samples.
- **Observations:** occupied zone/position, role/phase target region, support angle, passing-lane availability, teammate spacing/interference and feasible-position set.
- **Eligibility:** meaningful positioning responsibility and multiple feasible options in declared tactical state.
- **Controls/exclusions:** role, formation, instruction, phase, ball location, teammate/opponent shape and score/time; exclude fixed set-piece assignment, transition freeze, no feasible choice, ambiguous instruction and occlusion.
- **Boundary:** occupied position ≠ movement path ATTACK_02 ≠ run timing ATTACK_04 ≠ space exploitation ATTACK_05 ≠ teammate pass outcome.
- **Fixtures:** same final position/different paths; correct zone/blocked lane; useful support angle; no feasible choice.
- **Open issue:** approve role-aware rubric, snapshot sampling and feasible-option adjudication.

### 4.12 ATTR_BALL_03 — Shielding
- **Unit/window:** one shielding episode from active contest-capable pressure onset to retained release/pass, dispossession, foul, pressure end or censoring.
- **Observations:** pressure onset/sector/intensity, opponent reach/approach/contact, player-ball-opponent geometry, ball accessibility, retention and body orientation/action annotation.
- **Eligibility:** possession and opponent can materially contest under versioned reachability/pressure rule.
- **Controls/exclusions:** opponent reach/strength/speed, approach angle, player orientation, ball distance/speed, surface, fatigue, role and assistance; exclude no active pressure, deliberate pass before contest, unrelated collision, teammate intervention and invalid tracking.
- **Boundary:** shielding ≠ close control TECH_03 ≠ take-on TECH_04 ≠ generic strength/balance ≠ TECH_02/BALL_01 first-touch overlap.
- **Fixtures:** retention under pressure; retention without pressure; opponent cannot reach; loss after contact; close control without body shielding.
- **Open issue:** pressure envelope, opponent reachability and contact-state annotation.

## 5. Cross-contract acceptance gates

1. Eligibility is computed from pre-outcome state; publish eligible, attempted, valid, excluded and censored counts.
2. Freeze numerator/denominator and outcome grouping before evaluation. No opportunity = NOT_ASSESSED; invalid tracking = INVALID_DATA; ambiguous ground truth = AMBIGUOUS.
3. Distinguish direct telemetry, controlled-test ground truth, reviewed annotation and model inference. Hidden intent is not available by default in match logs.
4. Team-space creation/shared support requires versioned attribution or matched counterfactual; prevent double-credit.
5. Declare event boundaries, coordinate frames, timestamps, units, sampling rate, tolerance source, censoring, protocol version, uncertainty and tracking quality.
6. Before validator design, supply positive, negative, boundary, confound and invalid-data fixtures; annotation repeatability and sensitivity analyses.
7. Fixture pass establishes only expected logical behavior, not empirical validity, reliability, predictive validity or gameplay balance.

## 6. Explicit non-authorizations

This proposal does not change source definitions, IDs, taxonomy, data class or value direction; approve formal contracts or measure IDs; approve validators or empirical claims; define universal thresholds, 0–99 anchors or normalized formulas; change OVR/G10, card ratings, gameplay modifiers or runtime bindings; modify workbook, registry, schema, imports or production database; or reopen TECH_02/BALL_01 / DEC-027.

## 7. Required owner review and disposition

The domain owner must review each ID's construct fit, event/opportunity rules, controls, ground-truth/annotation source and candidate disposition. Silence or continued work is not approval.

**DOC-060 remains PROPOSED — DOMAIN REVIEW REQUIRED.** DOC-057 remains the canonical candidate document until explicit owner approval authorizes a controlled revision. DOC-058 and DOC-059 / DEC-027 remain in force. GitHub remains the official source of truth; the uploaded workbook is not canonical until its exact binary and provenance are committed and verified in GitHub.
