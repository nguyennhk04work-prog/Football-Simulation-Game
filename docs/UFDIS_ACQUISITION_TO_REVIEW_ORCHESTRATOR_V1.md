# UFDIS Acquisition-to-Review Orchestrator V1

## Purpose

PR #74 binds a wire acquisition intent to one RegistryGuardedAdapter and
executes it through AcquisitionRunner. PR #72 processes returned snapshot
descriptors through explicitly configured parsers and the durable parse
artifact/review queue store.

This milestone composes those existing stages into one controlled call:
`execute_intent_to_review`.

## Execution contract

1. Bind the intent and actual run ID through PR #73.
2. Pass the exact guarded adapter instance to AcquisitionRunner.
3. Require a typed TaskResult.
4. Pass only that TaskResult to SnapshotProcessingRunner with the same
   expected run ID.
5. Return the acquisition result and published parse-artifact references.

## Failure and recovery semantics

Acquisition and parsing are separate durable stages, not one distributed
transaction. If parsing fails after acquisition, the immutable snapshots
remain available. The caller must retry snapshot processing from those
snapshots; the orchestrator does not automatically repeat network acquisition.

An empty snapshot tuple creates no parse artifacts. Run binding is enforced by
SnapshotProcessingRunner for every descriptor. Parse artifact publication and
review queue insertion retain PR #71's idempotency and recovery semantics.

## Safety boundary

- No adapter discovery or construction.
- No source approval or registry mutation.
- RegistryGuardedAdapter preflight remains immediately before acquisition.
- No network fetch is performed by the processing stage.
- No claim approval, entity merge, canonicalization, or PSCIS export.
- No live source is contacted by tests.

## Validation

Synthetic async tests cover:
- acquisition result passed to snapshot processing;
- same guarded adapter object and actual run ID;
- empty snapshot result;
- mismatched snapshot run rejection;
- invalid runner result rejection.

This is an orchestration seam, not authorization for a live acquisition pilot.
