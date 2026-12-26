# DOC-113 — Tactical AI & Team Behavior M7

## Implemented
- Deterministic 4-3-3 role-slot assignment for each 11-player team, stable by player ID.
- Formation anchors blended toward the ball to create a compact team shape.
- Attacking support runs around the current carrier.
- Nearest-defender pressure and standing-tackle request when within configured reach.
- Carrier decision: shoot inside configured range, otherwise select a forward teammate for a pass, otherwise dribble.
- Bounded pitch targets and configurable movement gain/damping.
- Team attacking directions swap at half-time.
- Pure command generation: output feeds the existing Match Runtime; tactical policy does not mutate simulation state.

## API
`generateTacticalCommands(const MatchState&, const TacticalAIConfig&)` returns 22 `MatchPlayerCommand` values and assignment/press/support counts.

## Scope limits
This is a deterministic baseline policy, not a learned or attribute-aware football AI. No offside/line rules, passing-lane occlusion, role-specific player attributes, team instruction presets, substitutions, goalkeeper tactical positioning, or continuous tactical state memory. The tactical layer generates commands; the caller still advances the runtime.

## Validation
- GitHub Actions push workflow #857: SUCCESS.
- Pull request workflow #858: SUCCESS.
- Configure: PASS; Build: PASS; CTest: 19/19 PASS.
- Final validated code commit: `277797077cf72d8814974282321d37f4d8bad640`.
