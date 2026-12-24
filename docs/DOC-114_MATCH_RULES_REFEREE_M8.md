# DOC-114 — Match Rules & Referee M8 (initial slice)

## Implemented
- Configurable rectangular pitch boundaries.
- Fixed-step interpolated detection of touchline and goal-line exits.
- Throw-in awarded against the last-touch team.
- Corner kick when the attacking team last touched before a goal-line exit.
- Goal kick when the defending team last touched before a goal-line exit.
- Out-of-play pauses the match and clears possession/dribbling.
- Restart taker must belong to the awarded team; a valid restart restores possession and resumes play.
- Goal-mouth scoring takes precedence over out-of-play classification.

## Scope limits
This is the first referee/rules slice. Restart placement and execution are simplified: no throw-in animation or overhead legality, goal-area geometry, player-distance restrictions, fouls, cards, advantage, offside, or kickoff-after-goal sequence. The ball is placed at the restart location and possession is assigned to the valid taker.

## Validation
CI pending.
