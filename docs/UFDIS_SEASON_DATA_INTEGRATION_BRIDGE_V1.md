# UFDIS Season Data Integration Bridge V1

- Status: executable intake-contract bridge; no live collection or data acceptance.
- Parent dependency: PR #66 season candidate inputs and PR #67/#68 UFDIS acquisition/governance.
- Scope: convert PR #66 CSV source candidate rows into deterministic, explicit UFDIS acquisition-intent envelopes.

## What this bridge does

1. Reads the PR #66 club, manager-tenure, or player-registration CSV shape.
2. Requires an operator-supplied mapping from each `source_record_id` to an existing UFDIS `source_id`, `publisher_id`, `adapter_id`, and `adapter_version`.
3. Groups rows that share source record, URL, season, and league into one acquisition intent.
4. Preserves candidate labels and source locators as request scope.
5. Produces deterministic task and idempotency identifiers.

## What it deliberately does not do

- It does not fetch URLs or instantiate adapters.
- It does not approve a source. `RegistryGuardedAdapter.preflight` remains the runtime approval gate.
- It does not claim that a mapping entry proves the source is approved.
- It does not create entity candidates or claim/evidence records.
- It does not infer source authority, legal registration, manager incumbency, or canonical identity.
- It does not mint canonical IDs.
- It does not turn source locator text into a snapshot ID or content hash.

The output's `request` fields map to UFDIS `AcquisitionRequest` fields. The `adapterBinding` is a required operator-supplied binding to the registered adapter; runtime code must still instantiate the adapter and pass its registry preflight.

## Mapping file

Example shape (values are illustrative and must be replaced with IDs from the actual UFDIS source registry):

```json
{
  "schemaVersion": "1.0.0",
  "sources": {
    "SRC-PL-SQUAD-LISTS-202627": {
      "source_id": "registered-source-id",
      "publisher_id": "registered-publisher-id",
      "adapter_id": "registered-adapter-id",
      "adapter_version": "1.0.0"
    }
  }
}
```

A missing or incomplete mapping fails closed. The mapping file is configuration, not an approval grant.

## CLI

```bash
python tools/ufdis/season_intake.py \
  data/season_scope/player_registration_candidates_2026_27.csv \
  /path/to/operator-source-mapping.json \
  /path/to/acquisition-intents.json
```

The JSON report contains one intent per source-record/URL/season/league group. The `runId` is intentionally `ASSIGN_UFDIS_RUN_ID`; a caller must bind a real run ID created in the UFDIS run ledger before execution.

## Validation

Run:

```bash
python -m unittest tools.ufdis.tests.test_season_intake -v
python -m unittest discover -s tools/ufdis/tests -v
python tools/ufdis/validate_schemas.py
```

Tests cover deterministic grouping, required mappings, HTTPS-only source URLs, required locators, and preservation without identity resolution.

## Remaining integration milestones

This is only the intake/request bridge. The following stages remain separate work:

1. Approved source-specific acquisition adapters.
2. Snapshot-to-domain parser with parser version and exact snapshot linkage.
3. Entity candidate mapper that supplies a real immutable `sourceSnapshotId`.
4. Claim/evidence mapper that uses actual snapshot IDs, source IDs, content hashes, and precise locators.
5. End-to-end tests using synthetic captured bytes and schema validation.
6. Human review and separately governed canonicalization.

Do not describe the season data pipeline as complete until these stages are implemented and tested.
