# DOC-073 — AUD-002 W1 Schema v0.5.0 Typed Extension Draft

- **Document ID:** DOC-073
- **Version:** 0.1.0
- **Date:** 2026-12-22
- **Status:** ADDITIVE SCHEMA DRAFT — STRUCTURAL SHAPES ONLY; NOT APPROVED OR WIRED INTO CI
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
