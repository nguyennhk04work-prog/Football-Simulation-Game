# DOC-113 — Tactical AI & Team Behavior M7

## Implemented
- Deterministic 4-3-3 role-slot assignment for each 11-player team, stable by player ID.
- Formation anchors blended toward the ball to create a compact team shape.
- Off-ball attacking support runs around the current carrier.
- Nearest-defender pressure and a standing-tackle request when within configured reach.
- Carrier decision layer: shoot inside range, otherwise select a forward teammate for a pass, otherwise dribble.
- Bounded pitch targets and configurable movement gain/damping.
- Pure command generation: output feeds the existing Match Runtime; tactical policy does not mutate simulation state.

## API
`generateTacticalCommands(const MatchState&, const TacticalAIConfig&)` returns 22 `MatchPlayerCommand` values and assignment/press/support counts.

## Scope limits
This is a deterministic baseline policy, not a learned or attribute-aware football AI. No offside/line rules, passing-lane occlusion, role-specific player attributes, team instruction presets, substitutions, goalkeeper tactical positioning, or continuous tactical state memory. The tactical layer generates commands; the caller still advances the runtime.

## Validation
CI validation pending for the M7 implementation commit.
