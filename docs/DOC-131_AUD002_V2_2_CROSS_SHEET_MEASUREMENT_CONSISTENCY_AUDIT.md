# DOC-131 — AUD-002 V2.2 Cross-Sheet Measurement Consistency Audit

- **Document ID:** DOC-131
- **Version:** 0.1.0
- **Date:** 2026-12-31
- **Status:** DOCUMENTARY FINDING — SOURCE OWNER DECISION REQUIRED; NO WORKBOOK EDIT AUTHORIZED
- **Related:** DOC-055, DOC-056, DOC-058, DOC-130
- **Artifact inspected:** `Bo_danh_muc_nen_tang_game_bong_da_v2_2_AUD002_sua_PHY02_ATTACK04.xlsx`
- **Artifact identity:** 200,216 bytes; SHA-256 `1019c106911a4da24a16c8d3c5c2b6855e6d99d40995168d198d1d278e88b224`; 39 worksheets.
- **Inspection method:** Opened the supplied XLSX and directly compared the corresponding records in sheets 27, 36 and 37. This is a documentary cross-sheet audit, not empirical validation.

## 1. Executive finding

The supplied binary exactly matches the artifact identity recorded in DOC-130. The approved V2.2 corrections are present in sheet 27 for `ATTR_PHY_02` and `ATTR_ATTACK_04`. However, sheet 36 (logical mapping) still contains the pre-correction raw-measure/method wording for those same attributes.

This creates an internal inconsistency inside the same workbook:
- Sheet 27 presents the corrected operational measurement contract.
- Sheet 36 presents duplicated measurement fields that still describe the old physical maintenance/cost construct.
- Sheet 37 is a subsystem-consumer trace and does not duplicate the measurement units/method; its read-only/proposed binding status remains consistent with the current governance gate.

The discrepancy is not evidence that the V2.2 correction itself is wrong. It is a propagation/consistency gap between the measurement matrix and the logical mapping sheet.

## 2. Exact discrepancies

### 2.1 ATTR_PHY_02 — Tốc độ tối đa

**Sheet 27 (corrected V2.2):**
- Primary raw measure: peak running velocity in a preregistered stable tracking window (m/s).
- Supporting descriptors: time to peak (s), distance to peak (m), repeat-trial variability.
- Primary direction: `HIGHER_IS_BETTER`; secondary descriptors are not merged into the primary measure.
- Method: versioned tracking pipeline and preregistered filtering/smoothing; report trial-level values, quality flags and uncertainty; keep the 0–10 m split under ATTR_PHY_01.

**Sheet 36 (not propagated):**
- Raw-measure field still says `m/s, m, s; độ dốc suy giảm (%/khối lượng tải)`.
- Method field still says `Hiệu suất duy trì/chi phí vận động sau hiệu chỉnh`.

**Finding:** the raw-measure field retains a fatigue-decline descriptor that is explicitly excluded from the corrected primary construct, and the method field still operationalizes maintenance efficiency / movement cost rather than peak running velocity.

### 2.2 ATTR_ATTACK_04 — Canh thời điểm chạy chỗ

**Sheet 27 (corrected V2.2):**
- Primary raw measure: signed run-initiation timing offset relative to a preregistered useful timing window (ms); absolute offset is lower-is-better while early/late direction remains separately classified.
- Secondary measures: arrival-time error (ms/s), spatial arrival error (m), onside margin (m or frame/time offset).
- Method: timestamp passer readiness/valid release window, receiver initiation, ball release and defensive/offside state; classify early/offside, late, synchronized, lane blocked, pass unavailable, or delivery error despite valid timing.
- No valid pass option or no feasible run opportunity is `NOT_ASSESSED`, not failure.

**Sheet 36 (not propagated):**
- Raw-measure field says `m/s, m, s; độ dốc suy giảm (%/khối lượng tải)`.
- Method field says `Hiệu suất duy trì/chi phí vận động sau hiệu chỉnh`.

**Finding:** both duplicated fields are from a physical maintenance/cost construct and do not measure run initiation timing, arrival error or onside margin.

## 3. Why this matters

Sheet 36 labels these columns as raw measure/unit and method/indicator. They are not merely descriptive notes: downstream readers could use them to design telemetry, measurement IDs, calibration or subsystem bindings. Leaving stale values there can:
- reintroduce the exact construct contamination DOC-055 intended to remove;
- make a future consumer choose speed/fatigue or movement-cost signals for ATTR_ATTACK_04;
- undermine audit traceability between the measurement contract and logical storage mapping;
- produce inconsistent implementations even though sheets 04, 27, 36 and 37 contain matching attribute IDs.

The existing structural ID-equality checks in DOC-130 do not detect semantic equality of duplicated measurement fields.

## 4. Recommended controlled resolution

This document does **not** silently edit the workbook or expand the already approved DOC-055 scope. The project owner should choose one of the following before a new workbook revision is issued:

1. **Propagate the approved V2.2 measurement wording into sheet 36 only:** update the raw-measure/unit and method fields for these two rows so they reference the already-approved sheet-27 protocol; retain IDs, definitions, data classes, directions, storage entities, OVR/G10 policy and runtime locks. Record a new workbook revision and change log.
2. **Make sheet 27 the sole authoritative measurement source:** explicitly mark the duplicated sheet-36 raw-measure/method columns as non-authoritative references to sheet 27, and add a machine-checkable source pointer. This avoids duplicating mutable measurement definitions but requires an explicit workbook design decision.

Option 1 is the smaller content change; option 2 is the stronger long-term single-source-of-truth design. Neither is applied by this audit.

## 5. Required validation for any approved follow-up

- Verify each target attribute occurs exactly once in sheets 27 and 36.
- Verify the sheet-36 measurement reference matches the selected authority model for sheet 27.
- Assert that `ATTR_PHY_02` primary unit is m/s and that running economy/fatigue decline is not the primary measure.
- Assert that `ATTR_ATTACK_04` primary measure is signed timing offset in ms, with early/late classification retained; maximum running speed and pass-delivery error remain separate.
- Verify no attribute ID, name, definition, data class, value direction, taxonomy or storage entity changed.
- Verify `NOT_ASSESSED` opportunity semantics are preserved for ATTACK_04.
- Re-run workbook structural checks and semantic cross-sheet checks; record exact artifact size and SHA-256.
- Keep empirical validation, cohort calibration, 0–99, OVR/G10 and runtime binding as separate locked gates.

## 6. Explicit non-decisions

- No V2.3 workbook has been created or modified.
- No formal measure IDs have been created.
- No score, percentile, calibration anchor, OVR/G10 contribution or runtime binding is approved.
- No empirical validity or reliability is claimed.
- The source definitions and previously approved DOC-055/DOC-056 scope remain unchanged pending an explicit owner decision.
