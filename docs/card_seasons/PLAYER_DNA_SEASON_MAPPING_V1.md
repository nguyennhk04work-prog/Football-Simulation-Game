# Player DNA Season Mapping v1

- Date: 2026-12-24
- Status: **MAPPING CONTRACT DRAFT — NINE GROUPS ONLY**
- Authority: DOC-011 / DEC-019; DOC-116
- Scope: Expressing season-specific football identity through the approved DNA taxonomy.

## 1. Non-negotiable taxonomy

Use exactly the nine approved top-level groups:
1. Technical
2. Physical
3. Cognitive
4. Attacking
5. Defensive
6. Goalkeeping
7. Ball Interaction
8. Movement
9. Form

This document does not approve new groups, sub-attributes, measurement scales, OVR weights, hidden-trait triggers or numerical effects. The example concepts below are interpretation prompts, not an attribute catalog.

## 2. Group mapping guide

| DNA group | Season identity questions | Evidence examples | Guardrail |
|---|---|---|---|
| Technical | What technical actions were characteristic in this season and role? | Match footage, event data, scouting analysis | Do not equate highlight frequency with consistent ability. |
| Physical | Which verified physical capacities mattered to this version? | Reliable tracking/physical records, repeated match evidence | Respect existing physical/runtime caps; no inferred superhuman peak. |
| Cognitive | How did the player perceive, decide and anticipate? | Tactical footage, positional sequences, analyst reports | Separate decision quality from team/system effects. |
| Attacking | How did the player create, occupy space and contribute to attacks? | Shot/chance/assist context, movement and match samples | Avoid reducing attacking value to goals alone. |
| Defensive | How did the player defend, press, cover and contest? | Defensive actions, team shape, match samples | Role and team scheme must be accounted for. |
| Goalkeeping | Which goalkeeper-specific behaviors defined the season? | Shot-stopping, positioning, handling and distribution evidence | Do not apply goalkeeper concepts to outfield profiles. |
| Ball Interaction | How did first touch, contact, control and foot use vary by context? | Match footage, touch/event data | Keep separate from generic technical reputation. |
| Movement | What were the characteristic acceleration, deceleration, turning, running rhythm and body orientation patterns? | Tracking data or repeated video evidence | Must remain within approved locomotion/physics model. |
| Form | What was the short-term form window and how did it differ from season baseline? | Dated match sequence and form methodology | Form is time-bounded; never overwrite underlying ability. |

## 3. Mapping record

Every mapping row must contain:
- mapping_id, profile_id, dna_group_key, taxonomy_version.
- attribute_catalog_version and approved_attribute_keys (empty until catalog exists).
- identity_claim and behavior_hypothesis.
- evidence_refs, evidence_window and confidence.
- strength_context, limitation_context and counter_context.
- reviewer, review_status and change history.

Do not fill approved_attribute_keys with guessed names. Do not store numerical values in this mapping until an authoritative source and scale are defined.

## 4. Distinguish identity, trait and form

- Season identity: stable description of how the player performed in the defined season/role.
- Specialty/hidden trait: separately governed by DEC-020; tiers Bronze/Silver/Gold do not automatically add OVR.
- Form: short-term state under its own time window; it is not a permanent season attribute.
- Card presentation: visual theme only; cannot grant a DNA effect.

A trait may be proposed only when its trigger, scope, magnitude, counterplay and tests are defined by the approved trait/gameplay contract. This document defines none of those values.

## 5. Scenario-based validation

For each claimed differentiator, record:
- scenario and tactical context;
- expected behavior and observable metric;
- baseline/comparison profile;
- relevant approved attributes and DNA groups;
- success and failure conditions;
- opponent counterplay;
- sample size and regression coverage.

Test both favorable and unfavorable contexts. A profile must not dominate across unrelated situations merely because its card family is newer or more prestigious.

## 6. Change log

- v1 (2026-12-24): Maps the nine approved groups to evidence questions and guardrails; leaves all unapproved numerical and sub-attribute details unresolved.
