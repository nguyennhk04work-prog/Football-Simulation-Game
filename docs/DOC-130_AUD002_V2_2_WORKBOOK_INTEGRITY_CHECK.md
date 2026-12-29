# DOC-130 — AUD-002 V2.2 Workbook Integrity Check

- **Version:** 1.0.0
- **Status:** ATTACHMENT INTEGRITY / STRUCTURAL CHECK VERIFIED; EMPIRICAL VALIDATION AND DB INTEGRATION NOT PERFORMED
- **Related documents:** DOC-055, DOC-056, DOC-016.
- **Artifact:** `Bo_danh_muc_nen_tang_game_bong_da_v2_2_AUD002_sua_PHY02_ATTACK04.xlsx`

## 1. Artifact identity

The project owner supplied the V2.2 workbook as a conversation attachment for review.

- File size: **200,216 bytes**.
- SHA-256: `1019c106911a4da24a16c8d3c5c2b6855e6d99d40995168d198d1d278e88b224`.
- Workbook contains **39 worksheets**, including the AUD-002 review, measurement, calibration, acceptance, schema, dictionary, mapping and subsystem-traceability sheets.
- The binary workbook is still a conversation attachment and is **not present in the current GitHub main tree**. This document records the reviewed artifact checksum; it does not claim that the binary has been committed to GitHub.

## 2. Structural checks performed

The workbook was opened and inspected with an XLSX reader. The following checks were performed against the workbook contents:

| Check | Result |
|---|---|
| Attribute dictionary sheet (04) | 88 attribute IDs, unique |
| Measurement matrix sheet (27) | 88 attribute IDs, unique |
| Logical mapping sheet (36) | 88 attribute IDs, unique |
| Subsystem traceability sheet (37) | 88 attribute IDs, unique |
| ID set equality across sheets 04, 27, 36 and 37 | PASS; no missing or extra IDs |
| ATTR_PHY_02 in measurement matrix | Exactly one row |
| ATTR_ATTACK_04 in measurement matrix | Exactly one row |
| Schema constraints sheet (33) | 28 constraint rows |
| Schema reference-test sheet (34) | 22 test-case rows |

The workbook's results sheet (35) records 22/22 reference checks as PASS. This review inspected that recorded result; it did not independently rerun the workbook's original validator or any database integration test.

## 3. Corrections present in V2.2

### ATTR_PHY_02 — maximum running velocity

- Primary raw measure is peak running velocity (m/s) within a preregistered stable tracking window.
- Time to peak, distance to peak and repeat-trial variability are secondary descriptors, not substitutes for the primary measure.
- The measurement description keeps the 0–10 m split under ATTR_PHY_01.
- Tracking pipeline version, filtering/smoothing, trial quality and uncertainty are recorded as controls.
- Invalid runway or tracking dropout is INVALID/NOT_ASSESSED, not a low-speed observation.

### ATTR_ATTACK_04 — timing of off-ball run

- Primary raw measure is signed run-initiation timing offset relative to a preregistered useful timing window (ms); absolute offset is lower-is-better while early/late direction remains separately classified.
- Secondary measures include arrival-time error, spatial arrival error and onside margin.
- Passer readiness, valid pass window, receiver initiation, ball release and defensive/offside state are timestamped.
- Early/offside, late, synchronized, blocked lane, pass unavailable and delivery error despite valid timing are distinguished.
- No valid pass option or no feasible run opportunity is NOT_ASSESSED, not a failed attempt.

## 4. Invariants preserved by the corrections

The workbook states that V2.2 changes measurement-matrix wording only for ATTR_PHY_02 and ATTR_ATTACK_04. It retains attribute IDs, definitions, data classes, value directions, taxonomy, OVR/G10 policy and runtime gates. No empirical calibration or runtime binding is implied.

## 5. Acceptance boundary

This is an attachment identity and structural consistency check. It does not establish:
- empirical validity, reliability or scientific calibration;
- cohort representativeness or 0–99 anchors;
- database schema/migration/restore integration;
- OVR/G10 formula approval or runtime binding;
- player factual data validation or gameplay acceptance.

The existing DOC-055/DOC-056 owner-approved correction scope remains limited to the two measurement rows. All other AUD-002 gates remain governed by the canonical decision register and the current project handoff.
