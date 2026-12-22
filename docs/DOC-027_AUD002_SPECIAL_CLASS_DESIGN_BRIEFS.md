# DOC-027 — AUD-002 Special-Class Contract Design Briefs

- **Document ID:** DOC-027
- **Version:** 0.1.0
- **Date:** 2026-12-22
- **Status:** DESIGN PROPOSAL — NOT APPROVED CONTRACTS
- **Scope:** ATTR_COND_03, ATTR_COND_04, ATTR_COND_05, ATTR_MOVE_05 and ATTR_GK_07.

## 1. Why these require separate treatment

These five attributes do not fit a single baseline-skill measurement model. They represent risk prediction, runtime state, response sensitivity, descriptive kinematics and a goalkeeper composite. Their semantics, lifecycle and governance must be resolved before ordinary measurement component work.

## 2. Candidate contract boundaries

### ATTR_COND_03 — Nguy cơ chấn thương (RISK_PROFILE)

**Candidate outcome definition**
- Define injury event taxonomy and severity separately.
- Define exposure denominator (e.g. player-hours or another explicitly approved exposure unit).
- Define prediction horizon and landmark time; only use information available before that landmark.
- Report calibrated probability with uncertainty and subgroup performance, not a raw risk label alone.

**Required controls / safeguards**
- Account for prior injury, exposure, workload, age band, position/role, surface and other justified confounders.
- Prevent data leakage from post-injury events or future information.
- Assess calibration, discrimination, uncertainty and fairness across relevant cohorts.
- Restrict use policy: no medical diagnosis, selection exclusion or punitive use based on an unvalidated score.

**Open decisions**
- Injury taxonomy, severity, horizon, censoring rules, competing risks and intended use are all TBD.
- No individual probability should be emitted until independent validation and governance approval.

### ATTR_COND_04 — Độ sắc bén thi đấu (STATE_VALUE)

**Candidate state semantics**
- A time-stamped, contextual state variable rather than a permanent player baseline.
- Requires a lifecycle: initialization, update events, decay/recovery, match boundary, reset and persistence.
- Separate state inputs (recent training/match exposure, rest, minutes, fatigue and other approved signals) from downstream gameplay consumers.

**Required controls / safeguards**
- Specify valid timestamp, time zone/clock, update cadence and stale-state behavior.
- Specify missing inputs, conflicting events, substitution, extra time, postponement and season-boundary behavior.
- State value scale is not approved by the workbook's temporary 0–100 note; no calibration or gameplay mapping is authorized.

**Open decisions**
- State equation, update frequency, decay function, range and reset conditions are TBD.
- Runtime binding remains NOT AUTHORIZED.

### ATTR_COND_05 — Mức nhạy với phong độ (STATE_RESPONSE_PARAMETER)

**Candidate parameter semantics**
- A player-specific response coefficient linking a defined state change to a defined performance outcome.
- Must be estimated from repeated observations across multiple state levels, not a single match or one cross-sectional rating.
- Include uncertainty interval and minimum observation requirements.

**Required controls / safeguards**
- Define the state variable and performance outcome independently.
- Adjust for opportunity, role, opposition, minutes, tactics, fatigue, injury and measurement error.
- Test non-linearity, direction asymmetry and time variation before assuming one constant slope.
- Do not confuse sensitivity (response magnitude) with current state or baseline ability.

**Open decisions**
- State definition, outcome, model form, observation window, identifiability and minimum evidence are TBD.

### ATTR_MOVE_05 — Độ dài sải chân (DESCRIPTIVE)

**Candidate descriptor semantics**
- Retain as a descriptive locomotor profile, not an inherently positive or negative skill score.
- Define the exact gait phase and anatomical reference points used to estimate stride length.
- Record speed, cadence, acceleration phase, body dimensions and task context as interpretation variables.

**Required controls / safeguards**
- Specify coordinate frame, unit, sampling frequency, tracking method and calibration.
- Avoid interpreting longer stride as automatically faster or more efficient.
- Do not map directly to OVR or gameplay advantage without separate evidence.

**Open decisions**
- Define whether the target is step length, stride length (left-to-left/right-to-right), or a context-dependent distribution; these terms must not be conflated.

### ATTR_GK_07 — Kiểm soát bóng bổng (BASELINE_COMPOSITE_PENDING_ABLATION)

**Candidate composite decomposition**
- Candidate subconstructs may include aerial-ball trajectory assessment, command/claim decision, catch/punch contact execution and control of the subsequent second ball.
- These are hypotheses for ablation, not approved subcomponents.
- Separate decision quality from physical reach and contact technique.

**Required controls / safeguards**
- Define eligible aerial-ball situations and whether catch/punch choice is part of this attribute or a separate decision construct.
- Control ball flight, traffic, opponent pressure, keeper starting position and teammate defensive assignments.
- Use ablation to test whether the proposed subconstructs contribute distinct information beyond existing GK attributes (especially catching, punching, positioning, judgment and coming off line).

**Open decisions**
- Composite model, subcomponent boundaries, overlap matrix and ablation protocol are TBD.
- Retain COMPOSITE_PENDING_ABLATION; do not create a single opaque scalar or activate OVR/gameplay use.

## 3. Shared approval checklist

Before any component ID is created:
1. Confirm construct definition and attribute boundary.
2. Confirm data class and lifecycle semantics.
3. Specify raw value type, unit and coordinate/time basis where relevant.
4. Specify eligible observations, exclusions and denominator.
5. Specify protocol/model version and provenance.
6. Specify uncertainty, missingness and minimum evidence.
7. Define validation and independent review.
8. Obtain explicit domain approval for any gameplay or runtime consumer.

## 4. Explicit non-decisions

- No measure_id or unit_code is minted.
- No risk model, state equation, response coefficient or composite formula is approved.
- No 0–99 anchor or OVR weight is approved.
- No runtime binding is authorized.
- No empirical validation is claimed.
