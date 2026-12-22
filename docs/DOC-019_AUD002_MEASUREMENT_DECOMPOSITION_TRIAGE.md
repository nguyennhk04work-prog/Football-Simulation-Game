# DOC-019 — AUD-002 Measurement Decomposition Triage

- **Document ID:** DOC-019
- **Version:** 0.1.0
- **Date:** 2026-12-22
- **Status:** AUDIT RESULT — DESIGN WORK REMAINS OPEN
- **Source:** AUD-002 workbook V2.1, sheets 04 and 27; registry staging CSV; validator pilot.

## 1. Purpose

Determine whether the current 88-row measurement proposal contains enough attribute-specific detail to create machine-readable measure components safely. This is a source-quality triage, not a scientific or gameplay approval.

## 2. Findings

### 2.1 Data-class distribution

| Source data class | Rows |
|---|---:|
| BASELINE_ABILITY | 80 |
| BASELINE_COMPOSITE_PENDING_ABLATION | 2 |
| BASELINE_ABILITY_PROFILED_BY_FOOT | 1 |
| DESCRIPTIVE | 1 |
| BASELINE_PROFILE | 1 |
| RISK_PROFILE | 1 |
| STATE_VALUE | 1 |
| STATE_RESPONSE_PARAMETER | 1 |
| **Total** | **88** |

The workbook's source data class must not be treated as a normalized storage type or measurement shape. For example, BASELINE_ABILITY does not prove that a measure is scalar; one attribute may require multiple components.

### 2.2 Repeated generic proposal

53/88 rows (60.23%) use the exact same generic raw-measure text:
- “Sai số hành động (m/°/ms) và tỷ lệ thành công có điều kiện (%)”
- Generic calculation: “Đo theo scenario đã chuẩn hóa; không dùng số lần thô”
- Generic raw direction: “Chuyển đại lượng gốc sang điểm năng lực sau hiệu chỉnh độ khó”

These are not attribute-specific enough to define component IDs, units, numerator/denominator, protocol, or validation rules. Do not convert this template into three assumed components for every affected attribute.

Affected IDs:
- ATTR_TECH_02, ATTR_TECH_03, ATTR_TECH_05, ATTR_TECH_08, ATTR_TECH_09, ATTR_TECH_11, ATTR_TECH_14, ATTR_TECH_16, ATTR_TECH_17, ATTR_TECH_18
- ATTR_PHY_01, ATTR_PHY_03, ATTR_PHY_04, ATTR_PHY_09, ATTR_PHY_10
- ATTR_MENTAL_01, ATTR_MENTAL_02, ATTR_MENTAL_03, ATTR_MENTAL_05, ATTR_MENTAL_06, ATTR_MENTAL_07, ATTR_MENTAL_08, ATTR_MENTAL_09, ATTR_MENTAL_10, ATTR_MENTAL_11
- ATTR_ATTACK_01, ATTR_ATTACK_02, ATTR_ATTACK_03, ATTR_ATTACK_05, ATTR_ATTACK_07, ATTR_ATTACK_08
- ATTR_DEF_01, ATTR_DEF_03, ATTR_DEF_04, ATTR_DEF_06, ATTR_DEF_07, ATTR_DEF_08, ATTR_DEF_09
- ATTR_GK_02, ATTR_GK_04, ATTR_GK_05, ATTR_GK_06, ATTR_GK_08, ATTR_GK_10
- ATTR_BALL_01, ATTR_BALL_03, ATTR_BALL_04, ATTR_BALL_05, ATTR_BALL_06, ATTR_BALL_07
- ATTR_MOVE_02, ATTR_MOVE_08
- ATTR_COND_01

### 2.3 Remaining 35 rows

The other 35 rows contain more specific proposal families (e.g. success rate/position error, spatial/angular error, movement/time/efficiency, force/power, goalkeeper reaction, descriptive kinematics, injury risk, runtime state, and state-response slope). These remain proposals, not approved component contracts. Some still bundle multiple dimensions or ambiguous units and need further decomposition.

## 3. Triage rule

Do not mint measure IDs from a generic phrase alone. For each attribute:
1. Start from its operational definition and distinction from neighboring attributes.
2. Identify the observable action/outcome and the controlled opportunity set.
3. Decide whether the measure is a rate, scalar, vector/compound, event-derived, temporal/state, categorical, risk, or descriptive profile.
4. Split compound observations only where the definition requires distinct dimensions.
5. Define unit, raw direction, denominator, protocol, provenance, uncertainty and validation evidence.
6. Record unresolved items as TBD and route them to domain review.

## 4. Recommended implementation order

1. **Resolve generic 53 first:** create attribute-specific measurement briefs; do not reuse one generic template as a universal contract.
2. **Review specialized 35 second:** separate already specific proposal families from unresolved composite/ambiguous components.
3. **Protect special classes:** risk, state, state-response, descriptive and foot-profile attributes must not be forced into baseline scalar rules.
4. **Only then mint measure IDs:** after each attribute's observable components and protocol boundaries are clear.
5. **Expand validator by component type:** retain the six pilot contracts as regression fixtures; add positive and negative fixtures only when the component contract is approved.

## 5. Non-negotiable constraints

- 0/88 empirically validated at this audit baseline.
- No 0–99 anchor or OVR weighting is approved by this triage.
- No runtime binding is authorized.
- No attribute is deleted, merged, renamed, or reclassified by this document.
- This triage does not authorize production DDL, migrations, or gameplay consumption.

## 6. Conclusion

The registry staging index is structurally complete (88/88), but the source workbook does not yet support safe automatic decomposition of all 88 attributes. The clearest blocker is the 53-row repeated generic measurement template. The next work package must improve attribute-specific observability and protocol definitions before creating component IDs or broadening validator coverage.
