# Season Purpose Matrix v1

- Date: 2026-12-24
- Status: **REVIEW DRAFT — PURPOSE CATEGORIES, NOT RELEASE APPROVAL**
- Parent: DOC-011, DOC-116 Universal Season Identity contract
- Companion: SEASON_FAMILY_REGISTRY_V1.md

## 1. Rule
Every card release must answer: **What specific football or managerial identity does this card represent, and why should this version exist?** A different frame, foil, rarity, event label or release date is not a distinct sporting purpose by itself. Player Season Profile is the source of sporting identity; Card Variant is a release/presentation layer.

## 2. Purpose categories
| Purpose key | Candidate purpose | What makes it distinct | Required proof | Must not imply |
|---|---|---|---|---|
| historical_season | One specific football season | Verified role, form, attributes, tactical function and context from that season | Season dates, club/team, competition, appearances/role and reliable evidence | Later seasons are automatically stronger. |
| career_phase | A materially distinct career phase | Real change in role, physical profile, responsibilities or tactical use | Dated evidence across adjacent seasons | Best traits from all career phases can be combined. |
| national_team_tournament | A national-team tournament edition/period | Tournament role, team context and tournament performance | Squad/appearance records, edition, match evidence and scope | Tournament card is automatically superior to club-season version. |
| breakthrough | Breakthrough season/period | Emergence into a defined senior role or new tactical responsibility | Contemporary records and role evidence | Potential/youth status itself creates higher stats. |
| peak_period | A substantiated peak period | Specific, defensible peak in defined dimensions, not vague marketing | Metric set, comparison window, provenance and reviewer rationale | Every attribute is at career maximum. |
| veteran_or_late_career | Veteran/late-career context | Adapted role, experience, positioning or changed physical profile | Dated season evidence and tactical analysis | Age is a penalty or experience an automatic bonus. |
| special_role | A distinct tactical interpretation | Verified role not adequately represented by generic position alone | Tactical evidence, match samples and role definition | A new position label alone creates a new profile. |
| manager_tenure | A manager's specific club/team tenure | Tactical philosophy and organization in a defined tenure | Appointment/tenure dates, team, tactical evidence and match samples | Manager card is a player profile with different art. |
| manager_season | One managerial season | Changes in formation, pressing, build-up, block, transitions or adaptation | Season/team scope, match samples and tactical evidence | Every later managerial season is better. |

## 3. Mapping hypothesis by family example
This is for design review only; final mapping requires explicit approval.
| Family example | Candidate purpose mapping | Notes / unresolved boundary |
|---|---|---|
| SS | historical_season; possibly career_phase for a verified multi-season phase | Default SS is one football season. Multi-season scope requires explicit exception and dates. |
| TOTS | historical_season plus award/selection context | Decide whether award selection is Card Variant metadata or a separate profile. Award status is not a gameplay buff. |
| UCL | A club_competition_edition purpose would be needed | DOC-116 examples do not explicitly define this category; this row flags a schema gap, not an approved category. |
| WC | national_team_tournament | Bind to a specific World Cup edition and national-team context. |
| LEG | unresolved: historical_season, career_phase or presentation-only legacy wrapper | Must not blend unrelated seasons into a fictional composite player. |
| EVT | unresolved until event ontology is approved | Sporting events may reference a real profile; cosmetic/collection events remain presentation-only. |

## 4. Required Season Purpose statement
Each Player Season Profile must include:
1. **Context:** exact season/edition, club or national team, competition and role.
2. **Distinctiveness:** what changed or was exceptional in this version.
3. **Football identity:** how the player actually played (role, movement, decisions, ball use, defensive/attacking contribution).
4. **Gameplay expression:** which already-approved attributes/DNA groups and situational behaviors express the identity; no new taxonomy or physics constants.
5. **Strengths:** specific strengths supported by evidence.
6. **Limitations/trade-offs:** real constraints and weaknesses retained in the profile.
7. **Use case:** tactical situations where this version is useful, including context and counters.
8. **Comparison:** why it differs materially from adjacent profiles.
9. **Evidence/confidence:** source references, date, confidence and reviewer.
10. **Non-power-creep check:** explain why distinct does not mean strictly stronger.

## 5. Minimum evidence standard
- Prefer primary/authoritative records; use reliable contemporary reporting/statistics as support.
- Separate facts, analytical interpretation and provisional hypotheses.
- Every material claim records source, access date, scope and confidence.
- A profile cannot be production-approved if identity, season, team, role or core claims are unavailable or contradictory.
- Artwork/design token is not evidence of sporting identity.

## 6. Acceptance checklist
- [ ] Exact season/edition and team context identified.
- [ ] Purpose category selected and justified.
- [ ] Profile differs materially from adjacent profiles.
- [ ] Strengths and limitations both represented.
- [ ] DNA mapping uses only approved taxonomy and versioned attribute definitions.
- [ ] OVR delegated to approved rating service; no manual premium uplift.
- [ ] Gameplay differentiation scenario-tested and does not bypass simulation.
- [ ] Animation/signature/celebration are state-compatible presentation only.
- [ ] Rights and artwork evidence independently approved.
- [ ] Reviewer records confidence, unresolved facts and approval decision.

## 7. Change log
- v1 (2026-12-24): Initial purpose matrix based on DOC-116 categories. Adds an explicitly unresolved club-competition-edition gap for UCL rather than silently inventing an approved category.
