# DOC-034 — AUD-002 Candidate Brief Coverage Matrix (88 Attributes)

- **Document ID:** DOC-034
- **Version:** 0.1.0
- **Date:** 2026-12-22
- **Status:** COVERAGE INDEX — ALL ENTRIES REMAIN PROPOSALS
- **Source of truth:** Workbook V2.1, sheet 27; source dictionary sheet 04; DOC-019 and DOC-026.

## 1. Coverage summary

| Workstream | Attribute count | Candidate brief documents | Status |
|---|---:|---|---|
| Repeated generic measurement template | 53 | DOC-020 through DOC-025 | Candidate analysis drafted for 53/53 |
| Specialized measurement proposals | 35 | DOC-027 through DOC-033 | Triage and candidate briefs drafted for 35/35 |
| **Total** | **88** | **DOC-020 through DOC-033** | **88/88 candidate brief coverage** |

This is document/analysis coverage only. It is not approval of measurement components, protocol, units, validators, calibration, or empirical validity.

## 2. Specialized 35-row coverage

| Brief | Attribute IDs | Count |
|---|---|---:|
| DOC-028 — Specialized technical | ATTR_TECH_01, ATTR_TECH_04, ATTR_TECH_06, ATTR_TECH_07, ATTR_TECH_10, ATTR_TECH_12, ATTR_TECH_13, ATTR_TECH_15, ATTR_TECH_19 | 9 |
| DOC-029 — Specialized physical | ATTR_PHY_02, ATTR_PHY_05, ATTR_PHY_06, ATTR_PHY_07, ATTR_PHY_08, ATTR_PHY_11 | 6 |
| DOC-030 — Specialized mental | ATTR_MENTAL_04 | 1 |
| DOC-031 — Specialized attack/defense | ATTR_ATTACK_04, ATTR_ATTACK_06, ATTR_DEF_02, ATTR_DEF_05 | 4 |
| DOC-032 — Specialized goalkeeper | ATTR_GK_01, ATTR_GK_03, ATTR_GK_09 | 3 |
| DOC-033 — Ball/movement/condition | ATTR_BALL_02, ATTR_MOVE_01, ATTR_MOVE_03, ATTR_MOVE_04, ATTR_MOVE_06, ATTR_MOVE_07, ATTR_COND_02 | 7 |
| DOC-027 — Special classes | ATTR_COND_03, ATTR_COND_04, ATTR_COND_05, ATTR_MOVE_05, ATTR_GK_07 | 5 |
| **Total** |  | **35** |

## 3. Generic 53-row coverage

| Brief | Attribute group | Count |
|---|---|---:|
| DOC-020 | Technical | 10 |
| DOC-021 | Physical | 5 |
| DOC-022 | Mental/cognitive | 10 |
| DOC-023 | Attack/defense | 13 |
| DOC-024 | Goalkeeper/ball interaction | 12 |
| DOC-025 | Movement/condition | 3 |
| **Total** |  | **53** |

The exact generic-template IDs are enumerated in DOC-019 and DOC-020 through DOC-025.

## 4. Source reconciliation

Workbook V2.1 source dictionary contains 88 attribute IDs. Measurement matrix contains 88 rows and 88 unique IDs. The 53 generic-template rows plus 35 specialized rows reconcile to 88/88 with no omitted or duplicated attribute IDs at the time of this audit.

## 5. Remaining gates

1. Domain review of candidate dimensions and construct boundaries.
2. Attribute-level decision on which candidate dimensions are accepted, rejected, or left unresolved.
3. Component decomposition with stable measure IDs only after review.
4. Unit, raw direction, denominator, protocol, provenance, uncertainty and missingness definitions.
5. Positive/negative fixture design and validator expansion.
6. Empirical validation and independent review.
7. Only after separate authorization: persistence/DDL and runtime/gameplay consumers.

## 6. Non-decisions

No candidate in DOC-020 through DOC-033 is automatically approved by this index. No attribute is renamed, merged, removed or reclassified. OVR remains excluded by default; runtime binding remains not authorized; no empirical validation is claimed.


## 7. Machine-readable ledger and CI result

The machine-readable ledger is stored at `data/measurement_contract/brief_coverage.csv` with 88 data rows (89 lines including the header), one per source attribute ID. Every row is explicitly marked `DRAFTED_NOT_APPROVED`, `PENDING_DOMAIN_REVIEW`, `NOT_CREATED`, and `NOT_VALIDATED`; runtime remains `NOT_AUTHORIZED` and OVR remains `EXCLUDED_BY_DEFAULT`.

GitHub Actions run #12 (50986244649), commit `cbeaaf5b79a53e0fa51f61f9231a9e7fc0a3613b`, completed successfully: 30/30 unit tests passed; the attribute registry reported 88/88 structural pass; candidate brief coverage reported 88/88 structural pass. This validates ledger structure and safety-state invariants only, not domain correctness, measurement contracts, calibration, or empirical validity.
