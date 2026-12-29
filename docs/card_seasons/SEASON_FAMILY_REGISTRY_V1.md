# Season Family Master Registry v1

- Date: 2026-12-25
- Status: **FAMILY TAXONOMY APPROVED BY OWNER — RELEASE RULES REMAIN SEPARATE**
- Authority: explicit owner decision recorded 2026-12-25; DOC-011 (PSCIS / Player DNA framework); DOC-118 (Universal Season Identity contract).
- Scope of approval: the six family lines and their year-grouping rules below are approved. This does not automatically approve player eligibility, individual card records, source claims, image rights, or release batches.

## 1. Purpose
Provide one controlled register for card families and season contexts, separating Player, Player Season Profile, Card Variant and Card Inventory. A family or visual theme must never manufacture sporting ability. Every released card must resolve to an evidence-backed season identity and distinct purpose.

## 2. Binding invariants
- PSCIS four-layer model is authoritative (DOC-011 / DEC-018).
- Player DNA has nine approved groups: Technical, Physical, Cognitive, Attacking, Defensive, Goalkeeping, Ball Interaction, Movement, Form (DOC-011 / DEC-019).
- OVR range remains 40–99; 99 is extremely rare. No change to formula, position weights or distribution (DEC-016).
- No automatic power creep; rarity, price, presentation tier, release date or newer season does not imply greater strength.
- No superhumanization or merging best traits across unrelated career phases.
- Simulation remains authoritative over animation, signature presentation, celebration and artwork.
- SS suffix is the ending year of the football season: SS08 = 2007–08. It is an identifier, not a strength tier.
- Rights, likeness, kit, crest, competition marks and source artwork require independent evidence/review.

## 3. Registry status vocabulary
| Status | Meaning |
|---|---|
| framework_approved | Structural principle approved by an existing decision/document. |
| family_taxonomy_approved | Owner has explicitly approved the family line and its high-level grouping rule; detailed eligibility and release execution remain gated. |
| proposed_for_review | Organizational or operational rule awaiting explicit owner approval. |
| approved_for_release | Explicitly approved release rule and eligible card batch; not implied by family taxonomy approval. |
| deprecated | Retained for history; no new releases. |
| blocked | Cannot proceed until a named dependency is satisfied. |

Important: family_taxonomy_approved is a documentation-level approval label. Do not map it to approved_for_release or use it to bypass source, evidence, identity, human-review, artwork or rights gates.

## 4. Approved family register
| Family key | Year grouping | Intended identity scope | Owner decision |
|---|---|---|---|
| SS | Annual season editions, beginning with SS06 and continuing through the current season. The suffix is the ending year of the football season: SS08 = 2007–08. | A player's football-season profile. | family_taxonomy_approved |
| TOTY | Separate annual edition for each year, using the same two-digit year grouping convention as the SS line. | Team-of-the-Year award context; detailed selection/eligibility policy remains to be specified. | family_taxonomy_approved |
| TOTS | Separate annual edition for each year, using the same two-digit year grouping convention as the SS line. | Team-of-the-Season award context; detailed selection/eligibility policy remains to be specified. | family_taxonomy_approved |
| UCL | Separate edition for each year, using the same two-digit year grouping convention as the SS line. | UEFA Champions League competition/edition context. | family_taxonomy_approved |
| WC | Separate edition for each actual World Cup tournament year; do not generate entries for non-World-Cup years. | World Cup tournament and national-team context. | family_taxonomy_approved |
| LEG | One independent Legends line; not required to be divided by year. | Historical/legend identity context. | family_taxonomy_approved |

### Explicit exclusion
- EVT is removed from the approved taxonomy. Do not create, ingest, map, or release an EVT family.
- Event campaigns or limited-time promotions, if ever needed, must be represented as campaign/release metadata outside the six approved card families unless the owner explicitly approves a future taxonomy change.

### Year-key safeguards
- The SS suffix always means the ending year of the football season. Example: SS08 = 2007–08.
- For TOTY, TOTS and UCL, year suffixes identify the annual edition; the exact edition-to-season mapping must be explicit in source-backed data.
- WC entries exist only for actual tournament years.
- The current family taxonomy does not assert that every annual edition already has complete player data or is ready for release.
- Year and rarity do not confer strength. No family or edition may add OVR or attributes automatically.

## 5. Grouping and release boundary
- Annual season line: SS.
- Annual award lines: TOTY, TOTS.
- Annual competition/tournament lines: UCL, WC (WC only in actual tournament years).
- Non-annual historical line: LEG.

The six lines are the complete approved family taxonomy at this decision point. This does not authorize additional families, hidden subfamilies, or an EVT replacement under another name.
## 6. Required family record
Every candidate or approved family must populate:
- family_id (stable, immutable); canonical_code; display_name.
- registry_status and decision_reference.
- entity_scope: player, manager, or both.
- identity_layer: Player Season Profile, Card Variant, or presentation-only.
- purpose_statement; eligible_season_scope; competition_scope.
- eligibility_rules and exclusions; profile_linkage_rule.
- evidence_requirements and confidence threshold.
- gameplay_effect_policy (default: no direct effect; identity is represented through the approved profile).
- visual/presentation constraints; rights/licensing requirements.
- release cadence and retirement policy; compatibility/migration rules.
- owner, reviewer, version and change history.

## 7. Manager-card boundary
Manager cards are not player-card families with renamed attributes. A Manager Season Profile describes a specific club/team and tenure, tactical philosophy, formations, build-up, pressing, defensive block, transitions, organization, adaptation, strengths and limitations. No manager family is approved by this draft.

## 8. Known documentation collision
Two branches contain different documents with ID DOC-116:
- DOC-116 — Universal Season Identity, Gameplay Differentiation and Balance Contract.
- DOC-116 — Ten-Player Card Preview Evidence Gate.

Do not overwrite either. Before merge/release, assign a unique canonical document ID to one and update references, filenames and changelog in a dedicated reconciliation change. This registry uses titles and paths until reconciliation is approved.

## 9. Exit criteria
- Every family has explicit owner approval and a decision reference.
- Family scope is distinguished from Player Season Profile scope and presentation-only variants.
- Eligibility, evidence, competition/season boundaries and release cadence are explicit.
- No taxonomy examples are promoted to production families by inference.
- Manager-card scope is independently specified.
- Registry is reconciled with DOC-011, DOC-116 and artwork/rights pipeline.
- Automated validation rejects unknown or unapproved family codes in production data.

## 10. Change log
- v1 (2026-12-25): Owner-approved family taxonomy: SS, TOTY, TOTS, UCL, WC and LEG. EVT explicitly removed. Annual grouping and WC actual-tournament-year constraint recorded. Detailed eligibility, evidence, and release rules remain separate gates.
