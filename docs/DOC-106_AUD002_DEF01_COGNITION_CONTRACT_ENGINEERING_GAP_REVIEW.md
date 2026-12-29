# DOC-106 — AUD-002 DEF_01 Cognition Contract Engineering Gap Review

- **Document ID:** DOC-106
- **Version:** 0.1.0
- **Date:** 2026-12-29
- **Status:** PROPOSED ENGINEERING REVIEW — CONTRACT OWNER REVIEW REQUIRED — NOT APPROVED
- **Scope:** ATTR_DEF_01 only
- **Inputs:** DOC-063, DOC-069, DOC-073, DOC-074, DOC-075, DOC-076; v0.5.0 draft schema and draft semantic validator
- **Baseline:** official branch `docs/project-control-master-handoff-20261226`

## 1. Purpose and authority

This review continues the engineering work after the isolated DEF_01 v0.5 draft fixtures passed CI. It identifies the remaining gap between the intended cognition/visibility contract and the current draft schema/semantic guards.

This document does not amend DOC-063, approve a football-domain rubric, change the v0.5.0 schema, or authorize production integration. All field names and rules below are candidate engineering requirements only.

## 2. Verified current draft structure

The current v0.5.0 draft has typed records for:
- `actor_view`: actor, event, view basis, visibility state, rule reference, evidence references and adjudication state.
- `cue_windows`: actor, cue category reference, onset/optional closure, actor-view reference, evidence references and adjudication state.
- `detection_responses`: actor, cue OR non-cue reference, response state, optional detection event, evidence references and adjudication state.
- `non_cue_opportunities`: actor, one event reference, evidence references and adjudication state.

The draft semantic validator enforces identity uniqueness, actor consistency, references, cue/detection chronology when a detection event exists, and evidence chronology relative to the record's selected anchor event. It intentionally does not decide visibility, cue taxonomy, timeout, false-alarm denominator or domain eligibility.

## 3. Remaining engineering gaps

### G1 — Actor-view evidence is typed only at a coarse structural level
The current actor-view record has an event reference but no explicit observation-window boundaries or typed provenance/evidence class. `view_basis`, `visibility_state` and `visibility_rule_ref` are open strings. The schema cannot distinguish a controlled, adjudicated visibility record from a fixture author's assertion.

**Candidate requirement:** a future additive draft should carry an explicit observation time/window basis, versioned visibility adjudication reference, evidence provenance class, uncertainty record and adjudication state. Exact vocabulary and requiredness remain owner/domain review items.

### G2 — Cue taxonomy and actor availability remain unresolved
The cue record has a category reference and onset event, but the referenced taxonomy and the rule for first actor-available evidence are not defined by schema. The schema cannot establish that a cue was actionable for the evaluated actor.

**Candidate requirement:** require a versioned cue taxonomy reference and an explicit onset adjudication record tied to actor-view evidence. Keep visibility state and cue truth separate; do not infer cue truth from later movement or match outcome.

### G3 — NOT_DETECTED / timeout has no explicit temporal closure contract
A detection response may carry a cue reference and response state. A detection event is required only for `DETECTED`. There is no required timeout/observation-end event or response-window rule for `NOT_DETECTED`. Therefore a draft label can claim non-detection without a machine-verifiable observation interval closure.

**Candidate requirement:** model a response observation window and explicit terminal/timeout event or an adjudicated censoring state. Do not define a numeric timeout in engineering; its protocol value and censoring policy require domain approval.

### G4 — Non-cue exposure is represented by one event, not a bounded exposure interval
A non-cue opportunity currently has one event reference. That is enough to separate its identity from a cue event, but it does not describe the observation interval during which an actor could generate a false alarm, nor exposure duration or termination/censoring.

**Candidate requirement:** represent a bounded non-cue exposure interval with start/end events, actor-view basis, independent non-cue adjudication and censoring state. False-alarm denominator inclusion must remain unresolved until the exposure rule is approved.

### G5 — Anti-hindsight guard is incomplete for responses without a detection event
The semantic validator checks evidence chronology against a detection event when one is supplied. For response states without a detection event, the current evidence-reference helper has no timestamp anchor. It therefore cannot prove that all evidence used for an unresolved or non-detection label was available by the response-window close. It also does not provide a typed distinction between label-ground-truth evidence and later adjudication metadata.

**Candidate requirement:** every response label must have an explicit decision/closure anchor or an explicit unresolved/censored state with its own time boundary. Ground-truth evidence must be checked against that anchor. Later outcome/adjudication metadata may be retained only in a separate typed channel and must never be consumed as prior cue/detection truth.

## 4. Candidate negative/positive tests for a future additive draft

| Test | Expected structural/semantic result | Domain dependency |
|---|---|---|
| Visible cue with adjudicated actor-view record and prior evidence | Accept structurally | Visibility rubric still needs approval |
| Cue evidence after cue-onset anchor | Reject hindsight evidence | None for chronology rule |
| DETECTED response without detection event | Reject (already represented by schema conditionality) | None |
| NOT_DETECTED without response-window closure/timeout evidence | Reject or unresolved/censored, per future contract | Timeout/censoring protocol |
| UNRESOLVED response with evidence after its declared closure | Reject hindsight evidence | None for chronology rule |
| Non-cue exposure reuses a cue event as its own exposure anchor | Reject cross-record identity misuse | Non-cue taxonomy/denominator still needs approval |
| Non-cue exposure with missing/ambiguous actor-view evidence | Preserve unresolved; do not count as false alarm | Exposure eligibility protocol |
| Later goal/outcome linked to prior detection ground truth | Reject as forbidden evidence channel | None for anti-hindsight separation |

These are proposed test intentions, not current schema behavior or approved domain rules.

## 5. Recommended implementation sequence

1. Keep current v0.5.0 draft immutable as the CI-passing baseline.
2. Prepare a separate additive schema draft revision for typed observation/response windows and evidence-channel separation.
3. Extend the draft semantic validator with explicit anchor selection and anti-hindsight enforcement for every response state, including UNRESOLVED and NOT_DETECTED.
4. Add row-specific positive/negative fixtures and test them through an isolated PR/CI path.
5. Update DOC-063 and DOC-069 only through the applicable review/approval process.
6. Keep production v0.4.0 CLI, registry, source definitions, scoring, OVR/G10 and runtime bindings unchanged.

## 6. Disposition

**DEF_01 remains BLOCKED — CONTRACT + DOMAIN ADJUDICATION REQUIRED.**

The CI PASS for PR #116 verifies the repaired fixture structure against the current v0.5.0 draft schema and semantic harness. It does not close G1–G5, validate real actor perception, approve cue taxonomy, establish false-alarm/missed-cue rates, or authorize scoring/production use.

No production file or existing draft schema/validator was modified by this review.
