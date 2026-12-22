# DOC-045 — AUD-002 OVL-010 Goalkeeper High-Ball Control Boundaries

- **Document ID:** DOC-045
- **Version:** 0.1.0
- **Date:** 2026-12-22
- **Status:** DOMAIN-REVIEW CANDIDATE — NO COMPONENT OR MEASURE APPROVAL
- **Source basis:** AUD-002 V2.1 workbook sheets 04, 23, 27, 36 and 37; DOC-035; overlap ledger OVL-010.
- **Related cluster:** OVL-010 — ATTR_GK_03 (Bắt bóng), ATTR_GK_07 (Kiểm soát bóng bổng), ATTR_GK_08 (Đấm bóng), ATTR_GK_10 (Quyết định băng ra).

## 1. Purpose and source intent

The cluster concerns goalkeeper actions on aerial balls, often involving a decision about whether to intervene, how to reach the ball, and how to resolve contact. The four attributes must not be collapsed into one "high-ball success" outcome.

The workbook defines:
- **GK_03 — Bắt bóng:** contact, absorb force and retain control rather than parry/drop, when the ball is catchable.
- **GK_07 — Kiểm soát bóng bổng:** read aerial trajectory, select the drop/contact point, move to command the contact zone and control the aerial situation in the goalkeeper's intervention area.
- **GK_08 — Đấm bóng:** deliberately punch/deflect the ball away when catching safely is not possible or not appropriate; quality includes contact, clearance direction/distance and second-ball danger.
- **GK_10 — Quyết định băng ra:** decide whether to leave the goal area, when to start, which path to take and where to stop/intervene for balls behind the defensive line.

The source classifies GK_07 as BASELINE_COMPOSITE_PENDING_ABLATION, while GK_03, GK_08 and GK_10 are BASELINE_ABILITY. This class distinction must be preserved. GK_07 is not approved as an independently scored gameplay input; its incremental value must be demonstrated by ablation.

## 2. Candidate construct boundaries

| Attribute | Candidate construct question | Candidate observable | Boundary to preserve |
|---|---|---|---|
| ATTR_GK_07 — Kiểm soát bóng bổng | How well does the goalkeeper read and command an aerial-ball situation within the area they can reasonably intervene in? | Drop-point estimate error, arrival/contact timing, controllable-zone coverage and situation resolution | A composite candidate spanning aerial reading, movement/command and resolution; do not simply duplicate catch or punch execution |
| ATTR_GK_10 — Quyết định băng ra | Should the goalkeeper leave the goal area, when, and by which route/endpoint? | Go/stay choice under a defined opportunity, initiation time, route/endpoint error and counterfactual danger | Sweeper decision for balls behind/away from the goal line; not general positioning or running speed |
| ATTR_GK_03 — Bắt bóng | Once a ball is safely catchable and a catch is selected, how reliably is possession secured? | Clean catch, rebound/drop, secure retention conditional on catchability and contact difficulty | Ball-handling execution after contact; not aerial command, decision to claim or reflex initiation |
| ATTR_GK_08 — Đấm bóng | When punching is the appropriate resolution, how effectively is the ball redirected away from danger? | Contact quality, clearance vector/distance, immediate danger reduction and second-ball exposure | Punching/clearance execution; not the decision to leave the line or the quality of reading/claiming the aerial situation |

## 3. Aerial-ball decision and execution chain

This is a conceptual attribution model, not a mandated gameplay state machine. Decisions may be updated continuously.

1. **Situation observation and prediction:** estimate ball trajectory, landing zone, opponents, teammates, traffic and uncertainty using only information available to the goalkeeper AI.
2. **Intervention/command decision:** choose claim, punch, stay/hold position, or decline intervention. For a ball behind the defensive line, evaluate the specific go/stay decision (GK_10).
3. **Movement and access:** move toward the predicted contact point or sweeper interception point. Physical acceleration, top speed, agility and jump/reach are covariates or execution channels, not decision labels.
4. **Contact resolution:** if a catch is selected and safely possible, evaluate GK_03; if a punch is selected, evaluate GK_08.
5. **Outcome and second phase:** record possession retention, clearance danger, rebound, second ball, goal threat and team-shape effects as outcomes. Do not copy the same outcome as a direct score for every attribute.

GK_07 spans multiple stages and is explicitly composite-pending-ablation. Before any independent GK_07 score is approved, test whether its components add predictive/gameplay value beyond GK_03, GK_08, GK_10 and relevant physical/cognitive attributes. If not, preserve its useful outputs as derived situation telemetry or profiles rather than force a redundant baseline scalar.

## 4. Opportunity taxonomy

Every trial must be classified before scoring the result. At minimum:

- **CATCHABLE:** trajectory, speed, height, traffic, contact legality and goalkeeper access make a secure catch a viable action.
- **PUNCH-APPROPRIATE:** safe catch is not viable or is inferior under the defined danger/traffic, but a controlled punch is available.
- **CLAIM/COMMAND-APPROPRIATE:** the goalkeeper can reasonably arrive and command the aerial zone, with catch or punch still evaluated as a separate resolution.
- **STAY/HOLD-APPROPRIATE:** leaving the line creates greater danger, the ball is outside viable access, or a defender/goalkeeper has a better assigned response.
- **SWEEPER-GO-APPROPRIATE:** a ball behind the line creates a viable interception opportunity and the goalkeeper can arrive before the attacker under the scenario constraints.
- **SWEEPER-STAY-APPROPRIATE:** going out exposes the goal or loses the race; holding position is the correct decision.
- **NO-VALID-INTERVENTION:** no goalkeeper action can reasonably prevent the event. This is not a failure.

Do not label a trial as an error solely because a goalkeeper did not touch the ball. Correctly declining an unsafe claim or staying on the line may be the highest-quality action.

## 5. Pairwise separation tests

| Pair / boundary | Controlled contrast | Evidence needed |
|---|---|---|
| GK_03 vs GK_07 | Hold the ball in a catchable aerial zone; independently vary drop-point complexity and post-contact handling difficulty | GK_03 should track secure handling conditional on catch; GK_07 should add aerial command value beyond catch execution |
| GK_08 vs GK_07 | Create punch-appropriate trials with controlled trajectory/traffic; separately vary contact mechanics and aerial read/arrival difficulty | Punch execution quality must be separable from reading/commanding the aerial situation |
| GK_10 vs GK_07 | Hold aerial catch/claim scenarios aside; use balls behind the defensive line with go/stay counterfactuals | Sweeper go/stay decision should have a distinct task domain from high-ball command in the intervention area |
| GK_03 vs GK_08 | Match ball speed, height and contact access but pre-classify catchable vs punch-appropriate opportunities | Secure possession and controlled clearance are different resolutions; no penalty for selecting the correct alternative |
| GK_10 vs physical speed/agility | Freeze information and go/stay policy while varying locomotor execution, then freeze movement capability while varying opportunity cues | Decision quality must not become a proxy for raw sprint speed |
| GK_07 vs GK_05 (GK judgement) | Freeze the same pre-contact cues and score prediction separately from arrival/command/resolution | Trajectory prediction calibration must be distinct from composite high-ball handling/command |
| GK_07 vs GK_04 (GK positioning) | Compare pre-phase baseline position with within-phase aerial movement and contact-zone command | Static/phase positioning must not be counted again as the same movement/command component without explicit model rationale |

These contrasts are proposed. The workbook reports no empirical dataset or independent validation for these constructs.

## 6. Candidate scenario battery

### A. Catchable aerial balls
- Control trajectory height, speed, spin, drop point, wind/ball conditions and visibility.
- Include low-traffic and contested conditions; vary opponent pressure and legal contact.
- First label whether a secure catch is a viable option before observing the goalkeeper's response.
- Measure catch security after contact separately from arrival/claim timing and drop-point error.
- Record clean catch, parry, rebound, drop, collision, foul and second-ball danger.

### B. Punch-appropriate aerial balls
- Construct trials where safe catching is not viable or is strategically inferior, with a controlled punch opportunity.
- Vary one- and two-hand contact, ball height, spin, traffic, approach path and target danger zone.
- Measure contact quality and clearance vector, not distance alone.
- Score second-ball exposure and whether the clearance enters another dangerous area.
- Include no-valid-intervention trials to avoid forcing an action.

### C. High-ball command / GK_07
- Vary drop-point uncertainty, trajectory curvature/spin, cross origin, opponent runs, teammate traffic and goalkeeper starting position.
- Include decisions to claim, punch, hold or yield to a teammate.
- Measure predicted drop point before movement, arrival/contact timing, zone command and resolution.
- Run ablation against GK_03, GK_08, GK_10, GK_05, GK_04 and relevant physical attributes.
- Evaluate incremental value across keeper roles and tactical systems; do not promote the composite based on one aggregate success rate.

### D. Sweeper decisions / GK_10
- Vary ball speed and direction behind the line, attacker distance/speed, defender cover, goalkeeper starting depth, lob/chip threat and match risk context.
- Include matched go and stay counterfactuals.
- Record decision timestamp, go/stay choice, route, interception point, contact type and exposed-goal risk.
- Separate choice quality from arrival speed and physical execution.
- Include correct stays and non-intervention outcomes as positive decisions where appropriate.

## 7. Context and confounds

- Goalkeeper starting position, defensive line height, team tactics and assigned role (traditional keeper/sweeper keeper).
- Ball trajectory, speed, spin, height, drop point, wind/conditions and delivery quality.
- Opponent and teammate density, screens, legal contact, jump timing and aerial duels.
- Visibility, body orientation, field of view and information latency.
- Goalkeeper height/reach, jump, strength, acceleration, speed, agility and fatigue.
- Catch/punch animation, collision solver, hand/ball contact model and stochastic deflection.
- Score/time state, risk policy, match phase and tactical instructions.
- Opportunity exposure and whether the action was catchable, punchable, appropriate or impossible.
- Temporal leakage: do not use final ball destination or opponent action as information available before it occurred.
- Teammate responsibility and communication/claim-priority rules.

A goalkeeper should not be penalized for yielding a ball to a defender when the keeper has no safe access, or for staying when going out would create a higher expected danger. Raw claim, punch or sweep counts are exposure statistics, not ability measures.

## 8. Candidate review posture

| Attribute | Provisional posture | Reason |
|---|---|---|
| ATTR_GK_03 | KEEP DISTINCT — pending evidence | Secure possession after contact in a catchable opportunity |
| ATTR_GK_07 | COMPOSITE — ABLATION REQUIRED; do not independently score yet | Source already classifies it as BASELINE_COMPOSITE_PENDING_ABLATION |
| ATTR_GK_08 | KEEP DISTINCT — pending evidence | Punch/clearance execution when catching is unsafe or inappropriate |
| ATTR_GK_10 | KEEP DISTINCT — pending evidence | Go/stay decision and interception policy for balls behind the line |

No merge or reclassification is approved. GK_07's composite status is retained exactly as the workbook class; no OVR or runtime use is authorized by this review.

## 9. Open domain-review questions

1. What precise spatial boundary defines the goalkeeper's "high-ball intervention area" for GK_07, and how does it vary with tactics?
2. Should GK_07 be decomposed into read/arrival/command/resolution outputs for simulation while remaining non-scalar pending ablation?
3. What constitutes a safe catch versus a punch-appropriate ball, and who owns that label (scenario ground truth, referee/rules, or goalkeeper policy)?
4. How should keeper–defender claim priority and communication be represented without attributing teammate errors to the goalkeeper?
5. Which outcomes count as successful clearance: distance, direction, danger reduction, controlled teammate possession, or a weighted context-specific outcome?
6. How should a correct stay/hold decision be rewarded when the cross or through ball is subsequently handled by a defender?
7. Which goalkeeper roles and defensive line heights must be covered before GK_07 or GK_10 can be calibrated?

## 10. Explicit non-decisions

This document does not change the 88-attribute dictionary, merge/remove/rename attributes, change data classes, mint measure IDs, assign units, set thresholds or 0–99 anchors, approve a scoring formula, authorize OVR weights, enable runtime/gameplay binding, authorize production persistence, or claim empirical validity. GK_07 remains BASELINE_COMPOSITE_PENDING_ABLATION. All boundaries remain candidates pending domain review, validator fixtures, reliability/validity evidence and separate approval.

## 11. Next review gate

1. Verify the opportunity taxonomy and event ownership against goalkeeper gameplay/rules design.
2. Confirm that GK_07's composite class and ablation requirement remain intact.
3. Approve or revise pairwise contrasts and scenario coverage for keeper roles and tactical line heights.
4. Only then decompose accepted measures into contracts with units, event windows, opportunity rules, context controls, provenance, uncertainty and missingness.
5. Add positive/negative fixtures for catchable, punch-appropriate, stay, sweep-go, sweep-stay and no-valid-intervention cases.
6. Preserve all gates: no empirical claims, no OVR weighting and no runtime/gameplay binding.
