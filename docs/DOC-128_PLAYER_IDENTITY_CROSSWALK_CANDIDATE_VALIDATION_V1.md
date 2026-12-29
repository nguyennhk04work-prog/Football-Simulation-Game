# DOC-128 — Player Identity Crosswalk Candidate Validation V1

- Date: 2026-12-25
- Version: 1.0.0
- Status: **IMPLEMENTATION CANDIDATE — CI VALIDATION REQUIRED; NO CANONICAL ID APPROVAL**
- Parent: DOC-122, DOC-125, DOC-126, DOC-127
- Scope: structural validation of the existing 2026/27 Arsenal Premier League provider-native player identity crosswalk.
- Files:
  - `data/season_scope/arsenal_player_identity_crosswalk_candidates_2026_27.csv`
  - `tools/card_seasons/validate_player_identity_crosswalk.py`
  - `tools/card_seasons/tests/test_player_identity_crosswalk.py`

## 1. Purpose

Add a deterministic CI guard to the first player identity crosswalk candidate batch. The validator catches malformed provider IDs, mismatched profile URLs, non-official hosts, duplicate names/IDs, scope drift and accidental canonical-ID assignment before the crosswalk is used by later processing.

This closes a narrow engineering gap between the DOC-126 human-reviewed mapping notes and the DOC-127 bulk candidate-triage architecture. It does not expand the data population.

## 2. Enforced invariants

For the current pilot, every row must:
- belong to Premier League 2026/27 and Arsenal only;
- reference the registered PL submitted-squad source ID;
- preserve a non-empty source display name, source locator, provider player ID, profile URL, Arsenal squad URL and review note;
- use a numeric provider-native PL player ID;
- use HTTPS URLs on the official `www.premierleague.com` host;
- include the same provider ID in its linked player-profile URL;
- link to the registered Arsenal squad page path;
- remain `PROVIDER_ID_CANDIDATE_NOT_CANONICAL`;
- leave internal canonical Player ID and Club ID blank;
- contain no duplicate source display names or provider IDs in this pilot batch.

The scope is intentionally explicit. A future multi-league validator must use a versioned source registry rather than weakening these checks into generic URL acceptance.

## 3. CI integration

The Card Seasons workflow runs the new validator against the checked-in Arsenal crosswalk candidate CSV. Six focused unit tests cover:
1. valid candidate-only row;
2. accidental canonical Player ID assignment;
3. profile URL/provider-ID mismatch;
4. duplicate provider ID;
5. non-official profile host;
6. club-scope drift.

The workflow also retains existing schema, club intake, personnel intake, cross-record and full unit-test checks.

## 4. What a PASS means

A PASS means only that the current CSV obeys this pilot's structural and candidate-only rules. It does not prove:
- the person-to-profile mapping is factually correct;
- the Premier League provider ID is globally authoritative for the game's internal identity model;
- independent Arsenal publisher corroboration exists for every row;
- legal registration or eligibility intervals;
- match appearances, minutes, tactical role, attributes, DNA, OVR or card eligibility.

DOC-126's open independent-corroboration and human-review gates remain in force. In particular, provider-native mapping must not silently become canonical identity.

## 5. Run locally

```bash
python tools/card_seasons/validate_player_identity_crosswalk.py data/season_scope/arsenal_player_identity_crosswalk_candidates_2026_27.csv
python -m unittest tools.card_seasons.tests.test_player_identity_crosswalk -v
```

## 6. Boundaries

- Candidate data only; no new player records are ingested.
- No canonical Player or Club IDs are assigned.
- No source collection, scraping, provider API calls or external requests are performed by the validator.
- No automatic approval, registration determination, profile creation or PSCIS export.
- No OVR, attribute, DNA, trait, gameplay, runtime, physics or artwork changes.
- The 22-row pilot remains limited to the exact checked-in source snapshot; it is not a complete Arsenal or Premier League roster.
- No ten-card preview or mass image optimization is authorized.

## 7. Status

Implementation is committed on `data/player-identity-crosswalk-validation-v1`. CI must run on the exact pull-request head before this milestone can be called technically validated. The PR remains Draft and unmerged.
