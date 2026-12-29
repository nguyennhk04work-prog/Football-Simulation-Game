# DOC-125 — Premier League 2026/27 First-Team Squad Candidate Pilot

- Date: 2026-12-24
- Version: 1.0.0
- Status: **SOURCE-DERIVED CANDIDATE INTAKE — NOT CANONICAL / NOT ELIGIBILITY APPROVED**
- Scope: Arsenal first-team squad section only; not a complete Premier League player dataset.
- Source: https://www.premierleague.com/en/news/4706139
- Source publication date: 2026-09-03
- Retrieval timestamp: 2026-12-24T14:03:08Z
- Related: DOC-120, DOC-121, DOC-122, DOC-123, DOC-124.

## 1. Source claim and boundaries

The Premier League source says that after the summer 2026 transfer window, each club submitted a squad list, and it separately presents first-team squad lists and registered Under-21 players. It identifies the Arsenal first-team squad section and marks home-grown players with an asterisk.

The source article is a dated league publication, not a live registration database. It does not provide a stable player identifier in the displayed list or individual registration start/end dates. Its squad-list presence must not be interpreted as match appearance, current availability on 2026-12-24, contract validity, season-long eligibility, tactical role, or card eligibility.

## 2. Pilot extraction

- Captured all 22 player-name entries displayed in the Arsenal first-team squad section (page lines 124–145).
- Preserved exact source display strings, including diacritics and home-grown asterisks.
- Recorded one source record ID, source URL, publication date, retrieval timestamp, and per-row source locator.
- Set source-native category to `first_team_squad` and record kind to `official_league_submitted_squad_list`.
- Left source snapshot date blank because the publication date is not independently asserted as an exact player-registration snapshot date.
- Left registration start/end blank and registration status `not_established`.
- Left canonical Player ID and Club ID blank.
- All rows remain `SOURCE_CANDIDATE_NOT_CANONICAL`.

## 3. What this pilot does not establish

The 22 rows are not 22 verified canonical people, and they are not approved card candidates. No identity crosswalk, legal registration determination, match-appearance claim, attributes, DNA, OVR, traits, manager linkage, or image rights/source selection has been created from this intake.

The asterisk is retained as source notation only; it is not converted into a new eligibility rule or gameplay property.

## 4. Next verification

1. Compare each source display string with an independent official Arsenal player profile or another authoritative league/club record.
2. Preserve official person IDs and alias/transliteration evidence where available.
3. Resolve duplicates, name variants and club association claim-by-claim.
4. Review U21 section separately; do not combine it with first-team squad entries.
5. Expand to the remaining 19 PL clubs only after the pilot's capture and review process is accepted.
6. Apply the same source-quality review before extraction in each other league.

## 5. Explicit non-effects

This pilot changes no OVR formula, attribute measurement, DNA taxonomy, traits, simulation, physics, gameplay, season-family release policy, or artwork generation. It does not satisfy the data-completion gate, authorize the ten real-player preview batch, or authorize mass image optimization.
