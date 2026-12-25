# DOC-122 — Player Registration and Manager Tenure Intake Contract

- Date: 2026-12-24
- Version: 1.0.0
- Status: **CANDIDATE INTAKE CONTRACT — ELIGIBILITY AND TEMPORAL POLICY OPEN**
- Authority: DOC-119, DOC-120, DOC-121; DEC-024/025.
- Purpose: standardize source-backed personnel intake while preserving unresolved identity, date and eligibility decisions.

## 1. Current source-backed personnel candidates

### Manager candidates

`data/season_scope/manager_tenure_candidates_2026_27.csv` contains 40 manager/club candidate pairs:
- Premier League: 20, from the official Premier League manager overview published 5 August 2026.
- Serie A: 20, from the official Lega Serie A manager overview published 3 July 2026.

These are **source-date candidates**, not proof that the same manager remains in post at the current snapshot. The official pages may describe a pre-season line-up and subsequent changes may have occurred. Every row preserves the article publication date and source locator. Exact appointment dates are populated only where the cited source gives a date; month-only or unresolved dates remain as such. Some dates quoted from embedded club social posts are provisional appointment evidence and require direct club confirmation.

No manager or club canonical IDs are assigned.

### Player registration candidates

`data/season_scope/player_registration_candidates_2026_27.csv` is an empty, header-only intake file by design. Its columns now distinguish source publication date, actual retrieval timestamp, source snapshot date, record kind, squad category and eligibility basis. `player_source_coverage_2026_27.csv` records that:
- Premier League has an official post-window squad-list source published 3 September 2026, but player rows have not yet been ingested.
- LALIGA and Bundesliga official club/season squad source families have now been identified, but no bulk extraction is committed. Serie A official club squad pages are now identified (example: Lega Serie A Roma squad page); all 20 club pages still need capture. Its separate player-statistics endpoint currently reports no data. Ligue 1 official Data Zone reports 378 players in a statistical view and official first-team pages are identified for Marseille and Monaco; all 18 club pages still need capture, and statistical coverage is not a complete registration roster. See DOC-123.

The Premier League article distinguishes submitted first-team squad lists from additional eligible U21 players. Those categories must remain separate in ingestion; a squad-list appearance is not automatically equivalent to a match appearance or a fully resolved legal registration interval.

## 2. Required player registration fields

Each row must preserve:
- source league and season;
- exact club and player display names from the source;
- source record ID, URL, publication date, actual ISO 8601 UTC retrieval timestamp and exact locator;
- source snapshot/effective date only when explicitly stated by the source;
- source record kind (league squad list, club squad page, match report, statistics endpoint, etc.);
- source's own registration/squad category and separately recorded eligibility basis;
- registration interval start/end only when evidenced;
- candidate-only status;
- unresolved canonical player/club IDs and reviewer notes.

Do not convert a list publication date into a registration start date. Do not infer contract validity, squad eligibility, match availability or appearance from a name on a roster page.

## 3. Required manager tenure fields

Each row must preserve:
- league, season and source club display name;
- manager display name and source record ID;
- source URL, publication date and exact locator;
- tenure start/end at the precision explicitly stated by the source;
- caretaker/interim/permanent status when stated;
- candidate-only status and unresolved crosswalk/review notes.

Do not turn “summer”, “June” or “after the previous season” into an exact day. Do not infer an end date from a later article without a source explicitly establishing the departure or replacement.

## 4. Evidence and identity policy

- One source row is a candidate fact, not a canonical identity.
- A manager can have multiple club tenures; keep one person identity with separate tenure records.
- A player can have multiple club registrations within a season; preserve one person identity and separate time-bounded registration records.
- Loan, permanent transfer, youth registration and first-team squad eligibility are distinct source categories.
- Names are not identity keys. Use official/provider identifiers and human-reviewed crosswalks.
- Conflicting sources or ambiguous transliteration/name matches are quarantined.
- The source record must distinguish page publication date from actual retrieval timestamp.

## 5. Validation tooling

`tools/card_seasons/validate_personnel_candidate_intake.py` validates manager and player candidate CSV structure, source provenance, duplicate candidates, candidate-only status and blank canonical IDs.

Run:
```bash
python tools/card_seasons/validate_personnel_candidate_intake.py --managers data/season_scope/manager_tenure_candidates_2026_27.csv --players data/season_scope/player_registration_candidates_2026_27.csv
```

The validator is structural. It does not prove that a manager is still in post, that a player is eligible, or that a date is factually correct. Domain review and independent source verification remain mandatory.

## 6. Completion blockers

Before personnel data can be approved:
1. resolve current manager status at a declared UTC cut-off;
2. capture official appointment and departure evidence for every tenure;
3. establish the roster eligibility rule and snapshot cut-off;
4. capture official player roster/registration records for all five leagues;
5. separate senior squad, U21, loaned-out, loaned-in, academy and registration states;
6. establish transfer interval handling and reconcile conflicting dates;
7. map all players/managers/clubs to canonical IDs with reviewed crosswalks;
8. capture match lineups/appearances separately from roster status.

No OVR, DNA score, player/manager tactical rating, gameplay binding, card eligibility or image-generation authorization is created by this intake contract.


## 7. Source discovery follow-up

DOC-123 records the current official source discovery audit for all five leagues. Discovery is not equivalent to complete capture: no player rows have been ingested, and the roster cut-off and eligibility rule remain unresolved.\n\n## 8. CI verification

Card Seasons Artwork Validation run #406 (`51574334677`) completed **SUCCESS** on commit `e6cbab081ef5e1653abd4f9aa13abbfce8dae203`.
- Player/manager personnel candidate intake validator: SUCCESS.
- Club candidate intake validator: SUCCESS.
- Season identity schema and cross-record validators: SUCCESS.
- Full unit test discovery: **84 tests passed**.

This confirms the checked-in intake files are structurally consistent. It does not independently verify current incumbency, roster eligibility, actual registration intervals or the correctness of source claims.
