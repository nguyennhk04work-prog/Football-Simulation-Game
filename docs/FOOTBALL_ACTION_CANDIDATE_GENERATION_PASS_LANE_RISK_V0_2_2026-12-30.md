# Football Action Candidate Generation — Pass-Lane Risk Addendum

- Version: 0.2.0
- Status: implementation candidate; exact-head CI pending.
- Scope: bounded upstream football-intent candidate generation.

## Pass-lane assessment

For each eligible teammate target, the candidate generator evaluates the segment from the current ball position to the teammate's estimated position. Opponent beliefs above the configured minimum confidence are projected onto that segment. The nearest point-to-segment distance is compared with the explicit `passLaneHalfWidth` configuration.

The candidate exposes `interceptionRisk` in [0,1]. The current heuristic uses the maximum opponent confidence multiplied by normalized proximity to the pass corridor. The score penalty is scaled by decision quality, so a stronger decision policy can account more strongly for observed interception danger. The calculation uses only supplied EntityBelief records and never reads hidden world state.

## Boundaries

- This is a geometric corridor heuristic, not a ball-trajectory simulation.
- It does not yet account for opponent velocity during ball travel, pass speed, receiver control, body radius, goalkeeper behavior, offside, or tactical passing lanes.
- It must not be described as a calibrated probability of interception.
- Confidence and perception quality remain upstream inputs; low-confidence beliefs are filtered by the existing threshold.
- The pass candidate remains an intent option, not a MatchPlayerCommand. MatchRuntime remains unchanged.
- The corridor width is explicit caller configuration; no production default or difficulty preset is introduced.

## Regression tests

- A clear lane yields zero interception risk.
- An observed opponent inside the configured corridor increases risk.
- The exposed pass receives a lower score than the same pass with no opponent in the lane.
- Existing deterministic ordering, malformed-belief validation and candidate-budget tests remain required.
