# DOC-109 — AUD-002 DEF_01 v0.5.1 Contract Owner Decision Packet

- **Document ID:** DOC-109
- **Version:** 0.1.0
- **Date:** 2026-12-29
- **Status:** PROPOSED REVIEW AID — OWNER DECISIONS PENDING — NOT APPROVED
- **Inputs:** DOC-063, DOC-069, DOC-106, DOC-107, DOC-108; v0.5.0 draft schema/validator
- **Scope:** Decision preparation for additive ATTR_DEF_01 v0.5.1 contract only
- **Authority:** No amendment to approved contracts; no schema, validator, fixture, registry, scoring or production authority

## 1. Purpose

This packet converts the open points in DOC-107/DOC-108 into a bounded review checklist. It distinguishes:
- engineering-safe defaults that preserve information and prevent false claims;
- structural semantics that must be frozen before a validator can enforce them;
- football-domain decisions that engineering must not invent.

It is a decision aid, not an approval record. A recommendation below becomes binding only after explicit owner approval and incorporation into the applicable controlled contract.

## 2. Decision register

| ID | Question requiring decision | Safe engineering recommendation | Decision owner category | If deferred |
|---|---|---|---|---|
| D1 / C1 | Is actor-view evidence a snapshot or an interval, and what is its cardinality with cues? | Prefer explicit interval semantics with typed start/end anchors; require cue-to-view relation to be explicit. Do not assume interval containment until approved. | Contract + domain | Validate reference/actor identity only; disable visibility eligibility. |
| D2 / C2 | What does actor-available onset mean, distinct from world onset, source recording and actual player detection? | Define it as the earliest adjudicated time at which sufficient evidence was available to the evaluated actor under the approved observation model; keep actual detection as a separate response outcome. | Domain + evidence owner | Do not infer actor availability or a missed cue. |
| D3 / C3 | What can evidence_ref point to, and which timestamps/provenance are authoritative? | Use typed reference namespaces and separate event-time, source-time and adjudication-time fields. Treat provenance conflicts as unresolved, never silently choose. | Contract + data governance | Preserve refs as unresolved evidence; no ground-truth eligibility. |
| D4 / C4 | May a response window start after cue availability, or must it start exactly at onset? | Require start >= actor-available onset as the minimum structural invariant; exact equality or permitted delay must be domain-approved. | Contract + domain | Enforce only non-precedence after rule approval; no response scoring. |
| D5 / C5 | What field combinations are valid for DETECTED, NOT_DETECTED, CENSORED and UNRESOLVED? | Publish a complete state/field truth table before schema freeze. Detection event must be within the response window; missing event must never auto-convert a state. | Contract | Keep state unresolved; do not infer state from absent fields. |
| D6 / C6 | What constitutes a sufficiently closed observation window for NOT_DETECTED? | Separate structural CLOSED from domain-valid opportunity completion. Require approved timeout/closure and fair-opportunity protocol; do not invent numeric duration. | Football-domain owner | NOT_DETECTED remains unavailable as a scored miss; no denominator. |
| D7 / C7 | How are cue and non-cue identities kept distinct? | Use typed IDs/references and canonical event classification; do not compare opaque strings across namespaces as a substitute for type safety. | Contract / data architecture | Reject ambiguous cross-namespace inference; no false-alarm classification. |
| D8 / C8 | How does non-cue exposure relate to actor-view evidence over time? | Require an explicit exposure interval and an approved view-coverage relation; preserve occlusion/orientation changes as time-varying evidence where relevant. | Domain + contract | No false-alarm exposure denominator or rate. |
| D9 / C9 | Does ATTACK_05 share the DEF_01 cognition profile? | Keep the common envelope only if its shared fields are genuinely generic; define attribute-specific profile requirements separately until equivalence is demonstrated. Do not mutate ATTACK_05 fixtures as part of DEF_01 repair. | Contract owner + domain | DEF_01-only draft; ATTACK_05 remains unchanged and out of scope. |
| D10 / C10 | Should v0.5.0 records be automatically migrated to v0.5.1? | **No automatic semantic migration.** Preserve v0.5.0 originals; permit only explicit, lossless copying of fields whose meaning is verified. | Project owner / data governance | This is the default safe policy; no migration utility is needed. |

## 3. Recommended decision format

For each D1–D9, the owner should select exactly one:
- **APPROVE RECOMMENDATION** — accept the safe recommendation as written;
- **REVISE** — provide replacement semantics, cardinality, field rules or protocol;
- **DEFER** — name the unresolved dependency and explicitly disable affected validator/domain conclusions.

For D10:
- **ACCEPT NO-AUTOMATIC-MIGRATION**; or
- **REQUEST A SEPARATE MIGRATION DESIGN** (this does not authorize migration implementation).

A DEFER is not an implicit default and must not be represented as approval.

## 4. What can proceed after each decision class

### 4.1 Structural engineering work — only after field semantics are frozen
- Draft a separate `fixture.schema.v0.5.1.draft.json`.
- Implement a separate `draft_v051_semantic_validator.py`.
- Add positive/negative synthetic fixtures for approved structural rules.
- Test typed references, actor consistency, timestamp parsing/timezone requirements, chronology, detection within window, duplicate IDs, evidence-channel separation and deterministic validation.
- Add explicit tests that deferred/domain-dependent states remain unresolved and cannot enter denominators.

### 4.2 Football-domain work — requires domain protocol/evidence
- Actor-view visibility and occlusion adjudication.
- Cue taxonomy, actionability and first actor-available onset.
- Response opportunity, closure/timeout and censoring adequacy.
- Non-cue exposure sampling and false-alarm eligibility.
- Ground-truth source trust, adjudication conflict and confidence calibration.
- ATTACK_05 applicability and attribute-specific interpretation.

Engineering must not manufacture numeric thresholds, cue labels, denominator eligibility, confidence calibration or football truth.

## 5. Frozen boundaries

Until the owner review is complete:
1. Keep DOC-107 and DOC-108 PROPOSED.
2. Keep DEF_01 BLOCKED.
3. Keep v0.5.0 draft schema, validator and fixtures unchanged as the current CI-passing baseline.
4. Keep production v0.4.0 schema/CLI, source definitions, attribute registry, denominators, scoring, OVR/G10 and runtime bindings unchanged.
5. Do not merge PR #116 without explicit owner approval. Its CI result is limited structural evidence only.
6. Do not auto-migrate v0.5.0 fixtures or claim empirical validity.

## 6. Exit criteria for v0.5.1 implementation readiness

Implementation may begin only when all of the following are recorded:
- D1–D9 each have APPROVE or REVISE decisions; any DEFER has an explicit disabled-rule list.
- D10 migration policy is explicitly acknowledged.
- Field dictionary, requiredness, reference namespaces and timestamp semantics are frozen.
- Response-state/field truth table is complete.
- Domain-owned visibility, cue, closure and exposure protocols are either approved or explicitly excluded from structural validation and scoring.
- ATTACK_05 scope is explicitly decided.
- A separate v0.5.1 draft path and isolated test plan are approved.

Even then, implementation readiness is not production approval or empirical validation.

## 7. Current disposition

**DOC-109 is a review aid only. No owner decision has been made by this document. DOC-107/DOC-108 remain PROPOSED; DEF_01 remains BLOCKED.**

