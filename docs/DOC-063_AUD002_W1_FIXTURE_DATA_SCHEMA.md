# DOC-063 — AUD-002 W1 Fixture Data Schema (Candidate)

- **Document ID:** DOC-063
- **Version:** 0.4.0
- **Date:** 2026-12-22
- **Status:** REVISED SCHEMA DESIGN PROPOSAL — REVIEW REQUIRED; NOT AN IMPLEMENTED VALIDATOR OR APPROVED PRODUCTION CONTRACT
- **Parent:** DOC-058, DOC-060, DOC-061, DOC-062
- **Scope:** Machine-readable representation for deterministic W1 test fixtures covering the 14 candidate protocols.

## 1. Purpose and limits

Define a versioned, implementation-neutral structure for storing fixtures from DOC-062. The schema is intended to make scenario inputs, provenance, opportunity eligibility, observations, expected classifications and uncertainty explicit and testable.

This is a design artifact only. It does not assert that a validator, CI workflow, database, runtime binding or production telemetry pipeline exists. No measurement threshold, ability score, normalized rating, composite, OVR/G10 contribution or source attribute definition is introduced.

## 2. Design principles

1. Preserve source attribute IDs and source-definition versions; candidate protocol versions are separate.
2. Every fixture is deterministic for its declared fixture version and test environment.
3. Opportunity eligibility is represented independently from observed success.
4. Raw observations, annotations/inferences, outcomes and derived values are distinct record types.
5. Missing, unavailable, invalid, censored, ambiguous and not-assessed states are never silently converted to zero or failure.
6. Every event and opportunity has a stable identifier within its declared namespace.
7. Units are explicit and native; vectors retain components and coordinate-frame metadata.
8. Expected results describe structural classification and handling, not player ability.
9. Unknown enum values or unsupported versions must be rejected or quarantined, never silently defaulted.
10. Shared TECH_02/BALL_01 first-touch fixtures use one reception/opportunity identity and cannot emit independent scores.

## 3. Package layout

A fixture package should be stored as UTF-8 JSON. A package may contain one or more fixtures, but each fixture must be independently addressable.

Suggested layout (illustrative, not a required repository path):

```text
fixtures/
  manifest.json
  first_touch/
    FT-01.json
  close_control/
    CC-01.json
```

The manifest should declare:
- schema_id and schema_version;
- fixture_package_id and package_version;
- source registry/version and applicable definition versions;
- protocol document/version;
- fixture IDs and relative file references;
- generator/author identity as a non-personal tool or team identifier;
- created_at in ISO 8601 UTC;
- content checksum algorithm and checksum for each fixture file.

Do not embed personal identifying information in fixture actor identifiers. Use pseudonymous fixture actors.

## 4. Canonical fixture envelope

The following JSON is illustrative and normative for field meaning, but not yet a machine-enforced JSON Schema. In v0.2.0, `expected` was split into two independent namespaces: `expected_execution` concerns whether the fixture package can be parsed and executed; `expected_assessment` concerns the expected state of an opportunity/assessment. These must never be conflated.

```json
{
  "schema_id": "AUD002_W1_FIXTURE",
  "schema_version": "0.4.0",
  "fixture_id": "FT-01",
  "fixture_version": "1.0.0",
  "attribute_ids": ["ATTR_TECH_02", "ATTR_BALL_01"],
  "protocol_refs": [
    {"document_id": "DOC-061", "version": "0.2.0"}
  ],
  "source_refs": [
    {
      "registry_id": "AUD-002",
      "source_version": "V2.1",
      "definition_version": "UNVERIFIED_OR_SOURCE_DECLARED"
    }
  ],
  "scenario": {
    "task_id": "TASK-FIRST-TOUCH-MATCHED",
    "episode_id": "EP-0001",
    "scenario_family": "FIRST_TOUCH",
    "description": "Matched incoming reception with valid first contact",
    "conditions": {}
  },
  "environment": {
    "simulation_build": "fixture-only",
    "physics_build": "fixture-only",
    "tracking_pipeline_version": "fixture-only",
    "coordinate_frame": "WORLD",
    "timestamp_clock": "SIMULATION",
    "timestamp_precision": "1ms",
    "random_seed": 0
  },
  "actor": {
    "actor_id": "PLAYER-PSEUDO-01",
    "role": "UNSPECIFIED",
    "team_id": "TEAM-PSEUDO-A"
  },
  "opportunities": [],
  "events": [],
  "observations": [],
  "annotations": [],
  "expected_execution": {
    "status": "VALID",
    "assertions": []
  },
  "expected_assessment": {
    "opportunity_expectations": [],
    "assertions": []
  },
  "uncertainty": [],
  "notes": []
}
```

Placeholder strings such as UNVERIFIED_OR_SOURCE_DECLARED must be replaced by an explicit declared value or represented as unavailable with a reason before a fixture is eligible for executable validation. They are not valid production provenance.

## 5. Field contracts

### 5.1 Identity and versioning

- `schema_id`: stable schema family identifier.
- `schema_version`: semantic version of the envelope and field semantics.
- `fixture_id`: stable unique scenario identifier, e.g. FT-01.
- `fixture_version`: version of this scenario's inputs and expected behavior.
- `attribute_ids`: one or more source attribute IDs covered by the fixture.
- `protocol_refs`: exact candidate/approved protocol document and version.
- `source_refs`: exact source registry and definition provenance. Never infer a source version from the newest available workbook.

A fixture ID must not be reused for a materially different scenario. A changed expected classification or scenario input requires a fixture version increment and changelog entry.

### 5.2 Scenario and environment

The envelope may declare `controlled_vocabulary_refs` and `measurement_dictionary_refs` as versioned registries. Any executable fixture MUST include the exact vocabulary reference for each event type and the exact measurement-dictionary reference for each observation variable. A display label or an unversioned string is insufficient. Synthetic fixture vocabularies are permitted for structural tests only and must be unmistakably marked synthetic; they do not define production domain vocabularies.

Scenario fields describe task intent and controlled conditions. Environment fields identify the simulation, physics, tracking, coordinate and clock context. If an environment component is not applicable, encode an explicit NOT_APPLICABLE state with a reason; do not omit a required provenance field.

Timestamps use ISO 8601 UTC strings with precision declared in the environment. Durations and measurements must include units. Vector values must include coordinate frame and component units.

### 5.3 Opportunity record

Each opportunity should include:
- opportunity_id and event/episode linkage;
- attribute_id or shared research-track ID;
- eligibility_state: ELIGIBLE, INELIGIBLE, UNKNOWN;
- eligibility_rule_id and rule_version;
- eligibility_reason;
- exclusion_reason when INELIGIBLE;
- opportunity-level `observation_state`: ASSESSED, NOT_ASSESSED, INVALID, PARTIAL, CENSORED, UNAVAILABLE, AMBIGUOUS;
- `denominator_memberships`: zero or more explicit memberships, each with `denominator_id`, `denominator_scope`, `included`, `reason_code`, `rule_id` and `rule_version`;
- optional `endpoint_assessments`: one record per endpoint/variable, linking `endpoint_id` and (where present) `observation_id` to an assessment state, availability reason and evidence/adjudication reference;
- adjudication provenance.

The former single boolean `denominator_membership` is deprecated in v0.4.0 because it conflates distinct denominators. At minimum, keep separate denominator scopes for (a) eligible opportunity cohort and (b) endpoint-specific assessable observations. A rate/outcome denominator is a further, separately identified scope and must declare its estimand and numerator/outcome taxonomy. Do not infer any denominator from a global opportunity state alone.

An eligible opportunity with partial tracking remains in the eligible-opportunity cohort when eligibility was independently confirmed. For a specific endpoint that was not observed, it is excluded from that endpoint's complete-case assessable denominator and counted in the relevant missingness/censoring ledger. It may enter a time-to-event or other censoring-aware estimand only if that estimand, method, assumptions and version are explicitly preregistered and approved; this schema does not choose such a method. Other endpoints from the same opportunity may remain ASSESSED.

No opportunity must not be represented as a zero-valued performance observation. An unknown eligibility state cannot enter a rate denominator.

### 5.4 Event record

Each event should include:
- event_id unique within fixture;
- event_type from a versioned controlled vocabulary;
- timestamp and declared precision;
- actor_id where individual attribution is evidenced;
- participant IDs where relevant;
- causal/parent event references where known;
- event provenance and tracking-quality state.

Duplicate event IDs within a fixture are a structural error. Cross-attribute references to the same real event must reuse the same event_id rather than cloning it.

### 5.5 Observation record

Each raw observation should include:
- observation_id;
- event_id and opportunity_id references;
- variable_id from a versioned measurement dictionary;
- value in native numeric/string/vector form;
- unit or explicit categorical value-set reference;
- coordinate frame for spatial/vector data;
- observed_at timestamp;
- quality_state and missingness_reason;
- provenance source.

Raw observations must not contain a normalized ability score. Derived observations, if later authorized, must be stored separately with formula/version, input references and uncertainty.

### 5.6 Annotation record

Human or model annotations must identify:
- annotation_id, target event/opportunity and label;
- annotation_type: INTENT, ACTOR_VISIBLE_CUE, TACTICAL_RUBRIC, OUTCOME_LABEL or OTHER;
- label vocabulary/version;
- annotator/tool class (not a person's private identity);
- evidence window and actor-visibility basis where relevant;
- confidence/uncertainty and adjudication state.

For cognition/perception labels, only information available to the evaluated actor at the time may be used. Future events and omniscient state must not be substituted for actor-visible evidence.

### 5.7 Expected execution and expected assessment (separate namespaces)

The schema MUST keep two independent expectation domains:

**A. `expected_execution` — fixture/package handling**
- `status`: one of VALID, INVALID_FIXTURE, UNSUPPORTED_VERSION, QUARANTINED.
- `assertions`: structural assertions about parsing, schema conformance, references, uniqueness, controlled vocabularies and deterministic fixture loading.
- An execution status says nothing about player performance, opportunity eligibility or whether an attribute can be assessed.

**B. `expected_assessment` — opportunity/measurement handling**
- `opportunity_expectations`: each references an `opportunity_id` and declares the expected eligibility/assessment state, scoped denominator membership expectations (only where adjudicated), endpoint-specific assessment states, and reason codes.
- `assertions`: semantic structural assertions about whether observations remain ASSESSED, NOT_ASSESSED, INVALID, PARTIAL, CENSORED, UNAVAILABLE or AMBIGUOUS, and whether prohibited inferences/duplicate outputs are absent.
- An expected assessment state may be UNRESOLVED when domain ground truth has not been independently adjudicated. UNRESOLVED is not an execution status and must not be treated as a successful/failed performance label.

Every assertion declares:
- `assertion_id`;
- target path or semantic target;
- expected classification/value;
- comparison mode (EXACT, SET_MEMBERSHIP, REFERENCE_EQUALITY, MUST_BE_ABSENT);
- rationale;
- assertion rule version;
- evidence/adjudication reference when the assertion depends on a domain label.

Assertions test data handling and declared evidence only. They must not prescribe 0–99 ratings, performance cutoffs, scientific pass marks or an inferred outcome ground truth.

### 5.8 Uncertainty and censoring

Represent uncertainty as typed records linked to the affected event, observation, opportunity or annotation. Include uncertainty_type, reason, bounds/distribution only when justified, and provenance.

Censoring must include censoring type, last_valid_timestamp/event and reason. It is endpoint-specific where the censoring affects only some variables. A censored endpoint is not an observed value and is not equivalent to a measured zero. Keep the eligible opportunity count, endpoint-assessable count and censored/missing count separately; do not silently discard censored opportunities from cohort accounting.

## 6. Controlled states

Initial candidate vocabulary (each value belongs to its own namespace):

- Opportunity eligibility: ELIGIBLE, INELIGIBLE, UNKNOWN.
- Assessment/observation state: ASSESSED, NOT_ASSESSED, INVALID, PARTIAL, CENSORED, UNAVAILABLE, AMBIGUOUS, UNRESOLVED.
- Fixture/package execution status: VALID, INVALID_FIXTURE, UNSUPPORTED_VERSION, QUARANTINED.
- Measurement/tracking quality: VALID, DEGRADED, OCCLUDED, DROPPED, DUPLICATE, UNKNOWN.
- Annotation adjudication: CONFIRMED, DISAGREED, UNRESOLVED, NOT_REVIEWED.
- Intent/action declaration: DECLARED, UNAVAILABLE, NOT_APPLICABLE, UNRESOLVED (only where an attribute extension requires it).
- Catchability adjudication: CATCHABLE, NOT_CATCHABLE, ACTION_DEPENDENT, UNRESOLVED, NOT_APPLICABLE; this is a domain annotation, not an outcome inferred from the keeper's action.

A value from one namespace must never be copied into another merely because the words appear similar. In particular, `VALID` fixture execution is not `ASSESSED`; `INVALID` assessment is not `INVALID_FIXTURE`; and `UNRESOLVED` domain truth is not a validator pass. Vocabulary changes require a schema version change or a compatible vocabulary release explicitly referenced by the fixture. Implementations must fail closed on unknown critical states.

## 7. Cross-record integrity rules

A future structural validator should check at minimum:

1. All IDs are unique in their declared namespace.
2. Every event, observation, annotation and expected assertion reference resolves.
3. Every observation links to an event and, where relevant, an opportunity.
4. Every assessed observation has valid provenance, unit/value-set and quality state.
5. Every rate assertion has an explicit numerator definition, denominator_id/scope, eligible denominator definition and estimand/version.
6. Ineligible/unknown opportunities do not enter eligible or assessed denominators; eligibility and endpoint assessability are independently represented.
7. Censored eligible opportunities remain in the eligible-opportunity cohort but do not enter an endpoint's complete-case assessable denominator when that endpoint is unavailable; report the censoring count separately unless an approved censoring-aware estimand specifies otherwise.
8. NOT_ASSESSED, INVALID, PARTIAL, CENSORED, UNAVAILABLE and AMBIGUOUS remain distinguishable at the relevant endpoint/opportunity level.
8. Duplicate event IDs are rejected or quarantined; they are never double counted.
9. Unknown schema, protocol, source-definition or vocabulary versions are rejected or quarantined.
10. A derived value references its complete inputs and transformation version.
11. Individual attribution is rejected where the evidence/rubric reference is absent.
12. Actor-visible annotations include visibility evidence and do not use future outcomes as ground truth.
13. Shared TECH_02/BALL_01 fixtures reference one reception opportunity and event stream; independent ability-score outputs are prohibited.
14. No fixture-level expected assertion may be interpreted as construct validity or football realism.
15. A single opportunity may have different endpoint assessment states; opportunity-level PARTIAL must not erase valid endpoint observations.
16. Denominator membership is scoped and versioned; the deprecated single boolean field is rejected in v0.4.0.

## 8. Attribute-specific extensions

The canonical envelope is extended only when the attribute protocol requires additional structured fields. Extension objects use the namespace `extensions.<attribute_id>` and declare their own `extension_version`; they must not redefine common fields. The field lists below are candidate minimums for representing DOC-061/062. They do not create new measures or authorize scoring.

- **ATTR_TECH_02 + ATTR_BALL_01 — shared first-touch track:** `reception_track_id`; one shared `opportunity_id` and first-contact event identity; incoming ball state and pre-contact reachability adjudication; contact event/surface and post-contact ball state as separate raw observation families; intent-dependent variable availability; explicit duplicate-event/deduplication assertion for FT-06. Both attribute IDs may reference the same reception, but independent ability-score fields and duplicate denominator entries are prohibited under DEC-027.
- **ATTR_TECH_03 — close control:** sequence start/end and termination reason; versioned playable-envelope reference; ball-player relationship observations; corrective-touch sequence and control-excursion events; explicit intentional-release vs uncontrolled-loss termination.
- **ATTR_TECH_04 — dribbling:** attempt declaration and denominator eligibility; defender activity/reachability and viable-lane adjudication at attempt start; bypass event; retained-control horizon; outcome taxonomy separating pass choice, inactive defender, interruption, bypass and execution.
- **ATTR_TECH_08 — through ball:** corridor declared before release and corridor version; receiver-feasibility snapshot at release independent of eventual run outcome; release, corridor-crossing/arrival and receiver-opportunity events; defender access/interception separate from pass-execution classification.
- **ATTR_TECH_09 — crossing:** versioned delivery-family value set (OPEN_PLAY, SET_PIECE, CUT_BACK and explicitly approved extensions); predeclared target/contest corridor and release location; landing/arrival and contest events; receiver feasibility separate from defender/keeper outcomes.
- **ATTR_TECH_11 — finishing:** strike/contact event; target-intent state (DECLARED or UNAVAILABLE) and declaration timestamp/provenance when declared; keeper save, defender block and deflection as downstream events; goal/save outcome must not be used to infer target-intent ground truth.
- **ATTR_BALL_03 — shielding:** pressure opportunity start based on opponent challenge envelope plus feasible access path; ball/body/opponent geometry and pressure-sector observations; control retention, opponent access, intentional release and interruption states; proximity without feasible challenge is not denominator-eligible.
- **ATTR_PHY_03 — agility:** PREPLANNED vs REACTIVE task stratum; approach-speed band and validity adjudication; cue onset/visibility and cue-to-movement latency for reactive trials; turn completion, route deviation, exit velocity and stabilization events. The schema records trial inputs and observations but does not set numeric pass bands.
- **ATTR_ATTACK_01 — attacking positioning:** snapshot timestamp, phase, role and instruction versions; feasible position-choice state and target-region/tactical-rubric reference; distinguish fixed assignment/no-choice from an assessable positioning decision; endpoint assessment must not inherit path or reception outcomes.
- **ATTR_ATTACK_02 — off-ball movement:** off-ball episode boundary and movement/hold-support state; lane/support-option changes and teammate/opponent context; team-space creation event with attribution rubric and allocation/uncertainty; prevent duplicate full credit for shared space outcomes.
- **ATTR_ATTACK_05 — exploiting space:** actor-visible space window onset/closure timestamps; occlusion/view evidence and actor observation envelope; feasible action set, selected action and decision timestamp; separate recognition/selection from movement execution and arrival.
- **ATTR_DEF_01 — defensive awareness:** actor-visible cue onset, view/occlusion evidence and cue category; detection/identification response and timestamp; independently adjudicated non-cue opportunity for false-alarm cases; annotation disagreement/adjudication state; future outcomes excluded from prior cue truth.
- **ATTR_GK_03 — catching:** catchability adjudication independent of catch outcome, with rule/version and uncertainty; keeper action taxonomy distinguishing catch, spill/drop, parry and punch; contact/rebound/retention events; traffic, line-of-sight and interference evidence.

### 8.1 Cross-cutting extension rules

1. Every extension object declares `extension_id`, `extension_version` and the protocol reference that requires it.
2. Extension fields are required only for applicable scenario families; non-applicability must be explicit and reasoned, not silently defaulted.
3. Any adjudication that affects eligibility, intent, actor visibility, catchability or attribution carries a rule/rubric version, evidence references, uncertainty and adjudication state.
4. Separate pre-action feasibility/intent evidence from downstream execution/outcome evidence. Never derive the former from the latter.
5. Shared events use one canonical event ID. Attribute-specific references point to that event rather than cloning it.
6. Missing extension evidence yields the explicitly declared assessment state (e.g. NOT_ASSESSED, PARTIAL, UNAVAILABLE or UNRESOLVED); it does not automatically become zero, failure or fixture invalidity.
7. Extensions do not authorize new source attribute IDs, formal measure IDs, thresholds, score anchors or runtime bindings.

Extensions are not required when a fixture is outside the relevant scenario family. Missing required extension data makes the fixture invalid only when the fixture itself violates its declared schema; when the fixture is structurally sound but evidence is insufficient, the assessment state must express that insufficiency.

## 9. Versioning and migration policy

- Schema changes to required fields, field meaning, state semantics or integrity rules require a major version increment.
- Backward-compatible optional fields or additive controlled values require a minor version increment, with explicit compatibility notes.
- Documentation corrections that do not change machine semantics may increment patch version.
- Fixtures declare the exact schema and protocol versions they target.
- Migration must be explicit, deterministic, reversible where practical, and preserve original fixture bytes/checksum.
- Never rewrite historical fixture files in place without recording prior version and migration provenance.

## 10. Acceptance gates before implementation

Before implementing a machine-enforced JSON Schema or W1 validator:
1. Domain/measurement reviewers approve the semantics and controlled vocabularies.
2. Every DOC-062 fixture is mapped to the canonical envelope and required extensions.
3. Source definition/version provenance is resolved; the V2.2 binary is not available for independent inspection in this cycle and must not be fabricated or assumed.
4. TECH_02/BALL_01 shared-event constraints are reviewed against DEC-027.
5. A schema review confirms no accidental score/threshold/production fields.
6. The existing repository test/CI structure is preserved: `tools/measurement_contract/validator.py` and its unit tests currently cover six W0 pilot contracts, while `.github/workflows/measurement-contract-tests.yml` runs the W0 unit suite and registry structural check. The 14 W1 candidate contracts in DOC-061/062 are not implemented by those tests.

The repository history records W0 CI run #4 as 43/43 unit tests passing and the separate six-contract validator work as 20/20 passing. Those are historical, scoped checks—not a test run of DOC-063 or the W1 fixtures. No W1 test execution is claimed by this document.

## 11. Explicit non-decisions

This document does not approve:
- a production JSON Schema or physical database schema;
- Python/C++ validator implementation or CI workflow changes;
- a new runtime telemetry contract;
- source workbook edits or V2.2 claims;
- new measure IDs, thresholds, score anchors, 0–99 conversion, weights, OVR or G10;
- independent TECH_02 and BALL_01 scoring;
- scientific or construct-validity conclusions.

DOC-063 v0.4.0 remains a design proposal until separately reviewed and approved. Version 0.4.0 retains the v0.3.0 vocabulary provenance requirements and separates opportunity-cohort denominators from endpoint-specific assessable denominators. It also supports mixed/partial assessment states at the opportunity and endpoint levels, so a censored endpoint does not erase an eligible trial or imply that every other endpoint is unavailable. It does not close the domain-adjudication or source-provenance gates.
