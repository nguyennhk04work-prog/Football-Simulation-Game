# DOC-018 — AUD-002 Machine-readable Registry Staging

- **Document ID:** DOC-018
- **Version:** 0.1.0
- **Date:** 2026-12-22
- **Status:** STAGING — NOT A VALIDATED MEASUREMENT CONTRACT
- **Scope:** Establish a stable machine-readable index for all 88 AUD-002 attributes before decomposing individual measurement components.

## 1. Registry artifact

Canonical staging index: `data/measurement_contract/attribute_registry.csv`.

The CSV has 88 data rows and stable existing attribute IDs. It records group/name identity and explicit staging states. It is deliberately not a complete measurement contract.

## 2. Meaning of fields

| Field | Meaning |
|---|---|
| attribute_id | Existing stable attribute identifier; do not rename in this stage |
| group_id / group_name / name_vi | Identity metadata copied from the source dictionary |
| contract_status | `PENDING_DECOMPOSITION` until all components and rules are reviewed |
| data_shape | `TBD`; scalar/rate/vector/event/temporal/categorical/risk must be evidenced per component |
| unit_code | `TBD`; never infer a unit from a display scale |
| runtime_binding | `NOT_AUTHORIZED`; trace proposals do not enable runtime consumers |
| ovr_policy | `EXCLUDED_BY_DEFAULT`; no weighting approved |

## 3. Source-of-truth and preservation

Source workbook: `Bo_danh_muc_nen_tang_game_bong_da_v2_1_AUD002_anh_xa_88_thuoc_tinh.xlsx`.

Reference sheets:
- `04_TU_DIEN_THUOC_TINH`: attribute identity and source definition.
- `27_AUD002_DO_LUONG`: proposed raw measures, scenarios, controls and acceptance gates.
- `36_AUD002_ANH_XA_88`: logical storage, fallback, override and gameplay gates.
- `37_AUD002_TRACE_SUBSYSTEM`: proposed subsystem consumers and binding state.

The CSV is an index, not a replacement for those source texts. The next registry revision must preserve source wording and attach every normalized component to its source row/field. No unit, numerator, denominator, protocol, method, uncertainty or validation rule is invented here.

## 4. Required decomposition for each attribute

Each attribute may have one or more component records. Every component must receive a stable `measure_id` and explicitly define:
1. data shape and raw value type;
2. unit and dimension;
3. numerator/denominator or event eligibility when applicable;
4. raw direction, distinct from normalized score direction;
5. scenario and controlled protocol;
6. method, protocol and normalization versions;
7. source/provenance and timestamp semantics;
8. uncertainty/confidence and missingness behavior;
9. validation rules and acceptance evidence.

Use `TBD` or `PENDING` when source evidence is insufficient. Do not create placeholder measure IDs that imply a decomposition has been approved.

## 5. Gate and constraints

- Registry row coverage: 88/88 identities.
- Measurement component coverage: not yet established.
- Validator coverage: remains the existing six-attribute pilot until separately expanded and tested.
- Empirical validation: 0/88 at the last audit baseline.
- OVR, G10 and gameplay use remain locked.
- No runtime binding is authorized.
- No physical DDL or production migration is in scope for this staging step.

## 6. Acceptance checks for this staging revision

- Exactly 88 data rows.
- All attribute IDs unique and non-empty.
- All IDs retain the source dictionary's identity.
- All rows explicitly remain pending decomposition.
- No inferred units, measure IDs, empirical values or gameplay permissions.

This staging artifact is a traceable index only. It must not be consumed as a validated measurement registry.

## 7. Structural validator and CI

Added `tools/measurement_contract/registry_validator.py` as a standard-library-only structural guard. It checks the 88-row count, required columns, unique/non-empty IDs, identity fields, pending decomposition state, TBD shape/unit, and the non-authorized runtime / excluded-by-default OVR gates.

Five fixture tests cover valid registry, wrong row count, duplicate IDs, attempted runtime/OVR unlock, and missing columns. GitHub Actions now also triggers when `data/measurement_contract/**` changes and runs the registry structural guard after the existing measurement-contract unit tests.

This is structural CI coverage only. It does not establish component decomposition, measurement validity, scientific calibration, or validator coverage for 88 attributes. CI execution remains pending until GitHub reports a completed run.


## 8. CI correction note

The first workflow run after adding the registry tests failed in the negative fixture for missing columns: the CSV test writer rejected extra dictionary keys before the validator could inspect the intentionally incomplete header. This was a test-fixture construction defect, not a registry-data defect. The fixture now uses extrasaction=ignore so it writes only the selected test columns. The subsequent GitHub Actions result has not yet been confirmed; do not treat CI as passing until that run completes.


## 9. Verified CI result

GitHub Actions run #8 (50984965986), on commit 3085069bc412b99aae7897cda7ba20dc07b78c66, completed successfully. CPython 3.12 compileall passed; all 25 unit tests passed (20 existing pilot contract tests plus 5 registry structural fixtures); the registry structural command reported `AUD-002 registry structural validation: 88/88 PASS`.

Interpretation: the staging CSV has structural integrity and its safety gates are enforced by CI. This does not mean that all 88 measurement contracts are decomposed, that validator rules cover all 88 attributes, or that any attribute has empirical/scientific validation.
