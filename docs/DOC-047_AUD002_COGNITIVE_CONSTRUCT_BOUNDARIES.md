# DOC-047 — AUD-002 OVL-012 Cognitive Construct Boundaries

- **Document ID:** DOC-047
- **Version:** 0.1.0
- **Date:** 2026-12-22
- **Status:** DOMAIN-REVIEW CANDIDATE — NO COMPONENT OR MEASURE APPROVAL
- **Source basis:** AUD-002 V2.1 workbook sheets 04, 20, 27, 36 and 37; DOC-035; overlap ledger OVL-012.
- **Related cluster:** OVL-012 — ATTR_MENTAL_02 (Phán đoán), ATTR_MENTAL_03 (Ra quyết định), ATTR_MENTAL_05 (Nhận thức), ATTR_MENTAL_06 (Nhận thức không gian), ATTR_MENTAL_07 (Tư duy chiến thuật), ATTR_MENTAL_08 (Đánh giá rủi ro), ATTR_MENTAL_10 (Thích nghi).

## 1. Purpose and evidence boundary

This cluster contains seven cognitive attributes that can be correlated in match footage and AI behavior logs. They must be separated by the information-processing question being tested, not by labels alone.

The project must not claim to directly observe a player's private mental state. A valid assessment requires:
- a defined stimulus and information-availability window;
- a task with a known or defensible reference answer / reference distribution;
- observable response, forecast, choice or policy update;
- opportunity and visibility controls;
- uncertainty, reliability and bias reporting.

Match outcomes alone are insufficient. A completed pass does not prove good perception, a goal does not prove good risk assessment, and a tactically correct team shape does not prove that every individual understood the tactic. Where a construct cannot be independently observed, retain component telemetry or a descriptive profile rather than inventing a scalar.

## 2. Source-defined candidate boundaries

| Attribute | Candidate construct question | Observable evidence candidate | Boundary to preserve |
|---|---|---|---|
| ATTR_MENTAL_05 — Nhận thức | Which relevant cues/events did the player detect, classify and update from available sensory information? | Detection hit/miss, false alarms, classification error, update latency, cue confidence | Cue acquisition and recognition; not spatial map accuracy, future prediction, action choice or tactical interpretation |
| ATTR_MENTAL_06 — Nhận thức không gian | What relative spatial state did the player represent at a given observation time? | Relative position/distance/angle/zone estimates, uncertainty and update error against the visible/known reference state | Spatial representation; not merely noticing an object, predicting its future movement or choosing an action |
| ATTR_MENTAL_02 — Phán đoán | Given current cues and spatial state, what is likely to happen next, and with what probability? | Forecast distribution for next action, pass direction, run, ball destination or state transition; calibration and forecast latency | Prediction about future events; not cue detection, static spatial estimation or final action selection |
| ATTR_MENTAL_08 — Đánh giá rủi ro | What probability and consequence does the player assign to each relevant action/outcome? | Estimated probability of turnover, bypass, foul, chance creation or other consequence; expected-loss/benefit estimate and calibration | Risk/uncertainty estimation; not the final choice and not a generic prediction detached from action consequences |
| ATTR_MENTAL_03 — Ra quyết định | Given available options, objective, risk and information, which feasible action is selected? | Chosen option versus context-specific feasible reference policy; expected utility/regret under matched scenario | Action selection; not cue detection, prediction, risk estimation or motor execution quality |
| ATTR_MENTAL_07 — Tư duy chiến thuật | How well does the player interpret and apply the team's tactical principles, role and coordinated structure over a phase? | Role/shape/pressing/support behavior under known instructions and tactical triggers; phase-level consistency and coordination | Tactical model and application over a phase; not a single isolated choice, raw team instruction quality or teammate execution |
| ATTR_MENTAL_10 — Thích nghi | How effectively does the player update an established policy when opponent behavior, space, role or task conditions change? | Change-detection-to-policy-update delay, number of exposures to stable adjustment, post-change performance and resistance to repeating exploited patterns | Learning/adaptation across repeated evidence after a change; not one-step reaction, a single decision or a coach-ordered switch |

All rows remain candidate constructs. The workbook's current generic measurement family ("action error and conditional success") is not sufficient by itself to distinguish these seven constructs; task-specific contracts are required before any scoring.

## 3. Information-processing chain and attribution

The following sequence is a useful analysis model, not a claim that cognition is strictly serial or that the game must implement seven separate AI modules:

1. **Cue acquisition — MENTAL_05:** detect and classify available signals.
2. **Spatial representation — MENTAL_06:** estimate current relative geometry and zones from the information actually available.
3. **Prediction — MENTAL_02:** estimate plausible future states/actions and their probabilities.
4. **Risk estimation — MENTAL_08:** estimate action-conditioned likelihoods and consequences, including uncertainty.
5. **Action selection — MENTAL_03:** choose among feasible actions under objectives, instructions and constraints.
6. **Tactical interpretation/application — MENTAL_07:** maintain and apply role/team principles across a phase, coordinating local actions with collective structure.
7. **Policy adaptation — MENTAL_10:** update behavior after repeated evidence that the opponent, space, role or operating conditions have changed.

These processes can interact and update in parallel. The sequence exists to define measurement ownership and prevent a shared downstream success/failure label from being counted seven times.

## 4. Pairwise separation tests

| Pair / boundary | Controlled contrast | Evidence needed |
|---|---|---|
| MENTAL_05 vs MENTAL_06 | Present identical visible scenes but ask first whether a cue/event was detected, then ask for relative position/distance/angle estimates | Detection accuracy/latency must be separable from spatial representation error conditional on detection |
| MENTAL_05 vs MENTAL_02 | Freeze clips at pre-registered times; separately ask which cues/events are present and what happens next | Cue classification and future forecast scores must not collapse into one generic correctness label |
| MENTAL_06 vs MENTAL_02 | Use static snapshots for spatial estimates and motion sequences for future-state forecasts | Current-state geometry error must be separable from trajectory/next-action prediction error |
| MENTAL_02 vs MENTAL_08 | Use the same predicted event distribution, then ask for action-conditioned consequences and uncertainty/cost estimates | General future-event prediction must be distinct from probability × consequence/risk estimation |
| MENTAL_08 vs MENTAL_03 | Present identical options and risk estimates; vary the objective/risk tolerance or match-state utility function | Risk estimates remain comparable while the rational final choice may differ by objective; do not reward risk aversion universally |
| MENTAL_03 vs MENTAL_07 | Compare isolated choice among 2–4 feasible actions with multi-action phase tasks under a stated tactical scheme | One-step choice quality must be separable from sustained role/structure application |
| MENTAL_07 vs MENTAL_10 | Hold tactical instruction constant while opponents change behavior; separately test correct execution of a stable scheme and updating after a persistent change | Tactical comprehension/application under stable instructions must be distinct from the speed/quality of policy update |
| MENTAL_03 vs MENTAL_10 | Repeat a decision task before and after the environment changes; measure first response and subsequent stable policy | Single-decision quality must be separated from learning across repeated exposures |
| MENTAL_06 vs ATTR_DEF_07 / ATTR_GK_04 | Compare a player's estimate of spatial relations with actual defensive-shape or goalkeeper-position behavior | Internal spatial estimate proxy must not be inferred solely from the resulting position/action |
| MENTAL_05 vs ATTR_DEF_01 | Use general cue-detection tasks and defensive-threat-specific tasks under matched visibility | Test whether defensive perception is merely domain-specific cue detection or has incremental defensive signal; do not double-count shared cues |
| MENTAL_02 vs ATTR_GK_05 / ATTR_DEF_09 | Compare generic next-event prediction with domain-specific keeper prediction or intervention timing | Generic forecast must not be counted again without domain-specific incremental validity |
| MENTAL_07 vs ATTR_ATTACK_05 / ATTR_DEF_07 / ATTR_ATTACK_07 | Compare tactical principle interpretation with actual space exploitation, defensive shape and teammate coordination | Tactical understanding cannot be inferred solely from movement/action outcomes already scored by domain attributes |

## 5. Candidate scenario battery

### A. Cue detection — MENTAL_05
- Use controlled match scenes with multiple moving actors, ball changes, occlusion and distractor cues.
- Pre-register which cues are visible to the player at each timestamp and from the player's field of view/body orientation.
- Ask for event detection/classification or use controlled gaze/attention proxies only where the instrumentation is valid and consented.
- Record hits, misses, false alarms, classification errors and update latency.
- Include scenes with no target event to measure false positives.
- Do not use a full-pitch omniscient replay as evidence of what a player could perceive.

### B. Spatial representation — MENTAL_06
- Freeze scenes at known timestamps and vary view angle, occlusion and number of visible players.
- Ask for relative positions, distances, angles, open lanes and zone occupancy.
- Compare estimates with the true state and with the subset of state reasonably observable from the player's view.
- Record uncertainty and missing/occluded entities separately from estimation error.
- Do not score a player for failing to report information outside the valid observation envelope.

### C. Future prediction — MENTAL_02
- Present clips or simulated states truncated at multiple pre-event times.
- Ask for a probability distribution over next pass, run, ball destination, possession transition or other defined event.
- Use randomized/balanced outcomes and deceptive cues to prevent deterministic pattern memorization.
- Score calibration and proper probabilistic loss (e.g. Brier/log loss), discrimination and forecast latency.
- Keep future outcomes hidden until after the forecast is recorded.

### D. Risk estimation — MENTAL_08
- Present feasible actions with controlled probabilities and consequences: line-breaking pass, dribble, challenge, clearance, hold or recycle.
- Ask for estimated likelihoods and consequence magnitude before action selection.
- Vary score/time/field position/objective so risk tolerance may rationally change.
- Compare probability calibration and expected consequence estimates with simulation ground truth.
- Do not assume lower risk is always better; evaluate fit to the stated objective and context.

### E. Action selection — MENTAL_03
- Present 2–4 feasible actions with the same visible information, execution capabilities and tactical objective.
- Establish a reference set of feasible choices, not a single universal answer where multiple actions are equivalent.
- Compare chosen action with context-specific expected utility/regret, including uncertainty and constraints.
- Where execution is simulated, hold technical/physical ability constant to isolate selection.
- Do not use final outcome as the sole label; a sound choice can fail stochastically.

### F. Tactical reasoning — MENTAL_07
- Use multiple phases under explicitly stated tactical instructions: pressing triggers, defensive line, cover, width, transition and support roles.
- Vary phase state while keeping the underlying tactical principle stable; then vary the principle with a clear instruction update.
- Evaluate role-consistent decisions and coordinated structure over a sequence, not one coordinate or one action.
- Separate quality of coach/system instructions, teammate compliance and communication from the individual player's application.
- Do not label a valid alternative tactical philosophy as an error merely because it differs from a preferred style.

### G. Adaptation — MENTAL_10
- Establish a stable baseline policy, then introduce a persistent opponent adjustment (pressing trap, marking scheme, space denial or role constraint).
- Record when the change becomes observable, how many valid exposures occur, and when behavior updates.
- Measure update latency, learning curve, stable post-change policy and recurrence of previously exploited behavior.
- Include transient noise and false change cues to test overreaction.
- Separate self-initiated adaptation from explicit coach/system instruction changes.
- Do not equate immediate reaction to one cue with learning/adaptation.

## 6. Common controls, observability and fairness

- **Information envelope:** field of view, body orientation, occlusion, visual/audio cues, sensor latency and role-specific access to information.
- **Reference answer quality:** use scenario ground truth, tactical instruction, feasible-action sets or calibrated probability distributions; document ambiguous cases.
- **Action feasibility:** account for physical reach, technical skill, available time, player role and teammate positions before judging a choice.
- **Tactical context:** formation, team instructions, phase, score/time, opponent strategy and coach/system updates.
- **Exposure denominator:** count only valid opportunities; no opportunity is not a miss or failure.
- **Opponent and teammate effects:** separate an individual's inference/choice from teammate execution and opponent randomness.
- **Temporal leakage:** no post-event information may enter a pre-event detection, spatial estimate, prediction or risk label.
- **Uncertainty:** preserve confidence distributions and ambiguous/multiple-valid-answer cases; do not force a false binary label.
- **Reliability:** test–retest, inter-rater/scenario agreement where human labels are used, calibration drift and sensitivity to presentation format.
- **Fairness:** examine role, position, experience, language/interface comprehension, visual access and scenario familiarity; avoid treating test literacy as football cognition.
- **AI implementation constraint:** the in-game agent must reason only from valid observations and memory available to its simulated player, not omniscient world state.

## 7. Candidate review posture

| Attribute | Provisional posture | Reason |
|---|---|---|
| ATTR_MENTAL_05 | KEEP DISTINCT — pending evidence | Cue detection/classification and update |
| ATTR_MENTAL_06 | KEEP DISTINCT — pending evidence | Current spatial representation |
| ATTR_MENTAL_02 | KEEP DISTINCT — pending evidence | Probabilistic future prediction |
| ATTR_MENTAL_08 | KEEP DISTINCT — pending evidence | Action-conditioned probability/consequence estimation |
| ATTR_MENTAL_03 | KEEP DISTINCT — pending evidence | Selection among feasible actions |
| ATTR_MENTAL_07 | KEEP DISTINCT — pending evidence | Tactical principle and phase-level application |
| ATTR_MENTAL_10 | KEEP DISTINCT — pending evidence | Policy update across repeated evidence after persistent change |

This posture does not establish discriminant validity. All seven remain candidates until their task contracts, reliability and incremental validity are tested. No merge is approved.

## 8. Open domain-review questions

1. Which cognitive attributes should be evaluated through explicit in-game probes versus inferred from naturally occurring match telemetry, and what minimum evidence is acceptable for each?
2. How should player-specific field of view, body orientation and occlusion be represented in the observation envelope?
3. For MENTAL_03, who owns the reference feasible-action set and utility model when several options are tactically defensible?
4. For MENTAL_07, which tactical instructions and role expectations are authoritative, and how are coach/system instruction quality and teammate compliance separated?
5. For MENTAL_08, which consequences and risk horizons are relevant, and how should score/time objectives alter the reference risk policy?
6. What evidence distinguishes learning/adaptation (MENTAL_10) from a coach instruction change, opponent mistake or short-lived reaction?
7. Should any of these attributes be stored as a distribution/profile with uncertainty rather than a single scalar, especially when observation opportunity is sparse?
8. What minimum ablation and discriminant-validity evidence is required before domain-specific attributes (e.g. defensive perception, goalkeeper judgement) can coexist with general cognitive attributes without double counting?

## 9. Explicit non-decisions

This document does not change the 88-attribute dictionary, merge/remove/rename attributes, change data classes, mint measure IDs, assign units, set thresholds or 0–99 anchors, approve scoring equations, authorize OVR weights, enable runtime/gameplay binding, authorize production persistence, or claim empirical validity. All seven attributes remain BASELINE_ABILITY as recorded in the workbook; this review does not authorize any composite or subsystem binding. Boundaries remain candidates pending domain review, validator fixtures, reliability/validity evidence and separate approval.

## 10. Next review gate

1. Approve the information-processing boundaries and observable task definitions.
2. Define player-specific observation envelopes and valid opportunity labels for cognitive probes.
3. Resolve reference ownership for tactical instructions and feasible-action/utility sets.
4. Build positive/negative fixtures for missed/false cues, spatial estimation under occlusion, calibrated forecasts, risk estimates, multi-option decisions, tactical phases and adaptation after persistent changes.
5. Add discriminant and ablation tests against overlapping domain attributes (DEF_01, DEF_07, GK_04/GK_05, ATTACK_05, ATTACK_07 and others as applicable).
6. Only after approval, write measurement contracts with event windows, units, uncertainty, missingness, opportunity denominators, context controls and provenance.
7. Preserve all gates: no empirical claims, no OVR weighting and no runtime/gameplay binding.
