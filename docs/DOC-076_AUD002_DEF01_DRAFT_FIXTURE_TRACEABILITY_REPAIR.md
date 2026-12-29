# DOC-076 — DEF_01 Draft Fixture Traceability Repair

- **Document ID:** DOC-076
- **Version:** 0.1.0
- **Date:** 2026-12-29
- **Status:** PROPOSED ENGINEERING REPAIR — DRAFT ONLY — VALIDATION PENDING
- **Parent:** DOC-075, DOC-069, DOC-073
- **Baseline:** official GitHub branch docs/project-control-master-handoff-20261226

## 1. Purpose and boundary

Repair the traceability defects identified in DOC-075 without changing the v0.5.0 draft schema, DOC-069/073 domain requirements, production v0.4.0 schema/CLI, source definitions or measurement registry.

The five original files remain untouched as historical audit evidence:
- `fixtures/aud002_w1/v050_draft/def_01/DA-01_draft.json` through `DA-05_draft.json`.

Five additive replacements were created under:
`fixtures/aud002_w1/v050_draft/def_01/repaired/`.

They remain synthetic v0.5 draft fixtures, not production CLI inputs and not domain-approved measurement cases.

## 2. Repair actions

All five repaired fixtures:
- use `task_id = DEF01-COGNITION-SYNTHETIC` and unique DEF_01 episode/actor identifiers;
- retain only `ATTR_DEF_01` in attribute identity;
- remove PHY_03 task family, AG-01 episode, PHY_03 eligibility rule, PHY_03 endpoint assessments, PHY_03 stabilization denominator, PHY_03 assertion and PHY_03 measurement dictionary;
- use empty denominator membership and `eligibility_state = UNKNOWN`, `observation_state = UNRESOLVED`;
- keep actor-view, cue/detection, event and annotation records distinct;
- keep visibility adjudication unresolved and confidence uncalibrated;
- do not infer missed threat, eligible cue or false alarm from missing/ambiguous evidence.

### Row-specific handling
- **DA-01:** candidate visible cue, but visibility adjudication remains UNRESOLVED; no denominator membership.
- **DA-02:** candidate occlusion, but adjudication remains UNRESOLVED; no scored exclusion or missed-threat result.
- **DA-03:** independent non-cue exposure event is represented separately from cue events; no cue event is present; exposure/false-alarm adjudication remains UNRESOLVED.
- **DA-04:** ambiguous actor view remains UNRESOLVED; no detection failure is inferred.
- **DA-05:** later goal event is retained separately and is not referenced by detection or visibility evidence; response remains UNRESOLVED, not NOT_DETECTED.

## 3. New files

- `fixtures/aud002_w1/v050_draft/def_01/repaired/DA-01_traceability_repaired.json`
- `fixtures/aud002_w1/v050_draft/def_01/repaired/DA-02_traceability_repaired.json`
- `fixtures/aud002_w1/v050_draft/def_01/repaired/DA-03_traceability_repaired.json`
- `fixtures/aud002_w1/v050_draft/def_01/repaired/DA-04_traceability_repaired.json`
- `fixtures/aud002_w1/v050_draft/def_01/repaired/DA-05_traceability_repaired.json`

The isolated draft test file `tools/measurement_contract/w1/tests/test_v050_scenario_fixtures.py` now includes `test_defensive_awareness_traceability_repaired_rows`, covering v0.5 draft schema + semantic harness validation, DEF_01-only identity, removal of PHY_03 references, unresolved state/no denominator, independent non-cue event, and no later-goal evidence leakage.

## 4. Verification status

**Fetch-back / content inspection: PASS**
- All five repaired JSON files were fetched back from the official branch.
- All five parse as JSON.
- All five carry only `ATTR_DEF_01`.
- All five use the DEF01 synthetic task family.
- All five have UNKNOWN / UNRESOLVED state and empty denominator membership.
- A string scan found no PHY03 references in any repaired fixture.
- The updated draft test file was fetched back and the new test method was confirmed present.

**Schema / semantic execution: NOT RUN**
- No local Python environment was executed in this review.
- GitHub Actions was not run: the measurement-contract workflow is configured for pushes to `main` or pull requests; this work is on the project-control branch and no PR was opened.
- Therefore no JSON Schema PASS, semantic-validator PASS, CI PASS or production CLI PASS is claimed.

## 5. Remaining blockers

1. DOC-069 typed actor-view evidence and anti-hindsight requirements still require a reviewed contract and semantic enforcement.
2. Visibility vocabulary, evidence basis, cue taxonomy, cue-onset and non-cue exposure adjudication remain unresolved domain/contract decisions.
3. The v0.5.0 schema remains draft-only and is not loaded by the production v0.4.0 CLI.
4. The five original DA draft fixtures remain in place and should be treated as superseded defective evidence, not current valid coverage.

## 6. Disposition

The traceability repair is an additive draft engineering candidate. It does not close the DEF_01 domain blocker, establish false-alarm/missed-threat measurement validity, authorize scoring, or change any production contract. Next step is to run the isolated v0.5 test suite in CI after an authorized PR or approved workflow route, then review the remaining DOC-069 contract gaps.


## 7. Isolated CI validation PR

Because the project-control branch diverges from `main` (269 commits ahead, 1 behind at time of comparison), the full working branch was not used as a PR head. A clean validation branch was created from `main` and populated only with the five additive repaired fixtures plus the focused test update.

- Validation branch: `session05/def01-fixture-validation-20261229`
- Draft PR: [#116 — Validate repaired DEF_01 v0.5 draft fixtures](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/pull/116)
- PR head commit: `f1e470be1ad26e188b586cd8b9bb8298ae90f515`
- Changed files: 6 (five fixtures + one test file); no schema or validator changes.
- GitHub Actions run: [AUD-002 Measurement Contract Tests #52427054761](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/52427054761)
- Latest observed state: **QUEUED / PENDING**. No test conclusion is available yet.
- PR remains **DRAFT / OPEN / NOT MERGED**. No merge or production promotion is authorized by this validation action.

The validation PR is isolated from the project-control branch. The canonical project-control branch retains the repaired fixtures, DOC-076 and Master Handoff independently.

### CI result — 2026-12-29

The isolated PR workflow completed successfully:
- Run: [#52427054761](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/52427054761)
- Overall conclusion: **SUCCESS**
- Job: `Python unit tests` — SUCCESS.
- `Compile validator and tests` — SUCCESS.
- `Run measurement contract unit tests` — SUCCESS.
- `Validate 88-attribute registry structure` — SUCCESS.
- `Run W1 schema and semantic tests` — SUCCESS.
- `Validate isolated v0.5 typed-draft scenario fixtures` — SUCCESS, including the new DA-01..DA-05 repaired-fixture test.
- All existing synthetic W1 fixture validation steps in this workflow also completed successfully.

**Scope qualification:** This establishes that the additive repaired fixtures pass the isolated v0.5.0 draft JSON Schema and semantic harness under this workflow, and that the wider existing measurement-contract workflow passed on the PR head. It does not establish domain validity, empirical validity, production v0.4 CLI integration, scoring readiness, or authorization to merge/promote. PR #116 remains DRAFT / OPEN / NOT MERGED.
