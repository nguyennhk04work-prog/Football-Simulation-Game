# DOC-041 — AUD-002 OVL-006 Strength, Explosive Power and Jumping Boundary Proposal

- **Document ID:** DOC-041
- **Version:** 0.1.0
- **Date:** 2026-12-22
- **Status:** DOMAIN-REVIEW CANDIDATE — NO MEASURE CONTRACT APPROVED
- **Source basis:** Workbook V2.1 sheets 04, 19 and 27; OVL-006 membership cross-checked against `data/measurement_contract/overlap_review.csv`.
- **Related cluster:** OVL-006 — ATTR_PHY_05, ATTR_PHY_06, ATTR_PHY_08.

## 1. Source-defined intent and candidate boundaries

| Attribute | Source-defined construct | Candidate task window | Boundary to preserve |
|---|---|---|---|
| ATTR_PHY_05 — Sức mạnh | Ability to generate and resist mechanical force in contests, holding position, shielding and resisting opponent action | Controlled force/contact task with standardized posture, leverage and force direction | Force capacity under defined mechanical conditions; not body mass, maximum jump height or rate of force development by itself |
| ATTR_PHY_06 — Sức bật | Ability to generate impulse to leave the ground and achieve jump height/reach, including landing time and repeatability | Standing jump and approach jump, with landing phase recorded separately | Jump outcome and take-off/landing performance; not heading technique or generic maximal strength |
| ATTR_PHY_08 — Sức bùng nổ | Ability to develop substantial force in a very short interval (rate of force development) for explosive actions | Short force-time window in standardized rapid force tasks | Speed of force production / impulse development; not maximal force capacity or the downstream running acceleration result |

The source explicitly notes biomechanical relationships among all three. Correlation is expected; it does not itself prove that they are one construct. The review must test whether each provides stable incremental information under controlled tasks.

## 2. Candidate mechanical decomposition

1. **Force capacity:** amount of force/torque a player can generate or resist under a defined task (PHY_05).
2. **Rapid force development:** how quickly force rises and impulse is generated during a short time window (PHY_08).
3. **Task-specific jump outcome:** resulting take-off velocity, jump height/reach and landing stability (PHY_06).
4. **Sport action outcome:** contest success, acceleration, aerial reach or heading outcome. These are downstream, context-dependent outcomes and must not be used as interchangeable ground truth for the three physical constructs.

This decomposition distinguishes capacity, time profile and task outcome. A single raw metric such as body mass, peak force or jump height cannot represent all three.

## 3. Candidate task protocols

### A. Strength — ATTR_PHY_05
- Use controlled push/hold/contact tasks with specified posture, support base, leverage and force direction.
- Record force and/or torque over the task window, displacement under load and ability to maintain the assigned position.
- Stratify push vs resist, static vs dynamic and force direction; do not combine incomparable tasks without a model.
- Normalize or model body size where appropriate, but retain raw force and body-size covariates for auditability.
- In game scenarios, separate the player's force contribution from opponent mass, approach velocity, balance, leverage and contact technique.

### B. Jumping — ATTR_PHY_06
- Include standing vertical jump and approach jump as distinct protocol strata.
- Record take-off impulse/velocity, jump height or reach, time to take-off, landing time and landing stability.
- Control approach speed, arm-use rules, starting posture, surface and landing constraints.
- Separate take-off capacity from heading contact/accuracy; a player can jump well without being a skilled header.
- Repeated-jump capacity may be a different fatigue/repeatability construct and should not silently enter a single-jump score.

### C. Explosive power / rapid force development — ATTR_PHY_08
- Use standardized rapid force tasks with explicit force-onset and analysis windows.
- Capture force-time curve, rate of force development, impulse over defined intervals and time to peak force where measurement quality supports them.
- Compare rapid-force tasks with maximal-force tasks to determine incremental information beyond PHY_05.
- Use jump or short-start tasks only as external/criterion outcomes or separately labeled task families; do not define PHY_08 solely by jump height or 5 m time.
- Distinguish explosive force generation from movement skill, anticipation and reaction latency.

## 4. Pairwise separation tests

| Pair | Controlled contrast | Evidence needed |
|---|---|---|
| PHY_05 vs PHY_08 | Same apparatus/posture; compare maximal or sustained force task with rapid force-onset task | Rapid force-time features add reliable information beyond peak/sustained force |
| PHY_05 vs PHY_06 | Compare controlled force/contact task with standing and approach jump tasks | Jump outcome is not reducible to strength after controlling body mass, technique and approach |
| PHY_08 vs PHY_06 | Compare force-time window with jump outcome under matched jump protocol | Rate of force development predicts take-off characteristics incrementally, while jump outcome retains task-specific variance |
| PHY_05 vs contest outcomes | Hold leverage, posture and opponent approach constant while varying force capacity | Force capacity contributes without treating every contest win as pure strength |
| PHY_08 vs acceleration | Compare rapid force task with standardized running acceleration | Explosive force has distinct explanatory value beyond running technique and acceleration mechanics |

These are proposed tests, not completed experiments. No empirical correlations, thresholds or validity estimates are claimed.

## 5. Confounds and controls

- Body mass, body dimensions, age/development stage and body composition; do not use weight as a proxy for strength.
- Joint angle, posture, leverage, base of support, direction of force and contact surface.
- Opponent mass, approach velocity, balance, technique and legal-contact conditions.
- Surface compliance, traction, footwear and measurement apparatus calibration.
- Jump approach speed, arm swing, countermovement depth, take-off technique and landing constraints.
- Fatigue, warm-up, trial order, learning effects and repeated-effort recovery.
- Force sensor sampling rate, filtering, onset detection and force-time window definition.
- Distinguish reaction latency from force development after movement/force onset.
- Do not infer hidden physical capacity solely from match outcomes influenced by tactics, teammates or animation selection.

## 6. Candidate review posture

| Attribute | Provisional posture | Reason |
|---|---|---|
| ATTR_PHY_05 | KEEP DISTINCT — pending evidence | Force generation/resistance under defined mechanical conditions |
| ATTR_PHY_06 | KEEP DISTINCT — pending evidence | Jump-specific take-off and landing outcome |
| ATTR_PHY_08 | KEEP DISTINCT — pending evidence | Rapid force development over a short time window |

The three attributes remain separate candidates because their source definitions describe capacity, rate and task outcome. Their final separation requires test–retest reliability, discriminant validity and ablation evidence. A composite or parent-child design is not ruled out, but no such design is approved.

## 7. Open domain-review decisions

1. Which standardized force/contact tasks represent PHY_05 without overfitting to one body posture or contest type?
2. Should PHY_06 be a single jump profile or separate standing-jump and approach-jump profiles?
3. Which force-time windows and onset-detection rules are reliable enough for PHY_08?
4. How should body size be adjusted without erasing legitimate differences in absolute force relevant to football contests?
5. Should repeated-jump endurance be excluded from PHY_06 and reviewed under fatigue/endurance constructs?
6. Which physical test outputs can be represented in the game simulation without pretending that game telemetry is a laboratory force plate?

## 8. Explicit non-decisions

No measure IDs, units, numerator/denominator, thresholds, scoring formula, 0–99 anchors, OVR weights, runtime bindings, merge decisions or empirical validation are approved. No production contact/locomotion event schema is created.

## 9. Source coverage limitation

Sheet 19 contains operational definitions, boundaries and candidate task proposals for all three attributes; sheet 27 contains generic measurement and control proposals. Sheets 18, 24 and 25 do not contain dedicated rows for this physical-force cluster. Accordingly, this document does not infer a production subsystem binding or runtime event mapping. A later physical/contact simulation design pass must define observable game events and validate their relationship to the proposed physical constructs.
