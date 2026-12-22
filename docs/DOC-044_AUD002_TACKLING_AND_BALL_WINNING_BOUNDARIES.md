# DOC-044 — AUD-002 OVL-009 Tackling Technique and Ball-Winning Boundaries

- **Document ID:** DOC-044
- **Version:** 0.1.0
- **Date:** 2026-12-22
- **Status:** DOMAIN-REVIEW CANDIDATE — NO COMPONENT OR MEASURE APPROVAL
- **Source basis:** AUD-002 V2.1 workbook sheets 04, 22, 27, 36 and 37; DOC-035 and DOC-043; overlap ledger OVL-009.
- **Related cluster:** OVL-009 — ATTR_DEF_04 (Xoạc bóng), ATTR_DEF_05 (Tắc bóng đứng), ATTR_DEF_09 (Canh thời điểm tranh chấp).

## 1. Purpose

This cluster must separate the decision to intervene from the technique used to execute a challenge, and distinguish two materially different challenge mechanics: a low/sliding action and a standing action. A successful ball win is an outcome affected by timing, access, opponent behavior, contact mechanics, referee rules and stochastic collision resolution. It must not be used as a single undifferentiated label for all three attributes.

## 2. Candidate construct boundaries

| Attribute | Candidate construct question | Candidate observable | Boundary to preserve |
|---|---|---|---|
| ATTR_DEF_09 — Canh thời điểm tranh chấp | Was the intervention initiated at an appropriate moment within the available challenge window? | Timing error relative to a pre-defined intervention window; conditional benefit/cost of acting early, within-window or late | Decision/timing quality; not slide/standing contact technique or raw challenge success count |
| ATTR_DEF_04 — Xoạc bóng | How well was a legal low/sliding challenge executed once that action was selected and available? | Contact quality, ball-first/valid-contact outcome, body-control/recovery state, foul and bypass cost | Sliding/low-contact mechanics; not whether the player should have attempted the challenge |
| ATTR_DEF_05 — Tắc bóng đứng | How well was a standing challenge executed against the current ball carrier? | Ball-contact/possession-disruption quality, body balance and post-action control, foul and bypass cost | Standing contact mechanics against a carrier; not pass-lane interception or sliding technique |

## 3. Three-stage attribution model

1. **Opportunity and decision:** establish whether a challenge was available, whether the tactical state called for intervention, and when the action was initiated (DEF_09).
2. **Technique execution:** conditional on the selected technique and a valid opportunity, assess sliding or standing mechanics (DEF_04 / DEF_05).
3. **Outcome and cost:** record ball contact, possession change, foul, bypass, loss of balance, recovery and team-shape consequences as outcome variables. Do not feed the same outcome back as an unqualified score for every stage.

The stages are an attribution framework, not a mandated animation or gameplay state machine. The game may blend them, but telemetry must preserve enough event timing to separate the constructs.

## 4. Pairwise separation tests

| Pair | Controlled contrast | Evidence needed |
|---|---|---|
| DEF_04 vs DEF_05 | Match approach speed, angle, ball-carrier behavior and opportunity; compare low/sliding and standing task classes | Distinct technique-specific execution profiles after controlling for difficulty; no assumption that one technique is universally preferable |
| DEF_09 vs DEF_04 | Hold sliding technique and physical access constant; vary challenge initiation across early/valid/late windows | Timing quality must change independently of sliding execution quality |
| DEF_09 vs DEF_05 | Hold standing technique and physical access constant; vary intervention timing | Timing choice must be separable from standing-contact execution |
| DEF_04 vs DEF_02 | Compare a low challenge against the ball carrier with entry into a frozen pass trajectory | Challenge against the carrier must not be confused with interception of a pass lane |
| DEF_05 vs DEF_02 | Compare standing contact against a carrier with a pass-lane interception under matched body access | Ball-carrier challenge and trajectory interception require different eligible-event definitions |
| DEF_09 vs MENTAL_02 | Hold available cues constant while varying the intervention window and action cost | General future-event prediction must be separated from the action-specific decision threshold/timing |

These tests are proposals. No empirical reliability, validity or discriminant evidence is currently claimed.

## 5. Candidate task protocols

### A. Challenge opportunity and timing — DEF_09
- Define an eligible challenge window from ball-carrier control, ball distance, relative velocity, body orientation, legal contact conditions and tactical context.
- Present early, optimal-window and late intervention opportunities under matched conditions.
- Include no-challenge trials where containment, delay or preservation of defensive shape is the correct action.
- Record initiation timestamp, opportunity-window bounds, selected technique, target contact and costs.
- Evaluate timing error and conditional decision value; do not score frequency of challenges as ability.

### B. Sliding challenge execution — DEF_04
- First freeze or tightly control the decision and timing stage so execution can be evaluated conditional on an appropriate attempt.
- Stratify approach angle, speed, ball distance, opponent direction, surface/traction and legal-contact geometry.
- Record contact point, ball displacement, body trajectory, recovery-to-play, foul, miss and bypass.
- Include valid no-contact/miss cases and trials in which a slide is not a legal or viable option.
- Do not equate a spectacular animation or successful possession outcome with repeatable technique.

### C. Standing challenge execution — DEF_05
- Use a controlled ball carrier with known ball-side, shielding posture, movement direction and escape options.
- Vary contact timing and approach geometry only as designed; retain separate timing labels.
- Record ball contact, disruption/possession change, balance after contact, foul, bypass and recovery.
- Include contain-and-delay outcomes where a clean tackle is not available.
- Separate body strength and speed as covariates from technical contact quality.

## 6. Context, legality and confounds

- Referee/rule-set version and legal-contact definition.
- Ball distance, velocity, spin, carrier control and body orientation.
- Opponent skill, shielding, evasive movement and direction change.
- Defender starting position, approach speed, acceleration, agility, strength and fatigue.
- Surface, traction, weather and footwear/animation constraints.
- Team instruction, risk policy, score/time state and nearby cover.
- Teammate support and consequences of leaving the defensive line.
- Contact/animation selection, collision solver and stochastic variation.
- Eligible-opportunity denominator and non-intervention alternatives.
- Event timestamp precision and the distinction between action initiation, contact and outcome.

A challenge may be tactically correct even when it does not win the ball. A player may delay, contain or shepherd an opponent toward support rather than attempt a tackle. Conversely, a successful tackle after an unjustified or illegal attempt should not automatically receive a high decision score.

## 7. Candidate review posture

| Attribute | Provisional posture | Reason |
|---|---|---|
| ATTR_DEF_09 | KEEP DISTINCT — pending evidence | Action-specific intervention timing and decision |
| ATTR_DEF_04 | KEEP DISTINCT — pending evidence | Sliding/low challenge execution |
| ATTR_DEF_05 | KEEP DISTINCT — pending evidence | Standing challenge execution |

No merge is currently proposed. If later evidence indicates the two techniques share a higher-level motor-control factor, retain their task-specific observables and require explicit approval before introducing any composite or parent construct.

## 8. Open domain-review questions

1. Should DEF_09 be modeled solely as an action-selection/timing trait, with execution outcomes excluded from its score?
2. Which legal-contact and foul labels can be attributed to player technique versus referee/game-rule interpretation?
3. Should DEF_04 and DEF_05 be compared as separate task classes under a shared challenge-execution parent, or remain independent attributes?
4. How should a correct contain/delay action be represented when no tackle is attempted?
5. Which post-contact recovery measures belong to technique execution versus physical agility/balance?
6. What minimum opportunity coverage is required across ball-carrier styles, approach angles, surfaces and defensive roles?

## 9. Explicit non-decisions

This document does not change the 88-attribute dictionary, merge or remove attributes, mint measure IDs, assign units, set thresholds or 0–99 anchors, approve a scoring formula, authorize OVR weights, enable runtime/gameplay binding, authorize production persistence, or claim empirical validity. All candidate boundaries remain subject to domain review, validator fixtures and separate approval.

## 10. Next review gate

1. Review DEF_04, DEF_05 and DEF_09 boundaries against the workbook source rows and DOC-035/DOC-043.
2. Approve or reject the event windows and attribution rules for decision, technique and outcome.
3. Define component-level contracts only after domain review, including legal-contact protocol, opportunity denominator, context controls, provenance, uncertainty and missingness.
4. Add positive/negative fixtures for early/valid/late timing, no-challenge, legal/illegal contact, slide/standing technique and carrier/pass-lane distinction.
5. Preserve all existing gates: no empirical claims, no OVR weighting and no runtime/gameplay binding.
