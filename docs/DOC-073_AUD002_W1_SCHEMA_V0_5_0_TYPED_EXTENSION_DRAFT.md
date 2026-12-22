# DOC-073 — AUD-002 W1 Schema v0.5.0 Typed Extension Draft

- **Document ID:** DOC-073
- **Version:** 0.1.9
- **Date:** 2026-12-22
- **Status:** ADDITIVE SCHEMA DRAFT — STRUCTURAL + DRAFT-ONLY SEMANTIC CHECKS IN CI; NOT DOMAIN OR PRODUCTION APPROVED
- **Artifact:** `schemas/aud002_w1/fixture.schema.v0.5.0.draft.json`
- **Baseline preserved:** `schemas/aud002_w1/fixture.schema.json` (v0.4.0)
- **Parents:** DOC-063 v0.4.0, DOC-070, DOC-071, DOC-072

## 1. Purpose

Create a separately versioned JSON Schema draft for the structural extension shapes that are sufficiently grounded by DOC-063 and DOC-072. The existing v0.4.0 schema remains untouched and continues to be the executable baseline.

The v0.5.0 draft is additive: existing common envelope fields and W1 fixture semantics are retained; optional typed extension properties are introduced for ATTACK_05, DEF_01 and the shared TECH_02/BALL_01 research track.

## 2. Draft content

### 2.1 Top-level extension namespace

The draft adds optional typed properties under `extensions`:
- `ATTR_ATTACK_05` → actor-cognition extension structure;
- `ATTR_DEF_01` → actor-cognition extension structure;
- `shared_first_touch` → DEC-027 shared reception structure.

Unknown extension names remain permitted for forward compatibility; this draft does not claim to define all 14 protocols.

### 2.2 Common extension metadata

Each typed extension requires:
- `extension_id`;
- `extension_version`;
- `protocol_ref` using the existing common version-reference shape.

This closes the omission identified in DOC-072 FT-01 and follows DOC-063 §8.1.

### 2.3 Cognition structure

The draft defines typed arrays for:
- actor-view records referencing the common `actor_id` and `event_id`;
- cue-window records referencing onset and optional closure events, actor-view records and evidence;
- detection-response records referencing an actor and either a cue opportunity or an independently represented non-cue opportunity;
- optional decision-response records for ATTACK_05, with selected action, decision event and feasible-action-set reference.

The non-cue opportunity representation exists to preserve the structural possibility required by DOC-062 DA-03. It does **not** define the sampling unit, exposure window, false-alarm denominator or cue taxonomy.

Event-backed time is represented by event references. The common event record remains the timestamp and precision authority.

### 2.4 Shared first-touch structure

The draft requires:
- stable `reception_track_id`;
- both source IDs in `attribute_refs`;
- the common `opportunity_id`;
- one common `first_contact_event_id`;
- references to incoming-state, contact and post-contact raw observations;
- reachability adjudication reference;
- intent state and conditional declaration reference;
- deduplication assertion reference.

No duplicate opportunity ID or denominator object is introduced. The common opportunity continues to own scoped `denominator_memberships[]`.

## 3. Deliberately open fields

The schema uses open strings for cognition/domain vocabulary that has not been approved. It does not establish allowed values or thresholds for:
- visibility states and partial-occlusion eligibility;
- view-basis evidence classes;
- cue categories;
- detection response states and timeout;
- action categories and feasible action sets;
- adjudication and uncertainty taxonomies beyond common-envelope constraints;
- reachability rules and post-contact horizon;
- reception-track lifecycle.

The shared intent state reuses DOC-063's existing controlled values. Structural conditionality requires an intent declaration reference when state is DECLARED.

## 4. Validation boundary

This JSON Schema draft can validate local shape, required fields, primitive types, array constraints and mutually exclusive cue/non-cue reference forms. It does not by itself validate:
- whether IDs resolve to records in the same fixture;
- actor identity consistency across linked records;
- event chronology or evidence-window ordering;
- future-outcome leakage;
- opportunity/denominator membership uniqueness;
- whether a cue was actually visible or actionable;
- whether a non-cue opportunity is a valid false-alarm exposure;
- shared physical reception deduplication across records;
- prohibited score outputs in a future derived-output namespace.

Those checks require semantic validator work after contract review. The v0.5.0 draft is not currently used by the CLI, test suite or CI.

## 5. Compatibility and promotion gates

1. Keep v0.4.0 unchanged and retain all existing PHY_03 fixtures.
2. Review the v0.5.0 draft against the complete DOC-062 scenario matrix before adoption.
3. Resolve or explicitly version all required domain vocabularies and decision rules.
4. Add positive/negative synthetic structural fixtures, clearly marked as synthetic.
5. Implement semantic reference/chronology guards only after field paths and behavior are approved.
6. Validate schema meta-conformance and fixture compatibility, then wire the new version into CLI/CI as a separate, recorded change.
7. Do not claim W1 full coverage until all 67 DOC-062 rows across 13 fixture groups have executable tests.

## 6. Non-claims

This artifact is not an approved schema, production data contract, database design, telemetry interface or gameplay implementation. It does not authorize scoring, independent TECH_02/BALL_01 ability outputs, OVR/G10 changes or runtime modifiers. It does not establish construct validity, reliability or football realism. Source workbook V2.1 is the inspected baseline; no V2.2 binary provenance is claimed.


## 7. Structural validation update — 2026-12-22

- Added an explicit conditional schema rule: a detection response with `response_state = DETECTED` must provide `detection_event_id`. This implements DOC-072 COG-06 at the structural layer; resolution to an actual event, actor/episode consistency and chronology remain semantic-validator responsibilities.
- Added isolated tests at `tools/measurement_contract/w1/tests/test_v050_draft_schema.py`. The tests use the existing AG-01 fixture as a synthetic envelope base and do not change the v0.4.0 production validator or CLI.
- GitHub Actions run [#46](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51010067117) passed the existing pipeline plus six draft-specific tests: Draft 2020-12 meta-schema check, v0.5 envelope compatibility, positive/negative detection-event shape, non-cue opportunity shape, shared attribute-pair cardinality, and conditional declared-intent reference.
- A further baseline-diff guard was added after run #46 to assert that the common required fields and existing v0.4.0 definitions remain unchanged. Its CI run is pending at the time of this document update.
- Scope remains deliberately limited: the draft is still not loaded by the production CLI or semantic validator; cross-record reference integrity, chronology, hindsight prevention, domain eligibility and the full DOC-062 scenario matrix are not yet validated.


## 8. Draft-only semantic reference and chronology harness — 2026-12-22

Added `tools/measurement_contract/w1/draft_v050_semantic_validator.py`, deliberately separate from the production v0.4.0 semantic validator and CLI.

The draft harness currently checks:
- actor identity consistency across actor-view, cue, non-cue, detection and decision records against the fixture actor;
- resolution of actor-view event/evidence, cue onset/closure/view/evidence, detection cue/non-cue/event/evidence, and decision cue/event/evidence references;
- detection and decision events do not precede the referenced cue onset;
- evidence used for actor-view, cue, detection and decision records is not later than its anchor event (hindsight guard);
- shared first-touch opportunity and first-contact event references resolve; first-contact actor is consistent when the event supplies an actor;
- incoming/contact/post-contact observations resolve, belong to the shared opportunity, and respect the structural ordering BEFORE / AT_OR_BEFORE / AFTER relative to first contact.

Synthetic tests cover valid cognition and non-cue references, dangling cue, actor mismatch, hindsight evidence, valid shared first-touch references, wrong opportunity observation and post-contact chronology violation.

GitHub Actions run [#50](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51010896928) SUCCESS. The earlier run #49 exposed a test-fixture construction error (the alleged wrong-opportunity observation was actually linked to the same opportunity); the test was corrected to use a distinct, unresolved opportunity ID and rerun successfully. No production validator behavior was changed.

### 8.1 Shared first-touch canonical identity guards — 2026-12-22

The isolated v0.5 draft semantic harness now additionally rejects:
- repeated canonical event IDs in the common event list when a shared first-touch extension is present;
- repeated canonical opportunity IDs, including a non-unique record for the opportunity referenced by the reception track;
- repeated denominator-membership signatures inside that one canonical opportunity, using denominator ID, scope, endpoint ID and estimand ID.

Three synthetic negative tests cover these cases. The existing v0.4.0 production schema, validator and CLI remain unchanged.

**Important boundary:** these guards detect duplicate representations that reuse the same canonical IDs or duplicate the same denominator membership. They do not identify two different IDs that happen to describe the same physical contact in raw telemetry. That requires an approved upstream event-identity/deduplication rule and reception lifecycle. They also do not inspect a future derived-score namespace, infer reachability, set the post-contact horizon, or establish that a contact was the player's first eligible contact. No score, OVR/G10 or runtime behavior is introduced.

**Explicit limits:** these guards do not determine actor visibility/partial occlusion, cue category, response timeout or closure boundary, false-alarm denominator, feasible action-set semantics, reachability, reception lifecycle, required post-contact horizon, score output or OVR. The shared first-touch temporal labels are structural consistency checks for supplied references, not domain approval of a measurement window. Draft harness remains opt-in and is not called by production CLI.


## 9. Additional draft guards — decision responses and local identifier uniqueness

The isolated semantic harness now also:
- rejects duplicate actor-view, cue, detection-response, decision-response and non-cue-opportunity IDs within each cognition extension namespace;
- rejects a detection event that predates the referenced non-cue opportunity event;
- validates decision-response cue/event/evidence references, actor consistency and decision-at-or-after-cue-onset ordering.

Synthetic positive/negative tests cover valid decision references, decision before cue onset, duplicate cue ID and detection before non-cue opportunity. GitHub Actions [run #52](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51011171685) SUCCESS; the W1 test stage reports 44 tests passing, and the complete pipeline including registry structure and the three existing PHY_03 fixtures passed.

The harness still does not validate feasible-action-set contents or selected-action membership: those require an approved action-set namespace and semantics. It also does not infer cue closure/timeout or any performance score.

### 8.2 CI verification — 2026-12-22

GitHub Actions run [#61](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51014654468) completed **SUCCESS** after the three new shared-first-touch negative tests were added. The complete workflow passed compile checks, core measurement-contract tests, 88-attribute registry structure validation, W1 schema/semantic tests and the existing five PHY_03 CLI fixtures. This is engineering verification only; it does not promote the v0.5 draft into production.


### 8.3 Shared first-touch reachability adjudication reference checks — 2026-12-22

The draft semantic harness now resolves `reachability_adjudication_ref` against the common envelope `annotations[].annotation_id`, verifies that the annotation targets the same canonical reception opportunity, resolves both evidence-window event references, and rejects a reversed evidence window when timestamps are available. Two synthetic negative tests cover a dangling adjudication reference and an annotation targeting a different opportunity.

The synthetic annotation is explicitly UNRESOLVED and NOT_CALIBRATED; it does not encode a reachable/unreachable football judgment. These checks establish reference integrity only. They do not define the reachable envelope, collision/deflection eligibility, uncertainty model, confidence semantics, or adjudication rubric. The production v0.4.0 schema/validator/CLI remain unchanged.


### 8.4 Shared first-touch deduplication assertion reference checks — 2026-12-22

The draft semantic harness now resolves `deduplication_assertion_ref` against the common annotation namespace, requires the annotation target to equal the canonical `first_contact_event_id`, resolves both evidence-window event references, and rejects a reversed evidence window when timestamps are available. Two new synthetic negative tests cover a dangling assertion reference and an assertion targeting a different event. The existing duplicate canonical event/opportunity/denominator guards remain in place.

GitHub Actions run [#69](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51015874211) completed SUCCESS, including W0 tests, 88-attribute registry structure validation, W1 schema/semantic tests and all five PHY_03 CLI fixtures.

**Boundary:** this verifies that a deduplication assertion is present and internally points to the canonical contact event. It does not prove that two distinct event IDs are aliases of the same physical contact. That needs an approved upstream identity/evidence rule. The synthetic assertion remains UNRESOLVED/NOT_CALIBRATED; no score, OVR/G10, production v0.4.0 or gameplay runtime behavior changes.


### 8.5 Namespaced source-event identity and import idempotency — 2026-12-22

The draft event shape now permits the optional pair `source_system_id` + `source_event_id`. The semantic harness enforces pair completeness and uniqueness of the pair within the fixture. The same source_event_id may legitimately appear under distinct source-system namespaces; it is not treated as a global key. This is grounded in the uploaded AUD-002 workbook's proposed SC-018 rule (MatchState event import idempotency and `UNIQUE(source_event_id)`), refined here to avoid collisions across independent producers.

Three synthetic tests cover incomplete identity pairs, duplicate keys within one source namespace, and same local ID across two namespaces. GitHub Actions [#74](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51017084270) completed SUCCESS.

**Identity boundary:** this only makes repeated imports from the same producer idempotently identifiable. It does not infer that records from different producers are the same physical contact, and it does not merge event IDs. Cross-source aliasing remains unresolved unless an explicit, versioned reconciliation rule and evidence are supplied. The source identity fields are optional; absence is not silently imputed. Production v0.4.0 remains unchanged.


### 8.6 Source identity whitespace guard — 2026-12-22

The draft semantic harness now rejects `source_system_id` or `source_event_id` values that are empty or consist only of whitespace. Values are not silently trimmed or rewritten; this prevents visually blank producer identifiers from entering the namespaced idempotency key. One synthetic negative test covers the whitespace-only case. This remains a source-ingestion integrity check and does not resolve cross-source physical-event aliases or define reception lifecycle. Production v0.4.0 remains unchanged.


### 8.7 Reception observation phase exclusivity — 2026-12-22

The draft semantic harness now rejects reuse of the same observation ID across more than one of the three shared reception phases: incoming state, contact, and post-contact. This is an identity/representation invariant, not a definition of the reception lifecycle or post-contact horizon. The guard applies even when timestamps are absent, because chronology comparisons alone cannot detect a duplicated phase assignment in that case. One synthetic negative test covers an observation assigned to both incoming and post-contact. Production v0.4.0 remains unchanged.


### 8.8 Reception phase-reference uniqueness — 2026-12-22

The draft semantic harness now rejects a repeated observation ID within the same temporal phase list, in addition to rejecting one ID assigned across different phases. This prevents a duplicated reference from being counted twice inside incoming-state, contact, or post-contact evidence. A synthetic negative test covers a repeated incoming-state reference. The cross-phase overlap guard remains in place. GitHub Actions run #81 (51019361773) completed SUCCESS, including W0 unit tests, 88-attribute registry validation, W1 schema/semantic tests, and five synthetic PHY_03 CLI fixtures. Production v0.4.0 and gameplay runtime remain unchanged.


### 8.9 Cognition response chronology bounded by known cue closure — 2026-12-22

The isolated AUD-002 W1 v0.5.0 draft semantic harness now rejects both detection and decision responses that occur after a referenced cue's explicitly recorded closure event. Equality at the closure timestamp remains accepted by the order guard; no reaction-time threshold, timeout inference, or cue-closure event is synthesized. Four synthetic positive/negative tests cover detection/decision after closure and equality at closure. The production v0.4.0 schema/validator/CLI, source definitions, scoring, OVR/G10 and gameplay runtime remain unchanged. CI result is pending at the time of this note.


### 8.10 CI verification — cognition response cue-closure chronology

GitHub Actions run [#106](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51023071405) completed **SUCCESS** on commit `f1789cec61d8bf442819421f1e9d1ac5630b0c8e`. All configured workflow steps passed: Python compile, W0 measurement-contract tests, 88-attribute registry structure validation, isolated W1 schema/semantic tests, and the five existing PHY_03 synthetic CLI fixtures. The new detection/decision cue-closure guards remain isolated to the v0.5.0 draft harness. This CI result is software verification only; it does not promote the draft, approve cue taxonomy/timeout semantics, or increase the row-specific executable scenario count. Production v0.4.0 and gameplay runtime remain unchanged.


### 8.11 Shared first-touch observation phase chronology boundaries

The v0.5.0 draft harness already enforces incoming observations strictly before canonical first contact, contact observations at-or-before first contact, and post-contact observations strictly after first contact. Three additional synthetic tests now exercise the boundary conditions: incoming observation exactly at contact is rejected; contact observation after contact is rejected; post-contact observation after contact is accepted. This is a test-coverage increment for existing declared ordering rules, not a new reception-lifecycle definition. Production v0.4.0, source definitions, DEC-027, scoring, OVR/G10 and gameplay runtime remain unchanged. CI pending.


### 8.12 First-touch observation equality boundaries — 2026-12-22

After CI run #107 passed, two further synthetic tests were added to pin down the equality boundary already encoded by the draft guard: a contact-phase observation at the canonical first-contact timestamp is accepted, while a post-contact-phase observation at that same timestamp is rejected. Together with the prior three tests, this covers strict-before, at-or-before, and strict-after boundaries without introducing a new lifecycle or football judgment. GitHub Actions run [#108](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51023680835) completed **SUCCESS** on commit `b53b4cde407d648fd2e43c554b0bbf5b5bb6e032`; compile, W0 tests, registry validation, isolated W1 schema/semantic tests and all five PHY_03 CLI fixtures passed. Production v0.4.0, scoring, OVR/G10 and gameplay runtime remain unchanged.


### 8.13 First-touch observation reference integrity — 2026-12-22

The isolated v0.5.0 draft semantic harness now checks three additional reference-integrity failure modes for shared first-touch observations: an observation linked to a different opportunity is rejected; an observation whose event reference does not resolve is rejected; and a dangling observation reference is rejected. The wrong-opportunity test fixture was corrected to use a distinct opportunity ID, rather than accidentally reusing the canonical opportunity.

GitHub Actions [run #110](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51024065958) completed **SUCCESS** on commit `4fa5808aad542968a0ad6a5594142f3657fdff33`. All configured steps passed: Python compile, W0 measurement-contract tests, 88-attribute registry validation, isolated W1 schema/semantic tests, and all five PHY_03 synthetic CLI fixtures.

These tests improve reference-integrity coverage only. They do not establish cross-source physical-event identity, reception lifecycle, reachability, post-contact horizon, measurement validity or row-specific scenario coverage. Production v0.4.0 schema/validator/CLI, source definitions, DEC-027, scoring, OVR/G10 and gameplay runtime remain unchanged.


### 8.14 Row-specific first-touch draft fixtures — CI #243

Six of seven shared first-touch rows now have dedicated v0.5 draft fixtures: FT-01, FT-02, FT-03, FT-04, FT-06 and FT-07. Each is validated against the isolated v0.5 draft JSON Schema and shared-extension semantic harness. The six rows passed the dedicated scenario test step in GitHub Actions [run #243](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51033660878). The same run passed the existing production v0.4 W0/W1 and CLI steps.

**FT-05 remains explicitly blocked and has no fixture.** Its scenario is opponent deflection before the evaluated player's first contact. The current draft extension requires `first_contact_event_id` and contact-phase observation references. Pointing these at the opponent's deflection would mislabel an opponent event as player first contact; inventing a synthetic player contact would fabricate the very event the scenario says did not occur. A future additive draft revision must model a no-player-contact/terminated-reception state and a distinct termination event reference, with conditional requiredness and semantic tests. Do not alter production v0.4.0 or silently reinterpret the existing field.

ES-01..ES-05 and DA-01..DA-05 also have row-specific draft fixtures. All 16 available draft fixtures (six FT, five ES, five DA) passed schema and isolated semantic validation in CI #243. The draft harness validates structural identity/reference/actor/chronology invariants only; it does not approve visibility, reachability, reception lifecycle, response timeouts, tactical truth or measurement thresholds. The 17-row typed-draft category therefore comprises 16 fixture-backed draft rows plus one blocked FT-05 row, not 17 production-executable scenarios.


### 8.15 FT-05 representation decision — additive no-player-contact draft proposal

DOC-072 §10 now records the proposed representation for opponent deflection before player first contact: explicit `contact_state`, separate `reception_terminal_event_id`, conditional `first_contact_event_id`, and conditional contact-phase observations. This is a design proposal only; the current v0.5.0 draft schema and semantic harness have not yet been changed. FT-05 remains blocked and intentionally has no fixture until the conditional schema, terminal-event semantics and positive/negative tests are implemented. The proposal keeps opportunity assessment NOT_ASSESSED pending domain/estimand review and does not invent a failed first-touch score.


### 8.16 Conditional contact state and FT-05 fixture — isolated draft CI

The v0.5.0 draft now includes conditional shared-reception contact semantics: `CONTACTED` requires a player first-contact event and contact evidence; `NO_PLAYER_CONTACT`/ `UNRESOLVED` cannot carry a fabricated first-contact ID or contact/post-contact observations. A separate `reception_terminal_event_id` identifies the event closing the reception track. The semantic validator checks terminal reference resolution, CONTACTED terminal/first-contact identity, evaluated-actor attribution, no-contact actor separation and incoming-state chronology.

FT-04 has been repaired to represent a no-player-contact sequence with UNKNOWN eligibility and NOT_ASSESSED outcome; FT-05 now specifically represents an opponent deflection before player contact. Both avoid asserting a failed touch or denominator decision. The isolated tests add positive NO_PLAYER_CONTACT, rejection of a contradictory first-contact reference, and CONTACTED contact-evidence requiredness. Awaiting CI verification; no production v0.4.0 changes.


### 8.17 FT-05 conditional contact state — GitHub Actions #246 SUCCESS

GitHub Actions [run #246](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51035073250) completed **SUCCESS** on commit `4f68692a41d3838d72d4eeffc8b42df67cfa3c0a`. The W1 schema/semantic test step and isolated v0.5 typed-draft scenario step both passed, as did compile, W0 tests, 88-attribute registry validation and every existing production CLI fixture directory (PHY_03, TECH_03, TECH_04, TECH_08, TECH_09, TECH_11, BALL_03, ATTACK_01, ATTACK_02 and GK_03).

The new schema/harness tests validate NO_PLAYER_CONTACT without a fabricated player contact, reject a contradictory first-contact reference, and require contact evidence for CONTACTED. All seven FT rows now have dedicated draft fixtures (FT-01..FT-07), including FT-05. ES-01..05 and DA-01..05 remain fixture-backed. Thus all 17 typed-draft rows are now fixture-backed, separate from the 50 production-v0.4 executable rows. No production schema/CLI, domain truth, denominator policy, score, OVR/G10 or gameplay runtime was changed.
