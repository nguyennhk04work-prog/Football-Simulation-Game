# DOC-043 — AUD-002 OVL-008 Defensive Anticipation, Perception and Action Boundaries

- **Document ID:** DOC-043
- **Version:** 0.1.0
- **Date:** 2026-12-22
- **Status:** DOMAIN-REVIEW CANDIDATE — NO COMPONENT OR MEASURE APPROVAL
- **Source basis:** AUD-002 V2.1 workbook sheets 04, 20, 22, 27, 36 and 37; DOC-035; measurement overlap ledger OVL-008.
- **Related cluster:** OVL-008 — ATTR_DEF_01, ATTR_DEF_02, ATTR_DEF_03, ATTR_DEF_07, ATTR_DEF_08, ATTR_DEF_09, ATTR_MENTAL_02, ATTR_MENTAL_05, ATTR_MENTAL_06.

## 1. Purpose and review rule

This cluster contains several constructs that may use the same match events but represent different stages of defensive cognition and action. The review must distinguish what a player detects, what spatial state the player represents, what the player predicts, what action the player selects, and how the player executes or maintains that action.

A shared event, tracking coordinate or successful defensive outcome does not establish that two attributes are equivalent. Equally, different names do not prove discriminant validity. All boundaries below are hypotheses for domain review, not empirical findings.

## 2. Candidate construct boundaries

| Attribute | Candidate construct question | Candidate observable | Boundary to preserve |
|---|---|---|---|
| ATTR_MENTAL_05 — Nhận thức | Which relevant cues did the player detect and update? | Detection hit/miss, false alarms, classification accuracy and update latency for visible or partially occluded cues | Sensory/cue acquisition only; not spatial representation, future prediction or action choice |
| ATTR_DEF_01 — Nhận thức phòng ngự | Which defensive threats did the player detect and update? | Detection and classification of runs, ball direction, dangerous space and possession changes | Defensive-domain cue detection; test whether this is a domain-specific expression of general perception or an incremental construct |
| ATTR_MENTAL_06 — Nhận thức không gian | What spatial relationships did the player represent from available information? | Relative-position, distance, angle, lane and zone-representation error | Spatial representation, not cue detection, future prediction or choice |
| ATTR_MENTAL_02 — Phán đoán | What is likely to happen next, and with what uncertainty? | Probabilistic prediction of pass direction, run, ball destination or next action; calibration and prediction latency | Prediction from current cues; not merely recognizing cues or choosing an action |
| ATTR_DEF_03 — Kèm người | How well did the player maintain the assigned spatial relationship to a designated opponent? | Marking distance/angle error, access denial and controlled reception restriction under a fixed assignment | Relationship to a specific opponent and instruction; not general team-shape maintenance or pressing choice |
| ATTR_DEF_07 — Giữ vị trí phòng ngự | How well did the player maintain the assigned team defensive structure? | Position/depth/width and line-spacing deviation from a tactic-defined reference while the ball and opponents move | Team-structure maintenance; not opponent-specific marking or support movement |
| ATTR_DEF_08 — Tư duy áp sát | When and how should the player approach the ball carrier to apply controlled pressure? | Pressing initiation, approach angle, forced-direction quality and passing-lane closure relative to the scenario | Decision and approach intention; not running speed or tackle execution |
| ATTR_DEF_09 — Canh thời điểm tranh chấp | When should the player intervene in a challenge? | Timing error against an opportunity window, ball-contact opportunity, bypass/foul cost and conditional challenge value | Intervention timing/choice; not tackle technique or generic prediction |
| ATTR_DEF_02 — Cắt đường chuyền | How effectively did the player physically enter the ball trajectory before it reaches its target? | Interception opportunity conversion, contact point and trajectory-relative positioning under controlled pass conditions | Action execution at the passing lane; not simply detecting or predicting the pass |

## 3. Defensive processing chain

The following is a conceptual decomposition, not a mandatory serial architecture. Real gameplay may run these processes in parallel and update them continuously.

1. **Cue acquisition:** detect relevant visual/game-state signals (MENTAL_05; defensive specialization may be represented by DEF_01).
2. **Spatial representation:** estimate relative positions, distances, angles, lanes and zones from legitimately available observations (MENTAL_06).
3. **Prediction:** estimate likely next movement, pass or action and uncertainty (MENTAL_02).
4. **Action selection:** choose marking, holding shape, pressing, intercepting or challenging based on tactical instruction and situation (DEF_08, DEF_09 and related tactical policy).
5. **Action execution / maintenance:** move into the passing lane, maintain opponent relationship or preserve team structure (DEF_02, DEF_03, DEF_07).

A downstream success must not be used as a substitute label for every upstream stage. For example, a failed interception may follow correct detection and prediction but poor physical access; a successful interception may result from a poor read plus a random deflection. Attribution must isolate the player-controlled stage being measured.

## 4. Pairwise separation tests

| Pair / boundary | Controlled contrast | Evidence needed |
|---|---|---|
| MENTAL_05 vs DEF_01 | Present matched general cues and defensive-threat cues, including occlusion and decoys | Determine whether defensive cue detection adds stable information beyond general perception; avoid double-counting identical detections |
| MENTAL_05 vs MENTAL_06 | Hold visible cues constant while varying spatial arrangement; separately query cue identity and relative geometry | Detection performance and spatial-representation error must respond to different manipulations |
| MENTAL_06 vs MENTAL_02 | Hold the observed snapshot constant; vary the subsequent opponent movement distribution | Spatial estimate accuracy must be separable from future-event prediction/calibration |
| MENTAL_02 vs DEF_08 | Freeze the predicted pass/run distribution and vary tactical instruction and pressing objective | Prediction quality must be separable from the selected pressing response |
| DEF_03 vs DEF_07 | Compare fixed opponent assignment with team-zone/line-maintenance tasks | Opponent-relative marking and team-structure deviation must have distinct event windows and outputs |
| DEF_07 vs DEF_08 | Hold team structure and ball-carrier state constant; vary whether the instruction is hold, contain or press | Structural maintenance must not be scored as pressing aggressiveness; the correct action depends on instruction |
| DEF_08 vs DEF_09 | Hold approach speed and challenge technique constant; vary pressure trigger versus tackle/intervention window | Pressing approach choice and final challenge timing must be independently attributable |
| DEF_09 vs DEF_02 | Hold challenge technique and physical access constant; vary intervention timing; separately freeze pass trajectory for interception trials | Challenge timing and pass-lane execution must not collapse into one generic defensive-success score |
| MENTAL_02 vs DEF_02 | Provide identical pass cues and trajectories, but vary starting position/access to the lane | Prediction accuracy should be evaluated before motor access; interception execution should be evaluated conditional on opportunity |
| DEF_03 vs DEF_08 | Fix marking assignment, then vary whether the ball carrier enters a pressing trigger zone | Marking relationship and pressure decision should not be conflated |

These are candidate experiments only. No pair has been empirically separated, calibrated or validated.

## 5. Scenario and telemetry requirements

### A. Perception and threat detection
- Use controlled snapshots or short clips with known cue onset, visibility, relevance and occlusion.
- Include signal-present, signal-absent and misleading-cue trials to estimate hits, misses and false alarms.
- Record the player's legitimate field of view and information access at the relevant time.
- Do not reveal hidden opponent state to the player model or use full-pitch ground truth as if it were observed.

### B. Spatial representation
- Query relative positions, distance bands, angles, passing lanes and tactical zones at defined snapshots.
- Vary camera/body orientation, occlusion and number of moving entities.
- Compare estimates with ground truth while respecting what was observable.
- Avoid using subsequent player movement as the sole proxy for an internal spatial representation.

### C. Prediction
- Stop or branch scenarios at pre-registered decision times and request probability distributions over plausible next events.
- Score calibration and proper probabilistic accuracy, not only top-choice accuracy.
- Include uncertainty and prediction horizon; separate early prediction from late reaction.
- Prevent temporal leakage: labels and features must not include information revealed after the prediction timestamp.

### D. Marking and defensive shape
- Fix tactical instruction, assignment, role and team shape before varying opponent movement.
- Measure opponent-relative geometry for marking and line/zone geometry for team-shape maintenance.
- Include decoy runs, handovers and situations where leaving the opponent is tactically correct.
- Do not penalize a defender for following a valid team instruction or for a teammate's failed handover.

### E. Pressing, challenge timing and interception
- Define eligible opportunities and the action window before observing the result.
- Vary ball-carrier orientation, support options, escape lanes, pass speed/trajectory and defensive starting position.
- Separate decision quality, approach geometry, physical access and contact technique.
- Record both benefit and cost: forced direction, disrupted possession, bypass, foul and loss of team shape.
- Use conditional rates and opportunity denominators; raw tackle/interception counts are not ability measures.

## 6. Confounds and attribution safeguards

- Tactical instruction, pressing trigger, defensive block, marking assignment and role.
- Teammate support, line coordination, handover quality and opponent movement quality.
- Starting position, body orientation, field of view, occlusion and camera/sensor limits.
- Player speed, acceleration, agility, strength and fatigue as execution covariates, not perception labels.
- Ball trajectory, pass quality, receiver movement and opponent skill.
- Match state, score, time, risk policy and manager/team philosophy.
- Animation selection, AI assistance, collision resolution and stochastic variation.
- Opportunity exposure: a player cannot intercept or challenge an event that was not accessible.
- Temporal leakage between perception/prediction timestamps and post-action outcomes.
- Measurement uncertainty, sampling frequency, event attribution and missing telemetry.

A correct decision may intentionally avoid a tackle or interception. A low event count is not automatically poor ability. A defender may preserve shape rather than press, or hand an opponent to a teammate rather than continue marking. Scenario labels must encode the tactical objective and available alternatives.

## 7. Candidate review posture

| Attribute | Provisional posture | Reason |
|---|---|---|
| ATTR_MENTAL_05 | KEEP DISTINCT — pending evidence | General cue acquisition construct |
| ATTR_DEF_01 | CONDITIONAL / SPECIALIZATION CANDIDATE — pending evidence | Defensive cue subset; incremental value versus general perception must be tested |
| ATTR_MENTAL_06 | KEEP DISTINCT — pending evidence | Spatial representation from available information |
| ATTR_MENTAL_02 | KEEP DISTINCT — pending evidence | Probabilistic future-event prediction |
| ATTR_DEF_03 | KEEP DISTINCT — pending evidence | Opponent-specific marking relationship |
| ATTR_DEF_07 | KEEP DISTINCT — pending evidence | Team defensive structure maintenance |
| ATTR_DEF_08 | KEEP DISTINCT — pending evidence | Pressing decision and approach direction |
| ATTR_DEF_09 | KEEP DISTINCT — pending evidence | Challenge/intervention timing |
| ATTR_DEF_02 | KEEP DISTINCT — pending evidence | Physical execution at a pass trajectory |

The proposed conditional posture for DEF_01 is not a merge decision. It asks reviewers to test whether the defensive-specific attribute is a contextual specialization of MENTAL_05, a separate incremental construct, or a profile/consumer view. No attribute may be merged, renamed or removed without evidence and explicit approval.

## 8. Open domain-review questions

1. Should DEF_01 remain a separately stored baseline attribute, or be modeled as a defensive-context view of MENTAL_05 if it adds no independent information?
2. Should MENTAL_06 measure only spatial representation error, while all tactical interpretation remains in decision/positioning constructs?
3. Which defensive shape references should be derived from manager tactics versus player execution?
4. How should marking handovers and zonal/man-oriented hybrid instructions be represented without penalizing correct behavior?
5. Should DEF_08 and DEF_09 remain separate when pressing and tackling are part of one continuous action, and what event boundary separates them?
6. What minimum scenario coverage is required across roles, defensive systems and opponent styles?
7. Which observable labels are valid for latent perception/prediction constructs without exposing hidden state to the simulated player?

## 9. Explicit non-decisions

This document does not change the 88-attribute dictionary, merge or remove attributes, mint measure IDs, assign units, set thresholds or 0–99 anchors, approve measurement protocols, authorize OVR weights, enable runtime bindings, authorize production persistence, or claim empirical validity. All candidate boundaries remain subject to domain review, validator fixtures, reliability/validity evidence and separate approval.

## 10. Next review gate

1. Review candidate boundaries against workbook source definitions and DOC-035.
2. Record an explicit disposition for each attribute and pair: KEEP DISTINCT, MERGE CANDIDATE, CONDITIONAL, DESCRIPTIVE ONLY or DEFER.
3. Only after review, decompose accepted constructs into measure-level contracts with units, event windows, opportunity rules, context controls, provenance, uncertainty and missingness.
4. Add positive and negative fixtures before expanding automated validation.
5. Preserve all current safety gates: no empirical claims, no OVR weighting and no runtime/gameplay binding.
