# DOC-114 — Match Rules & Referee M8 (initial slice)

## Additional referee slice
- A foul-classified tackle awards a free kick to the fouled player's team.
- Foul event records offender, victim, awarded team and discipline outcome.
- Sliding tackles or high-relative-speed fouls trigger a caution.
- A second yellow card dismisses the offender; roster state records the dismissal.
- A dismissed player is immobilized and cannot take a restart; the 22-player roster remains stable for runtime identity and team indexing.
- Play is stopped immediately and the ball is placed at the foul location.

## Implemented
- Configurable rectangular pitch boundaries.
- Fixed-step interpolated detection when the entire ball crosses a touchline or goal line (ball radius is included).
- Throw-in awarded against the last-touch team.
- Corner kick when the attacking team last touched before a goal-line exit.
- Goal kick when the defending team last touched before a goal-line exit.
- Out-of-play pauses the match, clears possession/dribbling, and prevents same-step reacquisition.
- Restart taker must belong to the awarded team and must not be sent off.
- Kickoff rejects execution while any active opponent is inside the 9.15 m centre circle.
- Throw-in rejects execution while any active opponent is within 2 m of the restart point.
- Free kicks and corner kicks reject execution while any active opponent is within 9.15 m of the restart point.
- Goal kicks must be placed inside the goal area (5.5 m from the goal line and within 5.5 m of the goal centre); active opponents must remain outside the defending penalty area until execution.
- A valid restart restores possession and resumes play.
- Goal-mouth scoring takes precedence over out-of-play classification.

## Kickoff after a goal
- A valid goal updates the score and creates a kickoff restart for the team that conceded.
- The ball is reset to the centre mark with a 0.01 m solver clearance above ground plus ball radius; possession and dribbling are cleared.
- The restart pauses simulation until an active player from the awarded team executes it through `restartMatch`.
- A goal in the final fixed step of a half/match does not create a redundant kickoff. Kickoff placement uses a 0.01 m ground clearance: a microscopic offset caused repeated accelerated plane contacts and exhausted the fixed-step contact budget.
- Full teammate formation positioning, kickoff-touch restrictions and automatic second-half side/first-kick selection remain outside this slice. Free-kick and corner-kick 9.15 m opponent distance is enforced at restart execution; detailed wall formation, encroachment movement and corner-arc placement remain future work.

## Advantage
- When the fouled player retains possession and is moving forward at or above the configured threshold, the referee records an advantage and play continues.
- Otherwise, the foul stops play and awards a free kick.
- Advantage is a deterministic immediate decision; delayed rollback to the foul location is not implemented.

## Basic offside
- Evaluates the designated pass receiver at the moment the pass command is processed.
- Uses configurable attacking direction for each team.
- Checks attacking half, ball position and second-last opponent position.
- An offside pass is cancelled and awards a free kick to the defending team at the receiver position.
- This is a basic receiver-targeted implementation; it does not yet detect interfering with play, interfering with an opponent, rebounds/deflections, or the exact kick instant between fixed steps.

## Scope limits
This is the first referee/rules slice. Restart placement and execution are simplified: no throw-in animation or overhead legality, delayed advantage rollback, complete offside involvement criteria, or kickoff-after-goal sequence. Free-kick placement is simplified and no wall formation or encroachment movement is implemented. The ball is placed at the restart location and possession is assigned to the valid taker.

## Validation
Initial M8 CI run #860 validated the first implementation commit (Configure PASS, Build PASS, CTest 19/19 PASS). Final code HEAD validation pending.
