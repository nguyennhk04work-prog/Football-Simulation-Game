# DOC-056 — AUD-002 V2.2 Source Measurement Corrections Applied

- **Document ID:** DOC-056
- **Version:** 1.0.0
- **Date:** 2026-12-22
- **Status:** APPLIED — STRUCTURAL CHECKS PASSED; EMPIRICAL VALIDATION NOT PERFORMED
- **Parent:** DOC-054, DOC-055
- **Source baseline:** AUD-002 V2.1 workbook, sheet 27
- **Output:** `Bo_danh_muc_nen_tang_game_bong_da_v2_2_AUD002_sua_PHY02_ATTACK04.xlsx`

## 1. Approval and scope

The project owner approved the two source-matrix corrections in DOC-055. A new V2.2 workbook copy was created; V2.1 was not overwritten. The changes are restricted to measurement matrix wording for ATTR_PHY_02 and ATTR_ATTACK_04.

## 2. Applied corrections

### ATTR_PHY_02 — maximum running velocity

- Primary raw measure: peak running velocity (m/s) in a preregistered stable tracking window.
- Supporting descriptors: time to peak (s), distance to peak (m), and repeat-trial variability; these do not replace the primary measure.
- Calculation: versioned tracking pipeline and preregistered filtering; report trial-level values, quality flags and uncertainty. Keep the 0–10 m split under ATTR_PHY_01.
- Controls: start posture/velocity, footwear, surface, slope/wind, fatigue/load, ball condition, tracking frame rate and velocity estimator.
- Invalid runway/tracking trials are INVALID/NOT_ASSESSED, not low-speed observations.
- Running economy and fatigue decline are excluded from the primary construct.

### ATTR_ATTACK_04 — timing of off-ball run

- Primary raw measure: signed run-initiation offset relative to a preregistered useful timing window (ms).
- Secondary measures: arrival-time error (ms/s), spatial arrival error (m), and onside margin (m or frame/time offset).
- Calculation: timestamp passer readiness, valid release window, receiver initiation, ball release and defensive/offside state. Classify early/offside, late, synchronized, lane blocked, pass unavailable, or delivery error despite valid timing.
- Controls: vary pass release, defensive-line movement and receiver initiation independently; control receiver start state, passer readiness, offside line, pass assistance/latency, visibility and route.
- No valid pass option or no feasible run opportunity is NOT_ASSESSED, not a failure.
- Pass-delivery error and receiver maximum speed are not part of the primary timing measure.

## 3. Invariants

The following remain unchanged:
- Attribute IDs and names.
- Definitions, data classes and value directions.
- Taxonomy and storage mapping.
- Formal measure IDs (none created).
- 0–99 calibration, OVR and G10.
- Runtime gameplay binding and scoring formulas.

## 4. Verification

- Confirmed both target IDs exist exactly once in sheet 27.
- Confirmed only measurement fields E, F, G and I were changed for the two target rows.
- Confirmed the workbook was saved as a new V2.2 file and the V2.1 source file was preserved.
- No empirical dataset, scientific validation, DB integration or gameplay build was run as part of this change.

## 5. Follow-up

Continue W1 measurement clarification for the remaining generic/underspecified rows. Formal measurement registry and validator implementation must wait until raw measures, units, event windows, opportunity denominators, provenance and status semantics are sufficiently specified.
