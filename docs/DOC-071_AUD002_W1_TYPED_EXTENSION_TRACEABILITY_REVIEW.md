# DOC-071 — AUD-002 W1 Typed Extension Traceability Review

- **Document ID:** DOC-071
- **Version:** 0.1.0
- **Date:** 2026-12-22
- **Status:** ENGINEERING TRACEABILITY REVIEW — CONTRACT NOT FROZEN; DOMAIN/MEASUREMENT APPROVAL REQUIRED
- **Parents:** DOC-061 v0.2.0, DOC-062 v0.2.0, DOC-063 v0.4.0, DOC-069, DOC-070
- **Source boundary:** Repository candidate documents and AUD-002 workbook V2.1 inspected in this project. This review does not claim independent verification of workbook V2.2.

## 1. Executive result

DOC-070 is directionally consistent with DOC-061/062/063 for its two intended areas, but it is not yet a complete typed machine contract. The exact DOC-062 matrix contains **67 scenarios across 13 fixture groups**, covering **14 attribute IDs** because FT-01..FT-07 is one shared TECH_02/BALL_01 group under DEC-027.

This review separates:
- requirements already explicit in DOC-061/062/063 and safe to preserve;
- candidate fields in DOC-070 that can be traced to those requirements;
- details that remain under-specified and must not be guessed;
- unrelated fixture groups that DOC-070 does not attempt to model.

No schema, validator, fixtures, scoring or gameplay code is changed by this document.

## 2. Traceability by fixture group

| DOC-062 group | Scenario rows | DOC-070 coverage | Traceability result / remaining gap |
|---|---:|---|---|
| TECH_02 + BALL_01 shared first touch | FT-01..FT-07 (7) | `shared_first_touch` | Strong conceptual trace to DOC-061 §3.1–3.2, DOC-062 §3.1, DOC-063 §2(10), §7(13), §8. Canonical reception/opportunity/event, incoming/contact/post-contact families, intent availability and deduplication are represented as candidates. Exact reference paths, raw variable IDs, denominator representation and canonical score-output namespace remain unresolved. |
| TECH_03 close control | CC-01..CC-05 (5) | Out of DOC-070 scope | DOC-063 §8 names sequence boundaries, playable envelope, corrective touches and intentional release. DOC-070 does not claim coverage; existing PHY_03 validator tests provide no evidence for this group. |
| TECH_04 dribbling | DR-01..DR-05 (5) | Out of DOC-070 scope | DOC-063 §8 names attempt, active defender/reachability, viable lane, bypass and retained-control horizon. No new mapping is asserted here. |
| TECH_08 through ball | TB-01..TB-05 (5) | Out of DOC-070 scope | DOC-063 §8 names predeclared corridor, receiver feasibility at release, arrival and defender access. No new mapping is asserted here. |
| TECH_09 crossing | CR-01..CR-05 (5) | Out of DOC-070 scope | DOC-063 §8 names delivery-family strata, target/contest corridor and receiver feasibility. No new mapping is asserted here. |
| TECH_11 finishing | FN-01..FN-05 (5) | Out of DOC-070 scope | DOC-063 §8 names strike event, target-intent DECLARED/UNAVAILABLE, and downstream keeper/block/deflection events. No new mapping is asserted here. |
| BALL_03 shielding | SH-01..SH-05 (5) | Out of DOC-070 scope | DOC-063 §8 names eligible pressure/access path, geometry, control, intentional release and interruption. No new mapping is asserted here. |
| PHY_03 agility | AG-01..AG-05 (5) | Out of DOC-070 scope | Existing executable synthetic slice covers only this group; DOC-063 §8 separates PREPLANNED/REACTIVE, approach validity, cue latency and stabilization. This does not establish coverage of other groups. |
| ATTACK_01 positioning | AP-01..AP-04 (4) | Out of DOC-070 scope | DOC-063 §8 names snapshot, role/instruction, feasible choice and target-region rubric. No new mapping is asserted here. |
| ATTACK_02 off-ball movement | OM-01..OM-05 (5) | Out of DOC-070 scope | DOC-063 §8 names episode boundary, movement/hold, support-option changes and attribution/allocation. No new mapping is asserted here. |
| ATTACK_05 exploiting space | ES-01..ES-05 (5) | `actor_view`, `cue_window`, `detection_response`, `decision_response` | Strong conceptual trace to DOC-061 §3.12, DOC-062 §3.11 and DOC-063 §8. Visibility/occlusion, actor observation envelope, actionable window, decision and execution separation are required. Exact view basis, partial-occlusion eligibility, feasible-action-set vocabulary and timely-selection boundary are not yet normative. |
| DEF_01 defensive awareness | DA-01..DA-05 (5) | `actor_view`, `cue_window`, `detection_response` | Strong conceptual trace to DOC-061 §3.13, DOC-062 §3.12 and DOC-063 §8. Visible/occluded cue, detection response, ambiguity and hindsight prohibition are required. False-alarm/non-cue opportunity representation, cue taxonomy, response timeout and denominator rule need explicit protocol shape. |
| GK_03 catching | GK-01..GK-06 (6) | Out of DOC-070 scope | DOC-063 §8 names independent catchability adjudication, keeper action taxonomy, contact/rebound/retention and traffic/line-of-sight. No new mapping is asserted here. |
| **Total** | **67** | **2 targeted groups + shared pair** | **13 fixture groups / 14 attribute IDs** |

The 11 groups outside DOC-070 scope remain governed by DOC-061/062/063 and their own extension contracts. They are not considered validated merely because this traceability review exists.

## 3. Field-level traceability: actor-visible cognition

| DOC-070 candidate field | Source requirement | Assessment |
|---|---|---|
| `actor_view.actor_id` | Actor-specific view/observation basis in DOC-061 §3.12–3.13 and DOC-063 §8 | Required concept; exact actor reference namespace must match common envelope. |
| `actor_view.observed_at_utc` | Actor observation envelope and UTC timestamp rules in DOC-063 §§5.2, 5.6 | Required concept; timestamp must be tied to a declared clock/precision and not confused with cue onset. |
| `actor_view.view_basis` | View/occlusion evidence in DOC-061 §3.12–3.13 and DOC-063 §8 | Candidate only. Allowed source types and required evidence combinations are not specified. |
| `actor_view.evidence_refs` | Evidence/provenance and adjudication requirements in DOC-063 §§5.6, 8.1 | Required concept; exact allowed reference namespaces and evidence sufficiency rules remain open. |
| `actor_view.visibility_rule_ref` | Versioned visibility/occlusion adjudication required by DOC-061/063 | Required concept; rule registry/schema not defined in the current contract. |
| `actor_view.adjudication_state` | DOC-063 §6 annotation adjudication vocabulary | Can reuse CONFIRMED/DISAGREED/UNRESOLVED/NOT_REVIEWED only if this is explicitly the same adjudication namespace. |
| `actor_view.uncertainty_ref` | DOC-063 §5.8 uncertainty records | Required where uncertainty affects visibility/eligibility; reference type must be specified. |
| `cue_window.cue_id` / `cue_category_ref` | Cue category and cue-onset requirements in DOC-061 §3.13; DOC-063 §8 | Required concepts; cue-category vocabulary/version is not defined here. |
| `cue_window.onset_event_id/time` | Cue onset and temporal ordering in DOC-061/063 | Required concept; choose one canonical time authority or define event-time parity rule. Do not allow contradictory event and scalar timestamps. |
| `cue_window.closure_event_id/time` | ATTACK_05 space-window closure in DOC-061 §3.12 | Applicable to ES scenarios; closure may be unknown/censored. DOC-070 must state how unknown closure is represented without implying a missed window. |
| `cue_window.actor_view_ref` | Actor observation envelope in DOC-063 §8 | Required link; must resolve to same actor and relevant cue/time window. |
| `detection_response.response_state` | Detection/missed-threat/false-alarm cases ES/DA | Candidate vocabulary needs alignment with DOC-063 assessment states; NOT_DETECTED must only be emitted when opportunity eligibility is independently established. |
| `detection_response.detected_at_utc` | Detection latency in DOC-061 §3.13 | Required when DETECTED; response timeout and no-response representation need definition. |
| `decision_response.selected_action_ref` / `feasible_action_set_ref` | ATTACK_05 feasible action set and valid alternative choice in DOC-061 §3.12, DOC-062 ES-03 | Required for selection assessment; action taxonomy, feasibility rule and reference namespace are unresolved. |
| `decision_response.decided_at_utc` | Decision before space-window closure in DOC-061 §3.12, DOC-062 ES-01/ES-05 | Required concept; equality at closure and timestamp precision rules are not specified. |

### 3.1 State vocabulary and eligibility gaps

DOC-070's candidate visibility states VISIBLE, PARTIALLY_OCCLUDED, OCCLUDED, OUT_OF_VIEW, AMBIGUOUS and UNRESOLVED are not yet approved. DOC-063's common measurement quality state OCCLUDED is not interchangeable with a domain adjudication that a particular cue was or was not visible to a particular actor.

Required before implementation:
1. Define whether visibility is adjudicated per cue, actor, time interval, or cue sample; define interval boundary semantics.
2. Define partial occlusion handling through an independently versioned rubric. Do not auto-map PARTIALLY_OCCLUDED to eligible/ineligible.
3. Define how view/orientation, camera evidence, occlusion geometry and human adjudication combine; simulation omniscience is not actor visibility.
4. Define response timeout and NOT_DETECTED eligibility separately for ES and DA.
5. Define false-alarm opportunities for DA-03 without treating absence of a cue as an unobserved or unknown cue.
6. Define how closure unknown/censored, competing cues and disagreement affect assessment and denominators.
7. Prohibit future action/outcome evidence as prior cognition ground truth, while allowing later outcomes to remain separate fixture events.

## 4. Field-level traceability: shared first touch

| DOC-070 candidate field | Source requirement | Assessment |
|---|---|---|
| `reception_track_id` | One shared reception track in DOC-061 §§3.1–3.2, DOC-062 §3.1, DOC-063 §8 | Directly grounded; uniqueness scope and lifecycle need definition. |
| `attribute_refs` | Preserve both source IDs and shared research track under DEC-027 | Directly grounded; allowed values should be fixed to ATTR_TECH_02 and ATTR_BALL_01 for this extension. |
| `canonical_opportunity_id` | One shared opportunity identity | Directly grounded; should reuse common opportunity namespace, not create a parallel denominator record. |
| `first_contact_event_id` | One canonical first-contact event identity | Directly grounded; must resolve to common event namespace. |
| `incoming_state_observation_refs` | Incoming-ball state before contact | Directly grounded; variable IDs, pre-contact time boundary and cardinality remain dictionary/protocol dependencies. |
| `reachability_adjudication_ref` | Reachable reception opportunity and exclusions | Directly grounded; rubric, evidence and UNRESOLVED behavior need explicit typed contract. |
| `contact_observation_refs` | Contact event/surface and mechanics descriptors | Directly grounded as raw observation family; no attribute-specific derived score implied. |
| `post_contact_observation_refs` | Post-contact ball state/control retention | Directly grounded; observation horizon and next intentional touch boundary need explicit versioned definition. |
| `intent_state` | FT-07 unavailable intent; DOC-063 intent states | Reuse DOC-063 DECLARED/UNAVAILABLE/NOT_APPLICABLE/UNRESOLVED namespace; no duplicate enum. |
| `intent_declaration_ref` | Intent only when declared | Directly grounded; must reference pre-contact declaration evidence, never infer from next pass/shot. |
| `deduplication_assertion_ref` | FT-06 and no duplicate event/ability credit | Directly grounded concept; exact assertion target and canonical uniqueness key remain to be defined. |

### 4.1 DEC-027 enforcement gaps

1. Define whether a shared reception track is exactly one object per physical first-contact event and how retries, rebounds, multi-contact collisions and opponent deflections terminate or split a track.
2. Define the canonical denominator representation: DOC-063 uses scoped `denominator_memberships`; do not create a second shared denominator store.
3. Define whether attribute_refs are both mandatory on every shared track or only when both protocols are being researched in that fixture.
4. Define duplicate detection keys and behavior: reject, quarantine or normalize; do not silently merge distinct physical receptions.
5. Define the future derived-output registry before attempting to reject independent ability scores. DOC-070's proposed `derived_observations` path is not yet established by the current W1 fixture contract.
6. Preserve raw observations and source IDs. No independent score, ability credit, OVR/G10 contribution or runtime modifier is allowed under current DEC-027.

## 5. Cross-document corrections and safeguards

- DOC-061 describes 14 protocols/attribute IDs; DOC-062 has 13 fixture groups because TECH_02 and BALL_01 intentionally share one group. Do not describe this as a missing attribute group.
- DOC-063 §8 already names minimum extension concepts for all 14 attribute IDs. DOC-070 is a typed elaboration for only ATTACK_05, DEF_01 and the shared TECH_02/BALL_01 track; it is not a complete typed contract for all 14 IDs.
- DOC-063 §6 defines common state namespaces. DOC-070 must reference/reuse those where semantics match and create a separate namespace only when a distinct domain meaning is necessary.
- DOC-063 v0.4.0 remains unchanged. No schema bump is justified until field types, cardinalities, requiredness, reference namespaces, time semantics and scenario applicability are resolved.
- The current executable W1 slice covers three synthetic PHY_03 fixtures. It does not validate the 67 DOC-062 scenarios, all 13 groups or all 14 attributes.
- Source workbook V2.1 is the inspected baseline in this cycle. DOC-061/062/063 themselves state V2.2 binary was not available for independent reinspection; no V2.2 provenance claim is made.

## 6. Recommended next engineering sequence

1. Keep DOC-063 v0.4.0 and all current fixtures unchanged.
2. Resolve the seven cognition gaps in §3.1 and six DEC-027 gaps in §4.1 in a field decision table.
3. Confirm exact common-envelope reference namespaces and timestamp/precision semantics from the existing schema and validator.
4. Define typed positive/negative fixture shapes for ES-01..05, DA-01..05 and FT-01..07 using only adjudicated/synthetic structural data; synthetic fixtures must not masquerade as football ground truth.
5. Only after the contract is approved, add a new schema version and validator tests additively; preserve W0 and existing PHY_03 behavior.
6. Expand the remaining 11 fixture groups in separate vertical slices; do not claim full W1 coverage until all 67 rows have executable coverage and CI evidence.

## 7. Non-claims

This review does not approve domain visibility thresholds, partial-occlusion eligibility, tactical action-set definitions, cue taxonomies, response timeout, first-touch reachability thresholds, scientific estimands, production schema, DB/DDL, telemetry, score outputs, OVR/G10 or gameplay runtime. It does not establish construct validity, reliability or football realism.


## 8. Cross-check against the executable v0.4.0 schema and validator

A direct inspection of `schemas/aud002_w1/fixture.schema.json` (Draft 2020-12 candidate) and `tools/measurement_contract/w1/semantic_validator.py` confirms the following implementation boundary:

### 8.1 Existing common-envelope reference namespaces

- Actor identity is currently represented by the top-level `actor.actor_id`; events may optionally carry `actor_id`. The semantic validator checks event actor consistency against the one top-level actor. DOC-070's actor-view records must reuse this identity or a future explicitly versioned actor namespace; they must not invent an incompatible actor ID system.
- Events are keyed by `event_id`; opportunities by `opportunity_id`; observations by `observation_id`; annotations by `annotation_id`. Existing annotation targets may resolve to event, opportunity or observation IDs.
- Observation references use `event_id` and `opportunity_id`; annotation evidence windows use `start_event_id` and `end_event_id`. DOC-070 references should resolve to these common namespaces where they refer to existing records.
- Versioned event vocabularies and measurement dictionaries are declared at top level as `controlled_vocabulary_refs` and `measurement_dictionary_refs`; events/observations use the string refs `event_type_vocabulary_ref` and `variable_dictionary_ref`.
- Scoped denominator membership is represented inside each opportunity at `denominator_memberships[]`, with `denominator_id`, `denominator_scope`, `included`, rule ID/version and optional `endpoint_id`. The shared first-touch extension must link to this representation rather than creating a parallel denominator ledger.
- Annotation adjudication currently has a common string `adjudication_state`; uncertainty is a top-level array. The schema does not yet define a typed actor-view or cue-adjudication record.

### 8.2 What the executable schema currently does not constrain

- Top-level `extensions` is only typed as an object. It has no declared properties or required fields for `ATTR_ATTACK_05`, `ATTR_DEF_01` or `shared_first_touch`; arbitrary extension payloads can pass this schema layer.
- The schema's `additionalProperties: true` pattern on common records means DOC-070's candidate field names are not currently validated for type, cardinality, requiredness or controlled values.
- There is no canonical score-output object/path in the W1 envelope. The validator therefore cannot safely reject a guessed independent-score property path.
- There is no typed visibility-state, cue-category, response-timeout, feasible-action-set or partial-occlusion eligibility vocabulary in the current schema.
- The semantic validator checks common IDs, references, chronology, scoped denominator consistency, endpoint/raw-observation state parity, source-unavailability reason and assertion evidence references. It does not inspect `extensions`, actor-view/cue/detection/decision semantics, shared reception identity, cross-attribute duplicate opportunities, hindsight leakage or derived ability-score outputs.

### 8.3 Safe implementation conclusion

The common namespace mapping above is sufficiently grounded to guide a future additive extension. It is not sufficient to implement the extension yet. The next schema revision must explicitly define extension property shapes and references while preserving the existing common IDs and denominator model. The semantic validator must then add attribute-specific checks only after the domain decision table in §§3.1 and 4.1 is resolved. Do not treat current schema acceptance of an extension object as proof that the extension is valid.
