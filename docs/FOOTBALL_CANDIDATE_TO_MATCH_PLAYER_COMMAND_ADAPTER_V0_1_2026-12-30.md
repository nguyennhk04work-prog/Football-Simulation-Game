# Football Candidate to MatchPlayerCommand Adapter — v0.1

## Purpose

Provide a narrow execution boundary between the observer-limited football decision layer and the existing `MatchPlayerCommand` contract. This keeps tactical AI upstream of MatchRuntime; MatchRuntime continues to consume commands and does not gain tactical AI responsibilities.

## Movement intents

Support, Press, Cover and Recover are translated to:
- a bounded world-space acceleration request directed at the candidate target;
- an optional desired heading when the player's configured turn rate permits it;
- a caller-configured arrival radius and braking radius, with a deterministic linear braking blend;
- local-space acceleration conversion when `MovementConfig.accelerationUsesHeading` is enabled.

The adapter uses the supplied player's `MovementConfig` and does not alter Player DNA, movement defaults or simulation parameters.

## Pass intent

Pass candidates require a non-zero target entity ID and a caller-supplied `BallFootActionInput` whose action type is Pass. The adapter never invents:
- strike impulse or pass speed;
- foot/ankle geometry;
- ball radius;
- contact timing or contact success.

MatchRuntime remains responsible for validating and consuming the supplied foot action through the existing ball-foot contact path. A missing or mismatched pass payload is rejected.

## Invariants

- Candidate identity, score, confidence, risk and belief-age fields are validated before translation.
- Movement intents cannot carry ball actions; Pass cannot silently become Kick or Trap.
- The adapter does not inspect MatchState, hidden entities or referee state.
- The same translation contract can be used by autonomous teams and AI teammates/opponents around a user-controlled player; user input arbitration remains a higher layer.
- No tactical decision, difficulty policy or command translation is added inside MatchRuntime.

## Tests and limitations

Tests cover movement direction, braking interpolation, local-space conversion, pass payload requirements and invalid inputs. They verify command translation only; they do not establish good football decisions, foot contact success, pass completion or full match AI acceptance.
