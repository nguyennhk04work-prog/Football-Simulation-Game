# DOC-121 — Official Source Register: Initial 2026/27 League Tranche

- Date: 2026-12-24
- Version: 1.0.0
- Status: **SOURCE DISCOVERY REGISTER — NOT A VERIFIED DATASET**
- Authority: DEC-024 / DEC-025; DOC-119; DOC-120.
- Retrieval snapshot date: 2026-12-24 (UTC timestamp to be added by ingestion tooling).
- Purpose: identify official starting points for competition/club discovery and define what each source can and cannot prove.

## 1. Source register

| Source ID | Competition | Publisher | Official source URL | Observed page scope | Permitted initial use | Not sufficient to prove |
|---|---|---|---|---|---|---|
| SRC-PL-CLUBS-202627 | Premier League 2026/27 | Premier League | https://www.premierleague.com/en/clubs | Official clubs index filtered to 2026/27 | Discover current league club records; follow official club links | Player registrations, full roster eligibility, appearances, player ratings or manager tactical identity |
| SRC-PL-START-202627 | Premier League 2026/27 | Premier League | https://www.premierleague.com/en/news/4673099/the-202627-premier-league-season-officially-starts/ | Official announcement confirming 2026/27 membership transition and promoted clubs | Corroborate league membership and season-start context | Individual player eligibility or season performance |
| SRC-LALIGA-CLUBS-202627 | LALIGA EA SPORTS 2026/27 | LALIGA | https://www.laliga.com/en-US/laliga-easports/clubs | Official 2026/27 teams page | Discover league club identities and official club-detail links | Player registration/appearance or tactical claims |
| SRC-BL-CLUBS-202627 | Bundesliga 2026/27 | Bundesliga | https://www.bundesliga.com/en/bundesliga/clubs | Official clubs page labelled 2026–2027 | Discover candidate club identities; cross-check against official competition rules and standings | Final eligibility where page/list conflicts with competition regulations; player registrations or performance |
| SRC-SA-CALENDAR-202627 | Serie A 2026/27 | Lega Serie A | https://images.legaseriea.it/image/private/fl_attachment/prd/blpfycdm1ozusg4otblb.pdf | Official 2026/27 calendar PDF; the opening-round fixtures and participant-logo panel identify the 20 league clubs | Discover the 20 participating clubs and official season calendar; preserve PDF page/line evidence | Player registration, individual appearances/ratings or tactical identity |
| SRC-SA-CLUB-STATS-202627 | Serie A 2026/27 | Lega Serie A | https://www.legaseriea.it/serie-a/statistiche/clubs | Official club statistics page; on direct retrieval the selected season returned “NO DATA AVAILABLE” | Discovery only; retry later and capture timestamp if statistics become available | No 2026/27 statistics can be claimed from the current page response |
| SRC-L1-STANDINGS-202627 | Ligue 1 2026/27 | Ligue 1 official site | https://ligue1.com/en/competitions/ligue1mcdonalds/standings?season=2026 | Official standings route labelled Season 26/27; direct retrieval returned “No data...” | Record the official endpoint and its current unavailable state; retry on a later snapshot | No club participation, standings or player data can be claimed from the current response |
| SRC-PL-SQUAD-LISTS-202627 | Premier League 2026/27 | Premier League | https://www.premierleague.com/en/news/4706139 | Official article published 3 Sep 2026; submitted first-team squad lists plus separately listed U21 players after summer transfer window | Player roster candidate discovery; preserve first-team vs U21 categories and source locators | Current registration as of 24 Dec 2026, exact registration intervals, appearances, minutes or tactical role |
| SRC-PL-MANAGERS-202627 | Premier League 2026/27 | Premier League | https://www.premierleague.com/en/news/4679012/who-are-the-premier-league-managers-for-202627 | Official 2026/27 manager overview published 5 Aug 2026; states all 20 managers were in place | Manager/club source-date candidate discovery and career context | Whether each remains in post at later snapshot; exact appointment day where not stated |
| SRC-SA-MANAGERS-202627 | Serie A 2026/27 | Lega Serie A | https://www.legaseriea.it/serie-a/news/gli-allenatori-della-serie-a-enilive-2026-27 | Official manager overview published 3 Jul 2026; describes the 20-coach line-up and named appointments/continuations | Manager/club source-date candidate discovery | Whether each remains in post at later snapshot; exact tenure dates where not stated |
| SRC-SA-CLUB-SQUADS-202627 | Serie A 2026/27 | Lega Serie A | https://en.legaseriea.it/team/ROMA/squad | Official club-specific squad page; inspected Roma page groups players by goalkeeper/defender/midfielder/forward and displays names, shirt numbers and nationality | Player roster candidate discovery; capture all 20 clubs with retrieval timestamps and exact locators | Complete league-wide capture until all clubs reconciled; registration intervals, contract status, appearance/minutes or tactical role |
| SRC-L1-DATAZONE-PLAYER-STATS-202627 | Ligue 1 2026/27 | Ligue 1 / LFP Media | https://ligue1.com/en/data-zone/ligue1mcdonalds/season-stats/players/expectedGoals | Official Data Zone player-statistics view labelled Season 26/27; indexed view reports 378 players | Statistical/appearance candidate discovery and cross-checking; retain metric definition and season filter | Complete legal registration roster, players without qualifying statistics, registration intervals or first-team eligibility |
| SRC-L1-CLUB-SQUADS-202627 | Ligue 1 2026/27 | Official clubs (AS Monaco, Olympique de Marseille) | https://www.asmonaco.com/en/pros/players ; https://www.om.fr/en/team/men | Official club first-team squad pages inspected for Monaco and Marseille | Club-specific first-team roster candidates; capture remaining 16 clubs and preserve page timestamps | League-wide completeness, legal registration intervals or players outside published first-team page |

## 2. Retrieval observations and caution flags

The pages were discoverable and labelled for 2026/27 on the retrieval snapshot date. Direct page inspection confirmed usable club listings for Premier League, LALIGA and Bundesliga; the official Serie A calendar PDF contains the 20-club participant panel and fixtures. In contrast, the Serie A statistics endpoint and Ligue 1 26/27 standings endpoint returned explicit no-data states when opened. Their search-index snippets must not override the direct page response. Dynamic pages may change on later fetches. Ingestion must preserve:
- exact retrieval timestamp in UTC;
- page title, publisher and URL;
- raw response/archive or permitted snapshot hash;
- season selector/query parameters;
- extraction method and version;
- exact extracted claim and source locator;
- reviewer and confidence.

Do not store a search-result snippet as the source evidence. The ingestion process must open the official page and capture the relevant content/locator or use an official downloadable record.

Potential caution flags:
- The Bundesliga club page should be cross-checked against official competition rules/standings before declaring the complete club participation set.
- The Ligue 1 standings route currently returns no data for season 26/27; do not extract clubs from generic footer/logo lists. The official Data Zone player-statistics view reports 378 players, but this is not a complete registration roster.
- The Serie A player-statistics endpoint currently returns no data; however, official club-specific squad pages are available (e.g. Roma). Capture the full 20-club page set rather than treating the statistics endpoint as the only player source.
- Dynamic club/statistics pages may show current state, not an immutable season snapshot.
- A league-level club page does not automatically authorize scraping or bulk reuse of player images, badges, logos or other protected media.

## 3. Evidence classification

- **Competition identity / publisher:** official publisher page is primary evidence.
- **Season label:** official page label is primary evidence; actual dates still need an official calendar source.
- **Club participation:** official league competition membership/standings/official regulations are primary evidence; record the precise claim and effective date.
- **Player identity / registration:** requires official club, league or federation roster/registration evidence at a defined date or interval.
- **Appearances / minutes / events:** requires official match records or a reputable statistical provider with metric definitions.
- **Position / role / tactical behavior:** roster position may be a sourced label; tactical role requires representative match evidence and analyst review.
- **Manager identity / tenure:** official club appointment/exit announcements and dated match records.
- **DNA/attribute claims:** must follow the separate AUD-002 and profile evidence gates; a league table or player bio cannot establish an ability score.

## 4. Next source acquisition steps

1. Capture official season calendars and regulations for each league.
2. Resolve club participation from official 2026/27 season records; preserve source-specific IDs and aliases. Current direct evidence is available for PL, LALIGA, Bundesliga and Serie A; Ligue 1 is an explicit source gap.
3. Capture official club roster/registration pages for all 20 Serie A and 18 Ligue 1 clubs, plus the already identified PL/LALIGA/Bundesliga source families; preserve date intervals only where explicitly evidenced.
4. Capture official match reports/lineups and reputable statistical-provider coverage for appearances and minutes.
5. Capture official manager appointment/exit announcements and representative match samples.
6. Record source coverage gaps and access/usage terms. If official sources do not expose historical/structured data, do not infer it; identify a reputable or licensed provider and document its terms.
7. Run cross-source conflict checks before canonical ID assignment.

## 5. Explicit non-approval

This register does not:
- create canonical competition, club, player or manager IDs;
- establish complete club or player population counts;
- approve a roster eligibility rule or data cut-off timestamp;
- approve numerical ratings, DNA mappings, OVR, traits or gameplay effects;
- approve any card family or release;
- authorize image collection, mass scraping or mass artwork generation.

The official URLs are discovery and provenance anchors. Only claim-level captured evidence and review can move a record from candidate to verified.


## 6. First candidate extraction snapshot

A first source-display-name extraction has been committed to:
- `data/season_scope/club_candidates_2026_27.csv`
- `data/season_scope/source_coverage_2026_27.csv`

Current counts:
| Competition | Candidate club rows | State |
|---|---:|---|
| Premier League | 20 | Extracted from official PL 2026/27 article |
| LALIGA EA SPORTS | 20 | Extracted from official 2026/27 clubs page |
| Bundesliga | 18 | Extracted from official 2026–2027 clubs page |
| Serie A Enilive | 20 | Extracted from official 2026/27 calendar PDF participant panel |
| Ligue 1 | 0 | Official season standings endpoint returned no data on direct retrieval |
| **Total** | **78** | **Source candidates only; not canonical club records** |

All 78 rows deliberately leave `canonical_club_id` blank and carry `SOURCE_CANDIDATE_NOT_CANONICAL`. Exact source display names are preserved; alias normalization, canonical ID crosswalk, temporal participation review and human approval remain outstanding.

A structural intake validator is implemented at `tools/card_seasons/validate_club_candidate_intake.py`, with tests at `tools/card_seasons/tests/test_club_candidate_intake.py`. The Card Seasons workflow now validates candidate/coverage reconciliation on push and pull request when the relevant paths change. A successful CI run is still required before calling this guard verified.


## 7. CI validation result

GitHub Actions Card Seasons Artwork Validation run #390 (`51573467669`) completed **SUCCESS** on commit `ec792b0c802c25df3af919233058ad23d82bd704`.
- Candidate intake validator step: SUCCESS.
- Season identity schema validation: SUCCESS.
- Cross-record season identity fixture validation: SUCCESS.
- Full Card Seasons unit test discovery: **79 tests passed**.
- The five new intake tests are included in that test discovery.

This verifies structural consistency and safe candidate-only status for the checked-in CSV. It does not independently verify the underlying club membership claims, canonical identities, player/manager rosters or any sporting data.


The follow-up runs on the corrected PL source-record mapping also completed SUCCESS:
- Card Seasons run #392 (`51573598170`) — SUCCESS.
- Card Seasons run #393 (`51573602039`) — SUCCESS.
- Both ran on final candidate-intake commit `402ea23cf4ff0ca397a65bbb5578fbc7eddbd139`.

The final tested head therefore has passing intake validation and full Card Seasons tests. The earlier 79/79 test count remains the full unit-test result from run #390; runs #392/#393 reconfirmed the final corrected source ID mapping.


## 8. Personnel source extraction snapshot

- Premier League manager overview: 20 manager/club candidate pairs from the official 5 August 2026 article.
- Serie A manager overview: 20 manager/club candidate pairs from the official 3 July 2026 article.
- Total manager candidate pairs committed: 40.
- Premier League official squad-list article: identified as a source, published 3 September 2026, but player rows have not yet been ingested.
- LALIGA, Bundesliga, Serie A and Ligue 1 player registration sources remain open discovery tasks.

The 40 manager rows are source-date snapshots only. They are not asserted to be the current incumbents on 24 December 2026. Exact tenure dates are retained only where the source states them; all month-only/unknown dates remain unresolved.
