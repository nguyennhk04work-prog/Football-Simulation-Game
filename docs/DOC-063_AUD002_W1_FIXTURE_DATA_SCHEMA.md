# DOC-063 — AUD-002 W1 Fixture Data Schema (Candidate)

- **Document ID:** DOC-063
- **Version:** 0.1.0
- **Date:** 2026-12-22
- **Status:** SCHEMA DESIGN PROPOSAL — NOT AN IMPLEMENTED VALIDATOR OR APPROVED PRODUCTION CONTRACT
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

The following JSON is illustrative and normative for field meaning, but not yet a machine-enforced JSON Schema:

```json
{
  "schema_id": "AUD002_W1_FIXTURE",
  "schema_version": "0.1.0",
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
  "expected": {
    "fixture_status": "VALID",
    "classifications": [],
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
- observation_state: ASSESSED, NOT_ASSESSED, INVALID, PARTIAL, CENSORED, UNAVAILABLE, AMBIGUOUS;
- denominator_membership as an explicit boolean only when eligibility has been adjudicated;
- adjudication provenance.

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

### 5.7 Expected result

Expected results are executable assertions about data handling, not ability ratings. Each assertion should declare:
- assertion_id;
- target path or semantic target;
- expected classification/value;
- comparison mode (EXACT, SET_MEMBERSHIP, REFERENCE_EQUALITY, MUST_BE_ABSENT);
- rationale;
- assertion rule version.

Expected results must not prescribe 0–99 ratings, performance cutoffs or scientific pass marks.

### 5.8 Uncertainty and censoring

Represent uncertainty as typed records linked to the affected event, observation, opportunity or annotation. Include uncertainty_type, reason, bounds/distribution only when justified, and provenance.

Censoring must include censoring type, last_valid_timestamp/event and reason. An unavailable measurement is not equivalent to a measured zero.

## 6. Controlled states

Initial candidate vocabulary:

- Eligibility: ELIGIBLE, INELIGIBLE, UNKNOWN.
- Observation: ASSESSED, NOT_ASSESSED, INVALID, PARTIAL, CENSORED, UNAVAILABLE, AMBIGUOUS.
- Fixture execution: VALID, INVALID_FIXTURE, UNSUPPORTED_VERSION, QUARANTINED.
- Quality: VALID, DEGRADED, OCCLUDED, DROPPED, DUPLICATE, UNKNOWN.
- Annotation adjudication: CONFIRMED, DISAGREED, UNRESOLVED, NOT_REVIEWED.

Vocabulary changes require a schema version change or a compatible vocabulary release explicitly referenced by the fixture. Implementations must fail closed on unknown critical states.

## 7. Cross-record integrity rules

A future structural validator should check at minimum:

1. All IDs are unique in their declared namespace.
2. Every event, observation, annotation and expected assertion reference resolves.
3. Every observation links to an event and, where relevant, an opportunity.
4. Every assessed observation has valid provenance, unit/value-set and quality state.
5. Every rate assertion has an explicit numerator definition and eligible denominator definition.
6. Ineligible/unknown opportunities do not enter assessed denominators.
7. NOT_ASSESSED, INVALID, CENSORED, UNAVAILABLE and AMBIGUOUS remain distinguishable.
8. Duplicate event IDs are rejected or quarantined; they are never double counted.
9. Unknown schema, protocol, source-definition or vocabulary versions are rejected or quarantined.
10. A derived value references its complete inputs and transformation version.
11. Individual attribution is rejected where the evidence/rubric reference is absent.
12. Actor-visible annotations include visibility evidence and do not use future outcomes as ground truth.
13. Shared TECH_02/BALL_01 fixtures reference one reception opportunity and event stream; independent ability-score outputs are prohibited.
14. No fixture-level expected assertion may be interpreted as construct validity or football realism.

## 8. Attribute-specific extensions

The canonical envelope is extended only when the attribute protocol requires additional structured fields. Extensions must be namespaced and versioned; they must not redefine common fields.

- TECH_02/BALL_01: shared reception_track_id, one opportunity_id and shared event references; separate raw descriptor families may coexist, but no independent score fields.
- TECH_08: predeclared corridor reference and receiver-feasibility snapshot at release.
- TECH_09: delivery_family stratum (OPEN_PLAY, SET_PIECE, CUT_BACK or versioned extension).
- TECH_11: target_intent_state (DECLARED, UNAVAILABLE) and declaration timestamp where declared.
- PHY_03: task_stratum (PREPLANNED, REACTIVE), approach-speed validity and cue timing where applicable.
- ATTACK_02: attribution rubric reference and allocation/uncertainty for shared team-space outcomes.
- ATTACK_05 / DEF_01: actor-visibility and occlusion evidence for cognition labels.
- GK_03: catchability adjudication reference independent of eventual catch result.

Extensions are not required when a fixture is outside the relevant scenario family. Missing required extension data makes that fixture invalid or not assessable according to its declared reason; it must not be silently defaulted.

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

DOC-063 remains a design proposal until separately reviewed and approved.
