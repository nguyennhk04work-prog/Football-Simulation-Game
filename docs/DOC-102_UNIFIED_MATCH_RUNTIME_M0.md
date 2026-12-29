# DOC-102 — Unified Match Runtime M0

## Purpose
Establish the first engine-independent runtime that advances a complete 11-v-11 roster, player locomotion, ball free flight, and ball/player/ground contact through one deterministic fixed-step clock.

## Implemented scope
- Validates exactly 22 players split into two teams of 11.
- Validates unique stable player IDs and a distinct ball ID.
- Applies player movement commands by player ID.
- Uses a fixed-step accumulator and bounded catch-up substeps.
- Preserves unconsumed elapsed time when the per-call substep budget is reached.
- Coordinates PlayerMotionSimulator and stepWorld.
- Integrates ball gravity and ground contact.
- Emits contact events on the match timeline.
- Keeps input MatchState immutable; returns a new state.

## Explicit limitations
- This is a runtime foundation, not yet a playable football match.
- No player-player collision or body separation.
- No tactical/decision AI, goalkeeper behavior, possession, passing, shooting or tackling.
- No referee, offside, fouls, cards, substitutions, score or match phases.
- No finite pitch boundary, goals, nets or out-of-bounds handling.
- Player capsule orientation/animation is not coupled to heading.
- Movement parameters are caller-supplied prototypes, not calibrated football data.
- No Unreal integration or presentation layer.

## Validation
The dedicated match_runtime_tests target covers roster invariants, fixed-step backlog behavior, command validation, player motion, ball gravity and input immutability.
