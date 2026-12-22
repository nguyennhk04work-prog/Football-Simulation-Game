# DOC-067 — AUD-002 W1 validator implementation and CI result

- **Document ID:** DOC-067
- **Version:** 0.1.0
- **Date:** 2026-12-22
- **Status:** IMPLEMENTATION CANDIDATE — TECHNICAL CI PASS; DOMAIN/PRODUCTION APPROVAL PENDING
- **Parents:** DOC-063 v0.4.0, DOC-064 v0.1.0, DOC-065 v0.1.0, DOC-066 v0.1.0, DEC-027

## 1. Result

An additive W1 implementation candidate has been committed to the repository. GitHub Actions run **51004438026** completed with **success** and executed both the existing W0 checks and the new W1 checks.

Run: https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51004438026

The successful job explicitly contains these steps:
- compile Python validator/tests;
- run existing W0 measurement-contract unit tests;
- run the 88-attribute registry structural validator;
- install the isolated W1 JSON Schema dependency;
- run W1 schema and semantic unit tests;
- run the W1 CLI against the three synthetic PHY_03 fixtures.

This is a technical structural/semantic test result only. It is not domain approval, empirical validation, scientific validation, a production database contract or gameplay/runtime authorization.

## 2. Files added

- `schemas/aud002_w1/fixture.schema.json` — JSON Schema Draft 2020-12 candidate, structurally aligned to DOC-063 v0.4.0.
- `requirements-w1.txt` — pinned W1-only dependency: `jsonschema==4.23.0`.
- `tools/measurement_contract/w1/__init__.py`
- `tools/measurement_contract/w1/schema_validator.py`
- `tools/measurement_contract/w1/semantic_validator.py`
- `tools/measurement_contract/w1/cli.py`
- `tools/measurement_contract/w1/tests/test_w1.py`

Existing W0 validator, W0 tests and registry validator were not edited. W1 dependency is not imported by W0.

## 3. Enforced W1 checks

The current implementation candidate checks:
- Draft 2020-12 schema validity and the supported fixture schema version;
- required envelope and typed record structures;
- separate fixture execution and opportunity assessment namespaces;
- unique event, opportunity, observation and annotation IDs;
- event, observation, opportunity, annotation and endpoint evidence references;
- exact declared version references for synthetic event vocabularies and measurement dictionaries;
- timestamp format and actor consistency when an actor is declared;
- explicit source-unavailable reason;
- separate eligible-opportunity and endpoint-assessable denominator scopes;
- endpoint-specific denominator identity, rule/version and inclusion;
- eligible/ineligible cohort consistency;
- endpoint CENSORED cannot be counted in its own endpoint-assessable complete-case denominator;
- assessed endpoint must reference an observation; censored endpoint must not fabricate one;
- expected assessment opportunity, denominator and endpoint declarations must match the fixture's actual records;
- UNRESOLVED/QUARANTINED/UNSUPPORTED_VERSION are not reported as VALID.

The checks validate declared structure and consistency. They do not adjudicate the truth of the domain labels, choose estimands, prove construct validity or calculate ratings.

## 4. Synthetic PHY_03 slice

The CLI and tests cover:
- AG-01: eligible, assessed preplanned trial;
- AG-03: ineligible/invalid trial excluded from the eligible cohort and endpoint denominator;
- AG-05: eligible opportunity retained in the eligible-opportunity cohort; observed endpoints remain assessed; stabilization endpoint is censored and excluded from its own endpoint-assessable denominator.

All fixture values, events, actors and adjudications remain synthetic. They are not player data, performance norms, calibration or empirical evidence. Source workbook/definition provenance remains explicitly unavailable in these fixtures.

## 5. CI and compatibility

Run **51004438026**: SUCCESS. The job confirms the W0 unit-test step and 88-attribute registry structural check passed, followed by W1 dependency installation, W1 tests and the W1 fixture CLI.

The workflow now runs W1 on changes to the W1 package, schema, pinned dependency, fixture slice and workflow itself. W1 is additive; W0 commands and modules remain unchanged.

## 6. Known limitations and next gates

1. DOC-063 remains a candidate schema design; this JSON Schema is an implementation candidate and must be reviewed against all DOC-063 clauses before being treated as canonical.
2. Only three PHY_03 PREPLANNED synthetic fixtures are exercised. This does not cover the remaining 64 scenario rows, all 14 attribute IDs, or all 88 attributes.
3. Production event vocabulary and measurement dictionary are not approved.
4. Eligibility, endpoint completeness, attribution and denominator policy still require domain/measurement review.
5. Complete-case denominator suitability is estimand-specific. No censoring-aware estimator, weighting, imputation or assumptions are selected here.
6. AUD-002 V2.2 workbook/source provenance has not been independently verified in this implementation pass.
7. No production DB/DDL, migration, import pipeline, telemetry integration or save-game persistence is implemented.
8. No formal measure IDs, thresholds, 0–99 ratings, weights, OVR/G10, runtime binding or gameplay effects are created or enabled.
9. DEC-027 remains in force: TECH_02/BALL_01 shared first-touch research must not produce independent ability-score outputs.

## 7. Commits

Implementation and correction commits include:
- W1 package/schema/test baseline: `3eee0a9caea08889b42ff7bb6e155784c3cb7579`
- CI workflow W1 execution: `447e00e14926bf0c4848d96e133e8f1328f8aff1`
- W1 endpoint-scope and semantic consistency corrections: `678624d793fa688f2f9daab263339b5e42010fd2`, `f50e701f3cdd4e87a0e4ddf9ac1b21da17990524`
- W1 unresolved/version result handling: `f8e205eb3042faaad7b66a20aa37daf7488e6aa4`
- W1 regression tests: `cbc6b0a38a1c47fe271f240b7e8aa95f23360593`
- Workflow fixture-path trigger: `5961d7b85faa1e57f9b58719d826ff882d4f8e31`

DOC-067 records a narrow implementation and CI milestone only; it does not supersede DOC-063, DOC-064, DOC-065 or domain-owner approval.
