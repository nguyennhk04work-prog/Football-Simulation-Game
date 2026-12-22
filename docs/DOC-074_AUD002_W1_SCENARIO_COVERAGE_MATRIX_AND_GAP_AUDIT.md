# DOC-074 — AUD-002 W1 Scenario Coverage Matrix and Gap Audit

- **Document ID:** DOC-074
- **Version:** 0.3.0
- **Date:** 2026-12-22
- **Status:** ENGINEERING COVERAGE AUDIT — BASELINE INVENTORY; DOMAIN/MEASUREMENT APPROVAL REQUIRED
- **Parents:** DOC-061 v0.2.0, DOC-062 v0.2.0, DOC-063 v0.4.0, DOC-068, DOC-069, DOC-071, DOC-072, DOC-073
- **Machine-readable companion:** `data/measurement_contract/w1/coverage_matrix.csv`

## 1. Purpose and scope

This document maps every scenario row in DOC-062 to the currently inspected schema, fixture, validator and test artifacts. It is an inventory of implementation coverage, not approval of candidate protocols or proof of football construct validity.

The audit uses the 67 fixture IDs explicitly listed in DOC-062 v0.2.0. It preserves the 13 fixture groups and 14 source attribute IDs; FT-01..FT-07 is one shared research group for ATTR_TECH_02 and ATTR_BALL_01 under DEC-027.

## 2. Coverage result

| Coverage class | Scenario rows | Meaning |
|---|---:|---|
| Executable synthetic slice | 50 | AG-01..AG-05, CC-01..CC-05, DR-01..DR-05, TB-01..TB-05, CR-01..CR-05, FN-01..FN-05, SH-01..SH-05, AP-01..AP-04, OM-01..OM-05 and GK-01..GK-06 have fixture/test evidence; positive fixtures use the v0.4 W1 CLI CI path and GK-05 is an expected-rejection negative test |
| Typed draft, partial only | 17 | FT-01..07, ES-01..05, DA-01..05 have some typed representation in the separate v0.5 draft; representative unit tests exist, but no per-row fixture suite and no production CLI integration |
| Design only | 0 | All DOC-062 scenario rows now have at least a row-specific fixture/test path; 17 typed-draft rows remain separate and are not production CLI coverage |

**Total: 67/67 scenario rows inventoried.** 50/67 rows (74.6%) have confirmed fixture-plus-CLI evidence. The 17 typed-draft rows must not be counted as executable W1 coverage. No DOC-062 scenario remains design-only. The 17 typed-draft rows remain separate from production v0.4 CLI coverage and must not be counted as fully executable production fixtures.

## 3. Group-level findings

| Group | Rows | Current state | Main gap |
|---|---:|---|---|
| FT — shared first touch | 7 | Typed draft + reference/chronology and duplicate canonical-ID/denominator guards; no per-row fixtures | Reachability, lifecycle, post-contact horizon, alias-level physical-event deduplication and per-case fixtures |
| CC — close control | 5 executable, 0 design only | CC-01..CC-05 now have row-specific fixtures, focused tests and production v0.4.0 CLI evidence | Domain approval remains open for playable-envelope geometry, challenge-window eligibility, tracking censoring and outcome attribution |
| DR — dribbling | 5 executable, 0 design only | DR-01..DR-05 have row-specific fixtures, focused tests and production v0.4.0 CLI coverage; DR-05 interruption outcome is censored | Domain approval remains open for defender/lane feasibility, bypass semantics, post-bypass retention horizon and foul/contact interruption attribution |
| TB — through ball | 5 executable, 0 design only | TB-01..TB-05 have row-specific fixtures, focused tests and production v0.4.0 CLI validation; passer delivery, receiver timing and defender access are separated | Domain approval remains open for corridor feasibility, receiver-run timing, release pace and defender-access attribution |
| CR — crossing | 5 executable, 0 design only | CR-01..CR-05 have row-specific fixtures, focused tests and production v0.4.0 CLI validation; open-play, set-piece, cut-back and blocked-before-release are distinct | Domain approval remains open for target geometry, delivery trajectory and receiver-contest feasibility |
| FN — finishing | 5 executable, 0 design only | FN-01..FN-05 have row-specific fixtures, focused tests and production v0.4.0 CLI validation; target intent, shot execution, keeper outcome and blocked-before-contact are separated | Domain approval remains open for target-plane semantics, shot execution descriptors and keeper/deflection attribution |
| SH — shielding | 5 executable, 0 design only | SH-01..SH-05 have row-specific fixtures, focused tests and production v0.4.0 CLI validation; pressure eligibility, access path, intentional release and tracking interruption are distinct | Domain approval remains open for pressure eligibility, access geometry, shielding attribution and interruption/censoring policy |
| AG — agility | 5 | 5 executable | AG-02 now has an explicit visible-cue synthetic case and separate cue-to-movement latency; real visibility rules remain unapproved |
| AP — attacking positioning | 4 executable, 0 design only | AP-01..AP-04 have row-specific fixtures, focused tests and production v0.4.0 CLI validation; feasible choice set, endpoint/path separation, fixed no-choice assignment and no-reception state are distinct | Domain approval remains open for role/phase provenance, feasible choice-set construction and versioned position-quality rubric |
| OM — off-ball movement | 5 executable, 0 design only | OM-01..OM-05 have row-specific fixtures, focused tests and production v0.4.0 CLI validation; lane creation, movement volume, decoy/team-space effect, multi-runner allocation and HOLD_SUPPORT are separated | Domain approval remains open for utility rubric, team-space attribution/allocation and movement episode boundaries |
| ES — exploiting space | 5 | Typed draft + representative tests | Visibility/actionability, closure boundary and feasible-action-set semantics |
| DA — defensive awareness | 5 | Typed draft + representative tests | Cue taxonomy, false-alarm exposure, occlusion eligibility and timeout |
| GK — catching | 6 executable, 0 design only | GK-01..GK-06 have row-specific fixtures/tests; GK-05 is a negative expected-rejection case for circular catchability ground truth | Domain approval remains open for independent catchability adjudication, punch-appropriate classification and uncertainty policy |

## 3.1 FT shared-first-touch update

The isolated v0.5 draft harness now rejects duplicate canonical event IDs, duplicate canonical opportunity IDs (including a non-unique referenced reception opportunity), and repeated denominator-membership signatures within that canonical opportunity. Three additional synthetic negative tests exercise these guards.

This is narrower than full physical-event deduplication: two separately minted IDs that describe the same real-world contact cannot be recognized as aliases without an approved upstream identity rule. Reachability, reception lifecycle, post-contact horizon and first-contact eligibility remain unresolved. The FT group therefore remains **DRAFT_TYPED_PARTIAL**, not executable fixture coverage and not domain-approved.

## 4. Cross-cutting implementation boundary

### 4.1 Existing executable baseline

- Production W1 schema/validator remains DOC-063 v0.4.0.
- The confirmed executable synthetic slice contains AG-01..AG-05, CC-01..CC-05, DR-01..DR-05, TB-01..TB-05, CR-01..CR-05, FN-01..FN-05, SH-01..SH-05, AP-01..AP-04, OM-01..OM-05 and GK-01..GK-06.
- GitHub Actions run #52 is the latest W1 pass before this audit. The coverage CSV change triggered run #53 (51011837145), which completed SUCCESS on the previous baseline. After adding AG-04, run #55 (51012504940) completed SUCCESS: compileall, W0 unit tests, 88-attribute registry validation, 45 W1 tests and four PHY_03 CLI fixtures all passed. After adding AG-02, run #58 (51013259235) completed SUCCESS: compileall, W0 unit tests, 88-attribute registry validation, 46 W1 tests and five PHY_03 CLI fixtures all passed. These runs verify fixture/test paths, not the CSV's 67 scenario classifications.
- This is software-structure/semantic-fixture evidence only. It is not DB integration, measurement validation, reliability, calibration, fairness or football realism.

### 4.2 v0.5.0 typed draft

- The separate v0.5.0 draft defines typed structures for ATTR_ATTACK_05, ATTR_DEF_01 and the shared_first_touch track.
- The draft-only harness checks selected actor identity, references, event chronology, evidence timing, observation ordering and local ID uniqueness.
- It does not decide visibility, partial occlusion, cue taxonomy, timeout/closure, false-alarm exposure, feasible-action-set contents, reachability, reception lifecycle, post-contact horizon or score output.
- The v0.5 draft and its tests are not loaded by the production CLI. They must not be reported as production validator coverage.

### 4.3 Other W1 groups

CC-01..CC-05 and DR-01..DR-05 now have row-specific fixtures on the existing common v0.4.0 envelope. GK remains without row-specific executable fixture coverage. AG-02 and AG-04 each have a synthetic fixture and focused semantic test; AG-02's real-world visibility/occlusion protocol remains open.

## 5. DEC-027 invariant

For FT-01..FT-07:
- Preserve ATTR_TECH_02 and ATTR_BALL_01 as separate source IDs.
- Use one shared reception/opportunity and one canonical first-contact event for the research track.
- Keep denominator membership on the canonical opportunity only.
- Do not emit independent TECH_02/BALL_01 scores, OVR/G10 contributions or runtime modifiers.
- Do not infer that the two constructs are discriminant or merge them; the owner-approved interim decision remains a shared research track with independent scoring held.

## 6. Recommended next engineering sequence

1. Keep v0.4.0 production schema/CLI unchanged; preserve W0 and the five PHY_03 fixtures.
2. Keep v0.5.0 as a separate draft until its structural and semantic tests are clearly traceable to DOC-061/062 rows.
3. AG-02 and AG-04 now have synthetic fixtures and focused tests. Before expanding AG-02 beyond this synthetic slice, define and review the real actor-visibility/occlusion evidence contract, missed-cue handling and timing uncertainty.
4. For FT/ES/DA, do not encode open domain semantics as hard validator pass/fail rules. First resolve the specific field/rule decisions in DOC-072 and create positive/negative fixtures labelled SYNTHETIC.
5. Add new groups one at a time with a coverage delta, preserving scenario IDs, source definitions and denominator semantics.
6. Promote a new schema/validator version only after per-row fixture coverage, baseline compatibility, explicit domain review and CI evidence are recorded.

## 7. Explicit non-claims

This audit does not approve DOC-061 candidate protocols, DOC-063 v0.4.0 or v0.5.0 as production contracts. It does not claim 67 executable fixtures, W1 full coverage, empirical validation, calibration, 0–99 anchors, scoring, OVR/G10, DB/DDL, migration/import or gameplay runtime integration. No source workbook or source attribute definition is changed.

## 8. History

| Version | Date | Change |
|---|---|---|
| 0.1.0 | 2026-12-22 | Initial row-by-row coverage inventory against inspected repository HEAD; companion CSV created. |
| 0.1.1 | 2026-12-22 | Recorded CI run #53 SUCCESS triggered by the companion CSV; clarified that the existing pipeline does not execute the 67-row coverage matrix itself. |
| 0.1.2 | 2026-12-22 | Added AG-04 synthetic fixture and independent course-time/route-deviation test; run #55 passed 45 W1 tests and four PHY_03 CLI fixtures. Updated row/group coverage to 4 executable, 17 typed-draft partial and 46 design-only. |
| 0.1.3 | 2026-12-22 | Added AG-02 visible unexpected-cue synthetic fixture and separate cue-to-movement latency test; run #58 passed 46 W1 tests and five PHY_03 CLI fixtures. Updated inventory to 5 executable, 17 typed-draft partial and 45 design-only. Real visibility/occlusion rules remain unapproved. |
| 0.1.4 | 2026-12-22 | Added CC-01 synthetic multi-touch sequence fixture on the existing v0.4.0 common envelope, with focused tests and a separate CI CLI step. CI #114 passed; coverage becomes 6 executable, 17 typed-draft partial and 44 design-only. No close-control threshold or domain classification is approved. |
| 0.1.5 | 2026-12-22 | Added CC-03 intentional-release fixture and two focused tests. Initially tracked pending CI. |
| 0.2.2 | 2026-12-22 | Recorded CC-05 fixture/annotation correction and GitHub Actions #128 SUCCESS; updated scenario inventory to 8 executable, 17 typed-draft partial and 40 design-only. |

## 9. CC-01 executable fixture increment — CI #114 SUCCESS

CC-01 has a synthetic fixture representing three touch events and three raw ball-player-distance observations under exactly one sequence-level opportunity. Three focused tests verify the one-sequence sampling unit, shared opportunity references, native metre units, and absence of an invented threshold/composite score. GitHub Actions [run #114](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51025340781) completed SUCCESS on commit `0dfda8f3511fe4d3b517fc7e65539c8965933c97`. All steps passed: compile, W0 unit tests, 88-attribute registry validation, W1 schema/semantic tests, five PHY_03 CLI fixtures and the new TECH_03 CLI fixture. Coverage is now **6/67 executable, 17/67 typed-draft partial and 44/67 design-only**. This is structural synthetic evidence only; no playable-envelope threshold, composite score or football success classification is approved. Production schema/validator v0.4.0 was not modified.

## 7. CI verification for the FT guard increment

GitHub Actions run [#61](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51014654468) completed **SUCCESS** with the three additional synthetic negative tests. The run also passed the 88-attribute registry structural validator and the five existing PHY_03 CLI fixtures. FT remains typed-draft partial coverage; the passing CI result is not domain/measurement approval.


## 8. FT reachability evidence-reference increment

The v0.5 draft harness now resolves the reachability adjudication annotation against the common annotation namespace, verifies its target is the same reception opportunity, resolves its evidence-window event references and rejects a reversed evidence window when timestamps are present. Two new synthetic negative tests cover dangling and wrong-opportunity adjudication references.

This is reference integrity, not a football reachability decision. The annotation remains UNRESOLVED/NOT_CALIBRATED in the synthetic test. The actual reachability rubric, uncertainty/confidence interpretation, collision/deflection boundary, reception lifecycle and post-contact horizon remain open. FT remains DRAFT_TYPED_PARTIAL; production v0.4.0 and the five executable PHY_03 fixture rows are unchanged.


## 9. FT deduplication assertion reference increment

The v0.5 draft harness now resolves the shared track's `deduplication_assertion_ref` against common annotations, checks that its target is the canonical first-contact event, resolves the evidence-window event references and rejects reversed evidence chronology. Two additional synthetic negative tests cover dangling and wrong-event assertions. GitHub Actions run [#69](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51015874211) completed SUCCESS.

This remains an integrity check, not physical-event alias detection. Separate event IDs that describe the same physical contact still require an approved upstream identity/deduplication rule. The synthetic assertion is UNRESOLVED/NOT_CALIBRATED. FT remains DRAFT_TYPED_PARTIAL and awaits domain/measurement review; production v0.4.0 and executable PHY_03 coverage are unchanged.


## 10. Source-event identity increment for FT — 2026-12-22

The uploaded AUD-002 workbook's SC-018 proposes event-import idempotency and uniqueness of source_event_id for match-state events. The v0.5 draft now models source identity as an optional pair `(source_system_id, source_event_id)`; the pair must be complete and unique within the fixture, while equal local IDs from different source systems are allowed. CI [#74](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51017084270) passed all steps, including the W1 draft tests and PHY_03 CLI fixtures.

This is a source-ingestion identity guard, not proof that two records from different producers describe one physical contact. Cross-source alias resolution, contact lifecycle, reachability rubric and post-contact horizon remain open. FT remains DRAFT_TYPED_PARTIAL; no per-row FT fixtures or production v0.4.0 changes are claimed.


## 11. Source identity whitespace guard

The v0.5 draft rejects whitespace-only values in either member of `(source_system_id, source_event_id)` rather than silently trimming or normalizing them. This closes a malformed-key edge case in the namespaced idempotency guard. One synthetic negative test was added. It does not increase the 5/67 executable scenario count: FT remains typed-draft partial, and no per-row FT fixture or domain approval is claimed.


## 12. Shared reception phase-overlap guard

A shared first-touch observation ID may not be assigned to multiple temporal phase lists (incoming-state, contact, post-contact). This structural guard catches contradictory phase membership even if event timestamps are unavailable. It does not decide when a reception track begins/ends, what counts as a rebound or opponent intervention, or how long the post-contact observation horizon should be. One synthetic negative test was added; scenario coverage remains 5/67 executable, 17/67 typed-draft partial and 45/67 design-only.


## 13. Reception phase-reference uniqueness

The v0.5 draft now rejects both cross-phase reuse and repeated observation references within a single incoming-state, contact, or post-contact list. This is an identity/representation safeguard only; it does not define reception lifecycle, event aliasing, reachability, or post-contact horizon. One additional synthetic negative test was added. GitHub Actions run #81 (51019361773) passed the complete configured workflow. Coverage remains 5/67 executable synthetic scenario rows, 17/67 typed-draft partial and 45/67 design-only; this guard does not increase scenario coverage or constitute domain approval.


## 14. Cognition cue-closure chronology guard — CI #106

The isolated v0.5.0 draft harness now checks that both detection and decision responses do not occur after a cue's explicitly recorded closure event. Equality at closure is accepted by the chronology guard. Four synthetic tests cover detection/decision after closure and equality at closure. GitHub Actions run [#106](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51023071405) completed SUCCESS; compile, W0 tests, 88-attribute registry validation, W1 schema/semantic tests and all five PHY_03 CLI fixtures passed. Scenario coverage remains **5/67 executable, 17/67 typed-draft partial, 45/67 design-only**: these shared semantic tests do not create row-specific fixture coverage. No cue timeout/closure is inferred, no reaction-time threshold is set, and production v0.4.0, scoring, OVR/G10 and gameplay runtime remain unchanged.


## 10. CC-03 intentional-release fixture increment — pending CI

CC-03 adds a synthetic close-control sequence with one sequence-level opportunity, an explicit pass-release event, and an INTENT annotation targeting that release event. A sequence-end observation records INTENTIONAL_RELEASE rather than uncontrolled loss. Two focused tests verify the fixture is accepted by the v0.4.0 CLI and that intent is explicitly annotated, not inferred from ball trajectory. CI is pending. This does not define a close-control threshold, prove intent-adjudication reliability, or alter production schema/validator logic.


## 10. CC-03 intentional-release fixture increment — CI #119 SUCCESS

CC-03 represents one sequence-level opportunity with an explicit pass-release event and an INTENT annotation targeting that release event. The synthetic annotation remains NOT_CALIBRATED; the validator does not infer intent from ball trajectory and does not convert a declared intentional release into uncontrolled loss. Two focused tests and the separate TECH_03 CLI validation step passed GitHub Actions [run #119](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51025654578). All workflow steps completed SUCCESS, including compile, W0 tests, 88-attribute registry validation, W1 schema/semantic tests, PHY_03 CLI fixtures and TECH_03 CLI fixtures. Coverage is now **7/67 executable, 17/67 typed-draft partial and 43/67 design-only**. This is synthetic structural evidence only; no close-control threshold, score, loss attribution or domain approval is established. Production schema/validator v0.4.0 was not modified.


## 11. CC-05 tracking-dropout fixture increment — CI pending

CC-05 adds a synthetic sequence with a declared bounded dropout affecting ball-position and player-position streams. Two earlier raw ball-player-distance observations remain intact. The opportunity is PARTIAL; the final endpoint uses a null-valued `DROPPED`-quality missingness marker rather than a fabricated numeric distance. The first CI attempt exposed a v0.4 schema/semantic-validator mismatch: schema requires `observation_id` for every endpoint, while semantic validation requires CENSORED endpoints to have no observation. To keep production v0.4.0 unchanged, CC-05 uses the supported PARTIAL representation. Three focused tests assert CLI validity, explicit missingness, retention of observed values and absence of imputation. The corrected fixture is awaiting CI. The fixture does not infer distance, loss of possession, failed control or sequence completion from the tracking gap. This is structural handling only; the precise domain estimand/censoring policy still requires review. Production v0.4.0 remains unchanged.


### CC-05 v0.4 compatibility finding

The first CC-05 implementation used a CENSORED endpoint without `observation_id`, which failed schema validation because v0.4.0 marks that field required. Supplying an observation ID would then violate the semantic validator's `CENSORED` rule. This is an internal schema/semantic-contract incompatibility, not a tracking-data error. Production schema/validator was deliberately not changed. The revised synthetic fixture represents the endpoint as PARTIAL and includes a null-valued observation marker with quality_state DROPPED and assessment_state PARTIAL. The null is explicitly missingness metadata, not a measured zero or imputed value. A future contract revision should reconcile the absent-observation representation before first-class CENSORED endpoints are used in production fixtures.


## 12. CC-05 tracking-dropout fixture — CI #128 SUCCESS

The corrected `CC-05_tracking_dropout_synthetic.json` fixture passed the production v0.4.0 TECH_03 CLI path in GitHub Actions run [#128](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51026856360), on commit `33a6a58f1c867f397113519f5464b72d0f108204`. The run completed SUCCESS across compile, W0 unit tests, 88-attribute registry validation, W1 schema/semantic tests, five PHY_03 fixtures and the TECH_03 fixture directory.

The fixture retains two valid distance observations and represents the bounded tracking dropout as a PARTIAL endpoint with a null-valued DROPPED missingness marker. No numeric value is imputed and no control loss or failed execution is inferred. The commit also corrected cloned annotation identifiers/targets so they resolve to the CC-05 opportunity rather than the CC-01 opportunity.

Coverage is updated to **8/67 executable synthetic rows, 17/67 typed-draft partial and 42/67 design-only**. CC-02 and CC-04 remain uncovered. This is structural synthetic evidence only; the tracking-censoring estimand and domain interpretation remain open. Production schema/validator v0.4.0, scoring, OVR/G10 and runtime gameplay remain unchanged.


## 13. CC-02 and CC-04 completion — GitHub Actions #133 SUCCESS

Two additional TECH_03 synthetic fixtures were added and validated through the existing production v0.4.0 schema/semantic validator and CLI:

- **CC-02 — playable-envelope exit and control loss:** retains three raw ball-player distance observations, then records a separate BALL_EXIT_PLAYABLE_ENVELOPE event and CONTROL_LOST event. The fixture demonstrates that close proximity is not sufficient evidence of retained control. No distance threshold, geometry rule, score or player rating is defined.
- **CC-04 — opponent challenge pre-emption:** records an opponent tackle before a valid close-control challenge window is established. The opportunity is INELIGIBLE / NOT_ASSESSED, excluded from the eligible opportunity cohort, and has no endpoint observations. It is not labelled as a close-control failure.

The first CI attempt identified one expected-denominator rule-reference mismatch in CC-04. The fixture's expected record was corrected to match its actual opportunity rule ID; the validator was not weakened. GitHub Actions run [#133](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51028825130) completed SUCCESS on commit `f935911a73eea6355768acd3b8acb8d4ab1413e2`. All workflow steps passed: compile, W0 unit tests, 88-attribute registry validation, W1 schema/semantic tests, PHY_03 CLI and TECH_03 CLI.

Coverage is now **10/67 executable synthetic rows (14.9%), 17/67 typed-draft partial and 40/67 design-only**. All five CC scenarios now have executable synthetic fixture coverage. This is software-structure/semantic-fixture evidence only; domain/measurement approval, empirical validation and gameplay validation remain open. No production schema version, source definition, scoring, OVR/G10 or runtime gameplay was changed.


## 14. TECH_04 Dribbling completion — DR-01..DR-05

The five DOC-062 §3.3 cases now have individual synthetic fixtures, focused unit tests and production v0.4.0 CLI validation:

- **DR-01:** active defender + viable lane + explicit take-on attempt; defender bypassed and control retained.
- **DR-02:** defender bypassed but ball immediately lost; not classified as successful retained take-on.
- **DR-03:** inactive/out-of-reach defender; opportunity is INELIGIBLE / NOT_ASSESSED, not a failed attempt.
- **DR-04:** pass selected instead of take-on; no take-on attempt enters the attempt denominator.
- **DR-05:** eligible take-on attempt followed by foul/contact interruption before outcome; attempt remains in the eligible attempt cohort while the outcome endpoint is CENSORED with no fabricated observation or success/failure label.

DR-01..DR-04 passed GitHub Actions #144 (SUCCESS). DR-05 initially exposed a fixture-name mismatch in the test helper, then a required nullable observation_id field for CENSORED endpoints. Both fixture issues were corrected without modifying the production schema or weakening semantic validation. GitHub Actions #151 (SUCCESS) confirms DR-05 and the full TECH_04 CLI directory. These fixtures use synthetic state declarations only: no distance/timing threshold, foul severity rule, composite score or player rating is introduced.

The verified inventory is now 15/67 executable synthetic rows (22.4%), 17/67 typed-draft partial and 35/67 design-only. Domain/measurement review remains pending for all five DR scenarios.


## 15. TECH_08 Through Ball fixture completion — GitHub Actions #164 SUCCESS

All five DOC-062 §3.4 cases now have individual synthetic fixtures, focused unit tests and production v0.4.0 CLI evidence:

- **TB-01:** declared corridor, feasible receiver run and fitting trajectory; assess delivery while keeping receiver outcome separate.
- **TB-02:** correct corridor but unsuitable release pace; classify the synthetic delivery pace issue as passer-side evidence, not receiver error.
- **TB-03:** accurate pass with a late receiver run; preserve passer delivery as valid and record receiver timing separately.
- **TB-04:** technically feasible delivery intercepted by a defender with available access; preserve defender interception/access separately and do not infer automatic passer error.
- **TB-05:** no feasible receiver corridor at release; no through-pass execution opportunity or passer execution denominator is created.

The first focused-test CI attempt found a missing `status` field in the synthetic measurement-dictionary reference. The metadata was completed in all five fixtures; no production schema or validator change was required. GitHub Actions [run #164](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51030560713) completed SUCCESS across compile, W0 unit tests, 88-attribute registry validation, W1 schema/semantic tests, PHY_03 CLI, TECH_03 CLI, TECH_04 CLI and TECH_08 CLI.

The verified inventory is now **20/67 executable synthetic rows (29.9%), 17/67 typed-draft partial and 30/67 design-only**. All five TB scenarios remain subject to domain/measurement review. No corridor geometry, pass-speed, timing threshold, score, OVR/G10 or runtime gameplay behavior was introduced.


## 16. TECH_09 Crossing fixture completion — GitHub Actions #172 SUCCESS

All five DOC-062 §3.5 cases now have individual synthetic fixtures, focused tests and production v0.4.0 CLI evidence:

- **CR-01:** open-play cross to a predeclared target corridor with fitting trajectory; delivery geometry is assessed.
- **CR-02:** delivery reaches the target, while receiver contest feasibility is separately marked NOT_FEASIBLE; delivery is not conflated with receiver movement.
- **CR-03:** set-piece cross uses a dedicated SET_PIECE denominator stratum.
- **CR-04:** low cut-back uses a dedicated CUT_BACK denominator stratum.
- **CR-05:** cross blocked before release; no release event, execution opportunity or crossing denominator membership is created.

The fixtures retain delivery family and receiver feasibility as separate fields and do not pool open-play, set-piece and cut-back by default. GitHub Actions [run #172](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51030884830) completed SUCCESS across compile, W0 unit tests, 88-attribute registry validation, W1 schema/semantic tests, PHY_03 CLI, TECH_03 CLI, TECH_04 CLI, TECH_08 CLI and TECH_09 CLI.

The verified inventory is now **25/67 executable synthetic rows (37.3%), 17/67 typed-draft partial and 25/67 design-only**. All five CR scenarios remain subject to domain/measurement review. No target geometry, trajectory, pace or receiver-contest threshold, score, OVR/G10 or runtime gameplay behavior was introduced.


## 17. TECH_11 Finishing fixture completion — GitHub Actions #181 SUCCESS

All five DOC-062 §3.6 cases now have individual synthetic fixtures, focused tests and production v0.4.0 CLI evidence:

- **FN-01:** controlled shot with target declared before strike; a raw target-plane error descriptor is retained.
- **FN-02:** match shot without recorded target intent; target-plane metric is explicitly UNAVAILABLE while release trajectory remains observable.
- **FN-03:** target-plane execution observation is retained independently of a goalkeeper save.
- **FN-04:** poor target-plane descriptor remains poor even when a goal follows goalkeeper error/deflection; outcome does not retroactively relabel execution.
- **FN-05:** defender blocks before shooter contact; opportunity is INELIGIBLE / NOT_ASSESSED with BLOCKED_BEFORE_CONTACT reason and no strike observation.

The first implementation aligned FN-05 expected denominator rule ID with its actual exclusion rule before final CI. The fixtures keep target intent, shot execution, goalkeeper outcome and pre-contact blocking separate. GitHub Actions [run #181](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51031296510) completed SUCCESS across compile, W0 unit tests, 88-attribute registry validation, W1 schema/semantic tests, PHY_03 CLI, TECH_03 CLI, TECH_04 CLI, TECH_08 CLI, TECH_09 CLI and TECH_11 CLI.

The verified inventory is now **30/67 executable synthetic rows (44.8%), 17/67 typed-draft partial and 20/67 design-only**. All five FN scenarios remain subject to domain/measurement review. No target-intent inference, target-plane threshold, accuracy score, goalkeeper rating, OVR/G10 or runtime gameplay behavior was introduced.


## 18. BALL_03 Shielding fixture completion — GitHub Actions #189 SUCCESS

All five DOC-062 §3.7 cases now have individual synthetic fixtures, focused tests and production v0.4.0 CLI evidence:

- **SH-01:** eligible opponent challenge with retained controllable possession.
- **SH-02:** close ball-player distance is preserved as raw geometry, but the opponent has a clear access path and wins possession; proximity is not treated as shielding success.
- **SH-03:** opponent is nearby but cannot reach/challenge the ball; opportunity is INELIGIBLE / NOT_ASSESSED.
- **SH-04:** deliberate pass release ends the shielding episode as INTENTIONAL_RELEASE, not failure.
- **SH-05:** tracking dropout during an eligible pressure episode yields a PARTIAL attribution marker; no control-loss attribution or shielding failure is inferred.

The five focused tests and BALL_03 CLI step passed in GitHub Actions [run #189](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51031675285), together with compile, W0 unit tests, 88-attribute registry validation, W1 schema/semantic tests, PHY_03 CLI, TECH_03 CLI, TECH_04 CLI, TECH_08 CLI, TECH_09 CLI and TECH_11 CLI.

The verified inventory is now **35/67 executable synthetic rows (52.2%), 17/67 typed-draft partial and 15/67 design-only**. All five SH scenarios remain subject to domain/measurement review. No pressure radius, force, duration threshold, control score, OVR/G10 or runtime gameplay behavior was introduced.


## 19. ATTACK_01 Attacking Positioning fixture completion — GitHub Actions #196 SUCCESS

All four DOC-062 §3.9 cases now have individual synthetic fixtures, focused tests and production v0.4.0 CLI evidence:

- **AP-01:** valid role/phase snapshot with multiple feasible position choices; occupied-position quality remains UNAVAILABLE because no approved versioned rubric is present.
- **AP-02:** same endpoint position as AP-01 reached through a different movement path; endpoint position is kept separate from movement path.
- **AP-03:** fixed set-piece assignment with no position choice; INELIGIBLE / NOT_ASSESSED for choice-quality opportunity.
- **AP-04:** useful position is declared but no pass is received; reception state remains separate and does not downgrade positioning.

The fixtures do not invent a position-quality rubric or score. GitHub Actions [run #196](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51032018580) completed SUCCESS across compile, W0 unit tests, 88-attribute registry validation, W1 schema/semantic tests, PHY_03 CLI, TECH_03 CLI, TECH_04 CLI, TECH_08 CLI, TECH_09 CLI, TECH_11 CLI, BALL_03 CLI and ATTACK_01 CLI.

The verified inventory is now **39/67 executable synthetic rows (58.2%), 17/67 typed-draft partial and 11/67 design-only**. All four AP scenarios remain subject to domain/measurement review. No position-quality rubric, role score, OVR/G10 or runtime gameplay behavior was introduced.


## 20. ATTACK_02 Off-ball Movement fixture completion — GitHub Actions #204 SUCCESS

All five DOC-062 §3.10 cases now have individual synthetic fixtures, focused tests and production v0.4.0 CLI evidence:

- **OM-01:** short movement opens a feasible passing lane; movement and lane change are recorded, but individual utility credit remains UNAVAILABLE without an approved attribution rule.
- **OM-02:** long run creates no additional option; distance is retained as a descriptor and is not treated as high utility from volume.
- **OM-03:** decoy run pins a defender and opens teammate space; team-space effect is retained separately from individual credit.
- **OM-04:** two runners contribute to one shared space opening; one team-space outcome is retained while individual allocation remains UNRESOLVED, preventing duplicate full credit.
- **OM-05:** stationary support is represented as HOLD_SUPPORT without requiring movement distance.

The fixtures do not create an individual utility score or allocation weight. GitHub Actions [run #204](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51032379397) completed SUCCESS across compile, W0 unit tests, 88-attribute registry validation, W1 schema/semantic tests, PHY_03 CLI, TECH_03 CLI, TECH_04 CLI, TECH_08 CLI, TECH_09 CLI, TECH_11 CLI, BALL_03 CLI, ATTACK_01 CLI and ATTACK_02 CLI.

The verified inventory is now **44/67 executable synthetic rows (65.7%), 17/67 typed-draft partial and 6/67 design-only**. All five OM scenarios remain subject to domain/measurement review. No movement utility score, team-to-player allocation weight, OVR/G10 or runtime gameplay behavior was introduced.


## 21. GK_03 Catching fixture completion — GitHub Actions #214 SUCCESS

All six DOC-062 §3.13 cases now have row-specific fixture/test evidence:

- **GK-01:** independently pre-adjudicated catch-eligible ball, followed by secure catch.
- **GK-02:** independently catch-eligible ball spills after goalkeeper contact.
- **GK-03:** independently punch-appropriate ball is safely punched; it is not counted as a failed catch attempt.
- **GK-04:** ball outside the independently declared catchable envelope is excluded from the catch-success denominator.
- **GK-05:** negative fixture deliberately derives catchability from eventual catch result. The semantic validator now rejects it with `SEM_CIRCULAR_CATCHABILITY_GROUND_TRUTH`; this is an expected-rejection negative test and is intentionally stored outside the positive CLI fixture directory.
- **GK-06:** tracking/traffic ambiguity yields UNKNOWN / AMBIGUOUS / NOT_ASSESSED and preserves uncertainty.

The only production validator addition is a semantic guard rejecting catchability annotations whose declared ground-truth basis is the eventual catch result. It does not set catchability thresholds or scoring. GitHub Actions [run #214](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51032877448) completed SUCCESS across compile, W0 unit tests, registry validation, W1 schema/semantic tests and CLI fixture directories PHY_03, TECH_03, TECH_04, TECH_08, TECH_09, TECH_11, BALL_03, ATTACK_01, ATTACK_02 and GK_03.

The verified inventory is now **50/67 executable synthetic rows (74.6%), 17/67 typed-draft partial and 0/67 design-only**. The 17 typed-draft partial rows (FT-01..07, ES-01..05, DA-01..05) remain explicitly separate from production v0.4 CLI fixture coverage. Domain/measurement approval and empirical validation remain open.


## 22. v0.5 typed-draft row fixture verification — GitHub Actions #243 SUCCESS

Sixteen of the 17 typed-draft rows now have dedicated v0.5.0 draft fixtures and row-specific schema/semantic tests: FT-01..04, FT-06..07; ES-01..05; DA-01..05. GitHub Actions [run #243](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51033660878) passed the isolated typed-draft test step and all existing production v0.4.0 test/CLI steps.

**FT-05 is the single blocked draft row.** It represents opponent deflection before the evaluated player's first contact. The current shared-first-touch extension requires a canonical player first-contact event, so no honest fixture can be authored without either mislabeling the opponent's deflection or fabricating a player contact. The coverage CSV marks FT-05 as `DRAFT_TYPED_BLOCKED`. Required next engineering action: additive v0.5 draft representation for NO_PLAYER_CONTACT plus a distinct reception-termination event, then schema conditionality, semantic tests and a row fixture. Production v0.4.0 remains unchanged.

Coverage accounting is unchanged: **50/67 production-v0.4 executable synthetic rows; 16/17 typed-draft rows fixture-backed (draft-only); 1/17 typed-draft row blocked; 0 design-only rows**. These categories are mutually exclusive and total 67. CI success is software verification only; domain/measurement approval, empirical validation and runtime gameplay validation remain open.


## 23. FT-05 conditional no-player-contact implementation — CI pending

The v0.5.0 draft schema/harness now models `contact_state` and `reception_terminal_event_id`; `first_contact_event_id` is conditional on CONTACTED. NO_PLAYER_CONTACT and UNRESOLVED states prohibit first-contact/contact/post-contact references. FT-04 has been corrected and FT-05 now has a synthetic opponent-deflection-before-player-contact fixture. Both preserve UNKNOWN eligibility and NOT_ASSESSED measurement; no failed-touch score or denominator decision is inferred. New positive/negative schema and semantic tests cover the no-contact representation. This is draft-only pending CI; production v0.4.0 remains unchanged.


## 24. FT-05 implementation verified — GitHub Actions #246 SUCCESS

GitHub Actions [run #246](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51035073250) completed SUCCESS on commit `4f68692a41d3838d72d4eeffc8b42df67cfa3c0a`. The W1 schema/semantic tests and isolated v0.5 typed-draft scenario fixtures passed, along with every production v0.4 CLI directory and all other workflow checks.

The v0.5 draft now represents `CONTACTED`, `NO_PLAYER_CONTACT` and `UNRESOLVED` with a separate reception terminal event. FT-04 no longer maps an opportunity-termination event to player contact; FT-05 has an opponent-deflection-before-player-contact fixture. Positive and negative tests cover the conditional field requirements and semantic actor/reference rules.

Coverage is now **50/67 production-v0.4 executable synthetic rows; 17/17 typed-draft rows fixture-backed; 0 design-only rows**. Draft fixtures are not production v0.4 CLI coverage. FT-04/FT-05 remain UNKNOWN eligibility and NOT_ASSESSED until domain/estimand review; no failed-touch score or denominator exclusion is inferred. Domain/measurement approval, empirical validation and gameplay runtime validation remain open.
