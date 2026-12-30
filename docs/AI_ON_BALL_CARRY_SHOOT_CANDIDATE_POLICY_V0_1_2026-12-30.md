# On-Ball Carry and Shoot Candidate Policy — v0.1

## Scope

Adds bounded Carry and Shoot decision candidates for a confirmed ball possessor. It is a decision-layer extension, not a kick/shot execution implementation. It uses the same DifficultyProfile and observer-limited EntityBelief inputs as the rest of the football decision pipeline.

## Carry

- Only generated when the caller explicitly supplies `hasPossession=true`.
- Advances by a caller-configured step along the attack direction.
- When a sufficiently confident opponent belief is within the configured pressure radius, the lateral escape direction is selected away from that opponent.
- The score is a bounded heuristic using tactical/decision policy dimensions and belief confidence/pressure.
- It does not assume a successful dribble, invent ball-control ability, or change player movement attributes.

## Shoot

- Only considered inside the caller-configured maximum shot distance.
- Estimates shot travel time from caller-supplied speed and evaluates opponent beliefs at the profile-bounded prediction horizon.
- A belief in the shot corridor raises an exposed-lane signal and lowers the candidate score.
- The exposed-lane signal is a geometric heuristic, not a calibrated save/interception probability. It does not model keeper reach, shot height/curve, foot contact, body radius, deflections, block animations, or goal-mouth geometry.

## Safety boundaries

- No possession is inferred from hidden MatchState; caller must supply confirmed possession.
- No candidate is generated from missing/low-confidence opponent information beyond the configured threshold.
- No default difficulty presets or tuning values are introduced.
- Carry/Shoot are not yet translated to MatchPlayerCommand. The existing adapter explicitly rejects unsupported intents until dedicated foot-action payload contracts are designed.
- These candidates do not establish full AI gameplay acceptance. Scenario harnesses and calibration remain required.
