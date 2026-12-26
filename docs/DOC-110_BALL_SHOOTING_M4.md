# DOC-110 — Ball Shooting M4

## Implemented
- Ground and lofted shots.
- Aim-point based horizontal direction.
- Configurable launch speed, loft angle and deterministic yaw error.
- Shot impulse is applied through the existing BallInteraction kick primitive.
- MatchRuntime shot command is one-shot per advance call, releases possession and dribbling.
- Goal-mouth crossing detection emits a goal event when the ball center crosses the configured goal plane inside the usable width/height.

## Goal geometry
Each goal is configured with defending team ID, goal-plane X coordinate, crossing direction (+1 or -1), half-width and crossbar height. The ball radius is accounted for when checking the usable opening.

## Scope limits
No goalkeeper AI, shot animation/foot-contact window, spin/curve, goalkeeper saves, net deformation, post/bar collision geometry, rebounds off the frame, or tactical shot selection. Accuracy is represented by a deterministic caller-supplied yaw error, not a player-attribute probability model.

## Validation
Dedicated BallShooting tests and MatchRuntime integration tests. CI must validate the exact implementation commit.
