# DOC-061 — AUD-002 W1 Consolidated Candidate Measurement Protocols (Revision 0.2.0)

- **Document ID:** DOC-061
- **Version:** 0.2.0
- **Date:** 2026-12-22
- **Status:** CONSOLIDATED CANDIDATE — DOMAIN AND MEASUREMENT APPROVAL REQUIRED
- **Supersedes for candidate-protocol wording only:** DOC-057 v0.1.0
- **Review basis:** DOC-052, DOC-053, DOC-054, DOC-056, DOC-058, DOC-059, DOC-060 and owner decision DEC-027.
- **Source baseline:** AUD-002 V2.1 inspected directly; V2.2 correction intent is recorded in DOC-056 but its workbook binary was not available for independent reinspection in this cycle.

## 1. Purpose and authority

DOC-061 consolidates the 14 W1 candidate measurement protocols after cross-contract review. It incorporates the operational refinements in DOC-060 and the owner-approved interim hold DEC-027.

This document is a candidate protocol specification, not an approved measurement contract. It does not modify or supersede source attribute definitions, IDs, names, taxonomy, data classes or value directions. Where a candidate proposal conflicts with a source definition or owner decision, the source/decision prevails.

### 1.1 Covered attributes

- Technical / ball interaction: ATTR_TECH_02, ATTR_TECH_03, ATTR_TECH_04, ATTR_TECH_08, ATTR_TECH_09, ATTR_TECH_11, ATTR_BALL_01, ATTR_BALL_03.
- Physical: ATTR_PHY_03.
- Attacking: ATTR_ATTACK_01, ATTR_ATTACK_02, ATTR_ATTACK_05.
- Defence: ATTR_DEF_01.
- Goalkeeping: ATTR_GK_03.

## 2. Mandatory rules for all 14 protocols

1. Preserve the source definition and registry identity. A measurement proposal cannot redefine an attribute.
2. Keep raw observations, inferred intent/annotation, action outcome and normalized ability estimates as distinct data layers.
3. Define an eligible opportunity independently of success. Record eligible count, assessed count, exclusions, censoring and missingness.
4. No opportunity is NOT_ASSESSED / NOT_APPLICABLE; invalid tracking is INVALID; neither is zero or failure.
5. Use only actor-visible information for perception/decision labels. Never use hindsight or future outcomes as ground truth for a prior decision.
6. For team-interaction outcomes, individual attribution requires a versioned rubric or controlled/matched counterfactual and uncertainty. Prevent duplicate credit.
7. Record source, definition, protocol, annotation, pipeline and simulation versions; timestamp precision; tracking quality; context and uncertainty.
8. Preserve native units and vector components. Do not combine metres, seconds, milliseconds, degrees, rates or categories into an arbitrary scalar.
9. Rates must publish numerator and denominator and the complete outcome taxonomy.
10. A validator can verify structure and fixtures; it cannot prove construct validity, reliability or football realism.

## 3. Consolidated candidate protocols

### 3.1 ATTR_TECH_02 — Chạm bước một (HOLD: shared first-touch research track)
**Status:** candidate measurement held under DEC-027; no independent score or distinct validator contract.

- **Source-preserving construct:** first-contact execution and the resulting controllable ball state, as defined by the source registry. Do not narrow this to "next-action success" or claim a distinct boundary from BALL_01.
- **Candidate observations for shared research only:** incoming ball state; contact event and contact surface; post-contact ball position/velocity; deviation from a target/playable region declared before contact in controlled tasks; uncontrolled excursion from a preregistered envelope.
- **Window:** valid incoming state immediately before contact through a fixed post-contact observation horizon or next intentional touch.
- **Opportunity:** reachable reception under a predeclared task envelope. Exclude/unbundle unplayable delivery, opponent deflection before contact, deliberate no-touch, collision preventing contact and invalid telemetry.
- **Controls:** incoming speed/height/spin/angle; body pose and movement; receiving surface; pressure; task target; assistance; animation/input latency; physics and tracking versions.
- **Research fixtures:** matched incoming balls; pressure/no-pressure; clean contact with poor post-contact state; imperfect contact with useful post-contact state; unplayable delivery.
- **Restriction:** use one shared event representation for TECH_02/BALL_01 research. No separate score, duplicate ability credit, OVR/G10 contribution or runtime modifier until discriminant and incremental validity are demonstrated and a new owner decision is recorded.

### 3.2 ATTR_BALL_01 — Chất lượng tiếp xúc bóng đầu tiên (HOLD: shared first-touch research track)
**Status:** candidate measurement held under DEC-027; source definition and ID unchanged.

- **Source-preserving construct:** controlled first contact producing a favorable post-contact state. The source definition includes post-contact error/continuation; it is not approved as "contact cleanliness only".
- **Candidate observations for shared research only:** same first-contact event stream as TECH_02; contact mechanics descriptors may be retained as raw observations if independently measurable, alongside post-contact ball state and control retention.
- **Window/opportunity/exclusions/controls:** shared with TECH_02 for matched reception trials; maintain one opportunity identity and linked observations, not duplicate opportunities.
- **Research fixtures:** contact mechanics and post-contact control varied independently where the simulation/test rig permits; matched incoming state; valid/invalid contact; next-action continuation recorded only as a downstream outcome.
- **Restriction:** no independent ability score or validator implying construct separation. BALL_02 remains a neighboring construct; do not silently assign directional intent to BALL_01 or move its source definition.

### 3.3 ATTR_TECH_03 — Khống chế bóng gần
- **Construct:** maintain a controllable player-ball relationship over a multi-touch sequence in tight space.
- **Observations:** ball-player distance distribution; time/distance outside a versioned playable envelope; corrective-touch count; uncontrolled-loss events; sequence retention as a secondary rate.
- **Window/opportunity:** defined tight-space route/region through exit, loss, abort or censoring horizon; sequence is the sampling unit, not each touch.
- **Controls/exclusions:** route width/curvature/speed, turn angle, ball state, foot, surface, pressure/opponent approach, fatigue, balance and assistance. Separate deliberate pass/release, tackle before challenge, unplayable ball, tracking failure and aborted task.
- **Fixtures:** low touch count with loss vs many touches with stable control; matched speed/route; pressure variants; deliberate release; invalid task.
- **Boundary:** not take-on execution (TECH_04), shielding (BALL_03), or mere proximity.

### 3.4 ATTR_TECH_04 — Rê bóng
- **Construct:** execution of an attempted take-on against an active opponent while retaining usable ball control.
- **Observations:** outcome taxonomy; post-action control state; progression past defender; residual separation; loss/retreat/foul state.
- **Window/opportunity:** active defender, viable lane and actual attempt through bypass, retained control, loss, retreat or abandonment. Publish successful attempts / eligible attempts with taxonomy.
- **Controls/exclusions:** defender orientation/speed/distance, lane width, support, player/ball velocity, foot, contact, role and risk instruction. Separate pass choice, no viable lane, inactive defender, pre-execution foul, teammate intervention and telemetry failure.
- **Fixtures:** defender approach variants; beat defender but lose ball; feint with control; pass chosen; no viable lane.
- **Boundary:** attempt selection is not execution; distinguish TECH_03 and BALL_03.

### 3.5 ATTR_TECH_08 — Chọc khe
- **Construct:** execution of a selected through pass into a feasible moving-receiver corridor.
- **Observations:** release velocity/vector/trajectory; corridor deviation; lateral/longitudinal arrival error; arrival-time offset to receiver's feasible control window.
- **Window/opportunity:** release through receiver opportunity, interception, out-of-play or fixed resolution horizon. Target corridor must be declared before outcome; feasible corridor must exist at release.
- **Controls/exclusions:** passer/receiver/defender states, receiver run timing, line height, corridor width, distance, foot, ball state, pressure, assistance and latency. Separate no option, no attempt, blocked release, receiver did not run, unrelated deflection and tracking failure.
- **Fixtures:** same target with varied release timing; correct lane/wrong pace; accurate pass into closed corridor; no feasible option.
- **Boundary:** separate pass execution from ATTACK_04 run timing and defender access. Interception alone is not proof of inaccurate execution.

### 3.6 ATTR_TECH_09 — Tạt bóng
- **Construct:** execution of a cross toward a declared target/contest corridor.
- **Observations:** landing-point error; trajectory/height/pace/curve descriptors; spin where reliable; arrival-time compatibility; target-corridor entry.
- **Window/opportunity:** release through landing, first contest/contact, interception or fixed delivery horizon. Stratify open-play cross, set piece, cut-back/low cross and other versioned delivery families.
- **Controls/exclusions:** release location/angle, foot, speed, spin, target movement, defender/keeper state, pressure, surface/weather and physics version. Separate no target, blocked before release, no feasible corridor, deliberate recycle and tracking failure.
- **Fixtures:** same target with varied height/pace/curve; accurate delivery with impossible receiver run; poor delivery despite valid target; blocked lane.
- **Boundary:** do not attribute receiver/header execution, aerial duel, keeper action or contest outcome to crossing execution.

### 3.7 ATTR_TECH_11 — Dứt điểm
- **Construct:** execution quality after a shot is selected and initiated; distinct from shot choice/chance quality.
- **Observations:** strike/contact-state category; release speed and trajectory at defined planes; direction/target-plane error only where target is declared before outcome.
- **Window/opportunity:** pre-contact through target-plane crossing, keeper contact, block or resolution horizon. Separate valid strike, block-before-contact, deflection and non-shot pass/cross.
- **Two evidence modes:** controlled tests may use a predeclared target region; ordinary match telemetry must not infer hidden target intent from goal/save result. Store target-intent as unavailable unless explicitly recorded.
- **Controls:** ball state, distance/angle, body pose, body part, pressure/contact, surface, shot type, assistance, keeper state and target declaration.
- **Fixtures:** accurate shot saved; inaccurate shot scores; varied pressure; blocked before contact; unknown target.
- **Boundary:** goals/saves are outcomes, not direct execution labels. Separate selection, defender block and goalkeeper response.

### 3.8 ATTR_BALL_03 — Che chắn bóng
- **Construct:** maintain possession/control by positioning body and ball to resist an eligible opponent challenge.
- **Observations:** ball-body-opponent geometry; time under eligible pressure; control retention; opponent access/reach; shielding outcome taxonomy.
- **Window/opportunity:** pressure onset when opponent is within a versioned challenge envelope and has a feasible access path, through pressure exit, release, foul or loss.
- **Controls/exclusions:** opponent reach/speed/strength/orientation, pressure sector/intensity, ball position, body pose, player balance/strength, surface, support and referee/foul state. Exclude no genuine pressure, deliberate release, unrelated collision and invalid tracking.
- **Fixtures:** possession retained under matched pressure; ball close but exposed; opponent unable to challenge; deliberate pass; stronger/weaker opponent matched.
- **Boundary:** distinguish TECH_03 close control, TECH_04 take-on, and physical strength/balance. Proximity alone is not shielding quality.

### 3.9 ATTR_PHY_03 — Nhanh nhẹn
- **Construct:** controlled deceleration, direction change, re-acceleration and stabilization.
- **Observations:** course completion time; route deviation; exit velocity; stabilization time/error under a preregistered observable criterion.
- **Protocol strata:** preplanned 45°/90°/180° tasks and reactive-cue tasks must remain separate; cue-to-movement latency is not pooled into preplanned motor execution.
- **Window/opportunity:** target approach-speed band through turn and stabilization; valid trials only.
- **Controls/exclusions:** approach speed, angle, side/foot, body orientation, route, surface, footwear, fatigue, ball condition, cue visibility/timing and tracking rate. Exclude invalid start speed, missed cue, unrelated slip, insufficient tracking and abort.
- **Fixtures:** fast/inaccurate vs slower/accurate; left/right; preplanned/reactive; invalid start speed.
- **Boundary:** separate initial acceleration PHY_01, maximum velocity PHY_02 and cognition/reaction latency.

### 3.10 ATTR_ATTACK_01 — Chọn vị trí tấn công
- **Construct:** tactical quality of occupied position at a defined attacking snapshot, conditional on role/instruction.
- **Observations:** deviation from preregistered role/phase target region; support-angle geometry; passing-lane availability; spacing/interference annotation.
- **Window/opportunity:** predefined phase/decision snapshots where the player has a positioning responsibility and feasible alternatives; do not sample every frame as independent.
- **Controls/exclusions:** role, formation, instruction, phase, ball location, teammate/opponent shape, score/time context and feasible choices. Exclude fixed set-piece position, no choice, transition freeze, occlusion and ambiguous instruction.
- **Fixtures:** same final position via different paths; correct zone but blocked lane; useful support without receiving; role changes.
- **Boundary:** position state, not path (ATTACK_02), run timing (ATTACK_04), space exploitation (ATTACK_05) or pass/goal outcome.

### 3.11 ATTR_ATTACK_02 — Di chuyển không bóng
- **Construct:** purposeful off-ball movement or hold action supporting the carrier, stretching/pinning defenders, creating options or preserving structure.
- **Observations:** path/trajectory descriptors; viable passing-lane/support-option change; useful support duration; defender displacement and space creation only with versioned attribution; structural interference/negative utility rubric.
- **Window/opportunity:** relevant off-ball tactical window through action completion, closure, possession change or censoring horizon. Stationary support can be valid.
- **Controls/exclusions:** role, instruction, ball-carrier state, teammate/opponent locations and velocities, defensive shape, available space, phase and fatigue. Exclude forced displacement, possession by evaluated player, fixed set-piece role, no feasible choice and tracking failure.
- **Attribution:** team space creation is not automatically an individual outcome. Use a versioned annotation rubric or controlled/matched counterfactual; prevent duplicate credit to multiple runners.
- **Fixtures:** short run opens lane vs long run adds nothing; decoy pins defender; run causes interference; stationary support; same path under different structure.
- **Boundary:** separate ATTACK_01 position, ATTACK_04 specific run synchronization and ATTACK_05 space-window recognition/exploitation.

### 3.12 ATTR_ATTACK_05 — Khai thác khoảng trống
- **Construct:** recognize an actionable space window and select a feasible action before closure; physical execution/arrival is recorded separately.
- **Observations:** actor-visible window onset/closure; detection/decision timestamp; feasible action set; selected-action feasibility; corridor entry and arrival error as downstream execution descriptors.
- **Window/opportunity:** window must be visible to actor, reachable in principle and tactically usable; record onset, closure and actor observation envelope independently.
- **Controls/exclusions:** occlusion, orientation, role/instruction, ball/teammate positions, defender motion, corridor size/lifetime, actor speed and available actions. Exclude hidden/unreachable space, already occupied corridor, no feasible option and invalid tracking.
- **Attribution:** do not infer recognition from eventual goal/pass; a valid tactical decision not to enter must not be labelled a failure.
- **Fixtures:** recognize but decline for valid reason; late commitment; correct choice but insufficient speed; fast arrival into invalid space; occluded gap.
- **Boundary:** separate ATTACK_01 endpoint position, ATTACK_02 general movement utility, ATTACK_04 run timing and mental/cognitive component constructs. No hindsight labels.

### 3.13 ATTR_DEF_01 — Nhận thức phòng ngự
- **Construct:** detect and identify relevant attacking cues/threats from information available to the defending actor at the time.
- **Observations:** cue-onset-to-detection latency; threat-category accuracy; missed-threat and false-alarm counts/rates; confidence calibration only if confidence is emitted before outcome.
- **Window/opportunity:** actor-visible cue onset through detection/identification or timeout. Eligible cue requires versioned ground truth and visibility/occlusion annotation.
- **Controls/exclusions:** view angle, occlusion, salience, distance, threat speed, competing cues, orientation, role, instruction and perception update rate. Exclude unavailable/ambiguous cues and telemetry failure.
- **Fixtures:** visible late-detected runner; occluded runner; false alarm; competing simultaneous cues; delayed cue.
- **Boundary:** not future prediction, spatial-map quality, marking decision or interception/tackle execution. Never use omniscient state as actor-visible truth.

### 3.14 ATTR_GK_03 — Bắt bóng
- **Construct:** goalkeeper's catch execution/handling for an incoming ball inside a preregistered catchable envelope; catch-vs-punch decision and reaching the ball are separate.
- **Observations:** secure/controlled catch, parry, spill, drop, miss taxonomy; post-contact rebound distance/speed; retention duration.
- **Window/opportunity:** first valid contact with catch-eligible ball through secure control/spill/drop or fixed resolution horizon. Define catchable envelope from incoming trajectory/task conditions independently of outcome and keeper's observed success.
- **Controls/exclusions:** incoming speed/height/spin/trajectory, keeper starting position/momentum, traffic/occlusion, hand/body availability, surface/weather, gloves/contact model and physics version. Separate punch-appropriate, non-catchable, ambiguous, blocked line of sight and interference.
- **Fixtures:** catchable clean catch; catchable spill; non-catchable correctly parried; punch-appropriate ball; ambiguous envelope; traffic variant.
- **Boundary:** do not score a correct punch/parry as failed catch. Separate reaction, reach/dive, command/claim decision and aerial control.

## 4. Cross-contract ownership map

| Boundary | Required attribution |
|---|---|
| TECH_02 / BALL_01 | Shared unresolved first-touch construct track under DEC-027; no independent score or duplicate credit |
| BALL_02 vs first-touch | Intentional exit-direction usefulness remains a neighboring construct; no implicit reallocation |
| TECH_03 / TECH_04 / BALL_03 | Multi-touch close control vs attempted take-on vs possession shielding under pressure |
| TECH_08 / ATTACK_04 | Pass delivery execution vs receiver run timing |
| TECH_09 / receiver/keeper | Delivery geometry vs contest/heading/keeper outcome |
| TECH_11 / goalkeeper/defender | Shot execution vs keeper response and block |
| PHY_03 / PHY_01 / PHY_02 | Change-of-direction vs initial acceleration vs maximum straight-line velocity |
| ATTACK_01 / ATTACK_02 / ATTACK_04 / ATTACK_05 | Occupied position vs off-ball movement utility vs specific run timing vs space recognition/exploitation |
| DEF_01 / cognitive perception | Domain-specific cue acquisition; discriminant evidence required before separate scoring |
| GK_03 / GK_01 / GK_02 / GK_05 | Handling after contact vs reaction vs reach/dive vs pre-shot anticipation |

This is a proposed measurement-attribution map, not an approved taxonomy or merge/split decision.

## 5. Promotion gates

Before any contract is promoted or a formal measure ID/validator is created:
1. Approve source-to-construct crosswalk and event schema.
2. Freeze event boundaries, units, timestamp source/precision and opportunity/exclusion taxonomy.
3. Build positive, negative, boundary, confound, missingness, occlusion, censoring and duplicate-event fixtures.
4. Test tracking dropout, invalid inputs, no-opportunity and uncertainty behavior.
5. Evaluate inter-rater reliability for annotations and test-retest reliability for controlled tasks.
6. Conduct discriminant and incremental validity/ablation against neighboring attributes.
7. Review raw-measure direction separately from any future score transformation.
8. Obtain domain/measurement approval and record it before workbook/source promotion.

## 6. Workbook and source handling

- No workbook cells or source definitions were changed by DOC-061.
- DOC-056 remains the record of approved PHY_02 and ATTACK_04 corrections for V2.2.
- V2.2 workbook binary was not available for independent inspection during this cycle; do not claim that DOC-061 revalidated it.
- Do not create V2.3 until the V2.2 binary is available and a source-to-candidate change manifest is reviewed.
- No formal measure IDs, thresholds, normalized scores, 0–99 anchors, OVR/G10 changes, production schema or runtime binding are approved.

## 7. Next action

Create DOC-062 fixture specification for all 14 attributes. Include expected classification/state, not fabricated numeric thresholds. Keep TECH_02/BALL_01 fixtures on a shared research event model with duplicate scoring disabled. DOC-062 must remain a test-design proposal until domain/measurement review.
