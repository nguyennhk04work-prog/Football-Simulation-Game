# Season Family Registry v1

- Date: 2026-12-24
- Status: **REVIEW DRAFT — NOT A FINAL RELEASE TAXONOMY**
- Authority: DOC-011 (PSCIS / Player DNA framework), DOC-116 (Universal Season Identity contract)
- Owner approval: user approved proceeding with registry design; individual family names, eligibility and release cadence are **not** silently approved.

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
| example_only | Mentioned as an example in an approved framework; not release approval. |
| proposed_for_review | Organizational proposal awaiting explicit owner approval. |
| approved_for_release | Explicitly approved family with eligibility and release rules. |
| deprecated | Retained for history; no new releases. |
| blocked | Cannot proceed until a named dependency is satisfied. |

No item in this draft is approved_for_release unless an existing explicit decision proves it.

## 4. Family register
| Family key | Existing token/name | Intended identity scope | Current evidence/status | Approval still required |
|---|---|---|---|---|
| SS | SS + ending-year suffix | A player's football-season profile, e.g. SS08 = 2007–08 | example_only in DOC-011; year rule specified by DOC-116 | Complete SS release policy, eligible competitions, profile granularity and cadence. |
| TOTS | TOTS | Team-of-the-season / season-award context | example_only in DOC-011 | Award authority, selection basis, season/league scope; decide profile vs Card Variant. |
| UCL | UCL | UEFA Champions League competition context | example_only in DOC-011 | Edition/phase/eligibility and evidence threshold; no automatic peak implication. |
| WC | WC | FIFA World Cup tournament context | example_only in DOC-011 | Edition, national-team context, match/roster eligibility and profile linkage. |
| LEG | LEG | Legacy / historical identity context | example_only in DOC-011 | Historical eligibility, evidence threshold; profile scope or release wrapper. |
| EVT | EVT | Event/release context | example_only in DOC-011 | Event ontology; sporting vs presentation-only events and identity effect. |

These are the exact examples in DOC-011, not a complete or approved release list. This registry does not add unapproved names such as ICON, FUTURE STARS, TOTY or other families merely because design tokens/UI themes may exist. A visual token is not proof of a domain family.

## 5. Proposed organizational grouping (review only)
- Historical season context: SS.
- Competition / tournament / award context: UCL, WC, TOTS.
- Legacy / event context: LEG, EVT.

This is a navigation aid, not a new taxonomy. Grouping must not change gameplay, profile identity or eligibility.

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
- v1 (2026-12-24): Initial review registry. Captures only family examples already present in DOC-011; marks them example_only. Adds proposed grouping and records DOC-116 ID collision. No new family is approved.
