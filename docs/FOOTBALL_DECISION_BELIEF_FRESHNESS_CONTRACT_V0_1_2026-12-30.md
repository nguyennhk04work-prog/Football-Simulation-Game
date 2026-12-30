# Football Decision Belief Freshness Contract — v0.1

## Scope

Propagate the age of observer-limited entity beliefs into football action candidates so downstream policy can reason about information freshness without treating old estimates as current observations.

## Contract

- `FootballDecisionContext.decisionTimeSeconds` is the evaluation time for the candidate generation call.
- Every supplied belief must have finite observation time not later than decision time.
- A belief marked `currentlyObserved` must have an observation timestamp equal to decision time. Stale beliefs cannot be marked current.
- Pass, press and cover candidates expose `targetBeliefAgeSeconds` for the target belief.
- Candidate source confidence is copied unchanged. PerceptionMemory owns configured confidence decay; decision generation does not apply a second decay.
- Belief age is not yet a score penalty. No age-to-score mapping or difficulty-specific threshold is introduced without calibration and scenario evidence.
- Candidate generation remains observer-limited and upstream of MatchRuntime. It does not emit MatchPlayerCommand or inspect hidden world state.

## Tests

Regression tests verify age propagation, confidence preservation, rejection of future observation timestamps and rejection of stale beliefs marked currently observed.

## Follow-up

Use target belief age in pass-lane/interception and press/cover prediction only after a separately reviewed model accounts for ball travel, opponent velocity, uncertainty and calibrated evidence. Do not call the current geometric lane heuristic a probability.
