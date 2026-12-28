# CAREER MODE & CLUB MANAGEMENT — REQUIREMENTS DRAFT
**Date:** 2026-12-28 (UTC+7)  
**Owner:** Session 01 — Project Control & Game Director  
**Status:** WORKING DRAFT / PROPOSED — NOT OWNER-APPROVED  
**Scope:** Requirements and domain behavior only; coordinated with Session 02. This does not create Session 06.

## 1. Purpose and authority

This draft organizes Career Mode / Club Management requirements within Session 01's existing responsibility. It is based on the current Project Control Master Handoff, DOC-002 Gameplay Systems, DOC-004 Data Model, DOC-005 Roadmap, DOC-007 Prototype Plan and the approved decisions referenced there.

This document is not a product decision, implementation specification, physical database schema, schedule commitment or acceptance record. Where the source baseline is silent, the item is marked OPEN rather than filled with an invented rule.

### Status key
- **APPROVED BASELINE** — explicitly supported by an existing approved decision or approved conceptual model.
- **PROPOSED REQUIREMENT** — recommended product behavior awaiting review/approval.
- **OPEN** — insufficient approved evidence to decide.
- **DEPENDENCY** — requires a contract or evidence from another existing workstream.

## 2. Approved baseline relevant to Career

1. The game is PC, offline-first; core match play and local progress save must work offline. Online is not a prerequisite (DEC-001 / DEC-002).
2. Player and Manager identities are long-lived and must not be replaced when club, season or career context changes (DEC-004 and the approved Data Model baseline).
3. ManagerTenure is a distinct record for each spell at a club. A return to the same club creates a new tenure; history is preserved.
4. ManagerSeasonProfile is separate for each relevant season/tenure and represents the manager's organization/tactical profile in that period (DEC-005).
5. Match simulation is authoritative. Presentation/UI may display career and match state but cannot decide match outcomes.
6. SaveProfile is an independent offline progress slot; multiple slots are supported. CardInventory belongs to exactly one SaveProfile. Backup/restore must preserve IDs/revisions and prevent reward duplication (approved conceptual baseline recorded in DOC-004).
7. Club, Competition, Season and Match are distinct domain entities with stable opaque internal IDs. Display identifiers and external/source identifiers remain separate.
8. PlayerSeasonProfile and ManagerSeasonProfile preserve historical seasonal context. A new season or club association must not silently overwrite prior history.
9. DEC-029 approves six game modes and priority. Career is Player Career / Manager Career at priority 4; detailed progression loops remain unspecified. This draft concerns Career and Club Management requirements, not a change to that priority.
10. Economy, Box Draw, reward amounts, online modes and final OVR/attribute formulas remain behind their existing approval gates.

## 3. Product scope and mode boundary

### 3.1 Player Career — PROPOSED REQUIREMENT
A persistent career context centered on a player identity, sporting progression and the player's changing club/competition/season affiliations.

Minimum requirements to resolve:
- Link the career to a stable Player identity; never use name, shirt number or current club as its primary key.
- Represent season participation and club/competition context as time-bounded historical facts.
- Keep verified source facts, derived values, generated/sample content and unknown values distinguishable.
- Connect a played match to the relevant competition/season/participants and preserve its result/history.
- Define what the player controls and what is AI-controlled; progression, contracts and transfer behavior are OPEN.

### 3.2 Manager Career — PROPOSED REQUIREMENT
A persistent career context centered on a stable Manager identity and an ordered history of club tenures and season profiles.

Minimum requirements to resolve:
- Link the career to a stable Manager ID.
- Each distinct spell at a club is represented by its own ManagerTenure; a return creates a new tenure.
- Each relevant season/tenure has a ManagerSeasonProfile rather than mutating a single all-time tactical profile.
- Preserve club, competition, season and match history associated with the manager's career.
- Define appointment, departure, dismissal, contract, job offer and managerial progression rules as OPEN.

### 3.3 Club Management — PROPOSED REQUIREMENT
A management layer for a club's season operations and squad context, coordinated with the authoritative match and data domains.

Minimum areas:
- Club identity and season participation.
- Squad membership and player registration eligibility.
- Competition entry and fixture schedule.
- Availability context (injury/suspension) as distinct from long-term player identity and baseline ability.
- Manager tenure and manager season profile.
- Transfer and registration history.
- Season completion and historical archive.
- Offline persistence through SaveProfile.

These areas are requirements to specify; no transfer market mechanics, financial model, contract values or squad-size rules are approved here.

## 4. Core domain concepts and lifecycle

| Concept | Responsibility | Boundary / invariant | Status |
|---|---|---|---|
| SaveProfile | Independent local career/progress slot | Multiple slots; owns its saved progression and CardInventory | APPROVED BASELINE |
| CareerContext | Groups one Player Career or Manager Career progression | Exact schema, ownership and relationship to SaveProfile are OPEN | PROPOSED |
| Player / Manager | Stable long-term identity | Identity persists across clubs/seasons | APPROVED BASELINE |
| Club | Stable club identity | Current season membership does not redefine identity | APPROVED BASELINE |
| Season | Defines a season period/context | Calendar format and rollover policy OPEN | APPROVED CONCEPT |
| Competition | Defines a competition identity | Format, eligibility and participation rules OPEN | APPROVED CONCEPT |
| Squad | Club's roster for a defined context | Whether squad is season-scoped, competition-scoped or both is OPEN | PROPOSED |
| Registration | Eligibility record for a player in a competition/season | Rules, windows, limits and validation are OPEN | PROPOSED |
| Fixture / Match | Scheduled and played contest | Match result/state comes from Simulation; scheduling ownership/interface OPEN | PROPOSED |
| ManagerTenure | A manager's spell at a club | New record on return; retain start/end and history | APPROVED BASELINE |
| ManagerSeasonProfile | Tactical/organizational profile for a season/tenure | Historical profile retained; tactical fields/versioned schema remain open | APPROVED BASELINE |
| TransferRecord | Historical movement/registration transaction | Effective dates, status, provenance and contract semantics OPEN | PROPOSED |
| AvailabilityRecord | Time-scoped injury/suspension or other availability | Must not overwrite Player identity or seasonal baseline ability | PROPOSED |
| CareerHistoryEvent | Auditable career milestone/event | Event taxonomy, source and idempotency contract OPEN | PROPOSED |

## 5. Functional requirements — draft

### FR-01 — Offline-first progression
Career creation, continuation, season progression and local save/load must not require an online service. Online friend matches remain a future extension and must not become a prerequisite for offline Career.

**Basis:** DEC-001, DEC-002, DEC-015.  
**Acceptance evidence proposed:** create, save, close/reopen and resume a career while offline; verify no mandatory network dependency. Not yet tested.

### FR-02 — Multiple independent save slots
The player can maintain multiple independent SaveProfiles. Career progression and owned CardInventory instances must remain associated with the correct SaveProfile.

**Basis:** approved DOC-004 conceptual model.  
**Acceptance evidence proposed:** create two slots, advance each independently, and verify no cross-slot state or inventory leakage. Backup/restore must preserve identifiers/revisions and avoid duplicated rewards. Not yet tested.

### FR-03 — Stable identity and historical continuity
Player, Manager and Club identities remain stable across seasons and career changes. Seasonal profiles and tenure records are separate historical entities.

**Basis:** approved Data Model baseline; DEC-004/005/018.  
**Acceptance evidence proposed:** change club/season and return to a former club; verify identity continuity and distinct tenure/profile records. Not yet tested.

### FR-04 — Season lifecycle
The system must represent at minimum a season's identity, participating competitions/clubs, scheduled fixtures, played matches, completion state and historical record.

**Status:** PROPOSED REQUIREMENT. Season calendar, date semantics, rollover trigger, postponed/cancelled fixture rules, incomplete-season behavior and competition-specific calendar differences are OPEN.  
**Acceptance evidence proposed:** lifecycle scenarios for new, active, completed and interrupted seasons after rules are approved.

### FR-05 — Competition and fixture integrity
A fixture must reference its competition, season and participants; a played match must retain its authoritative match result and relevant event/statistics references.

**Status:** PROPOSED REQUIREMENT / DEPENDENCY on Session 02 and Session 03.  
**Open:** fixture generation, rescheduling, tie-breaks, table calculation, knockout brackets, aggregate ties, extra time, penalties, abandoned matches and result correction.  
**Acceptance evidence proposed:** referential integrity and deterministic schedule/result scenarios once competition rules are approved.

### FR-06 — Squad and registration
The system must distinguish a club's squad membership from a player's eligibility/registration in a specific competition and season.

**Status:** PROPOSED REQUIREMENT.  
**Open:** squad size, registration windows, homegrown rules, age limits, loan rules, roster lock dates, national-team selection and eligibility exceptions. Do not infer rules from real-world competitions without selecting and documenting the target ruleset.

### FR-07 — Transfers and player movement
Player movement between clubs must be represented as historical, time-bounded records. It must not change Player identity or rewrite prior season profiles and match history.

**Status:** PROPOSED REQUIREMENT.  
**Open:** transfer windows, permanent/loan/free transfer, contract negotiation, fees, wages, clauses, medicals, registration timing, AI negotiation, user approval flow and transfer-market simulation. No economy or contract model is approved by this draft.

### FR-08 — Injury, suspension and availability
Availability must be modeled as time-scoped state/history, separate from PlayerSeasonProfile baseline ability and separate from InjuryRiskProfile prediction.

**Basis:** DOC-004 distinction between MatchState, InjuryRiskProfile and seasonal baseline; match rules work in Session 03.  
**Open:** injury event model, diagnosis, duration estimation, recovery, training impact, suspension accumulation/carry-over, appeal and competition-specific rules.  
**Acceptance evidence proposed:** player unavailable only during the valid interval; history remains after recovery; prediction is not treated as an actual injury.

### FR-09 — Manager appointment and tenure
A manager's appointment/departure creates or closes a ManagerTenure. A return to the same club creates a new tenure. A season/tenure-specific ManagerSeasonProfile is preserved.

**Basis:** approved DOC-004 and DEC-005.  
**Open:** appointment, dismissal, resignation, interim manager, contract duration, job offers, national-team appointments and simultaneous roles.

### FR-10 — Tactical profile continuity
ManagerSeasonProfile describes organization for the relevant season/tenure, including formation preferences, build-up, pressing, defensive block, transition and team organization. It is not a direct player-stat boost.

**Basis:** DEC-005; DOC-002 and DOC-004.  
**Dependency:** Session 03 for tactical behavior semantics; Session 02 for contract ownership/versioning.  
**Acceptance evidence proposed:** profile version and match initialization evidence show which manager profile governed a match; runtime behavior validation remains outside this draft.

### FR-11 — Match and career history
Completed matches, competition outcomes, club affiliations, transfers and manager tenures must remain queryable as historical records and must not be silently rewritten by later season changes.

**Status:** PROPOSED REQUIREMENT.  
**Open:** statistics catalog, record correction policy, generated history versus user-played history, historical data provenance and retention policy.

### FR-12 — Versioned save and migration
Save data must carry a schema/version identity and support controlled migration when the data model changes. Migration must preserve stable IDs, historical records and slot isolation; failure must not silently corrupt the prior save.

**Basis:** approved offline-first and versioned-save architecture principles.  
**Dependency:** Session 02 to define save boundaries, versioning and migration contracts.  
**Acceptance evidence proposed:** migration fixtures from each supported prior version, rollback/recovery scenario and post-migration integrity checks. No physical format/DB choice is made here.

### FR-13 — Career event auditability
Material career transitions (season start/completion, transfer, registration, injury/suspension, manager appointment/departure) should be represented by auditable events or records with effective time and source.

**Status:** PROPOSED REQUIREMENT.  
**Dependency:** Session 02 event/idempotency contracts; Session 04 provenance where external facts are imported.  
**Open:** event sourcing versus state-plus-history model; no architecture choice is made.

## 6. Cross-session dependency requests

| Requester | Provider | Exact input needed | Why | Status / safe interim |
|---|---|---|---|---|
| 01 | 02 | SaveProfile ownership, CareerContext boundary, season/competition/fixture/squad/registration contracts, versioning/migration and event conventions | Prevent conflicting entity ownership and save design | PROPOSED; continue logical requirements, no physical schema |
| 01 | 03 | Match initialization/result contract; authoritative match/clock/events; injury/suspension/foul/card/restart semantics affecting availability and fixtures | Connect career schedule/history to match simulation and rules | PROPOSED; do not define referee rules independently |
| 01 | 05 | Player/Manager identity and seasonal profile references; identity merge/split and historical immutability; ManagerTenure/Profile ownership | Preserve player/manager history and card/data separation | PROPOSED; use approved conceptual entities only |
| 01 | 04 | Provenance/validation contract for imported club, competition, season, roster and transfer facts | Ensure imported career facts are traceable and rights-aware | PROPOSED; unknown facts/rights remain unknown |
| 01 | 07 | No dependency for requirements drafting; future presentation may consume career state | Avoid tying Career requirements to Unreal technical HOLD | NON-BLOCKING; no local work requested |

## 7. Open decision register

The following are not decided by this draft:

1. Career mode structure: one save slot can contain one career or multiple careers; relationship between CareerContext and SaveProfile.
2. Whether Player Career and Manager Career share one calendar/competition simulation or use separate progression rules.
3. Target competition set, ruleset versions and whether fictional competitions/clubs are supported.
4. Season calendar semantics, rollover, scheduling and rescheduling.
5. Squad size, registration windows, age/homegrown/foreign-player limits and loan eligibility.
6. Transfer system scope: real-world roster updates versus simulated transfer market; permanent/loan/free transfer; contract, wages, fees and negotiations.
7. Injury and suspension rules, duration/recovery, disciplinary carry-over and competition-specific rules.
8. Manager appointment/dismissal/resignation/interim/job offers and contract rules.
9. Career objectives, progression, reputation, rewards and failure conditions.
10. Statistics/history catalog and correction/rollback policy.
11. Save backup/restore UX, autosave cadence, recovery slots and corruption handling.
12. Time simulation granularity and user control over calendar advancement.
13. Interaction with MyClub, Exhibition, Tournament and Training modes; DEC-029 priority must remain unchanged absent owner approval.
14. Whether generated career data uses fictional entities, verified real-world facts or a configurable mixture; data rights remain a separate gate.

No numeric limits, financial values, progression rates or real-world league rules are assumed.

## 8. Risk register

| Risk | Impact | Mitigation / evidence required |
|---|---|---|
| Career creates duplicate Player/Manager identities | Broken history, cards and statistics | Stable opaque IDs; crosswalk and merge/split audit with Session 05 |
| Season rollover mutates historical profile | Loss of historical fidelity | Immutable/versioned season profiles; migration and lifecycle tests |
| Squad membership conflated with registration | Invalid competition eligibility | Separate roster and competition registration contracts |
| Match result independently authored by Career | Conflicting score/history | Simulation remains authoritative; Session 03 result contract |
| Injury risk confused with actual injury | Incorrect player availability | Separate predictive InjuryRiskProfile from actual time-scoped availability |
| Transfers overwrite historical club association | Broken career history | Time-bounded transfer/registration records |
| Save migration loses or duplicates progression | Data loss/exploit | Versioned migrations, slot isolation, backup/restore and idempotency tests |
| Real-world roster/competition data lacks rights/provenance | Legal and data-quality exposure | Session 04 provenance and rights verification |
| Prematurely selecting physical schema/financial model | Rework and unauthorized decisions | Keep this draft logical; escalate owner-reserved choices |

## 9. Proposed acceptance matrix

| ID | Scenario | Expected evidence | Status |
|---|---|---|---|
| CM-AT-01 | Offline create/save/resume | Save/load test log and stable slot identity | PROPOSED |
| CM-AT-02 | Two independent save slots | Isolation test; no cross-slot inventory/progression | PROPOSED |
| CM-AT-03 | Player changes club and season | Stable Player ID; preserved profile and match history | PROPOSED |
| CM-AT-04 | Manager leaves and later returns to same club | Two distinct ManagerTenure records; history retained | PROPOSED |
| CM-AT-05 | Season completes and next season begins | Prior season retained; new season identity/profile | PROPOSED |
| CM-AT-06 | Player transfer and registration change | Time-bounded movement; eligibility evaluated separately | PROPOSED |
| CM-AT-07 | Injury then recovery | Actual availability interval retained; risk prediction separate | PROPOSED |
| CM-AT-08 | Suspension across fixtures | Rule-based unavailable interval and audit trail | PROPOSED |
| CM-AT-09 | Match result enters career history | Exact authoritative result reference from Simulation | PROPOSED |
| CM-AT-10 | Save schema migration | IDs/history/slot isolation preserved; failure recoverable | PROPOSED |
| CM-AT-11 | Imported roster fact corrected | Provenance, source version and correction history retained | PROPOSED |

These are proposed acceptance scenarios, not executed tests or acceptance claims.

## 10. Next actions

1. Session 01 reviews this draft against specialist reports as they arrive and updates dependency/decision registers.
2. Session 02 provides early contract map; Session 01 reconciles CareerContext, SaveProfile, Season, Competition, Fixture, Squad and Registration boundaries.
3. Session 03 defines authoritative match result and relevant rules/availability event semantics.
4. Session 05 confirms identity/profile/tenure references and historical immutability.
5. Session 04 provides source provenance and rights/validation requirements for imported career facts.
6. Session 01 converts only stable, reconciled requirements into a proposed owner-review package. Owner approval is required for new product rules and any change to locked decisions.

**Current disposition:** requirements draft created for review. No implementation authorized; no Career Mode feature is claimed implemented or tested.
