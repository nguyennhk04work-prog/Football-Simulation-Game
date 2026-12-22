# DOC-070 — AUD-002 W1 Typed Extension Contract Proposal: Actor Visibility and Shared First Touch

- **Document ID:** DOC-070
- **Version:** 0.1.0
- **Date:** 2026-12-22
- **Status:** ENGINEERING CONTRACT PROPOSAL — DOMAIN REVIEW REQUIRED; NOT IMPLEMENTED OR PRODUCTION-APPROVED
- **Parents:** DOC-059, DOC-061 v0.2.0, DOC-062 v0.2.0, DOC-063 v0.4.0, DOC-069
- **Source boundary:** AUD-002 source workbook V2.1 currently available in this project; DOC-061/062/063 candidate contracts. This proposal does not claim V2.2 source verification.

## 1. Purpose

Turn the two gaps identified in DOC-069 into a typed, versionable candidate data contract that can later be translated into JSON Schema and semantic validation. It does not create new source attributes, measures, thresholds, score anchors, ratings or gameplay modifiers.

The proposal deliberately separates:
- what the evaluated actor could perceive;
- what the actor detected/decided and when;
- what action was executed;
- what happened afterward;
- the shared first-touch research track used by ATTR_TECH_02 and ATTR_BALL_01.

## 2. Compatibility and rollout

1. Keep schema v0.4.0 behavior unchanged.
2. Introduce these extensions only in a new schema minor/major revision after review determines whether they are additive or change required semantics.
3. Keep extension versions independent: `extensions.ATTR_ATTACK_05.extension_version`, `extensions.ATTR_DEF_01.extension_version`, and `extensions.shared_first_touch.extension_version`.
4. Existing PHY_03 fixtures remain valid and unchanged unless a later schema migration explicitly requires otherwise.
5. Unknown or missing domain evidence must remain UNRESOLVED/UNAVAILABLE/PARTIAL as appropriate; never synthesize a missed detection, failed action or zero.
6. All field names and state values below are candidate machine-contract names, not approved production vocabulary.

## 3. Actor-visible cognition extension

Applicable attributes: ATTR_ATTACK_05 and ATTR_DEF_01. Applicability is declared by scenario family/protocol; do not require these records for unrelated fixtures.

### 3.1 Candidate record groups

| Record group | Required content | Must remain separate from |
|---|---|---|
| `actor_view` | actor_id; observed_at_utc; view_basis; evidence_refs; visibility_rule_ref; adjudication_state; uncertainty_ref | detection response and later outcome |
| `cue_window` | cue_id; cue_category_ref; onset_event_id/time; optional closure_event_id/time; actor_view_ref; evidence_refs | movement arrival, pass/shot or goal |
| `detection_response` | response_id; actor_id; cue_id; response_state; detected_at_utc (when detected); evidence_refs; adjudication_state | cue visibility truth and physical execution |
| `decision_response` (ATTACK_05 where applicable) | decision_id; actor_id; cue/space-window reference; selected_action_ref; decided_at_utc; feasible_action_set_ref; evidence_refs; adjudication_state | movement trajectory and arrival result |

### 3.2 Candidate controlled states

Candidate `visibility_state` values:
- `VISIBLE`
- `PARTIALLY_OCCLUDED`
- `OCCLUDED`
- `OUT_OF_VIEW`
- `AMBIGUOUS`
- `UNRESOLVED`

Candidate `response_state` values:
- `DETECTED`
- `NOT_DETECTED`
- `NOT_APPLICABLE`
- `UNAVAILABLE`
- `UNRESOLVED`

These values require protocol/domain review. In particular, PARTIALLY_OCCLUDED must not automatically mean eligible or ineligible; the protocol's adjudication rule decides whether the relevant cue was available to the actor.

### 3.3 Semantic invariants proposed

1. Every actor-visible cue label used for assessment must resolve to an actor_view record for the same actor and relevant time window.
2. A cue classified OCCLUDED or OUT_OF_VIEW cannot be counted as a missed-detection opportunity unless an approved rule explicitly adjudicates that some independently observable cue remained available.
3. AMBIGUOUS/UNRESOLVED visibility cannot be silently converted into VISIBLE or OCCLUDED; affected assessment remains unresolved/unavailable as declared.
4. A DETECTED response requires a detection timestamp and evidence/adjudication reference. NOT_DETECTED is valid only when the cue opportunity itself is independently adjudicated as assessable.
5. Cue onset must not be later than the detection/decision timestamp. If closure is known, decision/selection after closure cannot be represented as a timely selection.
6. Evidence supporting prior detection/recognition cannot include future action/outcome evidence. Later events may remain in the fixture for execution/outcome assessment but cannot serve as prior cue truth.
7. Movement start, arrival, reception and downstream outcomes are separate events and cannot substitute for detection/decision evidence.
8. Denominator membership for actor detection is derived only from independently adjudicated eligible cue opportunities; do not infer it from whether the actor responded.

### 3.4 Evidence and provenance

`view_basis` should reference the available source representation, not claim human-like vision from omniscient simulation coordinates. Candidate basis classes may include camera/view-cone evidence, occlusion geometry, actor-facing/orientation state, or independently adjudicated video evidence. The final allowed basis types and required combinations must be approved in the relevant protocol.

Every adjudication that changes eligibility or visibility classification must reference:
- a versioned rule/rubric;
- evidence record(s);
- uncertainty or quality state;
- adjudication state.

A generic annotation evidence window is not sufficient by itself to prove actor visibility.

## 4. Shared first-touch extension under DEC-027

Applicable attribute pair: ATTR_TECH_02 and ATTR_BALL_01. Preserve both source IDs and definitions; this object is a shared research track, not a new merged attribute.

### 4.1 Candidate shared-track object

Candidate namespace: `extensions.shared_first_touch`.

| Field | Candidate meaning |
|---|---|
| `extension_version` | Version of this shared-track contract |
| `reception_track_id` | Stable ID for one reception research track |
| `attribute_refs` | Must include ATTR_TECH_02 and ATTR_BALL_01 when the shared fixture covers both |
| `canonical_opportunity_id` | One shared reception opportunity |
| `first_contact_event_id` | One canonical first-contact event |
| `incoming_state_observation_refs` | Raw incoming-ball state observations before contact |
| `reachability_adjudication_ref` | Independent pre-contact reachability decision and rule/evidence |
| `contact_observation_refs` | Raw first-contact mechanics observations |
| `post_contact_observation_refs` | Raw post-contact ball-state observations |
| `intent_state` | DECLARED, UNAVAILABLE, NOT_APPLICABLE or UNRESOLVED |
| `intent_declaration_ref` | Required only when intent_state is DECLARED |
| `deduplication_assertion_ref` | Assertion proving the canonical first-contact event is not cloned/double-counted |

### 4.2 Candidate semantic invariants

1. One physical reception has one `reception_track_id`, one canonical opportunity and one first-contact event identity.
2. Both attribute IDs may reference the same shared track. Attribute-specific observation families may coexist, but must reference the same canonical reception and must not create duplicate opportunity/denominator membership.
3. A repeated event representation under both attributes is rejected or normalized to a single canonical event reference; it must not create two event identities for one first contact.
4. Incoming-ball state and reachability adjudication are pre-contact evidence. Contact mechanics and post-contact ball state are separate observation families.
5. Intent-dependent variables are UNAVAILABLE when intent was not declared; the next pass, shot or later action cannot be used to infer prior intent.
6. The fixture contract contains no ability-score fields for either attribute. Any later scoring namespace is outside W1 and must remain blocked under DEC-027 until a new owner-approved decision.
7. Denominator membership is stored once for the shared reception track. Attribute-specific endpoint assessability may differ, but must not duplicate the shared opportunity cohort.
8. The shared track does not authorize merging, renaming or deleting source attribute definitions.

### 4.3 Score-output prohibition

The W1 fixture package must not carry player ability-score outputs. For DEC-027 tests, the validator should inspect the canonical `derived_observations` and any explicitly declared output namespace and reject records typed as independent ability scores for ATTR_TECH_02 or ATTR_BALL_01. The exact output type/property names must be aligned with the repository's future derived-data contract before implementation; absence of an agreed namespace must not be replaced by a guessed path.

## 5. Candidate fixture coverage

| Fixture family | Positive/negative behavior to test | Ground-truth boundary |
|---|---|---|
| ATTACK_05 visible actionable gap | visibility evidence resolves; decision occurs before closure; execution remains separate | tactical action-set/rubric needs independent adjudication |
| ATTACK_05 occluded gap | no missed-detection denominator membership when unavailable to actor | visibility adjudication required |
| DEF_01 visible runner cue | eligible cue and detection latency can be represented | cue category and visibility independently adjudicated |
| DEF_01 fully occluded runner | excluded from missed-threat denominator; occlusion retained | no assumed detection failure |
| DEF_01 hindsight leakage | future goal/outcome cannot support earlier cue label | temporal rule can be structurally tested |
| Cognition ambiguous visibility | assessment remains UNRESOLVED/UNAVAILABLE | do not invent visibility ground truth |
| FT-01 shared first contact | one track/opportunity/event; both attribute refs resolve | synthetic structural fixture only |
| FT-06 duplicate first-touch event | duplicate representation is rejected/deduplicated | duplicate identity is structurally testable |
| FT-07 unavailable intent | intent-dependent variable stays UNAVAILABLE | never infer from next pass/shot |
| DEC-027 forbidden score | independent score output for either attribute rejected | no production scoring implementation |

Do not claim the complete 67-row DOC-062 matrix is covered by this initial fixture slice.

## 6. Proposed implementation gates

- **Gate A — contract review:** confirm field semantics, applicable scenario families, visibility states, evidence basis and missingness behavior.
- **Gate B — schema:** introduce a versioned schema revision with typed objects, references and conditional requiredness.
- **Gate C — semantic validator:** add visibility chronology/eligibility checks, hindsight guard, shared-track identity/deduplication checks and score-output prohibition.
- **Gate D — synthetic fixtures:** add positive and negative fixtures for the table in §5 without fabricated football ground truth.
- **Gate E — CI:** run all existing W0/W1 tests plus new fixtures and report exact scenario coverage.
- **Gate F — domain/measurement approval:** keep scoring, OVR/G10, production telemetry and gameplay runtime blocked until separate approvals.

## 7. Owner support boundary

No technical work is requested from the project owner. A football-domain question will be raised only if a concrete scenario requires a judgment that cannot be resolved from the approved source definitions—for example, whether a defender's view of a runner was genuinely obstructed in a specific camera/player orientation setup. The question will include a recommended default and will not block unrelated engineering work.

## 8. Non-claims

This is a candidate engineering contract, not a domain-approved protocol, implemented JSON Schema, validator, production data model, empirical validation or gameplay feature. The source workbook V2.1 is not evidence of V2.2 provenance. No scoring, OVR/G10 contribution, runtime modifier or independent TECH_02/BALL_01 score is authorized.


## 9. Addendum — common-envelope alignment (DOC-072)

This addendum records engineering corrections to the candidate representation. It does not approve the domain semantics or change DOC-063 v0.4.0.

1. **Extension metadata:** each extension must include `extension_id`, `extension_version` and the exact protocol reference, as required by DOC-063 §8.1. The original field tables omitted two of these common metadata fields.
2. **Actor identity:** actor-view, cue and response records reuse the envelope's `actor.actor_id`; no parallel actor namespace is introduced.
3. **Event-backed time:** where cue onset, detection, decision or window closure is represented by an event, use the common event ID and its timestamp/declared precision as the time authority. Avoid a second scalar timestamp that can contradict the event. A separate timestamp is permitted only for a genuinely non-event sample and must follow the envelope's UTC/precision contract.
4. **Shared opportunity:** replace the candidate `canonical_opportunity_id` with a reference to the common `opportunity_id`. Store denominator memberships once on the common opportunity.
5. **Shared first-contact event:** `first_contact_event_id` resolves to one common event record; both source attributes reuse it.
6. **Raw evidence:** incoming-state, contact-mechanics and post-contact-state references resolve to common observations/events. Extension records do not duplicate raw values or create a second denominator ledger.
7. **State namespaces:** reuse common eligibility, assessment, adjudication and intent namespaces where semantics match. Visibility and response state vocabularies remain candidate domain vocabularies until approved.
8. **Score-output prohibition:** W1 fixtures contain no ability-score outputs. Automated detection of prohibited independent score outputs remains blocked until the repository defines a canonical derived-output namespace/type registry; no guessed `derived_observations` path is authorized.

DOC-072 is the detailed decision register. Any future typed schema must distinguish structural invariants from domain decisions and preserve unresolved visibility, cue taxonomy, response timeout, action-set, reachability and post-contact-horizon semantics as explicit unresolved/versioned inputs.
