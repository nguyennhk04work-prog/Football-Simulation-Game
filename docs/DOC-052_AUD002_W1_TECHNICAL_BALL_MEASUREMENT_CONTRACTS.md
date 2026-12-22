# DOC-052 — AUD-002 W1-A Technical Execution and Ball Interaction Measurement Contracts

- **Document ID:** DOC-052
- **Version:** 0.1.0
- **Date:** 2026-12-22
- **Status:** MEASUREMENT CONTRACT CANDIDATE — NO MEASURE IDs OR SCORES APPROVED
- **Source basis:** AUD-002 V2.1 sheets 18, 24, 27, 36 and 37; DOC-036..039; DOC-051.
- **Scope:** W1-A first measurement-contract design for eight technical attributes and three ball-interaction attributes.

## 1. Purpose and guardrails

This package decomposes 11 W1 attributes into candidate atomic observations. It does not create formal measure IDs, approve final units/thresholds, calculate 0–99 scores, or authorize gameplay binding. Where the workbook still uses generic measurement language, this document identifies what must be resolved rather than pretending a precise measurement is already specified.

All 11 attributes remain BASELINE_ABILITY. Their raw measurements must be stored separately from any future normalized ability estimate. Every rate requires an eligible-opportunity denominator. No-opportunity cases are NOT_ASSESSED/NOT_APPLICABLE, not failures or zero values.

## 2. Contract template required for every attribute

Each approved contract must define:
- attribute ID and definition version;
- atomic measure ID(s), scalar/vector shape and canonical unit;
- raw measure direction separately from attribute-score direction;
- event start/end and timestamp source;
- eligible opportunity and exclusion taxonomy;
- numerator/denominator where a rate is used;
- controlled scenario and mandatory context covariates;
- source/pipeline/method/protocol versions and rights/provenance;
- missingness, uncertainty and duplicate-event behavior;
- positive, negative, boundary and confound fixtures.

## 3. Candidate contracts — technical execution

### 3.1 ATTR_TECH_02 — Chạm bước một

**Construct ownership:** first receiving contact and its immediate controllable ball outcome. Distinguish contact cleanliness from intended exit direction (BALL_01/BALL_02).

**Candidate atomic observations**
- Post-contact ball displacement from a predeclared playable/target region (metres).
- Direction/velocity error relative to a target fixed before the contact outcome is observed (degrees and/or metres per second, exact unit schema TBD).
- Eligible first-touch continuation rate, only where a defined next action is feasible and the player had a valid reception opportunity.

**Event window:** incoming-ball state immediately before contact → first contact → immediate post-contact state / next intentional action. The precise closing horizon must be preregistered.

**Opportunity denominator:** eligible receptions with a valid incoming-ball trajectory and player access. Exclude unplayable passes, opponent deflections that remove control before contact, and tracking failure; record exclusions.

**Controls:** incoming speed/height/spin/direction, receiving foot/body surface, player velocity/pose, pressure, role, target space, assist/animation/input latency, ball-physics version.

**Fixtures:** clean contact with poor direction; imperfect contact with useful direction; same contact under different incoming ball states; no-touch/unplayable reception; pressure and unpressured matched trials.

**Boundary:** do not score shot/pass success as first-touch quality. BALL_01 owns contact cleanliness if separable; BALL_02 owns directional usefulness. Separation remains subject to DOC-036 pairwise tests.

### 3.2 ATTR_TECH_03 — Khống chế bóng gần

**Construct ownership:** multi-touch ball proximity/control while moving through tight space; not a single first touch or a take-on win.

**Candidate atomic observations**
- Ball-to-player distance distribution during the sequence (metres; report quantiles/dispersion, not one maximum only).
- Number of corrective touches per eligible sequence (count).
- Uncontrolled-ball excursions beyond an agreed playable envelope (count/time or distance; envelope must be defined).
- Sequence-level retention/continuation rate under eligible tight-space tasks.

**Event window:** entry into the predefined close-control task region → sequence completion, loss of control, or task abort. A sequence is one observation cluster; individual touches are not independent player samples.

**Opportunity denominator:** eligible tight-space movement sequences with controlled path, speed band and pressure geometry.

**Controls:** movement speed, turn angle, path width, surface, foot, ball speed/spin, opponent proximity/approach, body balance, fatigue and input/animation assist.

**Fixtures:** high touch count with stable proximity vs low touch count with loss; tight-space route with/without opponent pressure; same path at multiple speeds; task abort/no valid opportunity.

**Boundary:** do not use dribble take-on success as a proxy. TECH_04 owns beating an opponent; BALL_03 owns body shielding against contact/pressure.

### 3.3 ATTR_TECH_04 — Rê bóng

**Construct ownership:** execution of a take-on/dribble action to pass or eliminate an active opponent while retaining usable control.

**Candidate atomic observations**
- Take-on success among eligible 1v1 attempts (rate).
- Post-take-on control retention and ball displacement relative to the defender (metres).
- Progression past the defender or into the target lane (metres/angle; task-specific).
- Loss-of-control/foul/forced-retreat outcome taxonomy; do not collapse all into one binary failure.

**Event window:** defender becomes an active obstacle and a take-on opportunity is available → player passes, bypasses, retains, loses or abandons the attempt.

**Opportunity denominator:** only eligible 1v1 opportunities with defined defender access and a viable dribble lane. Do not divide by all touches or all possessions.

**Controls:** defender orientation/speed/distance, available lane width, support, foot, player/ball velocity, body contact, tactical role, risk instruction and starting space.

**Fixtures:** same player vs different defender approach angles; successful feint with no ball loss; defender beaten but ball lost; pass chosen instead of take-on; no viable lane.

**Boundary:** decision to attempt a dribble is not the same as execution quality. A no-take-on choice is not an execution failure. Separate shielding and close-control mechanics.

### 3.4 ATTR_TECH_06 — Chuyền ngắn

**Construct ownership:** execution accuracy of short/medium-range ground or low passes once a pass target/action is selected.

**Candidate atomic observations**
- Endpoint error from intended target region (metres).
- Angular deviation from intended pass vector (degrees).
- Target-zone arrival and receiver-playability rate among attempted passes.

**Event window:** ball release → first controlled receiver contact or ball reaches the declared target zone / is intercepted / goes out.

**Opportunity denominator:** attempted short-pass actions with a declared feasible target and valid ball state. The distance boundary between short and long pass must be approved as part of the measurement protocol; do not invent it in code.

**Controls:** pass distance, angle, target movement, receiving-foot/side, pressure, player stance, ball state, surface, foot used, animation and input assistance.

**Fixtures:** stationary vs moving target; equal distance with different angle; receiver under pressure; accurate arrival but poor receiver control; inaccurate pass despite feasible target.

**Boundary:** pass-option recognition and selection belong to perception/decision constructs. Do not score a technically accurate pass as poor solely because the receiver mishandles it.

### 3.5 ATTR_TECH_07 — Chuyền dài

**Construct ownership:** execution accuracy and delivery quality of long-range passes, including arrival point and trajectory compatibility with the intended receiver.

**Candidate atomic observations**
- Landing/arrival position error (metres).
- Angular/trajectory deviation from the declared target corridor (degrees or vector error; exact shape TBD).
- Receiver-controllability at arrival, separately from receiver's first-touch execution.

**Event window:** release → arrival/interception/out-of-play. Receiver-control evaluation ends at first contact and must be separated from the pass delivery measure.

**Opportunity denominator:** attempted long-pass actions with a declared target and valid feasible corridor.

**Controls:** distance, elevation/trajectory, spin, wind/environment, foot, ball state, pressure, target movement and defender interception geometry.

**Fixtures:** same target with different trajectories; accurate landing but contested by defender; receiver miscontrols accurate pass; no feasible long-pass corridor.

**Boundary:** distinguish from short passing by an approved distance/task protocol, not a label guessed by the validator. Do not use completion alone as ground truth.

### 3.6 ATTR_TECH_08 — Chọc khe

**Construct ownership:** execution of a pass into a moving receiver's future access window behind/between defensive lines, after the pass action has been selected.

**Candidate atomic observations**
- Ball trajectory/arrival error relative to the predeclared receiver access corridor (metres/time).
- Time-window compatibility between ball arrival and receiver reachability (milliseconds/seconds).
- Eligible through-ball delivery success with separate outcomes for overhit, underhit, intercepted, offside and receiver-route mismatch.

**Event window:** pass release → ball enters target corridor, is intercepted, becomes unreachable or exits play. Receiver run timing is a separate attribute.

**Opportunity denominator:** attempted through-ball deliveries with a valid receiver run and feasible target corridor.

**Controls:** receiver speed/path, defensive line movement, passer body/foot, pass power/spin, visibility, offside line, ball physics and input assistance.

**Fixtures:** correct run with poor delivery; correct delivery with mistimed run; pass arrives in corridor but defender intercepts; no valid receiver run.

**Boundary:** do not charge a pass-execution validator for receiver run timing (ATTACK_04), nor use the final goal as pass accuracy.

### 3.7 ATTR_TECH_09 — Tạt bóng

**Construct ownership:** execution of a delivery from a wide channel into a declared target/contest zone.

**Candidate atomic observations**
- Landing-point error from the predeclared target zone (metres).
- Height/trajectory and delivery-speed deviation from target corridor (physical units TBD).
- Rate of deliveries entering a viable contest/receiving zone among eligible crossing attempts.

**Event window:** cross release → target-zone arrival/interception/out-of-play.

**Opportunity denominator:** attempted crosses from a declared channel and ball state. Separate open-play and set-piece delivery protocols.

**Controls:** origin location, distance/angle, ball state, foot, pressure, target movement, defender position, weather/surface and target-zone definition.

**Fixtures:** same origin with near/far target; target runner changes direction; defender intercepts despite accurate delivery; no viable target zone.

**Boundary:** target-zone quality is not equivalent to a completed reception or goal. Receiver movement and finishing are separate.

### 3.8 ATTR_TECH_11 — Dứt điểm

**Construct ownership:** motor/technical execution of a shot after the decision to shoot has been made.

**Candidate atomic observations**
- Ball launch direction/placement error relative to a declared target region (degrees/metres).
- Ball speed/trajectory deviation from the intended execution profile (m/s, angle; profile definition TBD).
- Shot execution quality conditional on a valid shot attempt, with outcome taxonomy for clean contact, mishit, blocked, off-target and goalkeeper contact.

**Event window:** shot contact → ball reaches goal plane, is blocked, saved or leaves the scoring area.

**Opportunity denominator:** attempted shots only, stratified by location/body posture/foot/pressure. Shot selection quality is not part of this execution denominator.

**Controls:** distance, angle, body orientation, support foot, contact point, ball state, pressure, defender block geometry, animation/input assist and goalkeeper position for outcome context.

**Fixtures:** same target with varied execution; same execution under varied keeper position; clean shot saved by keeper; poor contact that still scores due to deflection.

**Boundary:** separate decision to shoot, shot execution and goalkeeper response. Goal/no-goal alone is not a valid technical measure.

## 4. Candidate contracts — ball interaction

### 4.1 ATTR_BALL_01 — Chất lượng tiếp xúc bóng đầu tiên

**Construct ownership:** cleanliness/stability of the contact itself, not the intended exit direction.

**Candidate atomic observations**
- Contact-point deviation from the intended/feasible contact region (metres).
- Post-contact ball-state disturbance/error under matched incoming ball conditions (velocity/position vector error; unit schema TBD).
- Contact execution failure taxonomy: clean, heavy, under-hit, mis-hit, unstable, no valid contact.

**Event window:** immediate pre-contact state → contact frame → immediate post-contact ball state. Do not include the entire next action as contact quality.

**Opportunity denominator:** eligible first-contact events with known incoming ball and contact surface/foot. Exclude no-contact/unplayable arrivals.

**Controls:** incoming speed/spin/height, contact surface, foot, body pose, player velocity, surface, animation and tracking precision.

**Fixtures:** clean but directionally unhelpful contact; useful direction with imperfect contact; matched incoming ball with varied contact point.

**Boundary:** must show discriminant value beyond TECH_02 before independent scoring. DOC-036 pairwise test is mandatory.

### 4.2 ATTR_BALL_02 — Hướng đỡ bóng

**Construct ownership:** directional choice and production of a useful exit vector on the receiving touch.

**Candidate atomic observations**
- Angular deviation between post-contact ball vector and a target/useful-space vector fixed before the outcome (degrees).
- Distance from the ball's post-contact state to the predeclared useful receiving zone (metres).
- Contextual usefulness of the chosen exit direction among feasible alternatives, with the feasible set and observation envelope recorded.

**Event window:** pre-contact target/space declaration → first touch → post-contact exit vector. Stop before unrelated later actions.

**Opportunity denominator:** eligible receptions with at least one feasible exit direction. If no usable direction exists, mark not applicable rather than failure.

**Controls:** incoming ball, player orientation, opponent locations/approach, teammate lanes, role/instruction, visibility and ball physics.

**Fixtures:** clean contact in wrong direction; imperfect contact in useful direction; multiple valid exits; all exits blocked; hidden lane unavailable to actor.

**Boundary:** do not infer useful direction from eventual pass completion. Separate contact cleanliness (BALL_01) and longer possession retention (TECH_01).

### 4.3 ATTR_BALL_03 — Bảo vệ bóng

**Construct ownership:** body positioning and ball shielding under an opponent's physical approach while maintaining usable control.

**Candidate atomic observations**
- Ball-to-body and opponent-to-ball geometry during the shielding phase (metres/angles).
- Control-retention time or rate under eligible contact/pressure sequences.
- Unforced ball exposure/loss events under defined opponent approach geometry.

**Event window:** opponent enters the defined pressure/contact envelope → shielding action → opponent disengages, ball is released intentionally, possession is lost or phase ends.

**Opportunity denominator:** eligible shielding/pressure events with opponent access and a valid ball-control state. Do not score unpressured possession as a shielding success.

**Controls:** opponent approach direction/speed, contact force, player mass/strength, balance, ball distance, support options, referee/foul rule and role.

**Fixtures:** same pressure with different body orientation; strong contact with poor ball protection; successful shield followed by deliberate pass; foul/illegal contact; no opponent access.

**Boundary:** separate physical strength/balance from the skill of placing the body and managing ball distance. Separate close control (TECH_03) and take-on execution (TECH_04).

## 5. Cross-attribute attribution and overlap controls

| Potential overlap | Rule before scoring |
|---|---|
| TECH_02 vs BALL_01 | TECH_02 owns first-touch setup/force/direction control as defined in its protocol; BALL_01 owns contact cleanliness only if the pairwise test shows incremental distinctness |
| TECH_02 vs BALL_02 | Contact quality and directional usefulness need independent labels and controlled perturbations |
| TECH_03 vs BALL_03 | Tight-space ball proximity vs shielding geometry under opponent contact |
| TECH_04 vs BALL_03 | Beating an opponent vs protecting possession under pressure |
| TECH_06/07/08/09 vs MENTAL_03 / passing vision | Execution after target/action selection; no hindsight credit for selecting the target |
| TECH_08 vs ATTACK_04 | Pass delivery timing/trajectory vs receiver run initiation/timing |
| TECH_09 vs ATTACK_03 | Cross execution vs receiver movement/box occupation |
| TECH_11 vs MENTAL_03 / goalkeeper attributes | Shot execution vs shot choice and keeper response |

One action may emit multiple telemetry streams, but that does not mean every attribute receives the same outcome. Preserve causal ownership and avoid duplicated outcome credit.

## 6. Cross-cutting technical validator requirements

- Validate attribute-to-measure ownership and definition/protocol/method/source versions.
- Require timezone-aware timestamps and stable event/observation IDs.
- Reject NaN/Infinity, invalid units, malformed vectors and impossible physical values once ranges are approved.
- Require opportunity eligibility and exclusion reason for every rate.
- Store numerator and denominator separately; never reconstruct them from a rounded percentage.
- Distinguish OBSERVED, ESTIMATED, IMPUTED, MISSING, UNKNOWN, NOT_ASSESSED and NOT_APPLICABLE.
- Require uncertainty for estimated/imputed observations.
- Preserve raw measures; do not write normalized 0–99 values before calibration approval.
- Ensure source evidence and annotation target are fixed before observing the outcome; no hindsight labels.
- Include deterministic fixture seeds and versioned ball/animation/assist settings.

## 7. Unresolved decisions before measure-ID creation

1. Final distance/task boundary between short and long pass.
2. Exact post-contact horizon for TECH_02 and BALL_01/BALL_02.
3. Operational target/feasible-space annotation protocol for directional touch and through-ball.
4. Whether BALL_01 adds a distinct construct beyond TECH_02 after controlled pairwise tests.
5. Standardized trajectory and target-corridor definitions for pass/cross/shot measures.
6. Which outcome taxonomy is primary vs secondary for blocked, deflected, intercepted and receiver-error cases.
7. Unit and vector schema for multi-dimensional measures; do not pack incompatible units into one scalar field.

## 8. Explicit non-decisions

No formal measure IDs, thresholds, score transformations, 0–99 anchors, OVR weights, merge/split decisions, production schema, empirical validity or runtime bindings are approved. All 11 attributes remain BASELINE_ABILITY as in the source workbook. This is a candidate measurement design package for domain and technical review.
