# Belief-Age-Aware Entity Prediction — v0.2

## Purpose

Expose the age of observer-limited entity beliefs to downstream football decision scoring without inventing confidence, consulting hidden world state or changing the current constant-velocity model.

## Contract

- The time-aware overload accepts `nowSeconds` and rejects non-finite time or time earlier than `lastObservedAtSeconds`.
- `beliefAgeSeconds = nowSeconds - lastObservedAtSeconds` is surfaced in the result so candidate scoring and coordination can distinguish fresh observations from stale estimates.
- A belief marked `currentlyObserved` must have an observation timestamp equal to the supplied current time. Stale beliefs cannot be relabelled as currently observed.
- Existing confidence is carried through unchanged. PerceptionMemory remains responsible for its configured confidence decay; EntityPredictor does not decay confidence a second time.
- Prediction horizon remains capped by the immutable DifficultyProfile. Position extrapolation remains constant velocity from `estimatedPosition`; no acceleration, hidden truth or intent inference is introduced.
- The existing two-argument overload remains source-compatible and treats the belief's last observation time as the evaluation time, therefore reports age zero. New decision code should use the time-aware overload.

## Validation

Regression tests cover reported age, unchanged confidence, preserved horizon cap, stale/current-observation consistency and invalid/non-monotonic evaluation time. These are API/contract tests, not proof of intelligent match behavior or calibration.

## Next integration

FootballDecision should consume age explicitly in pass/press/cover risk scoring only after a separate calibrated policy is defined. Do not add arbitrary age penalties or difficulty-specific numeric presets in this change.
