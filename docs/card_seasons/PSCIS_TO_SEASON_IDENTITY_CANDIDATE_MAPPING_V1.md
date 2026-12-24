# PSCIS → Season Identity Candidate Mapping Contract

- Version: 1.0.0
- Status: integration contract / review candidate only
- Related: PR63 DOC-117, PR65 Player Season Profile Schema, PR65 Evidence Record Schema

## Purpose

DOC-117's verified PSCIS export and seeded selector provide trustworthy source identifiers and provenance for artwork preview discovery. They do **not** contain enough information to instantiate an approved Player Season Profile under the PR65 schema. This contract prevents an unsafe direct conversion.

## Field mapping

| DOC-117 selected target | PR65 concept | Rule |
|---|---|---|
| `subjectId` | `playerId` | Preserve exactly; do not mint or rewrite IDs. |
| `seasonProfileId` | `sourcePscisSeasonProfileId` | Preserve as external source identity. Do not assume it is a canonical PR65 `profileId`. |
| `seasonLabel` | `sourceSeasonLabel` | Preserve verbatim. A human/data steward must resolve canonical `seasonId`. |
| `cardVariantId` | `sourcePscisCardVariantId` | Preserve as source identity; not a PR65 card inventory ID. |
| `subjectName` | `sourceDisplayName` | Display/reference only; stable identity remains playerId. |
| `identityEvidence` | candidate evidence links | Preserve URLs; create Evidence Records only after evidence metadata and review are supplied. |
| `seasonEvidence` | candidate evidence links | Same; URLs alone do not establish PR65 claim-level evidence records. |
| `variantEvidence` | candidate evidence links | Preserve as variant provenance; do not treat as player-season identity evidence automatically. |
| `momentEvidence` + `moment` | artwork discovery evidence | Keep in the artwork workflow; a card moment is not automatically a season-profile claim. |

## Deliberately unresolved fields

The DOC-117 export does not supply canonical `seasonId`, team IDs/context, primary position, purpose statement, strengths/limitations, nine-group DNA mappings, taxonomy version, claim-level Evidence Record IDs, confidence, or review status. Do not infer or fabricate these.

The PR65 schema requires a complete season-scope profile (identity, purpose and DNA mappings). Therefore a DOC-117 target must **not** be written directly as a PR65 `player_season_profile` record. It first becomes an integration/review candidate. Only a steward with authoritative source material can enrich and approve it.

## Identity and lifecycle rules

1. Keep all PSCIS source IDs unchanged and namespaced as source references.
2. Resolve canonical player and season IDs through an explicit crosswalk; never infer from display names or season labels.
3. Preserve all source URLs and record their evidence type, publisher, publication date, retrieval time and relevant excerpt when creating PR65 Evidence Records.
4. Do not combine identity, season, variant and artwork-moment evidence into one undifferentiated evidence claim.
5. Candidate status is not PR65 `approved`; no automatic gameplay, OVR, DNA attribute, card inventory or release binding is permitted.
6. Reject ambiguous or conflicting crosswalks for human review.

## Acceptance tests for a future executable adapter

- Exact preservation of player/profile/variant source IDs and source URLs.
- Missing canonical season crosswalk remains unresolved rather than guessed.
- A candidate cannot validate as a complete PR65 Player Season Profile without required human-enriched fields.
- Variant/moment evidence remains separate from season-profile claim evidence.
- Duplicate or conflicting crosswalk entries fail closed.
