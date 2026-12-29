# DOC-120 — Initial Season Data Scope Register v1

- Date: 2026-12-24
- Version: 1.0.0
- Status: **IMPLEMENTATION SCOPE DRAFT — DEC-024/025 AUTHORITY PRESERVED; ELIGIBILITY DETAILS OPEN**
- Authority: QLDA-002 decisions DEC-024 and DEC-025; DOC-011; DOC-015; DOC-119.
- Parent: `docs/card_seasons/SEASON_DATA_COMPLETION_MASTER_PLAN_V1.md`
- Purpose: turn the approved first tranche into an auditable data-ingestion boundary without inventing canonical records or silently expanding scope.

## 1. Approved first tranche

DEC-024 prioritizes source verification for the 2026/27 seasons of these five domestic leagues:

| Competition display name | Season label | Scope status | Data required |
|---|---|---|---|
| Premier League | 2026/27 | In approved first tranche | Official competition/season record, participating clubs, registered/eligible players, match/appearance evidence as available |
| La Liga | 2026/27 | In approved first tranche | Same |
| Bundesliga | 2026/27 | In approved first tranche | Same |
| Serie A | 2026/27 | In approved first tranche | Same |
| Ligue 1 | 2026/27 | In approved first tranche | Same |

DEC-025 establishes SS 26/27 as the initial card-system season. It does not approve the SS family release policy, individual Card Variants, or any player's eligibility/OVR.

## 2. What this scope includes

### 2.1 Competition and club layer
- One canonical season record for each of the five named league seasons, with actual official start/end dates and governing-body/source references.
- Competition edition records and participation records for clubs.
- Club identity, official name, aliases, country, active period and source-backed identity crosswalks.
- Club participation changes (promotion/relegation, withdrawal, sanctions or replacement) recorded with effective dates and source evidence.

### 2.2 Player layer
- Canonical player identity records for players evidenced as eligible in the five competitions during the 2026/27 season.
- Registration/roster intervals, club association and transfer history as separate time-bounded facts.
- Match appearances and role/position evidence only where supported by authoritative or reputable sources.
- A player appearing for multiple clubs in the season remains one Player identity with separately evidenced club intervals. Do not duplicate Player IDs to represent transfers.
- A Player Season Profile may require segmentation by club/competition context if the role or evidence materially changes. The segmentation policy must be recorded before profile approval.

### 2.3 Manager layer
- Candidate manager identity and tenure records for the head coaches/managers of the in-scope clubs, with appointment/exit dates and official club evidence where available.
- Manager Season Profiles remain separate from Player Season Profiles and require tactical match evidence, strengths, vulnerabilities and reviewer approval.
- This linked manager candidate population is an implementation dependency for the already-approved manager-card system (DEC-003..005); it does not approve any manager family code or manager-card release.

## 3. Explicit exclusions from tranche 1

Unless a separate approved decision expands scope, do not silently include:
- domestic cups, continental club competitions, super cups or international club tournaments;
- national-team tournaments, qualifiers or international friendlies;
- leagues outside the five named competitions;
- lower divisions, reserve/youth competitions or women's competitions;
- historical seasons before 2026/27;
- career-phase or multi-season composite profiles;
- managers not linked to an in-scope club tenure.

An in-scope player's separately evidenced national-team or cup performance may be retained as a source note, but it must not be folded into the five-league domestic season profile without an approved scope rule.

## 4. Temporal and eligibility policy — unresolved implementation fields

The following must be recorded in the ingestion manifest before bulk population:
- `source_cutoff_at`: exact UTC timestamp defining the frozen data snapshot.
- `competition_edition_id`: canonical ID for each official league edition.
- `roster_eligibility_rule_id`: whether eligibility is based on registration, match appearance, official squad list or another approved criterion.
- `club_participation_rule_id`: handling of promotion, relegation, withdrawal and mid-season replacement.
- `transfer_interval_rule_id`: treatment of players registered by multiple clubs during one season.
- `position_role_vocabulary_version`: approved source for positions and tactical roles.
- `manager_eligibility_rule_id`: head coach/manager role definition, caretaker/interim treatment and tenure boundaries.
- `evidence_policy_version`: source hierarchy, confidence, reviewer and claim scope.

Do not fill these fields with implicit defaults. A missing rule must be reported as unresolved and block the affected records from approval.

## 5. Source policy

Preferred sources:
1. Official league and governing-body pages for competition edition, rules, fixtures, tables and participating clubs.
2. Official club websites and official league registration/roster records for player identity, squad status, manager appointments and transfers.
3. Reputable statistical providers for appearances, minutes, positions and event statistics, preserving each provider's definitions and source date.
4. Match footage and reputable tactical analysis for role/behavior claims; analyst interpretation must be marked as such.

Fan databases, social posts and search snippets are discovery leads only. They cannot be sole evidence for an approved identity, registration, season claim or tactical profile.

Every claim-level evidence record must satisfy DOC-118 and DOC-119 requirements. A source URI alone is not sufficient.

## 6. Canonical ID and crosswalk rules

- Canonical IDs are minted only through the repository's approved ID policy after source identity has been reconciled.
- Preserve provider/source IDs in namespaced crosswalk fields; never replace them with display names.
- Duplicate names do not imply duplicate identities; identical names do not authorize merges.
- Ambiguous identity, conflicting dates or conflicting club registration is quarantined for human review.
- A transfer changes time-bounded club affiliation, not the Player ID.
- Do not create Player Season Profiles until player, season, team/competition and evidence references resolve.

## 7. Data deliverables for tranche 1

The tranche is not complete until the repository contains:
1. five canonical 2026/27 competition-season records;
2. a versioned club catalog and participation crosswalk for all five leagues;
3. a versioned player identity catalog and time-bounded roster/registration crosswalk;
4. match/appearance evidence references for profile candidates;
5. a linked candidate manager/tenure catalog for in-scope clubs;
6. candidate Player Season Profiles with all unresolved claims explicit;
7. candidate Manager Season Profiles with tactical evidence and counter-context;
8. source/evidence catalog and source freshness report;
9. duplicate/conflict/unresolved-crosswalk report;
10. coverage report by league, club, player, manager, profile and claim.

This list defines required deliverables, not a fabricated target number of players or managers.

## 8. Stop conditions

- No invented roster, player, transfer, appearance, manager tenure or tactical claim.
- No automatic approval from a single weak source or from name matching.
- No numerical player ratings, OVR changes, trait triggers, runtime binding or gameplay modifiers.
- No release-family eligibility inferred from DEC-024/025.
- No image preview or mass artwork optimization before the complete tranche is reviewed and accepted.

## 9. Change control

Any expansion to additional leagues, cups, national teams, historical seasons, youth/reserve competitions or new population classes requires an explicit scope change with decision reference, evidence policy and coverage denominator. Preserve previous tranche snapshots and version every correction.
