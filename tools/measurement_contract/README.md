# AUD-002 Measurement Contract Validator (Draft)

This directory contains a standard-library-only logical validator and unit tests for the six representative contracts in DOC-016 §33.

## Run

From this directory:

    python -m unittest -v

No third-party package is required.

## Scope

The validator checks:
- attribute/data-class identity;
- status vocabulary and missingness (no silent zero-fill);
- unit, scalar type, ranges and explicit raw direction;
- provenance and definition/protocol/method/source versions;
- numerator/denominator rules for rates;
- decision hindsight leakage;
- goalkeeper perception/execution separation;
- injury-risk horizon, model version and exposure unit;
- state validity, expiry and prohibition on baseline fallback;
- duplicate observation identity within a batch.

## Important limitations

- This is a draft logical validator, not a production schema, database integration, telemetry ingestion service or security boundary.
- The draft status vocabulary must be reconciled with the canonical registry.
- Unit codes and scalar measure IDs are pilot values and require formal registry approval.
- It does not calculate normalized 0–99 scores, injury probabilities, reliability, calibration or runtime effects.
- It does not validate the scientific validity of scenarios or source evidence.
- It does not replace integration tests, performance tests, property-based tests or human review.

A passing test means only that the current draft rules are internally satisfied. It does not certify the underlying measure as empirically valid.
