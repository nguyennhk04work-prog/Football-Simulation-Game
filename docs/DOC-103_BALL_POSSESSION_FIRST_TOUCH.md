# DOC-103 — Ball Possession and First-Touch Layer

Date: 2026-12-24
Status: Implemented; CI validated on the implementation commit.

## Purpose

Add a deterministic possession transition layer to the existing fixed-step match runtime. This milestone introduces explicit ownership state, nearest-player acquisition, retention/release checks, a relative-speed eligibility gate, and a one-time first-touch velocity response.

## Public API

- `BallPossessionState`: optional stable player ID for the current owner.
- `BallControlPlayer`: stable ID plus world-space position and velocity.
- `BallPossessionConfig`: acquisition/retention radii, maximum relative speed, first-touch velocity retention, and ball mass.
- `updateBallPossession`: pure transition function returning new possession state, ball velocity, and transition metadata.

## Transition rules

1. Validate finite ball/player state, unique nonzero player IDs, and configuration ranges.
2. If an owner exists, reject an owner ID not present in the supplied player set.
3. Keep the current owner while within the retention radius.
4. Otherwise release the current owner and search for a new eligible player.
5. Candidate players must be within acquisition radius and below the configured relative-speed threshold.
6. Choose the nearest eligible player; exact distance ties resolve to the lower stable player ID.
7. On acquisition, apply the existing velocity-relative Trap primitive once as the first-touch response.
8. Emit acquisition/release transition metadata; no event is emitted while ownership remains unchanged.

## Match Runtime integration

- `MatchState` now carries possession ownership.
- `MatchRuntimeConfig` exposes possession calibration.
- Each completed fixed substep evaluates possession after world physics.
- First-touch velocity is written back into the match ball state.
- Possession transition records are returned in `MatchAdvanceResult`.
- The player capsule's vertical endpoints are expressed relative to configured pitch ground height.
- Runtime rejects a persisted owner ID outside the 22-player roster, including calls that execute no fixed substep.

## Tests

Dedicated `ball_possession_tests` cover:
- nearest eligible acquisition and first-touch velocity damping;
- stable-ID tie breaking;
- owner retention;
- release followed by new acquisition;
- rejection of excessive relative ball speed;
- invalid owner/configuration rejection.

`match_runtime_tests` additionally cover runtime acquisition/event integration and invalid persisted owner state.

## Scope limitations

This is an ownership/first-touch foundation, not full dribbling or a playable action system. It does not yet attach the ball to a moving player's dribble anchor, implement pass/shot/tackle commands, model body/foot animation, or decide tactical intent. Those belong to subsequent gameplay-action and player-decision milestones.

## Validation

Implementation commit `6df044eb489fd80d3983a86b6487366f25d93e42`:
- Configure: PASS
- Build: PASS
- CTest: 12/12 PASS
- GitHub Actions run # (push): `51544428665`

PR #54 remains OPEN / DRAFT / UNMERGED.
