# Card Seasons Integration Dependency Map — PR63 / PR65

- Date: 2026-12-24
- Status: integration note; no authority to merge either PR or approve domain changes.
- Repositories branches: PR63 `feat/player-card-batch-preview-v1`; PR65 `design/season-registry-purpose-matrix-v1-20261224`.

## 1. Existing authoritative work — do not duplicate

### PSCIS and player/season/variant export
PR63 already contains DOC-117 and its implementation:
- `schemas/card_seasons/pscis_player_season_export.schema.json`
- `tools/card_seasons/select_pscis_preview_targets.py`
- `tools/card_seasons/tests/test_select_pscis_preview_targets.py`

DOC-117's export separates Players, Player Season Profiles and Card Variants, checks stable IDs/foreign keys/verified status/HTTPS evidence, and requires a specific artwork moment plus moment evidence. Its seeded selector chooses distinct players reproducibly and carries identity, season, variant and moment provenance into each target.

Do not create a competing PSCIS catalog or second selector in PR65. The selector's output is a candidate target list, not approved artwork and not a production catalog.

### Artwork acquisition, review and ten-card gate
PR63 also contains DOC-101 batch discovery/catalog, DOC-113–115 pipeline/approval worker contracts, DOC-116 ten-player preview evidence gate, the batch manifest and renderer. The ten-card batch intentionally remains blocked with an empty entries list until ten distinct real source images and their identity/moment/DOC-095 approvals exist.

PR63 latest verified CI at head `b70ddc2ce441f6107c7e68e6ad7ecda7671066c3` is run `51561597241`, SUCCESS. This validates software/tests only, not real-player source evidence or image approvals.

## 2. Existing AUD-002 work — do not restart the 88-attribute audit

On the PR63 source branch:
- DOC-016 records 88/88 draft attribute definitions and the unresolved measurement/scientific/DB gates.
- DOC-017 reports structural 88/88 mapping coverage but only six attribute IDs supported by the then-current measurement validator.
- DOC-018 through DOC-074 continue the decomposition, measurement-contract, fixture and validator-coverage work.

Therefore the Season Identity layer must consume the approved nine-group taxonomy and must not re-run a superficial 88-row count or claim 88/88 validated attributes. The current PR65 schemas intentionally carry DNA group identity and evidence references; attribute binding stays empty/unset unless an attribute catalog version is explicitly approved.

## 3. PR65 contribution

PR65 adds:
- purpose and family registry design;
- SS ending-year mapping;
- player and manager season identity contracts;
- four versioned JSON Schemas;
- evidence and family governance records;
- schema validator, fixtures and CI integration;
- cross-record export-bundle checks for player parent/profile/competition/evidence and manager tenure links.

Latest PR65 head `e2f148fb19d85bdf14c8881e7b41d14cb455fc5f` passed Card Seasons Artwork Validation runs `51569816359` and `51569808482`. The PR remains draft and unmerged.

## 4. Integration order

1. Review and merge PR63 only through the project's normal approval process; it is still an independent draft PR.
2. Review PR64/PR65 design contracts and retain distinct identifiers: PR63 DOC-116 ten-player preview gate; PR65 DOC-118 universal season identity contract before making the documentation catalog authoritative.
3. Use `PSCIS_TO_SEASON_IDENTITY_CANDIDATE_MAPPING_V1.md` as the integration boundary. DOC-117 records become review candidates, not complete PR65 profiles: the source export lacks canonical seasonId, identity/purpose/DNA claims and PR65 Evidence Record metadata.
4. Preserve PSCIS player/profile/variant IDs as source references. Resolve canonical IDs only through an explicit steward-approved crosswalk; never auto-create an approved PR65 profile from a DOC-117 target.
5. Run the seeded selector only against a real, source-backed export; the synthetic test fixtures and example.org links are not evidence.
6. Acquire and review ten distinct photographs; run DOC-095 and the batch gate; render ten cards for owner inspection.
7. Only after explicit owner approval of those ten rendered previews may scale optimization begin.

## 5. Explicit non-goals

This integration note does not approve season-family release eligibility, alter OVR or attribute scales, enable gameplay/runtime binding, claim real player assets exist, or authorize merging PR63/64/65.
