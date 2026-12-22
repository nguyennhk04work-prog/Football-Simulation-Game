# DOC-069 — AUD-002 W1 Cognition Visibility and Shared First-Touch Contract Audit

- **Document ID:** DOC-069
- **Version:** 0.1.0
- **Date:** 2026-12-22
- **Status:** ENGINEERING CONTRACT AUDIT — IMPLEMENTATION MAPPING REQUIRED; NOT DOMAIN OR PRODUCTION APPROVAL
- **Parents:** DOC-059, DOC-061 v0.2.0, DOC-062 v0.2.0, DOC-063 v0.4.0, DOC-068
- **Scope:** Determine whether the current DOC-063 v0.4.0 schema and W1 semantic validator can enforce actor-visible cognition evidence and DEC-027 shared first-touch invariants without inventing field semantics.

## 1. Executive result

The normative principles are clear, but the machine contract is not yet precise enough for safe attribute-specific enforcement. DOC-061 and DOC-062 define expected football/data handling; DOC-063 names minimum extension concepts. However, the extension objects do not yet define complete JSON property names, types, requiredness by scenario family, enum values, reference namespaces, or exact timestamp semantics.

The current schema permits additional properties and the current validator checks common IDs/references/chronology, but it does not enforce the two target invariants end-to-end. Adding guessed field paths would create a false appearance of conformance.

## 2. Cognition / actor-visible evidence

### 2.1 Authoritative requirements already present

- DOC-061 §2: perception/decision labels use only information visible to the actor; hindsight and future outcomes are not ground truth.
- DOC-061 §3.12: ATTR_ATTACK_05 records actor-visible space-window onset/closure, detection/decision time, feasible action set and separates selection from execution.
- DOC-061 §3.13: ATTR_DEF_01 requires actor-visible cue onset, versioned visibility/occlusion evidence, detection/identification and excludes unavailable/ambiguous cues.
- DOC-062 §2.1: an occluded cue unavailable to the actor is excluded from the actor-detection denominator while retaining the occlusion annotation.
- DOC-062 §3.11–3.12: ES-02 and DA-02 exclude actor-occluded cues; DA-05 prohibits using a later goal as prior detection truth.
- DOC-063 §5.6, §7(12), §8: annotations need an actor-visibility basis where relevant; cognition labels must use only information available at the time; ATTACK_05 and DEF_01 extensions identify view/occlusion evidence, actor observation envelope and cue timing.

### 2.2 Implementation gap

The common annotation record currently requires only annotation identity, target, type, label, vocabulary version, tool class, evidence window, confidence and adjudication state. It has no typed actor-view/occlusion evidence contract. The attribute extension bullets name concepts but do not define their JSON shape. A generic evidence window alone cannot prove that a cue was visible to the evaluated actor.

The validator also cannot infer temporal leakage merely from an annotation's event window: it needs an explicit cue/detection/decision timeline and a rule identifying which evidence is permitted for the label. A later outcome may be present in the same fixture without being referenced, so a reference-only check is insufficient.

### 2.3 Required contract clarification before implementation

DOC-063 should define, for applicable ATTACK_05 and DEF_01 scenario families:
1. A typed actor-view record with actor identity, observation timestamp, view/orientation basis, and versioned visibility/occlusion adjudication.
2. A cue/space-window record with onset and (where known) closure, cue category, and evidence references.
3. A detection/decision record with response state and timestamp, distinct from movement/arrival/outcome events.
4. A controlled visibility state vocabulary that distinguishes VISIBLE, PARTIALLY_OCCLUDED, OCCLUDED, OUT_OF_VIEW, AMBIGUOUS and UNRESOLVED (final vocabulary requires protocol-owner review).
5. A rule/rubric reference, evidence references, uncertainty and adjudication state for any visibility judgment that determines eligibility.
6. Explicit scenario applicability and missing-evidence handling: insufficient visibility evidence must produce the declared unresolved/unavailable assessment, not a guessed detection failure.
7. A temporal anti-hindsight rule defining that evidence used for a prior cue/detection label cannot include events later than the label's decision timestamp, except explicitly identified adjudication metadata that is not ground truth.

These are contract-design requirements, not newly approved football thresholds or labels. Exact names/enums must be finalized in a versioned DOC-063 revision before code enforcement.

## 3. DEC-027 shared first-touch invariant

### 3.1 Authoritative requirements already present

- DOC-059 records owner-approved Option C: preserve TECH_02 and BALL_01 source rows/IDs unchanged; defer construct separation; disable independent scoring.
- DOC-061 §3.1–3.2: both attributes use one shared first-contact research stream, one opportunity identity, and no independent score/duplicate ability credit.
- DOC-062 §3.1: FT-01–FT-07 require shared reception identity; FT-06 deduplicates a duplicate event; FT-07 leaves intent-dependent data unavailable when intent was not declared.
- DOC-063 §2(10), §7(13), §8: shared fixtures use one reception/opportunity/event identity, prohibit duplicate denominator entries and independent ability-score outputs; the extension minimum names reception_track_id and shared raw observation families.

### 3.2 Implementation gap

The current W1 validator does not inspect attribute IDs or extension contents for this invariant. DOC-063 does not define a complete typed shape for reception_track_id, shared opportunity/event links, incoming-state and reachability adjudication, contact/post-contact observation families, intent availability, deduplication assertions, or score-output locations. A generic assertion can state that duplicate outputs are absent, but the validator does not currently inspect a canonical score-output namespace.

### 3.3 Required contract clarification before implementation

DOC-063 should define:
1. A canonical shared-track object and stable reception_track_id.
2. Exactly one canonical opportunity_id and first-contact event_id for a reception; both attribute IDs may reference them.
3. Required raw observation families and their relationship to the canonical event, without requiring duplicate observations for each attribute.
4. How an optional attribute reference points to the shared track and how duplicate opportunity/denominator membership is represented and rejected.
5. The canonical forbidden score-output paths/namespace for independent TECH_02 and BALL_01 outputs.
6. Intent-dependent observation availability states and the evidence required to declare intent; missing intent remains UNAVAILABLE rather than inferred from the next pass/shot.
7. FT-06 duplicate-event and FT-07 unavailable-intent fixtures with expected structural assertions.

The validator must preserve the DEC-027 interim hold. It must not merge IDs, rewrite source definitions, create separate scores, or enable OVR/G10/runtime effects.

## 4. Safe work already covered by common validator

Existing checks remain useful and must be preserved:
- unique IDs and resolvable event/opportunity/observation/annotation references;
- explicit UTC timestamps;
- parent-event chronology and acyclic parent graph;
- chronological annotation evidence windows;
- assertion IDs, comparison modes and supplied evidence/adjudication references;
- endpoint/raw-observation assessment-state consistency;
- scoped opportunity/endpoint denominator checks implemented in the current candidate slice.

These checks do not substitute for the attribute-specific invariants above.

## 5. Implementation sequence

1. Revise DOC-063 with explicit typed extension shapes and scenario applicability for cognition visibility and shared first-touch.
2. Update the JSON Schema and semantic validator additively under a new schema version; do not silently change v0.4.0 semantics.
3. Add synthetic positive/negative fixtures based only on the approved field contract: visible cue, occluded cue, future-outcome leakage, ambiguous visibility, shared first-touch, duplicate event/opportunity and forbidden independent score output.
4. Run all existing W0/W1 tests and CLI fixtures; add the new fixtures to CI and report exact coverage.
5. Keep any football-domain ground truth unresolved until independently adjudicated. Structural CI must never be described as proof of football realism or measurement validity.

## 6. Review boundary

No technical action is required from the project owner. The owner is only asked for a football-domain judgment if the eventual visibility or opportunity rubric requires one—for example, whether a cue was genuinely available from the player's view in a concrete match situation. The schema design, code, tests, CI and documentation remain engineering work.

## 7. Non-claims

This audit does not claim full DOC-063 conformance, validation of all 67 DOC-062 scenarios, validation of all 14 protocol groups, empirical validity/reliability, source workbook V2.2 verification, production telemetry readiness, scoring, OVR/G10 or gameplay runtime integration.
