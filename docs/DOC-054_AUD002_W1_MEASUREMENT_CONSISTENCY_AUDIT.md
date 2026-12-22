# DOC-054 — AUD-002 W1 Candidate Contract Consistency Audit

- **Document ID:** DOC-054
- **Version:** 0.1.0
- **Date:** 2026-12-22
- **Status:** SOURCE-CROSSWALK AUDIT — CORRECTIONS PROPOSED, NOT APPROVED
- **Source basis:** AUD-002 V2.1 sheets 04, 18, 19, 21, 22, 23, 24, 27, 36 and 37; DOC-052; DOC-053; DOC-051.
- **Scope:** Reconcile the 21 W1 candidate measurement contracts with the source workbook's measurement matrix and attribute definitions.

## 1. Executive result

The W1 backlog contains 21 attributes. DOC-052 and DOC-053 cover all 21 exactly once (11 + 10). However, the workbook measurement matrix does not yet provide an attribute-specific operational measure for most of these rows:

- **16/21** W1 matrix rows still use generic or insufficiently specific measure descriptions.
- **5/21** rows have more specific raw-measure wording, but still require a formal event/opportunity protocol and validation.
- **2 explicit construct-to-measure mismatches** were found in the matrix:
  - ATTR_PHY_02 is defined as maximum running velocity, but its measurement-method cell describes maintenance/efficiency or movement cost rather than peak velocity.
  - ATTR_ATTACK_04 is defined as run initiation/timing and synchronization with passer/defensive line, but its measurement-method cell repeats a physical maintenance/cost description with no timing-specific metric.
- No correction is silently applied to the workbook. DOC-052/053 provide candidate operationalization; this audit records the source inconsistency for review.

These counts describe documentation specificity, not the number of validated measurements.

## 2. Coverage crosswalk

| Attribute | Source matrix status | Audit note |
|---|---|---|
| ATTR_TECH_02 | Generic | First-touch displacement/direction needs a defined post-contact horizon and split from BALL_01/02 |
| ATTR_TECH_03 | Generic | Close-control sequence and playable envelope need formal definition |
| ATTR_TECH_04 | Partially specific | Take-on opportunity, defender eligibility and outcome taxonomy need operational rules |
| ATTR_TECH_06 | More specific | Target endpoint/vector error; short/medium distance boundary remains open |
| ATTR_TECH_07 | More specific | Landing/trajectory error; receiver control must remain separate |
| ATTR_TECH_08 | Generic | Through-ball arrival corridor and time-window compatibility need operationalization |
| ATTR_TECH_09 | Generic | Cross target/contest corridor and trajectory variables need operationalization |
| ATTR_TECH_11 | Generic | Shot execution needs target declaration and separation from shot choice/keeper response |
| ATTR_PHY_02 | Mismatch | Maximum velocity construct vs matrix method text about maintenance/efficiency/cost |
| ATTR_PHY_03 | Generic | Agility requires time, path error and exit stabilization under separated preplanned/reactive protocols |
| ATTR_ATTACK_01 | Generic | Tactical position-quality rubric and snapshot sampling are not specified |
| ATTR_ATTACK_02 | Generic | Movement utility and valid support windows need annotation rules |
| ATTR_ATTACK_04 | Mismatch | Run-timing construct vs matrix method text about physical maintenance/efficiency/cost |
| ATTR_ATTACK_05 | Generic | Observable space-window onset and feasible action set need annotation protocol |
| ATTR_DEF_01 | Generic | Detection latency and cue taxonomy are not encoded in the generic matrix unit/method |
| ATTR_DEF_02 | More specific | Position/angle error and success probability; reachability and trajectory-plane rules remain open |
| ATTR_GK_01 | More specific | Reaction latency is explicit; stimulus onset and response detection require protocol |
| ATTR_GK_03 | Partially specific | Catch success rate needs catchable-envelope and spill/drop taxonomy |
| ATTR_BALL_01 | Generic | Contact quality needs a contact-frame and post-contact state definition |
| ATTR_BALL_02 | More specific | Direction/angle and distance are present; target/useful-space annotation must be fixed before outcome |
| ATTR_BALL_03 | Generic | Shielding geometry, pressure event and valid denominator need formalization |

The 16 generic/underspecified rows are: TECH_02, TECH_03, TECH_04, TECH_08, TECH_09, TECH_11, PHY_03, ATTACK_01, ATTACK_02, ATTACK_05, DEF_01, GK_03, BALL_01, BALL_03, plus the two construct-to-measure mismatch rows PHY_02 and ATTACK_04. The five more-specific rows are TECH_06, TECH_07, DEF_02, GK_01 and BALL_02. "More specific" does not mean approved or validated.

## 3. Required source corrections / clarifications

### 3.1 ATTR_PHY_02 — Tốc độ tối đa

**Source construct:** highest running velocity attainable after sufficient acceleration runway.

**Matrix issue:** the raw-measure field lists m/s, m, s and a fatigue/load slope, while the method field emphasizes maintenance/efficiency/cost. That is not a clean primary operationalization of maximum velocity.

**Proposed clarification:** make peak velocity (m/s) in a preregistered stable tracking window the primary raw measure; runway, start posture and velocity-estimation method are mandatory protocol fields. Treat time/distance to peak and repeated-trial variability as secondary descriptors. If running economy/maintenance is desired, it must be a separate construct or a separately justified secondary measure, not silently substituted for maximum speed.

### 3.2 ATTR_ATTACK_04 — Canh thời điểm chạy chỗ

**Source construct:** timing of run initiation/acceleration/direction change relative to passer readiness, ball release and defensive/offside line.

**Matrix issue:** the raw-measure and method fields repeat physical velocity/maintenance/cost wording. They do not specify timing error, synchronization or onside margin.

**Proposed clarification:** use run-initiation time offset from a preregistered useful window (ms), arrival-time/space error against a feasible receiving corridor, and onside margin at release as candidate raw observations. Keep pass delivery accuracy and receiver speed separate.

### 3.3 Generic measurement language

For each generic row, the next revision must replace the template with:
- atomic raw measure(s) and units;
- event window and timestamp source;
- eligible-opportunity definition and exclusions;
- primary vs secondary outcomes;
- controls and scenario strata;
- annotation target/ground truth and information availability;
- missingness, uncertainty and censored-event handling.

Do not solve generic wording by creating a universal success percentage. Position quality, movement utility, timing, perception, physical execution and ball-contact quality require different observation structures.

## 4. Cross-document consistency checks

- W1 backlog coverage: 21/21 IDs.
- DOC-052 coverage: 11 W1 IDs.
- DOC-053 coverage: 10 W1 IDs.
- Duplicate coverage between DOC-052 and DOC-053: 0.
- W1 source data classes: all remain BASELINE_ABILITY in the source workbook.
- No formal measure IDs are introduced by DOC-052/053.
- OVR and runtime bindings remain locked.

## 5. Recommended next implementation sequence

1. Resolve the two source matrix mismatches (PHY_02 and ATTACK_04) through an explicit source-workbook correction proposal and owner review.
2. Upgrade the 16 generic/underspecified W1 rows with measure-specific event/opportunity definitions; do not mark them complete merely because DOC-052/053 contain candidate text.
3. Freeze a versioned W1 measure registry only after unit, event, opportunity, annotation and provenance fields are resolved.
4. Build validators and fixtures in small slices: first physical movement (PHY_02/03), then goalkeeper handling/reaction (GK_01/03), then attacking/defensive perception and action.
5. Run structural and unit tests; report them separately from empirical reliability/validity.

## 6. Explicit non-decisions

This audit does not modify the source workbook, approve the proposed corrections, assign formal measure IDs, define thresholds, validate empirical performance, create 0–99 anchors, alter attribute classes, approve merge/split decisions, or unlock OVR/G10/runtime bindings.
