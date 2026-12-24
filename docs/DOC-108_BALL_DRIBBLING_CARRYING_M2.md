# DOC-108 — Ball Dribbling and Carrying M2

## Purpose
Add deterministic, possession-owner-driven ball carrying to the engine-independent match runtime.

## Behavior
- A player must own possession and issue a dribble request.
- The ball is placed at a forward/lateral anchor derived from player heading.
- Ball center height is ground height plus ball radius.
- The first touch starts carrying; subsequent touches occur at a configured fixed interval.
- The ball remains a free physical object between touches.
- Excessive ball-anchor separation or carrier speed releases dribble control.
- Removing the request or changing ownership ends the previous carry state.
- Dribble events are returned by MatchAdvanceResult.

## Explicit limits
This is a deterministic control primitive, not a full animation/foot-contact model. It does not yet implement skill moves, shielding, contextual touch selection, weak-foot behavior, stamina costs, opponent pressure response, or tactical decisions. Touch timing and distances are prototype parameters requiring gameplay calibration.

## Validation
Validated together with Gameplay M3 on code commit a1de48a0aba1acd637abe4ff9bfa7a0ebf0ab48e.
GitHub Actions PR workflow 51546316001 and push workflow 51546307716: Configure PASS, Build PASS, CTest 14/14 PASS.
