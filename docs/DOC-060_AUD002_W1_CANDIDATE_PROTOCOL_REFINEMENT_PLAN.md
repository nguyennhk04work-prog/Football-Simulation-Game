# DOC-060 — AUD-002 W1 Candidate Protocol Refinement Plan

- **Document ID:** DOC-060
- **Version:** 0.1.0
- **Date:** 2026-12-22
- **Status:** REFINEMENT PROPOSAL — NOT APPROVED MEASUREMENT CONTRACTS
- **Parent:** DOC-052, DOC-053, DOC-057, DOC-058, DOC-059
- **Governance decision:** DEC-027 (Option C) governs TECH_02/BALL_01 and overrides any implication in candidate text that these already have distinct score ownership.

## 1. Purpose and boundary

This document translates DOC-058 findings into a concrete revision checklist for the remaining W1 candidate protocols. It does not change source definitions, attribute IDs, taxonomy, data classes, workbook cells, score direction, measure IDs, validators or gameplay consumers.

The following remain mandatory:
- Preserve source definitions and distinguish observed raw events from inferred intent and normalized ability.
- Define opportunity independently of success; publish numerator, denominator, exclusions and censoring for every rate.
- Use actor-visible information for perception/decision labels; never use future outcomes as labels for earlier cognition.
- Keep individual contribution separate from collective outcome.
- Record method/protocol/annotation version, context, timestamp quality and uncertainty.
- No opportunity or invalid telemetry is NOT_ASSESSED/INVALID, not zero or failure.

## 2. Priority 0 — DEC-027 first-touch hold

**ATTR_TECH_02 and ATTR_BALL_01:** preserve both source rows unchanged and record unresolved overlap. Do not implement separate normalized scores, validators that imply discriminant validity, OVR contributions or runtime modifiers. Controlled telemetry/research may be collected only with a shared event model and no duplicate ability credit. ATTR_BALL_02 remains a neighboring construct; no boundary is assumed until pairwise review.

Required evidence before reopening: matched controlled receptions, independently observable event variables, discriminant validity, incremental validity/ablation and domain review. Any later split/merge/reclassification requires a new owner decision and change record.

## 3. Priority 1 — Material operational gaps

### 3.1 ATTR_TECH_08 — Through-ball execution
**Risk:** pass execution can be confounded with receiver run timing/speed and defender access.

**Revision requirements**
- Define release event and ball state at release: initial velocity vector, elevation, spin/curve where supported, and release position.
- Define arrival corridor and compatible time window from a target declared before outcome; separately store receiver trajectory and defender state.
- Partition controllable passer execution variables from receiver-run compatibility and defensive interception.
- Eligibility must not require the pass to succeed or receiver to reach the ball.
- Fixtures: same pass with varied receiver runs; same run with varied pass release; defender interception without execution error; overhit/underhit deliveries.

### 3.2 ATTR_TECH_09 — Crossing
**Risk:** delivery quality is confounded with target choice, receiver quality, contest and goalkeeper response.

**Revision requirements**
- Stratify delivery family: open-play cross, set-piece delivery, cut-back/low cross and other explicitly versioned types.
- Record release point, velocity/vector, height, curve/spin if valid, and target/arrival corridor fixed before result.
- Separate delivery geometry from contest access, receiver movement and keeper action.
- Define eligible crossing opportunity independently of completed reception or shot.
- Fixtures: same delivery with different receiver/defender outcomes; accurate uncontested delivery; accurate delivery defended; poor trajectory despite a goal.

### 3.3 ATTR_TECH_11 — Finishing
**Risk:** intended target is usually latent in ordinary match telemetry; goal/save outcome confounds execution with shot choice, block and goalkeeper response.

**Revision requirements**
- Controlled task: require predeclared target region and record strike contact/release state and trajectory error.
- Match observation: use only directly observable release/trajectory variables; mark target-intent metrics unavailable unless explicit intent telemetry exists.
- Separate shot selection/decision, shot execution, defender block and goalkeeper response.
- Define shot event, deflection handling, blocked-before-release and own-goal/deflected-shot classification.
- Fixtures: same release state with varied keeper response; good execution saved; poor execution scores; blocked shot; unknown target intent.

### 3.4 ATTR_ATTACK_02 — Off-ball movement
**Risk:** opened space and defender displacement are collective outcomes; attribution to a single runner is not automatic.

**Revision requirements**
- Separate individual movement descriptors (path, timing, speed, support angle, occupancy) from tactical value annotations.
- Define annotation rubric for decoy/pinning, support, line-breaking, outlet creation and structure preservation.
- If claiming individual causal contribution to space creation, use controlled replay/matched counterfactual or an explicit attribution method with uncertainty.
- Prevent double-credit to multiple players for the same space/outcome without allocation rules.
- Fixtures: useful decoy with no pass; teammate benefits from runner; identical path with different team structure; movement that opens space but breaks defensive balance.

### 3.5 ATTR_ATTACK_05 — Exploiting space
**Risk:** current candidate emphasizes recognition/commitment but under-specifies subsequent movement and occupation quality.

**Revision requirements**
- Separate stages: actor-visible cue/space availability; recognition/selection evidence; movement initiation; path/corridor entry; occupation before closure.
- Define feasible action set from information available to the player at the decision time.
- Keep final position quality (ATTACK_01), general off-ball movement utility (ATTACK_02) and run synchronization (ATTACK_04) as separate neighboring constructs.
- Do not use eventual pass completion, goal or defensive collapse as the sole label.
- Fixtures: recognize but decline for a valid tactical reason; recognize and move too late; occupy useful space without receiving; space unavailable due to occlusion.

### 3.6 ATTR_GK_03 — Catching / handling
**Risk:** catchability criteria can become circular if based on keeper capability or eventual catch result; catch-vs-punch decision is distinct.

**Revision requirements**
- Define a versioned ball/task envelope from incoming trajectory, speed, height, spin, traffic and legal reach assumptions independent of outcome.
- Classify opportunities: catch-eligible, punch-appropriate, non-catchable, ambiguous; do not mix categories in a catch-success denominator.
- Record initial keeper position, movement state, traffic/occlusion and confidence in envelope classification.
- Evaluate handling only conditional on eligible catch attempts; record spills, parries, drops and secure catches separately.
- Fixtures: catchable ball spilled; non-catchable ball not caught; punch-appropriate ball punched safely; catchable ball caught under traffic; ambiguous trajectory.

## 4. Priority 2 — Protocol details to tighten

### 4.1 ATTR_TECH_03 — Close control
- Define the playable envelope relative to player pose, velocity, ball velocity and intended movement corridor; version its geometry.
- Report ball-player distance distribution and time outside envelope, but do not treat proximity alone as control quality.
- Separate deliberate pass/release, opponent tackle, tracking loss and genuine uncontrolled loss.
- Define sequence start/end and censoring horizon; avoid counting multiple touches from one possession as independent opportunities without clustering.

### 4.2 ATTR_PHY_03 — Agility
- Specify separate preplanned change-of-direction and reactive trials.
- Define stabilization observables and tolerance/horizon before testing (for example, velocity/pose entering a preregistered band for a fixed interval); values remain protocol-specific, not universal thresholds.
- Report change-of-direction time/path error separately from cue reaction latency.
- Control approach speed, angle, surface, footwear, fatigue, direction and tracking rate.

### 4.3 ATTR_DEF_01 — Defensive awareness
- Version the cue taxonomy and threat labels; annotate only information available to the actor.
- Define cue onset, visibility/occlusion, detection evidence and false-alarm opportunities.
- Distinguish detection latency from decision quality and movement execution.
- Do not label a cue as threatening solely because it later produced a shot/goal.

## 5. Validation and implementation gates

Before any formal measure ID or validator is created for these contracts:
1. Approve the construct-to-source-definition crosswalk.
2. Freeze event schema, unit, timestamp source, event boundaries and opportunity/exclusion taxonomy.
3. Build positive, negative, boundary and confound fixtures for each protocol.
4. Test missingness, censoring, duplicate events, tracking dropout and no-opportunity behavior.
5. Review inter-rater reliability for annotated labels and test-retest reliability for controlled tasks.
6. Run discriminant/incremental validity and ablation against neighboring attributes.
7. Confirm raw-measure direction and any later score transformation separately.
8. Obtain domain/measurement approval and record it in the decision register before source/workbook promotion.

A software validator can check structural correctness and fixture behavior; it cannot establish scientific validity by itself.

## 6. Source and workbook handling

- V2.1 remains the binary workbook inspected directly for this review.
- DOC-056 records the approved V2.2 correction intent for PHY_02 and ATTACK_04; the V2.2 binary was not available for independent inspection in this work cycle.
- Do not generate or edit V2.3 until the V2.2 binary is attached/available and a source-to-candidate change manifest has been reviewed.
- No changes are made to workbook, source attribute definitions, data classes, score direction, formal IDs or runtime consumers by DOC-060.

## 7. Recommended next action

Revise DOC-057 as DOC-061 candidate version, incorporating DOC-058, DEC-027 and this checklist. Keep all contracts in candidate status. After that, create test-fixture specifications for the non-blocked attributes; keep TECH_02/BALL_01 in a shared unresolved research track.
