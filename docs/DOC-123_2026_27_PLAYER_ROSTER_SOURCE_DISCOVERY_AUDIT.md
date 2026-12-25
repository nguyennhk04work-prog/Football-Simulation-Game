# DOC-123 — 2026/27 Player Roster Source Discovery Audit

- Date: 2026-12-24
- Version: 1.0.0
- Status: **SOURCE DISCOVERY PARTIAL — NO BULK PLAYER INGESTION APPROVED**
- Authority: DOC-119, DOC-120, DOC-121, DOC-122; DEC-024/025.
- Scope: source discovery only for the five approved domestic leagues.

## 1. Findings

| League | Source discovery result | Current limitation |
|---|---|---|
| Premier League | Official league squad-list article, published 2026-09-03: https://www.premierleague.com/en/news/4706139 | First-team and U21 sections must remain separate. No player rows extracted yet. Squad-list presence is not a registration interval or appearance. |
| LALIGA | Official club squad pages, e.g. https://www.laliga.com/en-GB/clubs/real-betis/squad | Dynamic club-by-club pages; capture all in-scope clubs and preserve retrieval timestamp. A sample page is not league-wide completeness. |
| Bundesliga | DFB Data Center season-specific team squad pages, e.g. https://datencenter.dfb.de/en/competitions/bundesliga/seasons/2026-2027/teams/bayern-munich | Capture all 18 teams. Page separates trainer/interim coach and player-position groups, but youth/first-team eligibility must not be inferred from age alone. |
| Serie A | Official Lega Serie A club squad pages, e.g. https://en.legaseriea.it/team/ROMA/squad; the Roma page lists players grouped by goalkeeper/defender/midfielder/forward, with display names, shirt numbers and nationality. | A repeatable club-specific squad page family is now identified. Capture all 20 clubs, preserve page retrieval timestamps and category labels, and reconcile names/club membership. The separate player-statistics endpoint still returns “NO DATA AVAILABLE”; this does not invalidate the club squad pages. |
| Ligue 1 | Official AS Monaco 2026/27 team-photo PDF: https://www.asmonaco.com/media/2026/12/photo-officielle-as-monaco-26-27.pdf | Club-specific evidence only. Ligue1 squad-overview landing page https://ligue1.com/en/articles/squads-overview did not expose player-level roster content in retrieved page text. League-wide player source discovery remains incomplete. |

## 2. Provenance fields corrected

The player intake CSV now includes:
- `source_published_date`: publication date supplied by source, if available;
- `source_retrieved_at`: actual retrieval timestamp, stored in ISO 8601 UTC;
- `source_snapshot_as_of`: source's explicit snapshot/effective date, only when stated;
- `source_record_kind`: e.g. league squad list, club squad page, match report, statistics endpoint;
- `squad_category`: source's own category (e.g. first team, U21, matchday squad, bench);
- `eligibility_basis`: exact basis established by the source; do not infer.

These are distinct fields. Retrieval time must not be copied into publication date or snapshot date. If a source does not publish a date, leave it blank and explain in review notes.

## 3. Intake constraints

1. Do not bulk-ingest player names from search snippets. Open and capture the source record itself.
2. For dynamic pages, save retrieval timestamp and a stable source locator; preserve a source snapshot/archive where permitted.
3. Keep first-team, U21, academy, loaned-out, loaned-in, matchday squad, starting XI and bench categories distinct.
4. Do not infer legal registration, contract validity, eligibility, availability, minutes or tactical role from squad page membership.
5. Match reports are valid evidence for the named match's lineup/bench and date only.
6. A player can have multiple club registration intervals in one season; do not duplicate canonical identity.
7. Canonical IDs remain blank until source identity reconciliation and human review.

## 4. Readiness decision

- PL, LALIGA and Bundesliga: league/club roster source families identified; bulk extraction and completeness audit remain outstanding.
- Serie A: official player statistics source is currently unavailable in the retrieved page; match-report evidence is partial. A stable roster source is still required.
- Ligue 1: club-specific evidence found, but league-wide roster source is still required.
- No player records were ingested by this audit.
- No player registration, appearance, OVR, DNA, card eligibility or image generation is approved by source discovery alone.

## 5. Next required work

1. Freeze the approved snapshot cut-off and eligibility rule under DOC-120 before bulk population.
2. Enumerate the 20/20/18/20/18 in-scope clubs from the approved club participation register.
3. Capture official roster records for each club and reconcile source coverage.
4. Use match reports/appearance providers as a separate evidence stream, not as a substitute for registration.
5. Capture all 20 Serie A club squad pages and all 18 Ligue 1 first-team squad pages; reconcile Data Zone's 378 statistical player records as a separate appearance/statistics evidence stream.
6. Run duplicate, source freshness, identity crosswalk and completeness reviews before profile creation.
