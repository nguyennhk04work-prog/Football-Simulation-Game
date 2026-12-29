# UFDIS — Universal Football Data Intelligence System
## Architecture and Technical Specification v1

- Date: 2026-12-25
- Status: FOUNDATION SPECIFICATION — implementation is incremental; no production collection or factual-data approval is implied.
- Branch: `feat/ufdis-foundation-v1`
- Parent context: DOC-119 through DOC-127, PSCIS, PR65 season identity contracts and PR66 season-data completion.
- Initial approved domain scope: DEC-024 / DEC-025 as recorded in the repository. UFDIS itself is designed for future competitions, countries, seasons and data domains without hard-coded five-league limits.

## 1. Mission

UFDIS is the reusable data-intelligence platform that discovers permitted football-data sources, acquires reproducible source snapshots, extracts candidate records, resolves entity candidates, verifies claim-specific evidence, preserves historical change and publishes only approved data to downstream game systems.

The system must scale across:
- countries, confederations, leagues, cups, national teams and other competitions;
- seasons and competition editions, including historical seasons;
- players, clubs, managers, teams, matches, registrations, appearances, statistics and honours;
- standard and special card-family research inputs;
- additional data domains added without redesigning the acquisition core.

UFDIS is not a web scraper that equates a successful HTTP response with truth. It is a provenance-first evidence and workflow platform.

## 2. Non-negotiable boundaries

1. Discovery, collection, parsing, verification, canonical approval and game publication are separate stages.
2. Every factual claim must link to one or more immutable source snapshots and exact locators.
3. A source may support only the claim types its content actually establishes.
4. Candidate identity matches never mint canonical IDs automatically.
5. Unknown, unavailable, conflicting and not-applicable are distinct states.
6. Preserve raw source values and source display strings; normalized values are additional fields.
7. Corrections create versions and audit events; do not overwrite historical evidence.
8. Respect source terms, robots directives, authentication boundaries, rate limits and access controls. No bypassing anti-bot or paywall controls.
9. Do not infer legal registration, appearances, minutes, tactical identity or eligibility from a roster listing alone.
10. No OVR, DNA, attributes, traits, match simulation, physics, runtime or card-balance changes are authorized by UFDIS.
11. No artwork generation or mass image optimization is authorized by this specification.
12. PSCIS remains the downstream authority for player identity/profile/card inventory structure; UFDIS must not silently redefine it.

## 3. Logical architecture

### 3.1 Source Discovery and Registry
Responsibilities:
- discover candidate publishers and source endpoints;
- classify publisher, authority, geography, competition coverage and supported claim types;
- record source terms/access review, robots policy, authentication requirements, rate limits and collection method;
- monitor source health, schema drift and freshness;
- register human-approved adapter configurations.

Discovery output is a Source Candidate. Registration as an approved source requires review of publisher identity, permitted access, supported claims and reproducibility. Search ranking is not an authority score.

### 3.2 Acquisition Orchestrator
Responsibilities:
- schedule jobs by source, competition, season, club, entity type and claim type;
- execute independent workstreams concurrently under publisher-specific concurrency limits;
- support pagination, cursor checkpoints, retries, bounded backoff and resume;
- enforce global and per-publisher budgets;
- isolate source failures so one adapter cannot stop unrelated work;
- record run, task and attempt state.

Adapters expose a common contract but own source-specific request and parsing behavior. The orchestrator must not contain publisher-specific HTML selectors.

### 3.3 Immutable Raw Snapshot Store
Each captured source object records:
- snapshot ID;
- source ID and adapter/version;
- requested and final URI where permitted;
- retrieval timestamp in UTC;
- publication/effective/event timestamps when present in the source;
- HTTP/content metadata where available;
- content type, byte length and SHA-256;
- exact source locator or page/row/section identifier;
- storage URI or archive pointer;
- collection policy version and run ID.

Snapshots are append-only. Re-fetching changed content creates a new snapshot. If a publisher prohibits archival or storage, retain only permitted metadata and a reference, and mark the limitation.

### 3.4 Parsing and Normalization
Parsers transform snapshots into source-native records and normalized candidates.
- retain exact raw strings;
- store normalized names, dates, units and enumerations separately;
- attach parser name/version and source locator;
- emit structured parse warnings and field-level availability states;
- never infer missing values to make a record complete.

Parser upgrades reprocess existing snapshots into a new parser-output version.

### 3.5 Evidence and Claim Registry
A claim is an atomic proposition with:
- subject entity candidate or canonical entity;
- predicate / claim type;
- object value or related entity;
- scope (competition, season, match, club, time interval);
- valid-time interval where supported;
- source publication time and observation time;
- evidence links and exact locators;
- verification status, reviewer and decision history.

Examples: squad-list membership, legal registration interval, match appearance, minutes, manager appointment, club participation, shirt number, position observation. These are separate claims, not one generic "verified player" flag.

### 3.6 Identity Resolution
Identity resolution generates candidate links between source-native records and possible real-world entities.
Inputs may include:
- provider-native stable IDs within their namespace;
- official profile URLs;
- names and aliases with diacritics/transliteration retained;
- date/context evidence where appropriate and permitted;
- competition, club and season context;
- independent evidence.

Names, shirt numbers, nationality or position alone are never sufficient canonical keys. Ambiguous or conflicting candidates enter review. Internal canonical IDs are issued only by the governed canonicalization workflow.

### 3.7 Cross-Source Verification
Verification evaluates each claim type against an explicit evidence policy:
- source authority for that claim;
- directness and specificity;
- temporal fit;
- scope fit;
- independent corroboration requirements;
- source conflicts and known quality anomalies;
- reproducibility of the locator and snapshot.

Do not use a universal numeric confidence score as a substitute for claim policy. A deterministic policy outcome and its reasons must be inspectable.

### 3.8 Canonicalization and Historical Timeline
Approved entities and claims are stored with stable IDs and versioned relationships. Historical facts use temporal semantics:
- valid time: when the fact is true in the football world;
- transaction/recorded time: when UFDIS learned or approved it;
- source publication time: when the publisher stated it;
- retrieval time: when UFDIS captured it.

Use half-open intervals [start, end) for temporal affiliations where exact dates are known. Unknown boundaries remain unknown; do not manufacture dates from month/season wording. Corrections preserve prior assertions and audit history.

### 3.9 Publication and Downstream Exports
Only approved, schema-compatible records may be exported to PSCIS or other game systems. Export packages include:
- schema/version;
- source canonical IDs and crosswalk references;
- approved claims and evidence references;
- unresolved/unknown fields;
- data cutoff and generated timestamp;
- validation report and content hash.

Export is read-only with respect to UFDIS canonical data. A downstream consumer cannot silently rewrite evidence or canonical identity.

## 4. Core domain model

| Entity | Purpose | Key relationships |
|---|---|---|
| Publisher | Organization operating a source | owns Source |
| Source | Page, API, feed, dataset or archive | has SourceVersion, Adapter, Snapshot |
| Adapter | Versioned source-specific acquisition/parser implementation | targets Source |
| IngestionRun | Frozen execution context | contains Tasks and Snapshots |
| IngestionTask | Unit of work for source/scope | has Attempts and Checkpoints |
| Snapshot | Immutable captured evidence object | supports SourceRecords and Claims |
| SourceRecord | Publisher-native record | parsed from Snapshot |
| EntityCandidate | Possible real-world entity | linked to SourceRecords |
| CanonicalEntity | Approved real-world entity | referenced by Claims |
| Claim | Atomic factual assertion | supported by EvidenceLinks |
| EvidenceLink | Claim-to-snapshot locator relationship | references Snapshot |
| VerificationDecision | Policy evaluation/reviewer outcome | evaluates Claim |
| TemporalRelationship | Time-bounded affiliation/tenure | connects entities |
| ReviewTask | Human exception work item | groups conflicts and evidence |
| ExportPackage | Versioned downstream data package | contains approved entities/claims |

Entity categories are extensible. Initial categories include player, club, manager, competition, season, team, match, venue and person-role where required.

## 5. Claim taxonomy and evidence boundaries

The initial claim vocabulary is intentionally explicit and extensible:
- competition_participation;
- club_membership;
- squad_list_membership;
- legal_registration;
- transfer_event;
- loan_relationship;
- match_appearance;
- appearance_minutes;
- match_event;
- player_position_observation;
- manager_appointment;
- manager_tenure;
- manager_role;
- competition_result;
- season_statistic;
- honour_award;
- shirt_number_observation;
- source_identity_link;
- artwork_identity_context.

Each claim type must have a policy describing required evidence, acceptable publisher classes, temporal scope, corroboration and reviewer authority before production approval.

A squad list does not prove legal registration interval or appearance. A match sheet can prove appearance in that match but not season-long registration. A manager overview as of publication date does not prove incumbency at a later date. A statistics provider's coverage is not automatically a legal registration roster.

## 6. Workflow states

### Source lifecycle
DISCOVERED → ACCESS_REVIEW → APPROVED_FOR_COLLECTION / REJECTED / RESTRICTED → HEALTHY / DEGRADED / UNAVAILABLE.

### Acquisition lifecycle
PLANNED → RUNNING → PARTIAL / SUCCEEDED / FAILED / CANCELLED.

### Candidate/claim lifecycle
SOURCE_CANDIDATE → PARSED_CANDIDATE → NEEDS_CORROBORATION / CONFLICT / QUARANTINED / BATCH_REVIEW_READY → VERIFIED_CLAIM_CANDIDATE → APPROVED / REJECTED / SUPERSEDED.

BATCH_REVIEW_READY is not factual approval. VERIFIED_CLAIM_CANDIDATE still requires the relevant approval gate. Rejected and superseded records remain auditable.

### Availability states
KNOWN, UNKNOWN, NOT_FOUND_IN_SOURCE, NOT_APPLICABLE, WITHHELD, CONFLICTING. Do not collapse them into null without a reason code.

## 7. Scale and resilience

- Partition work by publisher/source and scope; parallelize independent partitions.
- Enforce publisher-specific concurrency and request budgets.
- Use idempotency keys based on source, scope, snapshot hash and parser version.
- Checkpoint at page/file/cursor boundaries.
- Retry transient failures only; permission, policy and permanent client failures require review.
- Use dead-letter/exception queues with reason codes.
- Deduplicate exact source records deterministically; preserve probable duplicates for review.
- Incrementally re-fetch based on source-specific freshness policy.
- Maintain source-health and schema-drift telemetry.
- Report throughput and completeness with numerator and denominator. If denominator is unknown, report UNKNOWN.
- Keep raw evidence, normalized records, claims and canonical entities in separate storage layers.

## 8. Security, privacy, licensing and governance

- Store secrets in a managed secret store; never commit credentials or tokens.
- Apply least-privilege service identities and audit all privileged operations.
- Do not collect unnecessary personal data. Sensitive personal information is out of scope unless separately justified, legally reviewed and approved.
- Respect publisher terms, licenses, robots directives, access controls and retention requirements.
- Keep source licensing and image/likeness rights separate from factual verification.
- Record data retention/deletion obligations at source registration.
- Do not bypass authentication, paywalls, CAPTCHAs, rate limits or anti-bot controls.

## 9. Technology-neutral implementation contracts

The first implementation must not lock the project prematurely to one database, queue or cloud provider. Define portable contracts first:
- JSON Schema for manifests, snapshots, claims and candidates;
- adapter interface with capability declaration;
- deterministic job/task identifiers;
- storage interface for immutable snapshots;
- repository interface for candidate/claim persistence;
- event envelope for workflow transitions;
- export contract for PSCIS.

A production technology selection requires workload estimates, deployment constraints, operational cost and recovery requirements. Avoid premature microservice fragmentation; begin with a modular monolith plus independently scalable workers unless measurements justify service separation.

## 10. Integration with existing project

- DOC-127 is reused as the first deterministic snapshot-to-triage processing capability.
- PR65 season identity contracts remain the authority for season profiles and card-family semantics.
- PR66 remains the initial season-data completion workstream.
- PSCIS remains the player/card identity boundary.
- UFDIS may provide evidence and approved data to PSCIS, but must not redefine PSCIS layers.
- The initial five-league 2026/27 scope is a validation tranche, not an architectural ceiling.
- Historical SS06–SS26 and future competitions are enabled by the same season/competition model, but source coverage must be proven independently for each historical period.

## 11. Delivery phases

A. Contracts and architecture baseline.
B. Source registry and adapter SDK.
C. Acquisition orchestrator and immutable snapshots.
D. Parsing, normalization and deterministic triage.
E. Evidence/claim registry and verification policies.
F. Identity resolution and canonicalization workflow.
G. Historical timeline and temporal relationships.
H. Coverage/quality dashboard and review tooling.
I. PSCIS exports and multi-league/multi-season expansion.

Each phase requires code, tests, sample fixtures clearly labeled synthetic or source-backed, operational metrics and acceptance review.

## 12. Acceptance criteria for v1 foundation

- Architecture defines all lifecycle boundaries and evidence semantics.
- Machine-readable schemas validate source manifests, claims and entity candidates.
- Adapter contract defines capabilities, scope, pagination, rate limits, provenance and error behavior.
- Example fixtures are explicitly synthetic and cannot be mistaken for real football records.
- No canonical IDs are minted by ingestion.
- No automatic approval occurs from source discovery or parser success.
- Existing DOC-127 and PSCIS boundaries are preserved.
- No gameplay, physics, OVR, DNA, traits or image pipeline behavior changes.

## 13. Known unresolved design decisions

These require later evidence or owner approval; the architecture does not invent them:
- exact production database and object-store technology;
- queue/orchestration technology and worker deployment model;
- source retention policy per publisher/license;
- source-specific historical coverage and cutoff policy;
- claim-specific corroboration thresholds and reviewer roles;
- canonical ID format and merge/split governance;
- exact data residency and operational deployment constraints;
- public API versus internal-only API boundary;
- production SLOs and capacity targets.

## 14. Current implementation status

This document establishes the architecture contract. It does not mean the live source discovery, crawler, verification engine, canonical database, dashboard or PSCIS export has already been implemented. Those are subsequent implementation phases with separate PRs and acceptance tests.
