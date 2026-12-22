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
- duplicate observation identity within a batch;
- pilot measure-to-attribute ownership, timezone-aware ISO-8601 timestamps, and finite numeric values.
- the 88-attribute validator backlog: complete ID coverage, priority waves, pilot status, and locked OVR/runtime flags.

## Important limitations

- This is a draft logical validator, not a production schema, database integration, telemetry ingestion service or security boundary.
- The draft status vocabulary must be reconciled with the canonical registry.
- Unit codes and scalar measure IDs are pilot values and require formal registry approval.
- It does not calculate normalized 0–99 scores, injury probabilities, reliability, calibration or runtime effects.
- It does not validate the scientific validity of scenarios or source evidence.
- It does not replace integration tests, performance tests, property-based tests or human review.

A passing test means only that the current draft rules are internally satisfied. It does not certify the underlying measure as empirically valid.

## Coverage backlog

`data/measurement_contract/validator_backlog.csv` is the source-controlled 88-attribute work queue:
- W0: six existing representative pilot contracts to harden and reconcile.
- W1: 21 high-frequency core gameplay attributes.
- W2: 55 remaining baseline abilities, prioritized later by telemetry readiness and overlap risk.
- W3: six special-class attributes requiring class-specific governance before ordinary ability scoring.

The backlog is a prioritization plan, not a claim that W1/W2/W3 validators exist. Only the six W0 pilot contracts are currently implemented in `validator.py`. The registry validator checks backlog completeness and safety flags, not measurement validity.
