# SS Year Mapping v1

- Date: 2026-12-24
- Status: **RULE TRANSCRIPTION + REGISTRY TEMPLATE**
- Authority: DOC-116 Universal Season Identity contract
- Scope: SS identifiers only; not a strength, rarity or progression scale.

## 1. Canonical rule
The numeric suffix is the ending year of the football season:
- SS06 = 2005–06
- SS07 = 2006–07
- SS08 = 2007–08
- SS09 = 2008–09

General mapping for ordinary two-calendar-year football seasons: SSYY maps to the season beginning in 20(YY-1) and ending in 20YY, within an explicitly configured era. Do not infer dates for leagues whose calendar differs. Store actual start/end dates and an explicit calendar_exception record.

## 2. Initial mapping register
| SS code | Football season label | Start year | End year | Mapping status |
|---|---|---:|---:|---|
| SS06 | 2005–06 | 2005 | 2006 | specified_by_DOC-116 |
| SS07 | 2006–07 | 2006 | 2007 | specified_by_DOC-116 |
| SS08 | 2007–08 | 2007 | 2008 | specified_by_DOC-116 |
| SS09 | 2008–09 | 2008 | 2009 | specified_by_DOC-116 |
| SS10 | 2009–10 | 2009 | 2010 | derived_from_canonical_rule |
| SS11 | 2010–11 | 2010 | 2011 | derived_from_canonical_rule |
| SS12 | 2011–12 | 2011 | 2012 | derived_from_canonical_rule |
| SS13 | 2012–13 | 2012 | 2013 | derived_from_canonical_rule |
| SS14 | 2013–14 | 2013 | 2014 | derived_from_canonical_rule |
| SS15 | 2014–15 | 2014 | 2015 | derived_from_canonical_rule |
| SS16 | 2015–16 | 2015 | 2016 | derived_from_canonical_rule |
| SS17 | 2016–17 | 2016 | 2017 | derived_from_canonical_rule |
| SS18 | 2017–18 | 2017 | 2018 | derived_from_canonical_rule |
| SS19 | 2018–19 | 2018 | 2019 | derived_from_canonical_rule |
| SS20 | 2019–20 | 2019 | 2020 | derived_from_canonical_rule |
| SS21 | 2020–21 | 2020 | 2021 | derived_from_canonical_rule |
| SS22 | 2021–22 | 2021 | 2022 | derived_from_canonical_rule |
| SS23 | 2022–23 | 2022 | 2023 | derived_from_canonical_rule |
| SS24 | 2023–24 | 2023 | 2024 | derived_from_canonical_rule |
| SS25 | 2024–25 | 2024 | 2025 | derived_from_canonical_rule |
| SS26 | 2025–26 | 2025 | 2026 | derived_from_canonical_rule |
| SS27 | 2026–27 | 2026 | 2027 | derived_from_canonical_rule |

The first four mappings are explicitly illustrated in DOC-116. Later rows are mechanical applications of its ending-year rule, not evidence that a corresponding card family/profile exists or is approved.

## 3. Required exception record
For any league/competition outside the ordinary season calendar, store:
- exception_id; ss_code (or explicit non-SS scope if SS is inappropriate).
- competition_id and governing body.
- actual_start_date and actual_end_date; official season label.
- reason (calendar-year season, split season, disrupted season, tournament edition, etc.).
- source references and access date; reviewer and approval status.

Never force a calendar-year tournament into an SS season merely to fit the code.

## 4. Validation rules
- SS code and season label unique within the configured registry.
- Suffix equals ending year under the configured era rule.
- Actual dates valid and ordered.
- Calendar exceptions require evidence and explicit review.
- A season mapping does not create a Player Season Profile or Card Variant.
- SS code is never OVR, rarity, release rank or gameplay multiplier.
- A player transfer mid-season requires explicit profile segmentation or a documented aggregation policy.

## 5. Open decisions
- Confirm supported historical range and era/prefix rule before using two-digit suffixes beyond SS00–SS99.
- Confirm whether an SS profile is one record per football season or can be split by club/competition when role/context materially changes.
- Confirm treatment of interrupted or calendar-year leagues.
- Confirm whether SS is player-only or also manager-season identifier; DOC-116 requires manager-specific identity but does not settle manager code naming.

## 6. Change log
- v1 (2026-12-24): Transcribes ending-year convention and extends it mechanically through SS27 for planning. Distinguishes source-specified rows from derived rows.
