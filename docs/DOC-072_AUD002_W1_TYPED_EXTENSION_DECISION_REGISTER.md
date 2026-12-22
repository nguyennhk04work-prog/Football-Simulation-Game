# DOC-072 — AUD-002 W1 Typed Extension Decision Register

- **Document ID:** DOC-072
- **Version:** 0.1.0
- **Date:** 2026-12-22
- **Status:** ENGINEERING DECISION REGISTER — SAFE STRUCTURAL RULES IDENTIFIED; DOMAIN SEMANTICS STILL OPEN
- **Parents:** DOC-061 v0.2.0, DOC-062 v0.2.0, DOC-063 v0.4.0, DOC-070, DOC-071
- **Source boundary:** Repository documents and inspected AUD-002 V2.1 workbook. No V2.2 binary verification is claimed.

## 1. Purpose

Convert the traceability findings into a field decision register. The register distinguishes (A) structural decisions already determined by DOC-063/common-envelope semantics, (B) candidate representation choices that can be prepared without deciding football ground truth, and (C) domain/measurement decisions that remain open.

This is not approval of DOC-070, a production schema, or an implemented validator. DOC-063 v0.4.0 remains unchanged.

## 2. Decision classes

- **S — Safe structural rule:** directly follows the common envelope or explicit fixture handling in DOC-061/062/063. May be implemented as structural/reference/chronology validation after schema review.
- **R — Representation recommendation:** reduces duplication or ambiguity without deciding the football classification. Adopt as the engineering default in a future schema proposal, subject to document review.
- **D — Domain decision required:** changes eligibility, visibility, tactical meaning, attribution, or the measurement estimand. Do not encode as a hard pass/fail rule until protocol/domain approval.
- **O — Owner/architecture decision required:** needs an agreed cross-project namespace or output contract; do not guess paths.

## 3. Cognition extension — ATTACK_05 and DEF_01

| ID | Question / field | Class | Engineering disposition | Source trace |
|---|---|---|---|---|
| COG-01 | Actor identity | S/R | Reuse the envelope's `actor.actor_id`. Any actor-view, cue and response record must resolve to that actor or to an explicitly declared participant identity already present in the fixture. Do not introduce a second actor-ID namespace. | DOC-063 §§4, 5.4; DOC-070 §3.1 |
| COG-02 | Cue onset, detection and decision times | S/R | Prefer canonical event references (`onset_event_id`, `detection_event_id`, `decision_event_id`) and obtain time/precision from the referenced event. Avoid duplicate free-standing timestamps that can disagree with event timestamps. If a non-event sample is genuinely needed, it must still declare ISO-8601 UTC and the envelope clock/precision. | DOC-063 §§5.2, 5.4; DOC-061 §§3.12–3.13 |
| COG-03 | Cue and response actor linkage | S | Cue/response/view references must resolve; response actor must match the actor being assessed; cue/view/response must belong to the same relevant episode and time window. | DOC-063 §§5.4, 5.6, 7; DOC-070 §3.3 |
| COG-04 | Visibility adjudication provenance | S | Any visibility classification affecting eligibility must carry a versioned rule/rubric reference, evidence reference(s), uncertainty/quality information and adjudication state. Reuse the common annotation adjudication namespace only where its meaning is identical. | DOC-063 §§5.6, 5.8, 6, 8.1 |
| COG-05 | Future-outcome leakage | S | Enforce that evidence supporting prior cue truth/detection/decision cannot reference later outcome events. Use event chronology and explicit evidence windows; do not use later goals, passes or arrivals as evidence of earlier visibility or recognition. | DOC-061 §2(5), §§3.12–3.13; DOC-062 DA-05; DOC-063 §§5.6, 7 |
| COG-06 | DETECTED response | S | A DETECTED record requires a resolvable detection event/time and evidence/adjudication reference. | DOC-070 §3.3 |
| COG-07 | NOT_DETECTED response | S/D | Structurally require an independently adjudicated eligible cue opportunity before this state can enter a missed-detection denominator. The exact timeout/closure rule that establishes eligibility remains a domain decision. | DOC-061 §3.13; DOC-062 DA-01/02; DOC-070 §3.3 |
| COG-08 | Visibility states | D | Keep DOC-070's VISIBLE/PARTIALLY_OCCLUDED/OCCLUDED/OUT_OF_VIEW/AMBIGUOUS/UNRESOLVED as proposed only. Do not map partial occlusion to eligible/ineligible automatically. Define adjudication unit (actor-cue-time interval/sample) and allowed evidence basis first. | DOC-061 §§3.12–3.13; DOC-062 ES-02, DA-02; DOC-070 §§3.2, 3.4 |
| COG-09 | Cue taxonomy | D | Versioned cue categories must be defined independently for actionable space (ATTACK_05) and defensive threat cues (DEF_01). Do not invent a universal cue list or infer categories from later outcomes. | DOC-061 §§3.12–3.13; DOC-062 DA-01..05, ES-01..05 |
| COG-10 | Partial occlusion and competing cues | D | Define whether partial visibility is sufficient for a particular cue, how multiple simultaneous cues affect eligibility, and how uncertainty/disagreement is handled. | DOC-061 §3.13; DOC-062 DA-04; DOC-070 §3.2 |
| COG-11 | Response timeout / closure boundary | D | Define timeout for DA detection and closure for ES actionable space. Define equality at boundary, censoring/unknown closure, and whether response after closure is late vs unavailable. No numeric timeout is authorized by current docs. | DOC-061 §§3.12–3.13; DOC-062 ES-01/05, DA-01 |
| COG-12 | False-alarm opportunity | D | DA-03 requires an independently adjudicated non-cue opportunity. Define its sampling unit, exposure window and taxonomy; absence of a positive cue alone is not automatically a false-alarm denominator. | DOC-062 DA-03; DOC-061 §3.13 |
| COG-13 | ATTACK_05 feasible action set | D | Define versioned tactical action taxonomy and feasibility rubric at decision time. A valid alternative action must not be scored as failure; recognition, selection and movement remain separate. | DOC-061 §3.12; DOC-062 ES-03/04; DOC-070 §3.1 |
| COG-14 | Decision time vs space closure | S/D | Structural chronology can reject a decision event later than a known closure event. Whether equality counts as timely, and how unknown/censored closure is assessed, requires protocol approval. | DOC-061 §3.12; DOC-062 ES-01/05 |
| COG-15 | Denominator memberships | S | Reuse opportunity-level `denominator_memberships[]`; keep eligible-cue cohort and endpoint-assessable denominator separately scoped. Never derive membership from response success/failure. | DOC-063 §5.3, §7; DOC-070 §3.3 |

## 4. Shared first-touch extension — DEC-027

| ID | Question / field | Class | Engineering disposition | Source trace |
|---|---|---|---|---|
| FT-01 | Extension identity | S/R | Every extension object must carry DOC-063's `extension_id`, `extension_version` and protocol reference. DOC-070 currently lists only extension_version in the shared-track field table; add the two missing common extension metadata fields in the next proposal. | DOC-063 §8.1(1); DOC-070 §4.1 |
| FT-02 | Canonical opportunity | S/R | Replace DOC-070's `canonical_opportunity_id` with a reference to the common `opportunity_id`. Store denominator memberships once on that opportunity; do not create a second opportunity or denominator ledger. | DOC-063 §§5.3, 7; DOC-062 FT-01/06 |
| FT-03 | First-contact event | S | `first_contact_event_id` must resolve to one common event record. Cross-attribute references reuse the same `event_id`; duplicate physical event identities are rejected/quarantined. | DOC-063 §5.4, §7; DOC-062 FT-06 |
| FT-04 | Attribute pair | S | For fixtures testing the shared pair, preserve both source IDs ATTR_TECH_02 and ATTR_BALL_01 on the fixture and shared research track. Do not create a merged source attribute ID. | DOC-061 §§3.1–3.2; DOC-062 §3.1; DEC-027 |
| FT-05 | Raw observation families | S/R | Incoming-state, contact-mechanics and post-contact-state references must resolve to common raw observations, linked to the same opportunity and relevant event(s). Keep descriptor families separate; do not infer a score or collapse them into one scalar. | DOC-061 §§3.1–3.2; DOC-063 §5.5; DOC-062 FT-01..03 |
| FT-06 | Reachability adjudication | S/D | Require rule/rubric version, evidence, uncertainty and adjudication state. The exact reachable envelope and treatment of edge cases (including collision/deflection timing) remain domain decisions. | DOC-061 §§3.1–3.2; DOC-063 §§5.3, 8.1; DOC-062 FT-04/05 |
| FT-07 | Intent state | S | Reuse DOC-063's DECLARED/UNAVAILABLE/NOT_APPLICABLE/UNRESOLVED namespace. If DECLARED, require a resolvable pre-contact declaration reference; never infer from next pass/shot. | DOC-061 §§3.1–3.2; DOC-062 FT-07; DOC-063 §6 |
| FT-08 | Post-contact observation horizon | D | Define fixed horizon or next-intentional-touch boundary, handling intervening deflections/rebounds and censoring. Do not pick a numeric horizon without protocol approval. | DOC-061 §§3.1–3.2 |
| FT-09 | Track lifecycle and uniqueness | D | Define when one reception track begins/ends across retries, rebounds, collisions and opponent deflections. Structural uniqueness can be enforced only after this lifecycle key is approved. | DOC-061 §§3.1–3.2; DOC-070 §4.2 |
| FT-10 | Attribute-specific endpoint assessment | S/D | A shared opportunity can have different endpoint assessment states; keep one eligible-opportunity cohort but allow endpoint-specific denominator memberships/assessments. Do not require both endpoints to be assessable merely because both IDs are present. | DOC-063 §5.3; DOC-061 §§3.1–3.2 |
| FT-11 | Duplicate ability credit / score output | S/O | W1 fixtures must not contain ability-score outputs. Validator can safely reject score outputs only after a canonical derived-output namespace/type registry is specified. Until then, preserve the explicit W1 no-score package rule and do not guess `derived_observations` paths or score field names. | DOC-061 §§3.1–3.2; DOC-062 §3.1, §4; DOC-063 §§5.5, 8, 11; DOC-070 §4.3 |
| FT-12 | Shared event vs two constructs | S | Preserve raw source definitions and separate observation families. Shared event identity is not evidence that constructs are discriminant or scoreable separately. No independent score, OVR/G10 contribution or runtime modifier under current DEC-027. | DOC-061 §§3.1–3.2; DOC-063 §8; DOC-070 §§4.2–4.3 |

## 5. Normalized representation recommendations

The next schema proposal should apply these representation rules:

1. **One identity source:** actor IDs, event IDs, opportunity IDs, observation IDs and annotation IDs come from the canonical envelope namespaces.
2. **One time authority:** event-backed cognition timestamps resolve to common event records; environment declares UTC clock and precision. Avoid duplicate scalar/event timestamps unless a specific sample record requires a separate time.
3. **One denominator store:** all cohort/endpoint memberships remain in the common opportunity's `denominator_memberships[]`.
4. **One extension metadata contract:** every extension includes `extension_id`, `extension_version`, and exact `protocol_ref` as required by DOC-063 §8.1.
5. **One raw evidence layer:** extension fields reference common observations/events/annotations; do not duplicate raw values inside extension objects unless the field is itself a domain adjudication.
6. **Separate state namespaces:** fixture execution, opportunity eligibility, endpoint assessment, measurement quality, annotation adjudication, visibility adjudication and response state are not interchangeable.
7. **No inferred intent or hindsight:** all pre-action intent/cognition evidence must be declared and temporally valid.
8. **No score contract in W1:** raw observations and expected handling assertions only.

## 6. Implementation readiness

### Safe to implement after schema design review (structural only)

- Common reference resolution and actor consistency.
- Event-backed chronology for cue onset/detection/decision and known closure.
- Required evidence/rule/adjudication references for visibility/reachability annotations.
- Required detection timestamp/event for DETECTED.
- No future event in evidence windows for prior cognition.
- Shared first-contact event reference resolves to one common event.
- Shared opportunity reuses common opportunity ID and one set of denominator memberships.
- Shared pair preserves both attribute IDs.
- Intent declaration reference required only when intent is DECLARED.
- Extension metadata required: extension_id, extension_version, protocol_ref.

### Not ready for machine-enforced domain classification

- Partial-occlusion eligibility and visibility state truth.
- Cue-category taxonomies and actor-view evidence combination.
- Detection timeout and false-alarm exposure/denominator.
- Feasible action set and valid alternative action for ATTACK_05.
- Space-window closure boundary semantics.
- First-touch reachability thresholds, track lifecycle and post-contact horizon.
- Independent ability-score output detection until canonical output namespace is approved.

## 7. Recommended next steps

1. Accept this register as the engineering baseline for a DOC-070 revision; do not alter DOC-063 v0.4.0 yet.
2. Update DOC-070 candidate field tables to reuse common IDs/time/denominator namespaces and include extension metadata.
3. Prepare a new schema draft separately (not yet production) with only typed object shapes and references for fields that are structurally determined; leave domain vocabularies explicitly version-referenced and unresolved.
4. Add synthetic structural fixtures for reference integrity, chronology, hindsight leakage, shared opportunity/event identity and intent availability. Label all as synthetic structural tests, not football ground truth.
5. Present the domain owner with one concise, scenario-based question only when a concrete unresolved rule is required. No such question is blocking this documentation step.

## 8. Non-claims

This register does not approve visibility thresholds, cue/action taxonomies, response timeout, reachability envelopes, track lifecycle, observation horizon, scientific estimands, production schema, DB/DDL, score outputs, OVR/G10 or gameplay runtime. It does not establish construct validity, reliability or football realism.


## 9. Follow-through — v0.5.0 structural schema draft

A separate artifact, `schemas/aud002_w1/fixture.schema.v0.5.0.draft.json`, has been created from the safe structural decisions in this register. It leaves `fixture.schema.json` v0.4.0 unchanged and is documented in DOC-073. The draft types the extension metadata, canonical references, cognition record arrays, shared first-touch identity and intent declaration dependency. It also permits an explicit non-cue opportunity shape for DA-03 without deciding its exposure/denominator semantics.

The draft remains outside CLI/tests/CI. It does not validate reference resolution, chronology, hindsight leakage, domain visibility/actionability, reception lifecycle or score-output prohibitions. No promotion claim is made.


## 10. FT-05 — no-player-contact / pre-contact opponent deflection representation decision

### 10.1 Problem statement

FT-05 describes an incoming reception sequence terminated by an opponent deflection before the evaluated player's first contact. The existing `shared_first_touch` draft extension requires `first_contact_event_id` and contact-phase observation references. Reusing the opponent's deflection event as the player's first contact would corrupt actor semantics; fabricating a player-contact event would falsify the scenario.

### 10.2 Additive v0.5 draft proposal (not yet implemented)

Introduce an explicit reception-contact state and a separate terminal event reference:

- `contact_state`: `CONTACTED`, `NO_PLAYER_CONTACT`, or `UNRESOLVED`.
- `reception_terminal_event_id`: required common event reference that closes the evaluated reception opportunity (player contact for a contacted reception, or an opponent deflection/interception event for a no-player-contact sequence).
- `first_contact_event_id`: conditionally required only when `contact_state=CONTACTED`; must resolve to an event attributed to the evaluated actor when actor identity is present.
- `contact_observation_refs`: required/non-empty only for `CONTACTED`; empty for `NO_PLAYER_CONTACT`; unresolved contact may not be silently mapped to either state.
- `deduplication_assertion_ref`: target and evidence window must bind to the canonical reception terminal/contact identity according to a clarified versioned rule; do not simply retarget the current first-contact assertion without revising its contract.
- For `NO_PLAYER_CONTACT`, no post-contact phase is asserted. The opportunity/denominator assessment remains `NOT_ASSESSED` pending an approved estimand and exclusion policy; no failed first-touch outcome is inferred.

### 10.3 Required tests before FT-05 fixture promotion

1. Positive: opponent deflection event resolves as terminal event; no first-contact event or contact observation is fabricated.
2. Negative: `NO_PLAYER_CONTACT` with a non-empty first-contact reference is rejected.
3. Negative: `CONTACTED` without first-contact event/contact evidence is rejected.
4. Negative: terminal event precedes incoming state or has invalid chronology.
5. Negative: terminal event actor mismatch is rejected when actor identity is declared.
6. Positive: `UNRESOLVED` preserves uncertainty and does not infer no-contact from missing tracking.
7. Denominator inclusion/exclusion is not promoted to domain truth until DOC-061/062 estimand and domain review confirm the rule.

This proposal is an engineering representation only. It does not define physical reachability, tackle/deflection causality, player skill, scoring or production telemetry. Implement as an additive draft revision after review; production v0.4.0 remains unchanged.


## 11. FT-05 draft implementation — conditional contact state

The isolated v0.5.0 draft schema now distinguishes `CONTACTED`, `NO_PLAYER_CONTACT`, and `UNRESOLVED`. Every shared reception references a `reception_terminal_event_id`. Only `CONTACTED` requires `first_contact_event_id` and at least one contact observation; `NO_PLAYER_CONTACT` and `UNRESOLVED` prohibit first-contact, contact-phase and post-contact references. The semantic harness verifies terminal-event resolution, terminal/contact identity for CONTACTED, evaluated-actor attribution for first contact, and absence of evaluated-actor attribution on a NO_PLAYER_CONTACT terminal event.

FT-04 has been corrected to a no-player-contact/unresolved-assessment representation rather than treating an opportunity-closed event as a player contact. FT-05 now has a dedicated synthetic opponent-deflection-before-player-contact fixture. Neither fixture asserts a failed first-touch outcome or denominator exclusion. Both retain UNKNOWN eligibility and NOT_ASSESSED measurement state until domain/estimand review. The schema remains draft-only and production v0.4.0 is unchanged.
