# DOC-111 — Ball Tackling & Interception M5

## Implemented
- Standing and sliding tackle attempts.
- Reach and facing-cone checks.
- Deterministic skill-versus-control contest with approach-speed bonus.
- Successful tackle applies a physical impulse to the free ball.
- High-relative-speed contact is classified as a foul.
- Interception classification when a player from the opposing team acquires a moving ball last touched by the opponent.
- MatchRuntime clears possession/dribbling on a won tackle and emits tackle/interception events.

## Scope limits
No animation windows, limb-level contact, referee/card/advantage system, injury simulation, probabilistic attributes, tactical AI, or advanced interception trajectory prediction. Interception classification is based on last-touch identity/team and incoming speed; actual acquisition remains governed by M1 possession rules.
