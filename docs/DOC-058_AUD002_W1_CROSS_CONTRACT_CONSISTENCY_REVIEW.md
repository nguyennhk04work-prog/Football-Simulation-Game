# DOC-058 — AUD-002 W1 Cross-Contract Consistency Review

- **Document ID:** DOC-058
- **Version:** 0.1.0
- **Date:** 2026-12-22
- **Status:** AUDIT FINDINGS — CORRECTIONS REQUIRED; NO SOURCE OR MEASURE APPROVAL
- **Parent:** DOC-052, DOC-053, DOC-054, DOC-056, DOC-057
- **Workbook inspected:** Project attachment AUD-002 V2.1, 39 sheets; source definitions and measurement matrix inspected directly.
- **Important limitation:** DOC-056 describes V2.2 corrections, but the V2.2 binary workbook was not present among the available project files during this review. V2.2 changes are therefore accepted as recorded in DOC-056, not independently re-opened/recomputed here.

## 1. Executive result

All 14 attribute IDs listed in DOC-057 were found in the V2.1 source workbook and in their respective domain sheets. The candidate protocols are directionally useful, but this cross-contract review found:

- **1 critical construct-ownership issue:** ATTR_TECH_02 and ATTR_BALL_01 are both explicitly defined around controlled first contact and a favorable post-contact ball state. DOC-057 assigns BALL_01 to contact cleanliness and TECH_02 to immediate controllable outcome, then claims a clean boundary. That split is not supported by the source definitions and risks silently redefining BALL_01.
- **6 material operational gaps** requiring clarification before formal measure IDs or validators: TECH_08, TECH_09, TECH_11, ATTACK_02, ATTACK_05, GK_03. (ATTACK_02 and ATTACK_05 also require careful individual/team attribution.)
- **3 protocol details needing tighter definitions:** TECH_03, PHY_03, DEF_01.
- **3 candidates with no blocking contradiction found at this documentary stage:** TECH_04, ATTACK_01, BALL_03, with no claim of empirical validity. TECH_02 remains blocked by the TECH_02/BALL_01 ownership issue.

These are documentary consistency findings only. No empirical validity, reliability, calibration, predictive value or gameplay effect is established.

## 2. Source-preservation rule

The source attribute definitions in workbook sheet 18 (TECH), 19 (PHY), 21 (ATTACK), 22 (DEF), 23 (GK) and 24 (BALL) remain authoritative. DOC-057 cannot narrow, expand or reassign a construct by describing a candidate metric. In particular:

- TECH_02 source intent: direction and force control of the first contact after receiving the ball, placing it in a useful region for the next action.
- BALL_01 source intent: controlled first contact after receiving the ball, producing a favorable state for the next action; its definition explicitly includes post-contact state error and continuation.
- BALL_02 owns intentional exit direction/usefulness, but that does not make BALL_01 merely "contact cleanliness".
- Any division of first-touch mechanics, post-contact control and directional intent must be proposed as an explicit domain decision, not assumed by a measurement document.

## 3. Attribute-by-attribute findings

| Attribute | Finding | Required clarification before formalization |
|---|---|---|
| TECH_02 — First touch | **BLOCKER: overlaps BALL_01 at construct level.** DOC-057's "BALL_01 = contact cleanliness; TECH_02 = controllable outcome" split is not grounded in source definitions. The proposed intended exit vector can also be unavailable in match telemetry. | Domain owner must decide whether TECH_02 and BALL_01 are distinct constructs, whether one is a narrower technical subskill, or whether the definitions/ownership need an approved revision. Until then, do not create separate scoring signals or validators that imply discriminant validity. In controlled tests, use predeclared target regions; in match telemetry, do not infer hidden player intent. |
| TECH_03 — Close control | Directionally consistent with multi-touch control in tight space. Ball-player distance alone could reward a close but unusable ball state. | Include touch cadence/sequence and controllability envelope; distinguish deliberate release/pass, loss and opponent challenge. Define route width/speed bands and independent sequence unit. |
| TECH_04 — Dribbling | Consistent with beating an active opponent while retaining possession. "Success" needs a stable bypass and retained-control definition. | Version the defender-active/reachability rule, bypass plane/space, control-retention horizon and outcome taxonomy. Keep attempt choice separate from execution. |
| TECH_08 — Through ball | Arrival compatibility is useful but can confound passer execution with receiver speed/run timing and defensive access. Source definition explicitly includes force, direction and timing. | Record release speed/vector/trajectory as passer-controlled outputs; score arrival-window compatibility separately and condition it on receiver run and defender state. Do not call every interception a pass-execution error. |
| TECH_09 — Crossing | Target/height/trajectory are directionally consistent; spin and delivery type are not explicit enough. Contest success risks conflating receiver/defender/keeper. | Add ball spin/curve and delivery strata (open play, set piece, cut-back); separate delivery geometry from contest and receiver outcome. |
| TECH_11 — Finishing | Direction/trajectory and strike state are suitable candidates, but intended target may be unavailable in ordinary match telemetry. | Separate controlled test with predeclared target from match observation. Record contact quality and ball release state; do not infer target intent from goal/save outcome. Keep shot selection, block and goalkeeper response separate. |
| PHY_03 — Agility | Consistent with source definition and explicit separation of preplanned vs reactive trials. "Stabilization error" remains underspecified. | Define observable stabilization event (e.g. velocity/pose within a preregistered tolerance for a fixed duration); keep cue reaction latency as a separate stratum, not part of preplanned change-of-direction execution. |
| ATTACK_01 — Attacking positioning | Snapshot/phase approach matches source; role and tactical instruction are necessary. | Define annotation rubric, feasible-position set and sampling snapshots. Avoid judging position solely by eventual pass/goal. |
| ATTACK_02 — Off-ball movement | Source-consistent intent, but "attributable space opened/defender displacement" is a team-interaction outcome and cannot be assigned to one runner without a counterfactual/annotation rule. | Define individual contribution rubric or matched counterfactual; include useful support, decoy/pinning and structure preservation. Distance remains telemetry only. |
| ATTACK_05 — Exploiting space | Recognition and commitment are present, but source also requires converting recognition into suitable movement/occupation. DOC-057 under-specifies the post-commitment movement/occupation quality. | Measure detection/selection separately from movement path, corridor entry and occupation before closure. Keep ATTACK_01 endpoint quality, ATTACK_02 general movement utility and ATTACK_04 run synchronization distinct. |
| DEF_01 — Defensive awareness | Cue-onset/detection is source-consistent. "Threat identity" and "urgency" require actor-visible, reproducible ground truth. | Define cue taxonomy, visibility/occlusion, onset, threat label and false-alarm denominator; never score unavailable cues or use future outcome as a label. |
| GK_03 — Catching | Catchable-envelope conditioning is necessary, but can become circular if catchability is defined using the keeper's own ability or eventual catch result. Catch-vs-punch is a separate decision. | Define a versioned ball/task envelope independent of observed outcome, record uncertainty and initial keeper state; distinguish catchable, punch-appropriate, non-catchable and ambiguous trials. Evaluate handling conditional on eligible catch attempts. |
| BALL_01 — First-contact quality | **BLOCKER with TECH_02.** Source definition includes controlled first contact and favorable post-contact state, not only contact cleanliness. | Resolve ownership jointly with TECH_02 and BALL_02. Do not implement DOC-057's proposed "cleanliness-only" narrowing without explicit source-definition approval. |
| BALL_03 — Shielding | Directionally consistent with maintaining possession using body/ball geometry under pressure. Opponent capability and pressure eligibility need normalization. | Define pressure onset/sector/intensity and opponent reach/strength controls; distinguish shielding from close control, strength, balance and dribble take-on. |

## 4. Cross-contract risks

### 4.1 First-touch construct ownership — critical
The source definitions of TECH_02 and BALL_01 materially overlap. The current candidate split is not a valid resolution by itself. A domain decision is required before a distinct-measure claim, separate score, or validator can be accepted. Preserve both source rows unchanged until that decision is recorded.

### 4.2 Intent and counterfactual observability
Several candidate metrics refer to an intended target, optimal option, opened lane or attributable defender displacement. These are not necessarily observable in ordinary match logs. They are acceptable in controlled scenarios with predeclared targets/ground truth, but live-match measurement must either have explicit intent/decision telemetry or use an observable construct that does not pretend to know hidden intent.

### 4.3 Opportunity denominators and selection effects
Rates must condition on independently defined opportunities. The opportunity rule cannot depend on whether the player succeeded. For dribbling, crossing, catching and shielding, report attempts, eligible opportunities, exclusions and censoring separately. No opportunity is NOT_ASSESSED, not a zero.

### 4.4 Team-interaction attribution
ATTACK_02 and ATTACK_05 may create value through teammates and opponent displacement. Use controlled replay/matched counterfactual or a versioned annotation rubric. Do not credit the same created space independently to multiple players without attribution rules.

### 4.5 Context controls are not a universal catch-all
The generic matrix controls in V2.1 are not enough on their own. Each contract must specify task-specific difficulty variables, role/instruction, actor-visible information, tracking validity, protocol version and uncertainty.

## 5. Gate decision

**DOC-057 remains a candidate document and must not be treated as approved W1 contracts.**

Allowed next steps:
1. Prepare a controlled revision proposal for DOC-057 based on the findings above.
2. Ask for a domain decision on TECH_02 vs BALL_01 ownership before editing source definitions or workbook.
3. Refine the six material operational gaps and three protocol details.
4. Re-review against the exact V2.2 workbook once that binary source is available.

Not authorized:
- No workbook V2.3 creation or modification.
- No formal measure IDs.
- No W1 validators for unresolved contracts.
- No score/0–99 anchors, OVR/G10 changes, runtime binding or player-data import.
- No claim of empirical validation.

## 6. Next work

Create DOC-059 as a narrow owner decision pack for the TECH_02 / BALL_01 construct overlap, with alternative resolutions and consequences. In parallel, prepare a DOC-057 revision checklist for the remaining operational gaps. Do not alter source definitions until the owner explicitly chooses an option.
