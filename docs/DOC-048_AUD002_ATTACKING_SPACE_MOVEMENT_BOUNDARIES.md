# DOC-048 — AUD-002 OVL-013 Attacking Space and Movement Boundaries

- **Document ID:** DOC-048
- **Version:** 0.1.0
- **Date:** 2026-12-22
- **Status:** DOMAIN-REVIEW CANDIDATE — NO COMPONENT OR MEASURE APPROVAL
- **Source basis:** AUD-002 V2.1 workbook sheets 04, 21, 27, 36 and 37; DOC-035; overlap ledger OVL-013.
- **Related cluster:** OVL-013 — ATTR_ATTACK_01 (Chọn vị trí tấn công), ATTR_ATTACK_02 (Di chuyển không bóng), ATTR_ATTACK_03 (Di chuyển trong vòng cấm), ATTR_ATTACK_04 (Canh thời điểm chạy chỗ), ATTR_ATTACK_05 (Khai thác khoảng trống).

## 1. Purpose and source intent

The five attributes describe related but non-identical parts of off-ball attacking behavior. They must not collapse into distance covered, number of runs, touches, receptions, shots or goals. Each attribute needs a distinct decision/behavior window and a defensible opportunity denominator.

Source definitions establish:
- **ATTACK_01 — Chọn vị trí tấn công:** quality of the position occupied at a time or over a phase, judged by passing angle, support distance, ability to create/retain advantage and avoiding interference with teammates. It does not measure the movement used to get there, run initiation timing or gap recognition.
- **ATTACK_02 — Di chuyển không bóng:** purposeful movement trajectory while not possessing the ball to support the carrier, stretch/pin opponents, create a passing lane or preserve attacking structure. Distance run is telemetry only; movement volume without value is not rewarded.
- **ATTACK_03 — Di chuyển trong vòng cấm:** specialized movement and position adjustment inside the attacking penalty area to create a receiving angle, occupy dangerous zones, evade marking or prepare for second balls. It is not finishing quality.
- **ATTACK_04 — Canh thời điểm chạy chỗ:** timing of initiating, accelerating or changing direction into a receiving lane/zone relative to passer/ball readiness, while avoiding offside and defensive anticipation. It is not sprint speed.
- **ATTACK_05 — Khai thác khoảng trống:** detect a usable space and convert that recognition into a suitable movement/occupation choice before the window closes. It is distinct from general spatial representation, general off-ball movement, position quality and run timing.

All five remain BASELINE_ABILITY. Workbook mapping to PlayerSeasonProfile → PlayerAttributeValue and proposed subsystem input is not runtime authorization.

## 2. Candidate construct boundaries

| Attribute | Candidate construct question | Observable evidence candidate | Boundary to preserve |
|---|---|---|---|
| ATTR_ATTACK_01 — Chọn vị trí tấn công | At this moment/phase, how valuable is the position occupied relative to role, ball, teammates and defensive shape? | Support angle, passing-lane value, support distance, occupation of useful zone, spacing and interference cost | Position quality at a snapshot/phase; not the path taken, run start time or gap-detection process |
| ATTR_ATTACK_02 — Di chuyển không bóng | While off-ball, does the player's movement trajectory serve a valid team/individual attacking purpose? | Trajectory utility, lane creation, opponent displacement/pinning, support availability, width/depth and structure preservation | Movement path and purpose across a window; not endpoint position alone, a specific run trigger or space recognition by itself |
| ATTR_ATTACK_03 — Di chuyển trong vòng cấm | Given a box-entry/cross/cutback/rebound phase, does the player adjust path and zone to create a viable receiving or second-ball opportunity? | Near/far-post occupation, penalty-spot/late-arrival lane, separation from marker, rebound coverage, receiving-angle availability | Box-specific movement under ball delivery and defender geometry; not general off-ball movement outside box or shot execution |
| ATTR_ATTACK_04 — Canh thời điểm chạy chỗ | When should the player initiate/accelerate/alter a run relative to passer readiness, ball state, defensive line and offside line? | Start-time error versus valid window, onside margin at pass release, synchronization with passer, arrival-time compatibility | Temporal coordination of a defined run; not top speed, initial static position or gap recognition |
| ATTR_ATTACK_05 — Khai thác khoảng trống | Which available space is usable now, and what occupation/movement action converts it into an advantage? | Space candidate detection, utility/availability estimate, selection and commitment before window closure | Space recognition plus exploitation choice; not general spatial awareness, raw movement volume or the eventual pass/goal |

## 3. Ownership model: separate recognition, choice, movement, timing and endpoint

The following decomposition is a measurement ownership aid, not a rigid serial AI architecture:

1. **Opportunity generation:** the game state creates a candidate lane/zone based on ball, teammate, opponent and tactical context. This is scenario ground truth, not a player attribute.
2. **Space recognition — ATTACK_05:** identify which candidate zone is available/usable, considering closure time, opponent reach, pass access and role.
3. **Position choice — ATTACK_01:** evaluate the quality of the position to occupy relative to the current phase and role. A good endpoint can exist without a long run.
4. **Movement policy — ATTACK_02:** select and execute a useful off-ball path over the phase, including support, width, depth, decoy and structure-preserving movement.
5. **Box specialization — ATTACK_03:** when the relevant opportunity is inside the attacking penalty area, evaluate the specialized path/zone choice for delivery, cutback, central combination or rebound.
6. **Run synchronization — ATTACK_04:** for a defined timed run, select start/acceleration/change-direction time relative to passer readiness and defensive line.
7. **Outcome and teammate interaction:** pass quality, teammate choice, defender error, interception, reception, shot and goal are outcomes/context variables. They are not direct substitutes for the five attributes.

The processes can interact and update continuously. Do not force every attacking movement into all five attributes. Score only constructs with a valid opportunity and observable evidence.

## 4. Pairwise separation tests

| Pair / boundary | Controlled contrast | Evidence needed |
|---|---|---|
| ATTACK_01 vs ATTACK_02 | Place the player at the same final position via different paths, then compare stationary occupation with trajectory utility | Position value remains stable when path differs; movement value responds to path purpose, not endpoint alone |
| ATTACK_01 vs ATTACK_05 | Present multiple candidate spaces; separately test recognition/selection of usable gap and evaluate the value of the final occupied position | Space detection/selection and endpoint value have distinct labels and error sources |
| ATTACK_02 vs ATTACK_04 | Use movement paths with identical distance/endpoint but vary run initiation relative to passer readiness; also use untimed support/decoy movement | General path utility must be separable from timing error of a defined run |
| ATTACK_02 vs ATTACK_03 | Replay equivalent support/decoy movements in open field and inside box under delivery/rebound tasks | Box-specific movement signal must add value beyond general off-ball movement |
| ATTACK_03 vs ATTACK_04 | Hold run timing constant while varying box lane/zone choice; then hold lane constant and vary initiation time | Box occupation/path quality must be separable from synchronization with pass release |
| ATTACK_04 vs ATTACK_05 | Provide a known open lane in timing trials; in separate trials vary which lane becomes available and its closure time | Run timing can be tested without gap recognition; gap exploitation can be tested without rewarding raw timing alone |
| ATTACK_05 vs MENTAL_06 | Compare general relative-space estimation in static scenes with attacking-specific recognition/commitment under changing defensive shape | Domain-specific attacking exploitation must show incremental value beyond general spatial representation |
| ATTACK_05 vs MENTAL_02 / MENTAL_03 | Separate next-state forecasts and generic option selection from identifying and exploiting an attacking gap | Avoid duplicate prediction/decision scores unless domain-specific signal is demonstrated |
| ATTACK_01/02 vs ATTACK_07 / team coordination | Hold teammates' movement constant, then vary coordinated rotations/overlaps | Individual position/movement value must not absorb teammate coordination or collective pattern execution |

## 5. Candidate scenario battery

### A. Position quality — ATTACK_01
- Use frozen snapshots and short stable phases with the same ball carrier, role, teammates and defensive structure.
- Vary candidate positions: support angle, distance, passing lane, width/depth, occupation of a useful zone and risk of blocking a teammate's lane.
- Establish role- and instruction-specific reference rankings before evaluating the player.
- Include multiple equivalent positions where appropriate; do not force one exact coordinate as the only correct answer.
- Measure position value at sampled timestamps and across a phase; separate ability to reach that position.
- Do not use receptions, touches or goals as the position score.

### B. General off-ball movement — ATTACK_02
- Present the same possession structure with choices such as hold, short support, width/depth run, decoy run, pin a defender, rotate or preserve spacing.
- Evaluate full trajectories over a defined window: lane creation, opponent displacement, passing options, support distance and structural cost.
- Include movement that covers large distance but creates no advantage, and low-distance movement that creates a valuable lane.
- Include valid hold/hold-position cases; standing still can be correct when movement would collapse spacing or obstruct a teammate.
- Condition on role, tactical instruction, teammate movement and opponent response.
- Record path utility and counterfactual effect, not only meters run.

### C. Penalty-area movement — ATTACK_03
- Create cross, cutback, low delivery, central combination, blocked-shot rebound and second-ball scenarios.
- Vary near post, far post, penalty spot, edge-of-box late arrival, blind-side separation and rebound zone.
- Control ball trajectory, delivery timing, defender orientation and marking scheme.
- Evaluate whether the path creates a viable receiving/second-ball opportunity and avoids occupying a teammate's target lane.
- Separate movement before reception from first touch, shot selection and finishing execution.
- Include no-entry/hold-edge cases when the box is crowded or the role requires rest defence.

### D. Run timing — ATTACK_04
- Replay the same run lane and target with controlled passer readiness, ball contact/release time, defensive line movement and offside line.
- Vary initiation, acceleration and direction-change timestamps.
- Define the valid timing window using pass feasibility, onside status, defender response and arrival compatibility.
- Record run-start error, onside margin at the legally relevant moment, synchronization and whether the window was missed.
- Vary pass delay/early release and include aborted-pass cases.
- Hold sprint speed and physical acceleration constant in timing-isolation tests; score physical capacity separately.
- Do not treat a failed pass as proof of poor run timing if the runner's timing was valid.

### E. Space exploitation — ATTACK_05
- Present controlled gaps between defensive lines, behind the back line, wide channels and half-spaces; vary gap width, depth, closure speed, ball access and defender cover.
- Ask which space is usable now and what action exploits it: occupy, run through, receive between lines, drag a defender or deliberately leave it for a teammate.
- Include false gaps, baited pressing traps, spaces that are visible but not reachable, and spaces that close before arrival.
- Record detection/selection timestamp, chosen space, estimated availability, commitment and realized occupation.
- Separate failure to detect from correct detection followed by poor timing, slow physical arrival or inaccurate pass.
- Include multiple-valid-space cases and role-dependent alternatives.

## 6. Coordination, overlap and anti-herding controls

- **One opportunity, one primary owner:** define which player/role is expected to attack each lane; avoid rewarding every teammate for entering the same gap.
- **Spacing and collision costs:** measure whether movement blocks a teammate, duplicates a run, collapses width/depth or leaves required support/rest-defence zones empty.
- **Complementary movement:** include decoy, pinning, underlap, overlap, third-man run, late arrival and hold actions as distinct tactical options, not all as "run into space."
- **Opponent response:** a successful decoy may create space for a teammate without the runner receiving the ball. Track counterfactual defender displacement and teammate opportunity, not only personal touches.
- **Shared outcomes:** a single passing lane or chance creation event must not be counted as full credit for several players without an attribution model.
- **Tactical role:** striker, winger, attacking midfielder, fullback and deeper midfielder have different movement responsibilities; compare like roles and instructions.
- **Team instruction quality:** separate poor or contradictory coach/system instructions from an individual's execution.
- **Physical feasibility:** adjust for speed, acceleration, stamina, agility and current fatigue; do not attribute an inability to arrive physically to cognitive space recognition.
- **Ball-carrier compatibility:** a lane is only useful if the carrier can see, reach and deliver into it within the valid time window.
- **Offside law/state:** use the actual legal reference event and defensive-line state; do not score runs from an incorrect or stale offside snapshot.

## 7. Candidate review posture

| Attribute | Provisional posture | Reason |
|---|---|---|
| ATTR_ATTACK_01 | KEEP DISTINCT — pending evidence | Position value at snapshot/phase |
| ATTR_ATTACK_02 | KEEP DISTINCT — pending evidence | General off-ball path utility |
| ATTR_ATTACK_03 | KEEP DISTINCT — pending evidence | Specialized penalty-area movement |
| ATTR_ATTACK_04 | KEEP DISTINCT — pending evidence | Run timing and passer/line synchronization |
| ATTR_ATTACK_05 | KEEP DISTINCT — pending evidence | Attacking-specific gap recognition and exploitation |

All five are recorded as BASELINE_ABILITY in the source. This review does not establish discriminant validity or authorize a merge. Their subsystem trace rows are proposed read-only inputs only; no runtime binding is approved.

## 8. Open domain-review questions

1. Which tactical role taxonomy and instruction set should define the reference position/movement quality for each position?
2. Should ATTACK_03 be treated as a specialization profile of ATTACK_02 for sparse data, while retaining a separate construct only when enough penalty-area opportunities exist? No data-class change is proposed.
3. For ATTACK_05, should the construct explicitly include recognition plus exploitation choice, or should future governance split these only if evidence supports it?
4. What counterfactual attribution method is acceptable when a decoy run creates a teammate's chance without the runner touching the ball?
5. How should multiple simultaneously valid spaces be represented: ranked alternatives, probability distribution or set-valued labels?
6. Which exact timestamp defines passer readiness and the legally relevant offside comparison for ATTACK_04 in the simulation event model?
7. How should the system handle correct movement that fails because of poor pass execution, teammate choice or opponent randomness?
8. What minimum role-stratified opportunity count is required before producing a season estimate for ATTACK_03 or ATTACK_05?

## 9. Explicit non-decisions

This document does not change the 88-attribute dictionary, merge/remove/rename attributes, change data classes, mint measure IDs, assign units, set thresholds or 0–99 anchors, approve scoring equations, authorize OVR weights, enable runtime/gameplay binding, authorize production persistence, or claim empirical validity. All five attributes remain BASELINE_ABILITY as recorded in the workbook. Boundaries remain candidates pending domain review, validator fixtures, reliability/validity evidence and separate approval.

## 10. Next review gate

1. Confirm role/instruction ownership and opportunity classes for each attacking movement construct.
2. Approve attribution rules for decoy/pinning/teammate-created advantage and simultaneous gap options.
3. Define passer-readiness, run-start and offside event timestamps for ATTACK_04.
4. Build fixtures for good/bad endpoint positions, useful/useless movement, box movement, valid/invalid run timing, reachable/unreachable gaps and multiple-valid-space choices.
5. Add ablation/discriminant checks against MENTAL_02/03/06, ATTACK_07 and physical attributes.
6. Only after approval, define measurement contracts with event windows, units, opportunity denominators, uncertainty, role controls, physical confounds and provenance.
7. Preserve all gates: no empirical claims, no OVR weighting and no runtime/gameplay binding.
