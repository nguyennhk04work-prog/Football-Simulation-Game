# DOC-046 — AUD-002 OVL-011 Goalkeeper Reaction, Dive Execution, Anticipation and 1v1 Boundaries

- **Document ID:** DOC-046
- **Version:** 0.1.0
- **Date:** 2026-12-22
- **Status:** DOMAIN-REVIEW CANDIDATE — NO COMPONENT OR MEASURE APPROVAL
- **Source basis:** AUD-002 V2.1 workbook sheets 04, 23, 27, 36 and 37; DOC-035; overlap ledger OVL-011.
- **Related cluster:** OVL-011 — ATTR_GK_01 (Phản xạ thủ môn), ATTR_GK_02 (Bay người), ATTR_GK_05 (Phán đoán thủ môn), ATTR_GK_06 (Đối mặt).

## 1. Purpose and source intent

The cluster spans distinct stages of goalkeeper shot-stopping: predicting the attack before release, reacting after a defined stimulus, executing a dive/reach, and managing a complete one-on-one situation. The same save outcome can be influenced by all four, but this does not make them interchangeable.

The source definitions establish:
- **GK_01 — Phản xạ thủ môn:** initiate a motor response and bring a body part into the ball path after the shot/contact cue appears; measure latency and conditional contact/block rate.
- **GK_02 — Bay người:** execute a lateral dive/jump/reach to access a ball outside the current stationary reach envelope; includes push-off, trajectory, reach and landing control.
- **GK_05 — Phán đoán thủ môn:** predict likely action and direction/destination from pre-shot posture, gaze, plant foot, distance, approach angle and attacker context; record the probability forecast before ball release.
- **GK_06 — Đối mặt:** handle the overall 1v1 situation through stance, angle reduction, distance management, delay or timely intervention. The source explicitly classifies this as BASELINE_COMPOSITE_PENDING_ABLATION because it may duplicate GK_01, GK_05, GK_04 (positioning) and GK_10 (coming off line).

The source class for GK_01, GK_02 and GK_05 is BASELINE_ABILITY. GK_06 must remain BASELINE_COMPOSITE_PENDING_ABLATION and disabled as an independent composite output until ablation demonstrates incremental value.

## 2. Candidate construct boundaries

| Attribute | Candidate construct question | Candidate observable | Boundary to preserve |
|---|---|---|---|
| ATTR_GK_05 — Phán đoán thủ môn | Before release, what shot/action and trajectory does the goalkeeper predict from available cues? | Probability distribution over shot type/direction/target; calibration, discrimination and forecast timestamp | Pre-release prediction only; no post-release reaction latency, dive execution or optimal starting position |
| ATTR_GK_01 — Phản xạ thủ môn | After a defined, previously unavailable stimulus, how quickly does the goalkeeper initiate a response and make a timely contact attempt? | Stimulus-to-movement onset latency; stimulus-to-interception/contact timing; conditional contact/block rate | Post-stimulus response latency; not pre-shot anticipation, movement range or secure catch/hold |
| ATTR_GK_02 — Bay người | Given a required reach displacement and a defined start posture, how effectively does the goalkeeper execute the dive/reach? | Reach envelope, trajectory error, contact point, push-off and landing control | Physical/technical execution conditional on a movement demand; not whether the goalkeeper read or selected the correct direction |
| ATTR_GK_06 — Đối mặt | How well does the goalkeeper manage the complete attacker-versus-keeper 1v1 policy over the situation? | Angle/space management, delay/intervention choice, attacker option restriction and situation outcome under matched scenarios | Composite situation policy; do not independently score or feed to OVR/gameplay until ablation proves added value beyond components |

## 3. Temporal attribution model

Use event timestamps and information-availability boundaries. This is an analysis model, not a mandated animation/state machine.

1. **Pre-shot information window:** collect only cues visible/available before ball release. GK_05 predicts the likely action and trajectory. Do not leak the eventual shot direction, ball path or goal outcome into this label.
2. **Release/stimulus boundary:** define the exact event that makes the shot direction or ball flight newly observable. For reaction tests, the stimulus must not be inferable from earlier cues; otherwise anticipation contaminates GK_01.
3. **Post-stimulus response:** measure GK_01 from the stimulus timestamp to movement onset and relevant contact/interception events. Report misses and censored responses, not just successful saves.
4. **Movement execution:** evaluate GK_02 conditional on a standardized start pose, required displacement, direction, ball path and action demand. Distinguish insufficient reach capacity from a wrong-direction choice.
5. **Whole 1v1 policy:** GK_06 observes the complete situation including approach, distance, angle, attacker options, delay and intervention. Keep it composite-pending-ablation; component telemetry can be evaluated without publishing a composite scalar.
6. **Outcome accounting:** save, parry, rebound, goal, attacker bypass, contact, foul and second-ball state are outcomes. Attribute them to components only through controlled contrasts; do not duplicate a single outcome as an unqualified score for every attribute.

## 4. Pairwise separation tests

| Pair / boundary | Controlled contrast | Evidence needed |
|---|---|---|
| GK_05 vs GK_01 | Use identical pre-shot cues but randomize the post-release shot direction after a concealed/randomized release stimulus; separately vary cue informativeness | GK_05 tracks forecast quality before release; GK_01 tracks response latency after the new stimulus |
| GK_01 vs GK_02 | Hold start pose and required movement path constant; vary stimulus timing for reaction, then vary reach displacement/ball placement for dive execution | Reaction onset latency and dive/reach quality remain separately estimable |
| GK_05 vs GK_02 | Freeze the goalkeeper's chosen direction or provide a forced direction in execution trials; separately assess forecast accuracy | Prediction calibration must not be a proxy for reach distance or dive mechanics |
| GK_06 vs GK_05 | Compare complete 1v1 policy trials with a cue-prediction-only task and matched attacker choices | GK_06 may remain only if policy-level value is incremental beyond prediction |
| GK_06 vs GK_01 | Match post-stimulus shot and movement demand; compare 1v1 decisions with reaction-only trials | Composite policy cannot simply repackage reaction latency/save percentage |
| GK_06 vs GK_02 | Standardize the required dive/reach in component trials; compare with free-choice 1v1 scenarios | Composite must add decision/space-management value beyond physical dive execution |
| GK_06 vs GK_04/GK_10 | Vary starting position and whether leaving the line is relevant; separately freeze position and go/stay policy | Avoid counting angle/position management or sweeper intervention twice in the 1v1 composite |

## 5. Candidate scenario battery

### A. Anticipation — GK_05
- Present controlled pre-shot sequences varying plant foot, hip/shoulder orientation, gaze, approach angle, run-up rhythm, deception and occlusion.
- Record the keeper's probability forecast before ball release, with timestamp and confidence.
- Randomize or balance actual shot direction so cue reliability can be measured without deterministic shortcuts.
- Include deceptive cues and no-shot/changed-action trials to measure false certainty and calibration.
- Evaluate log loss/Brier score, calibration, discrimination and forecast latency; do not reduce the construct to raw correct/incorrect guesses alone.

### B. Reaction — GK_01
- Use a stable, documented starting posture and position.
- Trigger a shot or direction stimulus only after a defined cue boundary; ensure the direction was not available earlier in the trial.
- Vary direction, speed, distance, visual occlusion and stimulus salience in a balanced design.
- Record stimulus time, movement onset, first relevant contact, miss and censored/no-response events.
- Separate simple reaction latency from choice reaction where multiple plausible directions exist.
- Do not include pre-release prediction quality or dive reach as the reaction score.

### C. Dive/reach execution — GK_02
- Begin from a standardized pose and provide a known target displacement/direction.
- Vary reach distance, ball height, lateral angle, ground friction and approach/plant conditions.
- Include forced-direction trials to isolate execution from direction selection.
- Record push-off impulse/sequence, body trajectory, hand/foot contact point, reach margin and landing/recovery control.
- Normalize for anthropometry and starting geometry; distinguish a ball outside feasible reach from poor execution within feasible reach.
- Do not score catch security here; catching/handling belongs to the appropriate handling construct.

### D. Complete 1v1 policy — GK_06
- Vary attacker speed, approach angle, distance, ball control, available shot/pass/dribble options, teammate cover and goalkeeper starting position.
- Include choices to hold, advance, narrow angle, delay, commit, block or recover.
- Construct matched counterfactuals so the optimal action can vary; avoid a single scripted "rush out" solution.
- Record action sequence and intermediate states, not only goal/save outcome.
- Run ablation against GK_01, GK_02, GK_05 and relevant positioning/coming-off-line attributes (including GK_04 and GK_10 where appropriate).
- Until ablation is accepted, retain component evidence only and keep the GK_06 composite output disabled.

## 6. Context, confounds and fairness controls

- Goalkeeper height, reach, limb proportions, strength, explosive power, mobility and dominant side.
- Starting position, stance, balance, readiness and preceding movement.
- Shot distance, angle, speed, height, spin, trajectory, target location and shot type.
- Attacker approach, plant foot, body orientation, deception, gaze and run-up variability.
- Visibility, camera/viewpoint, occlusion, lighting, visual latency and information availability.
- Ball/foot contact timing, animation selection, collision solver, hand/ball model and stochastic deflection.
- Goal size, surface, friction, weather and match rules.
- Tactical line height, defensive cover, teammate responsibility and match state.
- Fatigue and recovery state.
- Opportunity class: saveable/reachable, marginal reach, physically unreachable, blocked/occluded or no valid intervention.
- Temporal leakage: no post-release trajectory or final outcome in pre-shot prediction features.
- Censoring: a response not observed before the ball passes must not be silently dropped or treated as an ordinary latency.

Raw save percentage is not a valid isolated measure of any one of these attributes without controlling shot difficulty, exposure, starting position, opportunity and team context.

## 7. Candidate review posture

| Attribute | Provisional posture | Reason |
|---|---|---|
| ATTR_GK_05 | KEEP DISTINCT — pending measurement evidence | Pre-release probabilistic prediction |
| ATTR_GK_01 | KEEP DISTINCT — pending measurement evidence | Post-stimulus response initiation and timing |
| ATTR_GK_02 | KEEP DISTINCT — pending measurement evidence | Dive/reach execution under standardized movement demand |
| ATTR_GK_06 | COMPOSITE — ABLATION REQUIRED; output disabled | Source explicitly flags duplication risk with reaction, anticipation, positioning and sweeper decision |

No merge or reclassification is approved. GK_06's composite class and disabled state are preserved.

## 8. Open domain-review questions

1. What exact event defines "stimulus appears" for GK_01 in the game simulation: ball release, first visible trajectory update, contact sound, or a perception-system event?
2. Which pre-shot cues may goalkeeper AI actually observe, and how are occlusion, animation variation and information latency represented?
3. Should GK_02 be measured only with forced-direction movement trials, or also include a separate choice-plus-execution profile that is not conflated with GK_01/GK_05?
4. Which 1v1 policy outputs are essential to GK_06, and which belong to positioning (GK_04), coming off line (GK_10), anticipation (GK_05) or reaction (GK_01)?
5. What counterfactual scenario coverage is required before a composite ablation can be considered credible?
6. How should physically unreachable shots be classified so they do not unfairly depress goalkeeper ability?
7. Should GK_06 remain in the 88-attribute dictionary as a gated composite, or should a later governance review consider replacing it with a non-scalar situation profile? No change is proposed here.

## 9. Explicit non-decisions

This document does not change the 88-attribute dictionary, merge/remove/rename attributes, change data classes, mint measure IDs, assign units, set thresholds or 0–99 anchors, approve scoring equations, authorize OVR weights, enable runtime/gameplay binding, authorize production persistence, or claim empirical validity. GK_06 remains BASELINE_COMPOSITE_PENDING_ABLATION and disabled as an independent output. All boundaries remain candidates pending domain review, validator fixtures, reliability/validity evidence and separate approval.

## 10. Next review gate

1. Confirm the exact pre-release and post-release information boundaries for GK_05 and GK_01.
2. Approve opportunity classes and standardized start-pose controls for GK_02.
3. Confirm the component ownership map for GK_06 and the ablation gate against GK_01, GK_02, GK_05, GK_04 and GK_10.
4. Build positive/negative fixtures for predictable/deceptive cues, reaction latency, reachable/unreachable dives, and alternate 1v1 policies.
5. Only after domain approval, define measurement contracts with event timestamps, units, opportunity denominators, censoring, context controls, provenance and uncertainty.
6. Preserve all gates: no empirical claims, no OVR weighting and no runtime/gameplay binding.
