# DOC-055 — AUD-002 Proposed Source-Matrix Corrections: PHY_02 and ATTACK_04

- **Document ID:** DOC-055
- **Version:** 1.0.0
- **Date:** 2026-12-22
- **Status:** APPROVED BY PROJECT OWNER; APPLIED TO WORKBOOK V2.2
- **Parent audit:** DOC-054
- **Source:** AUD-002 V2.1, sheet 27 (measurement matrix), cross-checked against sheets 04, 19, 21 and 36.

## 1. Purpose

Correct two construct-to-measure wording mismatches in the W1 measurement matrix. The proposed replacement text is deliberately limited to measurement fields; it does not change attribute identity, definition, data class, value direction, storage layer, score policy or gameplay use.

The project owner approved both corrections on 2026-12-22. The corrections were applied to a new AUD-002 V2.2 workbook copy; V2.1 was preserved unchanged. DOC-056 records the application and validation checks. This is a source wording correction, not empirical validation.

## 2. ATTR_PHY_02 — Tốc độ tối đa

### Current source issue

The dictionary defines ATTR_PHY_02 as the highest running velocity attainable and briefly maintained when sufficient runway is available. The matrix scenario also asks for peak velocity in the middle/end segment and explicitly separates the 0–10 m acceleration split.

However, the matrix's primary calculation wording emphasizes "hiệu suất duy trì/chi phí vận động sau hiệu chỉnh" (maintenance efficiency / movement cost after adjustment). That does not identify maximum velocity as the primary raw measure and risks shifting the construct toward running economy or fatigue resistance.

### Proposed replacement

**Raw measure / unit (proposed):**
- Primary: peak running velocity in a preregistered stable tracking window (m/s).
- Supporting descriptors: time to peak velocity (s), distance to peak velocity (m), and short-window repeatability/variability. These are not interchangeable with the primary measure.
- Running economy, energy cost and fatigue-related decline are excluded from the primary ATTR_PHY_02 measure.

**Observation / calculation (proposed):**
- Estimate the maximum valid velocity from a versioned tracking pipeline after a preregistered smoothing/filtering method.
- Report trial-level peak velocity and uncertainty/quality flags; aggregate repeated trials only under an approved protocol.
- Keep the 0–10 m acceleration split separate under ATTR_PHY_01.
- Do not normalize to 0–99 until a reference cohort and calibration method are approved.

**Scenario and controls (clarification):**
- Straight-line run with sufficient runway; record start posture, start velocity, footwear, surface, slope/wind, fatigue/load, ball/no-ball condition, tracking frame rate and velocity estimator.
- Exclude invalid trials with insufficient runway or tracking dropout; do not convert invalid trials to low speed.

**Reason:** aligns the matrix's primary measure with the dictionary construct and avoids contamination from acceleration, agility or running economy.

## 3. ATTR_ATTACK_04 — Canh thời điểm chạy chỗ

### Current source issue

The dictionary defines ATTR_ATTACK_04 as timing of run initiation, acceleration or direction change relative to passer readiness, ball release and defensive/offside line. The matrix scenario also explicitly varies run initiation time and scores the useful timing window, onside status and access to the receiving point.

However, the raw-measure and calculation fields currently repeat physical speed/maintenance/cost wording. These do not operationalize run timing.

### Proposed replacement

**Raw measure / unit (proposed):**
- Primary: run-initiation time offset from a preregistered useful timing window (ms).
- Secondary: arrival-time error relative to a feasible receiving corridor (ms or s); spatial arrival error (m); onside margin at pass release (m or frame/time offset).
- Pass-delivery error and receiver's maximum running speed are separate measures, not components of the primary timing measure.

**Observation / calculation (proposed):**
- Timestamp passer readiness/valid release window, receiver run initiation, ball release and defensive-line/offside state.
- Calculate timing offset relative to the preregistered useful window and record a categorical outcome: early/offside, late, synchronized, lane blocked, pass unavailable, or delivery error despite valid timing.
- Score timing against the available feasible corridor, not against whether the phase ended in a goal.

**Scenario and controls (clarification):**
- Replay a fixed phase while varying pass-release time, defensive-line movement and receiver run initiation independently.
- Control receiver starting position/speed, passer body/ball readiness, offside line, pass assistance/latency, visibility and route.
- No valid pass option or no feasible run opportunity is NOT_ASSESSED, not a failure.

**Reason:** aligns the measurement with timing and pass-run synchronization while preventing contamination from speed, position quality, space recognition and pass execution.

## 4. Change impact

| Area | Proposed impact |
|---|---|
| Attribute ID/name | No change |
| Definition / data class | No change; both remain BASELINE_ABILITY |
| Value direction | No change |
| Measurement matrix | Replace/clarify raw-measure and calculation wording only |
| Scenario / controls | Clarify operational details; no new approved threshold |
| Logical mapping / storage | No change |
| Measure IDs | None created |
| 0–99 / OVR / G10 | Remain locked |
| Runtime binding | Remains NOT_AUTHORIZED |

## 5. Acceptance checks before editing the workbook

1. Owner accepts the construct-to-measure correction for both attributes.
2. Source workbook revision increments and records a change note.
3. Sheets 04, 19, 21, 27 and 36 remain internally consistent.
4. No generic physical efficiency field remains as the primary measurement method for either attribute.
5. Backlog and docs record the correction as a source-definition clarification, not as empirical validation.
6. Any formal measure IDs are added only after unit/event/opportunity/provenance fields are finalized.

## 6. Application record

- Applied in `27_AUD002_DO_LUONG`, rows for `ATTR_PHY_02` and `ATTR_ATTACK_04`, columns E–G and I.
- New workbook: `Bo_danh_muc_nen_tang_game_bong_da_v2_2_AUD002_sua_PHY02_ATTACK04.xlsx`.
- No change to attribute IDs/names, definitions, data classes, value directions, taxonomy, scoring, OVR/G10 or runtime binding.
- No formal measure IDs created; no empirical validation claimed.
- See DOC-056 for exact change summary and verification.

## 7. Explicit non-decisions

This proposal does not edit or replace the source workbook, does not create formal measure IDs, does not approve a scoring formula, does not change the data classes, and does not authorize runtime/OVR usage. The project owner must explicitly approve the wording before it is applied to the canonical source.
