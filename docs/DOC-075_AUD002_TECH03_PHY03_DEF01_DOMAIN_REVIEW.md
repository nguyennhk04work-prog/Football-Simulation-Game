# DOC-075 — AUD-002 Domain Review: TECH_03 / PHY_03 / DEF_01

- **Document ID:** DOC-075
- **Version:** 0.1.0
- **Date:** 2026-12-29
- **Status:** PROPOSED REVIEW FINDINGS — DOMAIN OWNER REVIEW REQUIRED — NOT APPROVED
- **Parents:** DOC-058, DOC-061 v0.2.0, DOC-062 v0.2.0, DOC-065, DOC-067, DOC-069, DOC-073, DOC-074
- **Baseline:** official GitHub branch docs/project-control-master-handoff-20261226

## 1. Scope and authority

This is a separate review artifact. It does not replace DOC-061 v0.2.0, DOC-062, DOC-063, DOC-065, DOC-069, DOC-073 or DOC-074. GitHub-tracked source definitions and approved decisions remain authoritative. The review covers ATTR_TECH_03 (Close control), ATTR_PHY_03 (Agility) and ATTR_DEF_01 (Defensive awareness).

The five TECH_03 fixtures and five PHY_03 fixtures are synthetic implementation evidence. DEF_01 DA-01..DA-05 are v0.5 draft fixtures, not production CLI fixtures. None of these artifacts establishes football-domain validity, reliability, calibration or real-player performance.

No source definition, attribute ID, registry, fixture, schema, validator, scoring formula, OVR/G10 or runtime binding is changed or approved by this document.

## 2. Cross-cutting review rules

- Keep eligible opportunity, endpoint assessability, censoring, invalidity and NOT_ASSESSED distinct.
- No opportunity or missing/invalid tracking must never become zero or failure.
- Synthetic labels and thresholds prove only that a fixture can express a case; they are not football ground truth or calibrated protocol values.
- A candidate protocol must identify the target estimand, sampling unit, event boundaries, controls, exclusion taxonomy, missingness policy and uncertainty before normalization or scoring.
- Separate motor execution from cue perception/reaction, tactical choice and downstream match outcome.
- A passing schema/validator/CI run verifies only the exact structural and semantic rules executed; it does not approve the domain construct.

## 3. ATTR_TECH_03 — Close control

### Evidence reviewed
- DOC-020 source decomposition brief.
- DOC-061 v0.2.0 §3.3 and DOC-062 §3.2.
- CC-01..CC-05 synthetic fixtures and DOC-074 coverage inventory.

### What is directionally sound
- Sequence, not each touch, is the sampling unit.
- The candidate keeps distance/proximity as raw geometry rather than equating closeness with successful control.
- CC-02 distinguishes leaving the playable envelope and losing control.
- CC-03 distinguishes intentional release from uncontrolled loss.
- CC-04 prevents an opponent challenge that pre-empts the eligible window from being scored as pure control failure.
- CC-05 preserves earlier observations while censoring the missing endpoint.

### Remaining domain/measurement gaps
1. **Playable-envelope definition:** no approved geometric/kinematic envelope is specified (ball-player relative position, velocity, reachable control region, body orientation, player motion, ball state and task context). It must be versioned and independent of the observed success label.
2. **Tight-space eligibility:** route/region width, curvature, obstacle/pressure configuration and minimum meaningful control episode are not operationally fixed. Do not invent numeric thresholds in this review.
3. **Challenge-window onset:** DOC-061 says an opponent challenge may pre-empt a valid window, but no reproducible opponent reach/threat rule or onset boundary is approved.
4. **Corrective-touch taxonomy:** distinguish corrective touch, continuation touch, intentional directional manipulation, pass/release, deflection and emergency recovery. Touch count alone is not a quality score.
5. **Unforced loss attribution:** define how to separate player-control loss from opponent contact, collision, deflection, poor incoming ball, surface/physics disturbance and tracking failure.
6. **Estimand/denominator:** sequence retention, time/distance outside envelope, excursions and loss are different endpoints. Define endpoint-specific assessable denominators and avoid a single composite before validation.

### Required domain decisions
Approve (a) playable-envelope rubric and version owner, (b) tight-space/opportunity rule, (c) challenge-window onset and pre-emption, (d) corrective-touch/loss taxonomy, and (e) endpoint-specific estimands. Until then, TECH_03 remains candidate only.

## 4. ATTR_PHY_03 — Agility

### Evidence reviewed
- DOC-021 source decomposition brief.
- DOC-061 v0.2.0 §3.9 and DOC-062 §3.8.
- DOC-065 manual slice review and its DOC-067 CI follow-up.
- AG-01..AG-05 synthetic fixtures and DOC-074 coverage inventory.

### What is directionally sound
- PREPLANNED and REACTIVE strata are kept separate.
- Approach-speed invalidity is not treated as a poor ability result.
- Completion time and route deviation remain separate endpoints (AG-04).
- Stabilization censoring does not erase the eligible opportunity (AG-05).
- AG-02 represents a synthetic unexpected visible cue and separates cue-to-movement latency from preplanned motor execution.
- DOC-067's later CI result supersedes DOC-065's earlier no-validator statement only for the three-file PREPLANNED slice; DOC-074 later records AG-01..AG-05 executable synthetic fixture/CLI evidence.

### Remaining domain/measurement gaps
1. **Approach-speed band:** fixture labels state validity but no approved numeric band, tolerance, approach segment length or measurement window is defined. Synthetic labels do not supply a production band.
2. **Turn geometry:** 45°/90°/180° task strata are named, but cut angle tolerance, path reference, turn apex/entry/exit boundaries and route-deviation method require protocol definition.
3. **Stabilization:** no approved observable criterion specifies which velocity/pose/body-state variables must enter tolerance, the tolerance itself, or the sustained duration. A timestamp alone does not define stabilization.
4. **Endpoint estimands:** course time, route deviation, exit velocity and stabilization are non-equivalent endpoints. The complete-case denominator for stabilization must be justified against the intended estimand; censoring should be reported with reason and follow-up horizon.
5. **Reactive cue visibility:** AG-02's VISIBLE_TO_ACTOR and occlusion_state NONE are synthetic declarations, not an independently validated actor-view rule. A real protocol needs actor-view basis, cue onset, presentation/update latency, visibility/occlusion adjudication and uncertainty.
6. **Cue latency boundary:** define cue onset, earliest actor-available time, movement onset and whether anticipation/pre-cue movement invalidates or separately classifies a trial. Do not combine cue latency with change-of-direction motor time.
7. **Context controls:** specify footwear/surface, turn side, body orientation, fatigue, ball/no-ball condition, cue type, tracking rate and assistance. State matched vs stratified factors.

### Required domain decisions
Approve (a) task geometry and approach-speed validity protocol, (b) stabilization operational criterion and endpoint estimands, and (c) reactive cue visibility/onset/latency protocol. PREPLANNED synthetic CI evidence does not approve REACTIVE domain semantics.

## 5. ATTR_DEF_01 — Defensive awareness

### Evidence reviewed
- DOC-023 source decomposition brief.
- DOC-061 v0.2.0 §3.13 and DOC-062 §3.12.
- DOC-069 cognition-visibility contract audit.
- DOC-073 v0.5.0 typed-extension draft.
- DA-01..DA-05 draft fixtures and DOC-074 coverage inventory.

### What is directionally sound
- Candidate construct is detection/identification of attacking cues from information available to the defending actor at the time.
- Cue latency, threat-category accuracy, missed threats and false alarms are kept distinct from subsequent positioning/interception/tackle.
- DOC-069 correctly identifies that generic annotation evidence windows cannot prove actor visibility or prevent hindsight leakage.
- DOC-073 is a separate typed draft; it is not the v0.4.0 production schema/CLI.

### Critical fixture traceability findings
All five checked files under fixtures/aud002_w1/v050_draft/def_01/DA-01..DA-05_draft.json declare:
- task_id = PHY03-PREPLANNED-SYNTHETIC;
- episode_id = AG01-EP-001;
- scenario_family = AGILITY_PREPLANNED;
- a preplanned 90-degree turn description/conditions;
- the PHY_03 rule DOC061_PHY03_VALID_PREPLANNED_TRIAL.

Further inconsistencies:
- DA-01 declares an eligible/assessed cue opportunity while its visibility annotation and actor-view adjudication are UNRESOLVED.
- DA-02 is marked cue-occluded/ineligible, but its second denominator membership refers to PHY03 stabilization complete-case assessment.
- DA-03 declares a non-cue opportunity, but the non-cue record points to the cue event itself; its detection response is also attached to that cue episode.
- DA-04 and DA-05 retain PHY03 stabilization denominator membership even though they are DEF_01 cognition scenarios; DA-05's NOT_DETECTED response is not supported by an independently adjudicated actor-visible cue.
- The files use schema_version 0.5.0 while DOC-073 explicitly labels that schema as draft-only, not production CLI coverage.

**Disposition:** DA-01..DA-05 cannot currently be counted as valid DEF_01 domain fixtures. Treat them as draft artifacts requiring correction and independent review. This review does not edit them.

### Remaining domain/measurement and contract gaps
1. **Cue taxonomy/ground truth:** define reproducible cue classes (runner, pass option, ball-carrier action, overload, etc.) and threat relevance independently of future outcome.
2. **Actor visibility:** define actor identity, view/orientation basis, observation timestamp, occlusion/partial visibility, distance/salience and evidence source. VISIBLE/OCCLUDED labels require versioned adjudication, not fixture-author assertion alone.
3. **Onset and detection:** define cue onset as first actor-available evidence, detection evidence and identification timestamp. A later movement response is not automatically proof of detection at an earlier time.
4. **False-alarm denominator:** define non-cue exposure windows and adjudication independently of detection response; do not use a cue event as the non-cue opportunity.
5. **Missed cue/timeout:** define timeout horizon and competing-cue handling. No response may mean missed, not observable, ambiguous, censored or no actionable response; these states must not collapse.
6. **Hindsight leakage:** enforce that evidence used to label prior detection/identification is no later than the decision timestamp, except separately marked adjudication metadata that is not ground truth.
7. **Confidence calibration:** only assess confidence when emitted before outcome and when calibration sample size/protocol is defined. Otherwise omit.
8. **Schema/validator boundary:** DOC-069's typed actor-view and cue/detection timeline gaps remain open. Do not add guessed field paths or claim v0.5 draft unit tests prove complete anti-hindsight enforcement.

### Required domain and engineering decisions
Approve a versioned cue taxonomy, actor-visible evidence rubric, cue-onset/detection/timeout protocol, false-alarm exposure rule and ambiguity policy. Separately, engineering must correct the DA fixtures and implement typed timeline/anti-hindsight checks under a new additive schema draft, preserving v0.4.0.

## 6. Consolidated disposition

| Attribute | Existing implementation evidence | Main unresolved gate | Disposition |
|---|---|---|---|
| TECH_03 | CC-01..CC-05 synthetic fixtures; DOC-074 records executable v0.4 CLI coverage | Playable envelope, tight-space eligibility, challenge window, corrective touch/loss attribution, endpoint estimands | PROPOSED — DOMAIN REVIEW REQUIRED |
| PHY_03 | AG-01..AG-05 synthetic fixtures; DOC-067 CI evidence and DOC-074 coverage inventory | Numeric approach protocol, turn geometry, stabilization criterion, endpoint estimands, reactive visibility/latency | PROPOSED — DOMAIN REVIEW REQUIRED |
| DEF_01 | DA-01..DA-05 v0.5 draft files only; DOC-069/073 contract audit | Fixture misclassification, actor-view ground truth, cue taxonomy/onset, false-alarm denominator, anti-hindsight typed enforcement | BLOCKED — FIXTURE TRACEABILITY + DOMAIN/CONTRACT REPAIR |

## 7. Non-claims and next action

- No domain approval, empirical validity, reliability, calibration or football realism is claimed.
- No formal measure IDs, 0–99 anchors, attribute weights, OVR/G10, import pipeline or runtime binding is authorized.
- No fixtures, schemas, validators, source definitions, registry or canonical workbook were modified.
- Recommended next action: correct the DEF_01 DA-01..DA-05 draft fixture traceability first, then perform a fresh review of actor-view/anti-hindsight enforcement. Keep TECH_03 and PHY_03 candidate-only pending domain decisions.
