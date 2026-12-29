# DOC-108 — AUD-002 DEF_01 v0.5.1 Contract Consistency and Migration Readiness Audit

- **Document ID:** DOC-108
- **Version:** 0.1.0
- **Date:** 2026-12-29
- **Status:** PROPOSED ENGINEERING AUDIT — CONTRACT OWNER REVIEW REQUIRED — NOT APPROVED
- **Inputs:** DOC-063 v0.4.0, DOC-069, DOC-073 v0.1.9, DOC-106, DOC-107, v0.5.0 draft schema and semantic validator
- **Scope:** Contract consistency, version compatibility and implementation readiness for ATTR_DEF_01
- **Authority:** No schema, validator, fixture, registry or production authority

## 1. Executive disposition

DOC-107 establishes a useful direction but is not yet implementation-ready. The field concepts are broadly coherent; several relationships and semantics remain underspecified in ways that would make a validator either under-enforce or invent domain rules.

This audit closes the independent engineering analysis by recording those ambiguities, a non-lossy compatibility policy and a deterministic implementation sequence. It does not silently resolve contract-owner decisions.

**Disposition: DOC-107 remains PROPOSED. No v0.5.1 schema or validator is authorized by this audit.**

## 2. Consistency findings

### C1 — Actor-view interval has no explicit relationship to the cue it supports

DOC-107 requires actor-view observation-window start/end event IDs and a cue actor_view_ref, but does not state whether the entire cue availability interval must be contained in the view interval, whether the view record is a snapshot at onset, or whether one view record can support multiple cues.

**Required clarification:** define the intended relation (snapshot, point-in-time observation, or interval containment), cardinality, and whether a view record may be reused. Until then, validator may check reference and actor identity only.

### C2 — Actor-available onset needs a precise temporal interpretation

DOC-107 describes actor_available_onset_event_id as the first event at which a cue is adjudicated as available. That is not necessarily the same as:
- the event at which the cue exists in world state;
- the event at which a camera or tracking system first records it;
- the event at which a reconstructed actor view can establish it;
- the time the player actually detects it.

**Required clarification:** define the distinction between objective evidence availability to an observer and the player's cognitive detection. The schema must not imply that a player noticed a cue merely because it was visible.

### C3 — Evidence channel is not yet a complete provenance contract

The two proposed roles GROUND_TRUTH and ADJUDICATION_ONLY are useful but do not specify:
- whether evidence_ref points to an event, observation, annotation, source asset or adjudication record;
- how source creation time differs from event time and actor-availability time;
- whether adjudication metadata itself has a canonical ID and timestamp;
- whether evidence may be shared between actor-view and cue records;
- how evidence conflicts or supersession are represented.

**Required clarification:** define evidence_ref namespace/type and the authoritative timestamp for each evidence class. A source file's creation timestamp must not be mistaken for the time the underlying football event occurred.

### C4 — Response-window start is not linked to cue availability

The response record contains start_event_id and cutoff_event_id, but DOC-107 does not explicitly require the start to equal or follow actor_available_onset_event_id for cue-linked responses.

**Required clarification:** define the allowed relation. At minimum, a cue-linked response window must not start before the cue's actor-available onset. Whether it must start exactly at onset or may start later is a protocol decision.

### C5 — Detection event and response cutoff ordering needs a complete state table

DOC-107 requires DETECTED to have detection_event_id, but does not fully specify whether cutoff must be at or after the detection event, whether detection event is also the response's decision timestamp, or how a detected-then-censored record is represented.

**Required clarification:** publish a state/field truth table covering DETECTED, NOT_DETECTED, CENSORED and UNRESOLVED, including required/forbidden fields and temporal relations. Do not infer a domain state from a missing event.

### C6 — NOT_DETECTED semantics depend on a domain closure rule

A CLOSED window is only a structural fact. It does not establish that the observation interval was long enough or that the actor had a fair opportunity to respond.

**Required clarification:** domain owner must approve the closure protocol and response opportunity criteria. Until then, validator may check presence and chronology of closure references but must not declare a football miss or denominator eligibility.

### C7 — Non-cue identity collision is underspecified

A cue_id and an event_id are different identifier namespaces. A rule saying a non-cue interval must not reuse a cue event identity is ambiguous unless the prohibited comparison is defined.

**Required clarification:** specify whether collision means reusing the same event ID as a cue onset/closure, reusing a cue_id as a non_cue_opportunity_id, or referencing an event classified as a cue in the canonical event taxonomy. Prefer explicit typed references over comparing opaque strings across namespaces.

### C8 — Non-cue exposure and actor-view evidence need matching interval semantics

The non-cue record has an exposure interval and actor_view_ref but no rule stating whether the actor-view interval must contain the exposure interval or whether a sequence of view records is needed.

**Required clarification:** define interval/snapshot relationship and how changes in orientation/occlusion during exposure are represented. No false-alarm denominator can be built until this is approved.

### C9 — Shared extension scope is unresolved

DOC-107 scopes initial work to ATTR_DEF_01 and explicitly defers whether the same record profile applies to ATTR_ATTACK_05. The v0.5.0 schema currently points both attributes to the same actorCognitionExtension definition.

**Required clarification:** v0.5.1 must either keep a shared common structure with separately versioned profile requirements or define distinct DEF_01 and ATTACK_05 profiles. Do not silently alter ATTACK_05 fixtures while repairing DEF_01.

### C10 — Migration policy must preserve unknowns rather than fabricate fields

Existing v0.5.0 fields such as event_id, onset_event_id, actor_view_ref, evidence_refs and detection_event_id cannot generally determine actor_available_onset_event_id, response_window.cutoff_event_id, typed evidence roles or bounded non-cue exposure.

**Required clarification:** none is needed to establish the safe default: no automatic semantic migration. Any explicit migration tool must preserve original records and emit unresolved placeholders only where the v0.5.1 schema expressly allows them.

## 3. v0.5.0 → v0.5.1 compatibility matrix

| v0.5.0 source | Candidate v0.5.1 destination | Safe automated action |
|---|---|---|
| actor_view[].actor_view_id | actor_view[].actor_view_id | Copy opaque ID |
| actor_view[].actor_id | actor_view[].actor_id | Copy; validate against envelope actor |
| actor_view[].event_id | observation_window.* | No automatic mapping; point event does not define interval |
| actor_view[].view_basis | view_basis_ref | Copy only if source is already a versioned reference; otherwise preserve as legacy text |
| actor_view[].visibility_state | visibility_state | Preserve original literal; do not map to new controlled vocabulary |
| actor_view[].visibility_rule_ref | visibility_rule_ref | Copy |
| actor_view[].evidence_refs | evidence_items[] | Preserve refs, but evidence_role must remain unresolved until provenance is adjudicated |
| cue_windows[].cue_id | cue_id | Copy |
| cue_windows[].actor_id | actor_id | Copy |
| cue_windows[].cue_category_ref | cue_taxonomy_ref | Copy only if it is a versioned taxonomy reference; otherwise retain as legacy ref |
| cue_windows[].onset_event_id | world_onset_event_id | Candidate copy only after confirming source meaning is world onset |
| cue_windows[].onset_event_id | actor_available_onset_event_id | **Never infer or copy automatically** |
| cue_windows[].closure_event_id | world_closure_event_id | Candidate copy only after confirming source meaning |
| cue_windows[].actor_view_ref | actor_view_ref | Copy opaque ref |
| detection_responses[].detection_event_id | detection_event_id | Copy; validate actor and chronology |
| detection_responses[].evidence_refs | evidence_items[] | Preserve refs; evidence role remains unresolved |
| detection_responses[].response_state | response_state | Preserve literal; no automatic enum remapping |
| detection_responses[] without cutoff | response_window.cutoff_event_id | **No mapping; cannot infer a close event** |
| non_cue_opportunities[].event_id | exposure_window.* | **No mapping; point event does not define interval** |
| non_cue_opportunities[].evidence_refs | evidence_items[] | Preserve refs; provenance role remains unresolved |

A migration adapter, if later approved, must:
1. read v0.5.0 without mutating the source;
2. write a distinct v0.5.1 candidate artifact;
3. include a migration report per field: COPIED, TRANSFORMED, UNRESOLVED, or NOT_APPLICABLE;
4. never synthesize actor availability, response closure, interval boundaries, evidence roles, visibility adjudication or denominator membership;
5. preserve original IDs and provenance;
6. validate both the source and destination independently;
7. be idempotent and tested on all existing v0.5.0 DEF_01 and ATTACK_05 fixtures;
8. never feed production v0.4.0 ingestion or scoring.

## 4. Safe implementation boundary

The following engineering checks are independent of football-domain judgments once the field contract is approved:
- JSON Schema meta-validation and required/optional field shape;
- typed ID/reference resolution within the fixture;
- actor identity consistency across linked records;
- timestamp parsing with explicit timezone offsets;
- start/end/cutoff event chronology;
- response detection event within its declared response window;
- evidence-role channel separation;
- duplicate IDs and duplicate references where prohibited;
- no mutation of v0.5.0 source fixtures during migration;
- migration report completeness, determinism and idempotency.

The following remain owner/domain decisions and must not be coded as truth:
- visibility and partial-occlusion vocabulary/eligibility;
- cue taxonomy and tactical actionability;
- what constitutes first actor-available time versus first actual detection;
- response-window duration/closure adequacy;
- NOT_DETECTED or false-alarm denominator eligibility;
- exposure sampling unit and interval;
- evidence source trust/conflict policy;
- shared profile applicability to ATTACK_05.

## 5. Required contract-owner resolution list

Before schema implementation, resolve C1–C9 and explicitly confirm C10 migration policy. Decisions may be answered as:
- APPROVE AS WRITTEN;
- REVISE (with replacement semantics);
- DEFER (and state which validator checks remain disabled).

A DEFER must not be converted into an assumed default.

## 6. Implementation sequence after review

1. Freeze a reviewed field dictionary and state/field truth table as a versioned DOC-063 addendum or successor.
2. Generate `fixture.schema.v0.5.1.draft.json` from the reviewed dictionary only.
3. Implement `draft_v051_semantic_validator.py` separately from v0.5.0.
4. Add synthetic positive/negative fixtures for every enabled rule; disabled/deferred rules must have explicit tests proving unresolved handling.
5. Add a migration utility only if the owner explicitly wants migration; default remains no automatic migration.
6. Run the isolated draft test suite and CI without changing production v0.4.0 or the v0.5.0 baseline.
7. Report exact test coverage and limitations; do not claim empirical validity.

## 7. Non-claims and disposition

This audit does not amend DOC-063, approve DOC-107, define domain truth, validate football realism, establish empirical reliability, enable denominator membership, authorize scoring, or promote any schema/validator to production.

**DOC-108: PROPOSED ENGINEERING AUDIT — REVIEW REQUIRED. DEF_01 REMAINS BLOCKED.**
