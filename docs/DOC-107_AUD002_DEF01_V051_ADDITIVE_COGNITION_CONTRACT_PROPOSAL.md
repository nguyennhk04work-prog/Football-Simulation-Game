# DOC-107 — AUD-002 DEF_01 v0.5.1 Additive Cognition Contract Proposal

- **Document ID:** DOC-107
- **Version:** 0.1.0
- **Date:** 2026-12-29
- **Status:** PROPOSED SCHEMA DESIGN — CONTRACT OWNER REVIEW REQUIRED — NOT APPROVED
- **Scope:** `ATTR_DEF_01` first; shared actor-cognition record compatibility with `ATTR_ATTACK_05` to be reviewed separately
- **Baseline:** `schemas/aud002_w1/fixture.schema.v0.5.0.draft.json` (CI-passing draft)
- **Authority:** Engineering proposal under DOC-063 / DOC-069; no production authority

## 1. Purpose and version boundary

Define a candidate additive v0.5.1 typed contract that closes the five engineering gaps in DOC-106 without changing the existing v0.5.0 draft or production v0.4.0 contract.

The proposal deliberately separates:
- objective/world event time;
- first time evidence becomes available to the evaluated actor;
- actor-view adjudication;
- response observation window and response decision/cutoff;
- ground-truth evidence available by that cutoff;
- later adjudication metadata, which must never be treated as prior actor knowledge.

No numeric football thresholds, cue taxonomy values, timeout duration, visibility eligibility, denominator rules or confidence calibration values are set here.

## 2. Design invariants

1. **Actor-scoped:** every view, cue, response and exposure record references the evaluated actor.
2. **Two onset concepts:** world cue onset and actor-available onset are separate. The latter cannot be inferred from later player movement or match outcome.
3. **Typed evidence channel:** evidence used to establish actor-visible ground truth is distinct from evidence added only for later adjudication.
4. **Explicit temporal anchor:** every response has a cutoff event. A terminal non-detection claim additionally requires a closed response window.
5. **Bounded exposure:** non-cue exposure is a start/end interval, not a single point event.
6. **Uncertainty is preserved:** missing, ambiguous or censored evidence remains unresolved/unavailable; it is not converted to a negative detection.
7. **No future ground truth:** ground-truth evidence event time must not exceed the relevant cue-availability or response cutoff anchor.
8. **No domain inference:** schema validity is not proof that a cue was genuinely visible or actionable.

## 3. Candidate typed records

All field names below are proposal names, not approved DOC-063 vocabulary. References resolve to canonical envelope event IDs, observation IDs or the relevant typed record ID. Timestamps are inherited from referenced events; do not duplicate timestamps in the extension.

### 3.1 Actor-view record — candidate `actorViewRecordV051`

Required:
- `actor_view_id`
- `actor_id`
- `observation_window.start_event_id`
- `observation_window.end_event_id`
- `view_basis_ref` — versioned camera/view reconstruction or adjudication protocol reference
- `visibility_state` — open string pending controlled vocabulary approval
- `visibility_rule_ref` — versioned rule/rubric reference
- `evidence_items[]`
- `adjudication_state`

Each `evidence_items[]` entry:
- `evidence_ref` — event or observation ID
- `evidence_role` — proposed values `GROUND_TRUTH` or `ADJUDICATION_ONLY`
- `evidence_source_class` — open string pending source taxonomy
- `uncertainty_refs[]` — optional uncertainty record references

Semantics:
- observation window start must not follow end;
- GROUND_TRUTH evidence must fall within the actor-view observation window and must be available by the associated cue/response cutoff;
- ADJUDICATION_ONLY evidence may be later, but cannot be referenced as cue/detection ground truth;
- unresolved view adjudication cannot make a cue denominator-eligible.

### 3.2 Cue record — candidate `cueWindowRecordV051`

Required:
- `cue_id`
- `actor_id`
- `cue_taxonomy_ref` — versioned taxonomy reference; no values prescribed here
- `world_onset_event_id`
- `actor_available_onset_event_id` — first event at which the cue is adjudicated as available to this actor
- `actor_view_ref`
- `availability_state` — open string pending domain vocabulary
- `evidence_items[]`
- `adjudication_state`

Optional:
- `world_closure_event_id`
- `actor_availability_closure_event_id`

Semantics:
- world onset and actor-available onset are distinct fields even if they resolve to the same event in a particular case;
- actor-available onset cannot precede world onset;
- actor-available onset must be supported by GROUND_TRUTH evidence and a referenced actor-view record;
- a later outcome, movement response or successful action cannot establish earlier cue availability;
- no default availability is inferred when evidence is missing.

### 3.3 Detection-response record — candidate `detectionResponseRecordV051`

Required:
- `response_id`
- `actor_id`
- exactly one of `cue_id` or `non_cue_opportunity_id`
- `response_state` — open string pending domain vocabulary
- `response_window.start_event_id`
- `response_window.cutoff_event_id`
- `window_terminal_state` — proposed structural values `CLOSED`, `CENSORED`, `UNRESOLVED`
- `evidence_items[]`
- `adjudication_state`

Conditional:
- `DETECTED` requires `detection_event_id`; detection time must be within the response window and not before actor-available cue onset.
- A future approved `NOT_DETECTED` state requires `window_terminal_state = CLOSED` and a domain-approved response-window closure protocol. Without closure, it must remain unresolved/censored rather than being called a miss.
- `CENSORED` requires the cutoff to be explicitly identified as a censoring boundary; it is not equivalent to `NOT_DETECTED`.
- `UNRESOLVED` retains the cutoff used for evidence separation but is not scored.

Semantics:
- GROUND_TRUTH evidence must be at or before `response_window.cutoff_event_id`;
- ADJUDICATION_ONLY evidence is retained in a separate channel and excluded from response truth/score derivation;
- if a detection event exists, its time must be within the response window;
- no timeout duration is defined by this document.

### 3.4 Non-cue exposure — candidate `nonCueOpportunityRecordV051`

Required:
- `non_cue_opportunity_id`
- `actor_id`
- `exposure_window.start_event_id`
- `exposure_window.end_event_id`
- `actor_view_ref`
- `non_cue_adjudication_state`
- `evidence_items[]`

Semantics:
- start must not follow end;
- exposure interval must be independent of cue events and cue IDs;
- actor-view basis must refer to the same actor;
- only independently adjudicated, domain-approved exposure can later be considered for false-alarm denominator membership;
- no false-alarm denominator membership is created by this schema proposal.

## 4. Candidate semantic validator rules

Stable error-code names are proposed; exact names may change during implementation.

| Rule | Candidate error | Expected behavior |
|---|---|---|
| Event/observation references resolve | `V051_DANGLING_TYPED_EVIDENCE` | Reject unresolved evidence refs |
| Window start ≤ end/cutoff | `V051_REVERSED_EVIDENCE_WINDOW` | Reject reversed intervals |
| Actor IDs match across linked records | `V051_ACTOR_LINK_MISMATCH` | Reject cross-actor links |
| Actor-available cue onset ≥ world onset | `V051_CUE_AVAILABLE_BEFORE_WORLD_ONSET` | Reject impossible chronology |
| Cue ground-truth evidence ≤ actor-available onset | `V051_CUE_HINDSIGHT_EVIDENCE` | Reject future ground-truth evidence |
| Response ground-truth evidence ≤ response cutoff | `V051_RESPONSE_HINDSIGHT_EVIDENCE` | Reject future ground-truth evidence for every response state |
| Detection event inside response window | `V051_DETECTION_OUTSIDE_RESPONSE_WINDOW` | Reject early/late detection |
| NOT_DETECTED requires closed window | `V051_NONDETECTION_WITHOUT_CLOSED_WINDOW` | Reject or retain unresolved/censored |
| ADJUDICATION_ONLY not used as ground truth | `V051_ADJUDICATION_AS_GROUND_TRUTH` | Reject cross-channel references |
| Non-cue interval independent from cue event identity | `V051_NONCUE_CUE_IDENTITY_COLLISION` | Reject identity reuse |
| Non-cue interval start ≤ end | `V051_REVERSED_NONCUE_EXPOSURE` | Reject reversed exposure |

The validator must not determine whether the visibility state is factually correct, whether the cue is tactically relevant, whether an actor should have detected it, or whether a particular timeout is appropriate.

## 5. Required synthetic test matrix

| Case | Fixture intention | Expected result |
|---|---|---|
| V51-AV-01 | Actor-view interval and prior ground-truth evidence | Structural accept; domain truth remains unapproved |
| V51-AV-02 | Reversed actor-view interval | Reject |
| V51-CUE-01 | World onset precedes actor-available onset | Structural accept |
| V51-CUE-02 | Actor-available onset before world onset | Reject |
| V51-CUE-03 | Cue ground-truth evidence after actor-available onset | Reject hindsight |
| V51-RESP-01 | DETECTED event within response window | Structural accept |
| V51-RESP-02 | Detection event before start or after cutoff | Reject |
| V51-RESP-03 | NOT_DETECTED with closed window and approved protocol reference | Structural accept only; domain rule still pending |
| V51-RESP-04 | NOT_DETECTED with censored/open window | Reject as terminal miss; preserve CENSORED/UNRESOLVED |
| V51-RESP-05 | UNRESOLVED with later adjudication-only evidence | Accept only in separate channel; not scored |
| V51-RESP-06 | Future ground-truth evidence after cutoff | Reject hindsight |
| V51-NC-01 | Bounded non-cue interval, no cue identity reuse | Structural accept |
| V51-NC-02 | Non-cue interval reuses cue event identity | Reject |
| V51-NC-03 | Missing actor-view adjudication | Preserve unresolved; no denominator membership |

All fixtures must be synthetic and carry explicit synthetic provenance. No fixture may be counted as empirical/domain validation.

## 6. Versioning and compatibility

- Preserve `fixture.schema.v0.5.0.draft.json` unchanged as the CI-passing baseline.
- Create a separate `fixture.schema.v0.5.1.draft.json` only after contract-owner review of field names, requiredness and evidence-channel semantics.
- Keep the production `fixture.schema.json` v0.4.0 and production CLI unchanged.
- The v0.5.1 draft validator must be a separate module and must not be imported by the production CLI.
- Existing v0.5.0 fixtures are not silently upgraded; a migration or compatibility adapter requires its own tests.
- No denominator membership, attribute score, OVR/G10 contribution or runtime binding is introduced.

## 7. Decisions still requiring contract/domain owner review

1. Approve or revise field names and requiredness for the typed evidence objects.
2. Define controlled visibility and availability vocabularies and versioned cue taxonomy.
3. Decide whether actor-view evidence windows are required for every cue family and how partial/occluded views are represented.
4. Define the domain protocol for response-window closure and censoring; engineering must not invent a numeric timeout.
5. Define the non-cue exposure eligibility rule before any false-alarm denominator is considered.
6. Define provenance classes and evidence source trust policy.
7. Confirm whether the shared actor-cognition extension can serve ATTACK_05 unchanged or needs a separate profile.

## 8. Disposition

**PROPOSED ONLY — NO IMPLEMENTATION OR APPROVAL.** DOC-107 is a design proposal for an additive v0.5.1 draft. It does not amend DOC-063/DOC-069, change the current schema or validator, close the DEF_01 blocker, or authorize production use.
