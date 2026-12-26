# DOC-115 — Match Orchestration & Human Control M9 (initial slice)

## Purpose
Provide one simulation entry point that combines the existing deterministic Tactical AI with local human-player commands. The caller no longer needs to generate 21 AI commands and manually merge the controlled player's input.

## Implemented
- Generate a complete 22-player command set through Tactical AI.
- Replace AI commands for explicitly human-controlled players.
- Require exactly one command per human-controlled player on each advance.
- Validate controlled player IDs, duplicate assignments, duplicate commands and dismissed-player control.
- Advance the existing Match Runtime with the merged command set.
- Support AI-only simulation by passing no human-controlled players or commands.

## API
`advanceMatchWithTacticalAI(state, elapsedSeconds, humanCommands, humanControlledPlayerIds, runtimeConfig, tacticalAIConfig)`

The function is deterministic for the same state, commands and configuration, subject to the determinism guarantees of the underlying simulation. It does not add rendering, input-device polling, camera, animation or an Unreal Engine adapter.

## Validation
Dedicated tests cover human override, AI control of remaining teammates and opponents, AI-only advancement, invalid assignments and dismissed-player restrictions.
