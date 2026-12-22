# DOC-051 — AUD-002 Validator Coverage Inventory and Prioritization Plan

- **Document ID:** DOC-051
- **Version:** 0.1.0
- **Date:** 2026-12-22
- **Status:** IMPLEMENTATION PLAN — FIRST-WAVE ORDER PROPOSED
- **Approved governance basis:** DOC-050 D-01..D-06 accepted by project owner on 2026-12-22.
- **Source basis:** AUD-002 V2.1 sheets 04, 17, 18–27, 29, 35–38; DOC-049; existing `tools/measurement_contract` implementation.

## 1. Purpose

Convert the 88-attribute AUD-002 scope into a traceable validator work queue without pretending all 88 have complete measurement contracts. The inventory is stored in `data/measurement_contract/validator_backlog.csv` and structurally checked by `registry_validator.py`.

The backlog distinguishes:
- existing pilot implementation;
- next high-frequency gameplay measurement wave;
- remaining baseline ability work;
- special data classes that need separate lifecycle and governance.

A priority wave is an order of work, not an approval to score or consume the attribute in gameplay.

## 2. Verified starting point

- 88 attribute IDs exist in the source dictionary, logical mapping and subsystem trace.
- Six representative attributes already have draft logical observation validators in `validator.py`:
  - `ATTR_TECH_01` — Kiểm soát bóng;
  - `ATTR_PHY_01` — Tăng tốc;
  - `ATTR_MENTAL_03` — Ra quyết định;
  - `ATTR_GK_02` — Bay người;
  - `ATTR_COND_03` — Nguy cơ chấn thương;
  - `ATTR_COND_04` — Độ sắc bén thi đấu.
- The six are representative pilots, not six empirically validated attributes. Their unit/measure IDs are pilot contract values and remain subject to formal definition/measurement approval.
- The existing code has structural registry/brief/overlap checks and a CI workflow. This plan adds a backlog integrity check and tests; it does not claim the full measurement system is production-ready.

## 3. Coverage waves

| Wave | Count | Scope | Exit condition |
|---|---:|---|---|
| W0 | 6 | Harden the six existing pilot contracts and reconcile them with approved definitions | Explicit raw measure, unit, direction, opportunity, provenance, missingness and negative/boundary fixtures for each pilot |
| W1 | 21 | High-frequency core ball, passing/shot, movement, attacking, defensive and goalkeeper pathways | Attribute-specific event contracts and positive/negative fixtures; no generic rate-only substitution |
| W2 | 55 | Remaining baseline abilities | Measurement readiness and overlap risk assessed; contracts and validators built in ranked sub-waves |
| W3 | 6 | Special-class records not already in W0 | Class-specific lifecycle, missingness, temporal scope and safety guards; no conversion into generic ability score |

Counts sum to 88. The CSV is the machine-readable inventory and is validated against the canonical attribute registry.

### W0 — existing pilot contracts (6)

| Attribute | Existing validator focus | Main hardening requirement |
|---|---|---|
| ATTR_TECH_01 | Ball-control retention / unforced loss / ball deviation | Opportunity eligibility and controlled pressure/difficulty |
| ATTR_PHY_01 | Acceleration split times / velocity curve | Start posture, timing method and split consistency |
| ATTR_MENTAL_03 | Decision regret / feasible action / latency | Actor information envelope and no hindsight leakage |
| ATTR_GK_02 | Reach margin / contact / landing control | Perception controlled separately from dive execution |
| ATTR_COND_03 | Injury risk / exposure | Horizon, exposure unit, model version and calibration evidence |
| ATTR_COND_04 | Match sharpness state | Timestamp validity, expiry and no baseline fallback |

### W1 — first new gameplay wave (21)

| Domain | Attributes |
|---|---|
| Technical execution | ATTR_TECH_02 first touch; ATTR_TECH_03 close control; ATTR_TECH_04 dribbling; ATTR_TECH_06 short passing; ATTR_TECH_07 long passing; ATTR_TECH_08 through-ball execution; ATTR_TECH_09 crossing; ATTR_TECH_11 finishing |
| Physical movement | ATTR_PHY_02 maximum speed; ATTR_PHY_03 agility |
| Ball interaction | ATTR_BALL_01 first-contact quality; ATTR_BALL_02 first-touch direction; ATTR_BALL_03 shielding |
| Attacking | ATTR_ATTACK_01 attacking positioning; ATTR_ATTACK_02 off-ball movement; ATTR_ATTACK_04 run timing; ATTR_ATTACK_05 exploiting space |
| Defence | ATTR_DEF_01 defensive perception; ATTR_DEF_02 interception |
| Goalkeeping | ATTR_GK_01 reaction; ATTR_GK_03 catching |

These are prioritized because they cover frequent and foundational match interactions. Priority does not imply that every one is ready for measurement today; each still needs its own event and opportunity definition.

### W2 — remaining baseline abilities (55)

All other BASELINE_ABILITY attributes not in W0/W1. The backlog intentionally does not invent a false fine-grained order. Rank them in sub-waves using:
1. gameplay criticality and frequency;
2. availability of controllable ground truth in the prototype;
3. clarity of eligible-opportunity denominator;
4. risk of overlap/double counting with already specified constructs;
5. role/context coverage and ability to produce repeatable fixtures;
6. implementation dependency and test cost.

### W3 — special-class safeguards (6)

| Attribute | Class | Required handling |
|---|---|---|
| ATTR_GK_06 — Đối mặt | BASELINE_COMPOSITE_PENDING_ABLATION | Keep disabled until incremental value and component redundancy are tested |
| ATTR_GK_07 — Kiểm soát bóng bổng | BASELINE_COMPOSITE_PENDING_ABLATION | Keep disabled until component ablation and opportunity taxonomy pass |
| ATTR_BALL_05 — Tiếp xúc bóng bằng chân không thuận | BASELINE_ABILITY_PROFILED_BY_FOOT | Preserve foot/action scope; no blanket duplication or unsupported dominant-foot inference |
| ATTR_MOVE_05 — Độ dài sải chân | DESCRIPTIVE | Preserve descriptive units; no universal better/worse score |
| ATTR_COND_01 — Độ ổn định phong độ | BASELINE_PROFILE | Longitudinal season/profile estimate; requires adequate repeated evidence and confound adjustment |
| ATTR_COND_05 — Mức nhạy với phong độ | STATE_RESPONSE_PARAMETER | Versioned response slope; descriptive/no universal good-bad direction |

The two pilot special-class attributes ATTR_COND_03 and ATTR_COND_04 remain in W0 because their existing validators already implement risk/state-specific safeguards. They are not reclassified as baseline abilities.

## 4. Required validator contract for each new attribute

Before a new validator is considered complete, its contract must declare:

1. stable `attribute_id`, data class and definition version;
2. one or more atomic `measure_id` values with explicit unit and scalar/vector shape;
3. raw measure direction separately from normalized ability direction;
4. event start/end and timestamp policy;
5. eligible opportunity definition and numerator/denominator where applicable;
6. role, instruction, difficulty, opponent, physical and environmental controls as relevant;
7. source ID, provenance, license/rights, source/pipeline/method versions;
8. value status, missing/unknown/not-assessed/expired semantics;
9. uncertainty for estimated/imputed values;
10. class-specific guards for risk, state, profile, response, descriptive and composite data;
11. positive, negative, boundary, missingness and duplicate fixtures;
12. explicit out-of-scope statement: no 0–99 calibration, OVR or runtime binding by default.

Do not use a generic success percentage as the primary measure where the construct is timing, spatial choice, path quality, probability calibration, a descriptive morphology value or a time-varying state.

## 5. Current implementation boundaries

Existing:
- six representative pilot observation contracts in `validator.py`;
- W0 hardening guards: each pilot measure ID must belong to its attribute; assessed timestamps must be timezone-aware ISO-8601; raw values and rate numerator/denominator must be finite;
- structural checks for the 88-row attribute registry, 88-row brief coverage and 14 overlap clusters;
- CI workflow for Python unit tests and structural registry validation;
- new 88-row `validator_backlog.csv` and its structural safety check.

Not yet implemented:
- 82 additional attribute validators;
- complete attribute-specific measure-ID registry;
- telemetry ingestion and production persistence;
- empirical data collection, reliability, calibration, fairness/drift or ablation validation;
- 0–99 score mapping;
- OVR/G10 or runtime gameplay binding.

## 6. CI acceptance criteria for this step

The backlog validator should reject:
- missing/extra/duplicate/unknown attribute IDs;
- incorrect pilot coverage declarations;
- invalid wave values or incorrect wave counts;
- special-class records moved out of W3 without an explicit code/plan update;
- any runtime binding or OVR policy unlock;
- missing priority rationale or next action.

A passing CI run demonstrates structural backlog integrity and unit-test success only. It does not pass G04–G09 or certify any measurement's scientific validity.

## 7. Next implementation sequence

1. Run CI and repair any structural or unit-test failures.
2. Harden W0 pilot contracts: align status vocabulary, canonical definition versions, raw direction and opportunity semantics.
3. Create the first W1 contract package in small groups, starting with ball interaction and technical execution.
4. Add fixtures and negative tests per attribute; do not bulk-create fake validators from generic templates.
5. Expand registry metadata only when the relevant unit/measure and definition have been reviewed.
6. Maintain a coverage dashboard from the backlog; only mark an attribute implemented after code and fixtures exist.
7. Keep OVR/G10 and runtime binding locked.

## 8. Governance statement

DOC-050 D-01..D-06 approval authorizes this planning and validator work. It does not approve attribute merges/splits, new score anchors, empirical validity, production persistence or gameplay use. The 88-row backlog is a work queue; the six existing pilot contracts remain the only attribute-level validator implementations at this checkpoint.

### W0 hardening increment — 2026-12-22
- Added explicit attribute-to-measure ownership for all scalar measure IDs in the six pilot contracts.
- Added timezone-aware ISO-8601 validation for assessed observation timestamps.
- Rejected non-finite raw values and non-finite/boolean rate numerators or denominators.
- Added four unit tests for measure ownership, unknown measures, timestamp timezone and NaN values.
- GitHub Actions passed 43/43 unit tests after this increment; backlog validation reports 88/88 structural pass. No measurement validity claim is implied.
