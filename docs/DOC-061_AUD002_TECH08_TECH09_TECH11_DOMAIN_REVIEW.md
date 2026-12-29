# DOC-061 — Domain Review of DOC-060: TECH_08 / TECH_09 / TECH_11

- **Document ID:** DOC-061
- **Version:** 0.1.0
- **Date:** 2026-12-29
- **Status:** PROPOSED REVIEW FINDINGS — DOMAIN OWNER REVIEW REQUIRED — NOT APPROVED
- **Parent:** DOC-057, DOC-058, DOC-059, DOC-060
- **Canonical baseline:** GitHub branch `docs/project-control-master-handoff-20261226`

## 1. Authority and scope

This is a separate review artifact, not a replacement for DOC-057 or DOC-060. GitHub-tracked source records remain authoritative. This review covers only three DOC-060 candidates: ATTR_TECH_08 (Through-pass), ATTR_TECH_09 (Crossing), and ATTR_TECH_11 (Finishing).

DOC-058 classifies all three as material operational gaps. Its findings remain active. No source definition, attribute ID, taxonomy, registry, workbook, schema, validator, scoring formula, OVR/G10 or runtime binding is changed or approved here.

## 2. Shared acceptance rules

For all three attributes:
- Define the independent unit as one eligible execution attempt, not each telemetry frame.
- Freeze event onset/end, censoring and attribution rules before inspecting outcomes.
- Define opportunity eligibility without using pass completion, cross success, goal or save.
- Keep raw release/contact observations separate from intended target, inferred intent, teammate execution, defender/keeper intervention and team outcome.
- Record coordinate frame, units, timestamp precision, tracking validity, uncertainty, missingness, simulation/physics version and relevant assistance/latency.
- A missing target/intent annotation means target error is NOT_ASSESSED; invalid tracking is INVALID_DATA; neither is zero or failure.
- Controlled tests with predeclared ground truth and ordinary match telemetry are distinct evidence channels and must not be pooled without a validated bridge.
- Positive, negative, boundary and confound fixtures are required before validator design. Reliability and construct validity remain separate empirical gates.

## 3. ATTR_TECH_08 — Through-pass

### Retain from DOC-060
One attempted through-pass is the unit. Preserve release position, initial velocity vector and trajectory as passer-controlled observations. Keep receiver control-window compatibility and defender interception geometry conditional and separate. An interception is not automatically a passer execution failure.

### Review findings / required amendments
1. **Separate execution from compatibility explicitly.** Report at least two evidence groups: (a) release execution (speed/vector/trajectory, with height/spin when observable); (b) arrival compatibility conditional on receiver's feasible control window and defender state. Do not collapse these into one unqualified pass-quality score.
2. **Make target provenance auditable.** A target corridor must be declared before release in controlled trials, or supplied by a versioned independent annotation with annotator confidence and adjudication. If neither exists, omit target-corridor error and retain only observable release telemetry.
3. **Define the receiver window without hindsight.** Specify the receiver's reachable/control envelope and its time interval from state available at release. Do not define it using eventual reception, possession retention or successful attack.
4. **Disaggregate outcomes.** Distinguish receiver not running, corridor closed at release, defender interception, ball deflection, out-of-play, receiver unable to control and censored/invalid tracking. These are contextual outcomes, not interchangeable pass-execution errors.
5. **Control and stratify** pass distance/angle, release foot, ball state, pressure, receiver and defender motion, line height, assistance/latency and physics version. State which are stratification variables versus covariates.

### Required fixtures
- Identical release under different receiver runs.
- Same receiver window with varied release speed/vector.
- A geometrically accurate release intercepted because defender state differs.
- No feasible receiver corridor at release.
- Missing target annotation and invalid release tracking.

### Open domain decisions
Approve the corridor annotation source, receiver reachability model, uncertainty policy and outcome taxonomy. Until then: PROPOSED; no formal measure ID or scoring.

## 4. ATTR_TECH_09 — Crossing

### Retain from DOC-060
One attempted cross is the unit. Record release state, trajectory/height, landing point and spin/curve when available. Keep open-play, set-piece and cut-back deliveries as distinct strata. Receiver failure to arrive is not by itself delivery failure.

### Review findings / required amendments
1. **Freeze delivery taxonomy.** Define mutually understandable labels and boundary rules for open-play cross, set-piece delivery and cut-back; clarify whether driven/lofted/whipped deliveries are secondary technique tags rather than mutually exclusive top-level classes.
2. **Define the target reference.** A target zone/point must be predeclared or independently annotated with provenance/confidence. Without it, landing-point deviation from intended target is NOT_ASSESSED.
3. **Operationalize spin/curve.** Specify whether spin is directly available from simulation state or estimated from observed trajectory; declare units, coordinate frame, sampling and uncertainty. Do not treat unavailable spin as zero.
4. **Separate delivery from contest.** Delivery geometry ends at a predeclared landing/first-contact boundary. Receiver arrival, aerial duel, defender interception, goalkeeper claim and resulting shot/goal are separate downstream events.
5. **Avoid outcome leakage.** Do not define a good target or cross quality from whether a teammate scored, won a duel or reached the ball.
6. **Control and stratify** release location/angle, foot, ball speed, spin/curve, delivery type, pressure, receiver run, defender/keeper state, surface/weather and physics version. Clarify which factors are matched, stratified or modeled.

### Required fixtures
- Same target with varied height, pace and curve.
- Identical delivery with different receiver run.
- Accurate delivery intercepted by defender.
- Cut-back versus lofted delivery from comparable context.
- No target annotation; invalid trajectory tracking.

### Open domain decisions
Approve delivery taxonomy, target annotation protocol, spin/curve source and delivery-versus-contest event boundary. Until then: PROPOSED; no formal measure ID or scoring.

## 5. ATTR_TECH_11 — Finishing

### Retain from DOC-060
One shot attempt is the unit. Record shooter/contact identity, body part, contact state where available, release velocity vector, trajectory, speed at a defined plane and target-plane crossing. Intended-target error is allowed only with predeclared target or independently reviewed annotation. Do not infer hidden intent from goal/save.

### Review findings / required amendments
1. **Define shot attribution and event segmentation.** Specify when a shot begins, who owns the strike, and how blocked-before-contact, deflected-before-release, multi-contact and rebound sequences are classified. A later touch must not silently become part of the original strike.
2. **Define the measurement plane.** Specify goal-plane coordinate frame, mouth boundaries, vertical/horizontal target coordinates, sampling/interpolation and treatment of post/block/keeper contact before plane crossing.
3. **Separate strike execution from shot selection and outcome.** Distance/angle/chance quality, decision to shoot, block, keeper response, post contact, goal and save must remain separate. Goal/save is not a direct strike-quality label.
4. **Handle intent as optional evidence.** Use target error only in controlled predeclared-target trials or independently adjudicated annotation. Ordinary telemetry without intent reports observed release/trajectory only.
5. **Clarify contact quality.** Record body part and contact-state observables only where instrumented and reproducible. Do not substitute goal outcome or animation labels for contact evidence.
6. **Control and stratify** incoming ball state, distance/angle, body pose, pressure, body part, surface, assistance, keeper initial state and physics version. Keeper state is a downstream context variable, not a component of shooter execution.

### Required fixtures
- Same strike under different keeper initial states.
- Comparable strike with varied release direction/speed.
- Poor placement followed by keeper error; accurate placement followed by exceptional save.
- Block before shooter contact.
- Deflected/multi-contact shot with attribution ambiguity.
- Valid strike without target-intent annotation.

### Open domain decisions
Approve shot event taxonomy, multi-contact attribution, measurement-plane convention and contact observables. Until then: PROPOSED; no formal measure ID or scoring.

## 6. Consolidated disposition

| ID | DOC-058 finding | DOC-061 review disposition | Blocking decision |
|---|---|---|---|
| ATTR_TECH_08 | Material operational gap | Candidate is directionally sound; release execution and arrival compatibility must remain separate; target/receiver-window provenance unresolved | Corridor annotation + receiver reachability + outcome taxonomy |
| ATTR_TECH_09 | Material operational gap | Candidate is directionally sound; delivery taxonomy, target provenance, spin source and contest boundary unresolved | Delivery taxonomy + target/spin protocol |
| ATTR_TECH_11 | Material operational gap | Candidate is directionally sound; shot segmentation, multi-contact attribution and target-plane convention unresolved | Shot taxonomy + attribution + measurement plane |

**Overall:** all three remain PROPOSED / DOMAIN REVIEW REQUIRED. DOC-060 is not approved by this review. DOC-057 and all source definitions remain unchanged. No empirical validation, validator implementation, score mapping or runtime integration is claimed.

## 7. Next review sequence

After domain-owner feedback, revise only the relevant proposal artifact and obtain explicit approval for any source-definition or taxonomy change. Then review TECH_03, TECH_09? No: TECH_09 is covered above. Continue with TECH_11 complete, then ATTACK_02, ATTACK_05 and GK_03 as separate review units. Do not batch approval by silence or by the instruction to continue.
