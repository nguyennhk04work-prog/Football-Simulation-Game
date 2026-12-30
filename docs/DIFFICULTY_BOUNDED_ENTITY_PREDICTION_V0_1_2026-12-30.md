# Difficulty-Bounded Entity Prediction v0.1

## Purpose

This increment connects the immutable `DifficultyProfile` to a real perception-derived runtime operation. It predicts a perceived entity's near-future planar position for an upstream AI decision layer. It is not a tactical decision engine and does not issue commands.

## Contract

- Input is an `EntityBelief` produced by `PerceptionMemory`, never a world-state query.
- The estimate starts at `EntityBelief::estimatedPosition` and uses only its estimated velocity.
- The caller may request a horizon, but the effective horizon is clamped to `DifficultyProfile::policy().predictionHorizonSeconds`.
- A profile horizon of zero disables extrapolation.
- Entity ID, team ID, source confidence and currently-observed status are carried into the result unchanged.
- Confidence is never increased, synthesized or silently thresholded. Consumers must decide how to use confidence and must preserve uncertainty.
- Invalid/non-finite belief data, invalid confidence and negative/non-finite requested horizons are rejected. A non-finite predicted position is an overflow error.
- The predictor does not discover unseen entities, bypass FOV/occlusion, inspect referee/world truth, mutate Player DNA or modify MatchRuntime.
- Deterministic constant-velocity extrapolation is the only model in this increment. No acceleration, intent, turn-rate or tactical inference is claimed.

## Boundary and next integration

This is a bounded geometric estimate, not a complete opponent-motion model. The next increments must add scenario-driven candidate generation and decision selection using only legal observations/beliefs, while keeping uncertainty explicit. Tactical AI remains upstream of MatchRuntime and must emit legal `MatchPlayerCommand` values.

## Tests

The dedicated test target covers profile horizon capping, shorter caller horizons, zero-horizon behavior, confidence/identity preservation, invalid inputs and numeric overflow. Exact-head CI is required before merge.
