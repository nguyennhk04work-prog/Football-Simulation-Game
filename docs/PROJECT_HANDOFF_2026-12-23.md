# PROJECT HANDOFF — DỰ ÁN HỒI SINH
## Football Simulation Game

**Snapshot date:** 2026-12-23  
**Language:** Vietnamese project coordination; English code/documentation  
**Purpose:** Authoritative session-to-session engineering handoff. This document records verified repository state at the snapshot above. It is not a claim that the game is playable.

---

## 0. Read this first — immediate continuation protocol

The next session MUST:

1. Read this entire document before taking action.
2. Re-fetch PR #33, #34, #35 metadata and their current heads/bases. This document is a dated snapshot, not a substitute for live verification.
3. Confirm the current `main` HEAD and each PR's base/head SHA before modifying code.
4. Re-fetch CI runs for the exact current PR head SHA. Never carry a green CI result from an older SHA onto a newer commit.
5. Preserve the stacked dependency: PR #35 depends on PR #34. Do not retarget #35 to `main` or merge it ahead of #34.
6. Do not merge any PR, push to `main`, or alter a previously approved architectural decision without explicit user authorization.
7. Continue toward a real simulation vertical slice. Avoid spending another session on broad audits or documentation alone when a concrete, bounded implementation task is ready.
8. At the end of every response/work unit, update this handoff or create a new dated handoff commit/PR. The user explicitly requires a detailed handoff after every response to prevent context loss.

**Repository:** https://github.com/nguyennhk04work-prog/Football-Simulation-Game

**Snapshot main SHA:** `49773f7f51d3a85d21612cf36a34d1d087d45bf5`  
This SHA is the common base recorded on PR #33 and #34 at the time of verification. Re-verify live before relying on it.

---

## 1. Project mission and engineering mandate

Build a football simulation game whose match outcomes emerge from a deterministic, engine-independent simulation core. The target is not merely a collection of menus, player cards, or a visual football scene. The core must eventually simulate football as a coherent system and expose state/events to a presentation layer.

The user has delegated technical direction and prioritization. The engineering team should make sensible implementation decisions independently, report risks clearly, and keep the project moving toward playable football rather than repeatedly asking the user to choose low-level implementation details.

### Product/technical direction

- Simulation-first and offline-first.
- Engine-independent C++ simulation core.
- Simulation is the source of truth; rendering/animation must not decide match outcomes.
- Deterministic behavior and repeatable tests are foundational.
- Unreal Engine 5.9 is the intended presentation/prototype target under the previously approved DEC-026 direction, but integration is gated on a stable core loop.
- A passing C++ CI suite is evidence of build/test correctness only. It is not evidence of a playable game.
- No claim of a playable vertical slice without runtime evidence.

### Target first playable vertical slice

The first meaningful match slice should demonstrate:

1. Match can be created and kicked off.
2. Match clock advances in sync with accepted simulation time.
3. Ball moves under physics.
4. Players move through explicit control/motion state.
5. Ball/player and player/world interactions are simulated deterministically.
6. Player decision logic selects actions from the game state.
7. Match events are emitted and consumed.
8. Match lifecycle reaches half-time and full-time correctly.
9. A visible runtime client can present the simulation without becoming the source of truth.

The current implementation is far earlier than this complete slice. Current code has a match lifecycle, a ball/world-step coordinator, and translating player capsules, but not yet a complete 22-player football match.

---

## 2. Verified GitHub state at snapshot

### Pull request summary

| PR | Purpose | Base | Head SHA | Status at snapshot | CI evidence |
|---|---|---|---|---|---|
| #33 | CCD rounded separating-contact correction | `main` @ `49773f7` | `1afb38c9fec2633333fce17d46c1e856d1a8e2b0` | OPEN, DRAFT, not merged, mergeable | Run #581 SUCCESS |
| #34 | Deterministic match lifecycle core | `main` @ `49773f7` | `e58df3b13ee096c446c39e626d9fd8fadd93b88c` | OPEN, DRAFT, not merged, mergeable | Run #583 SUCCESS |
| #35 | Match simulation tick coordinator | `feature/match-core-lifecycle` @ `e58df3b` | `a7cc29c9c31b8f6480c9bdaa3272a116906f8e1f` | OPEN, DRAFT, not merged, mergeable | Run #586 SUCCESS |

PR URLs:
- #33: https://github.com/nguyennhk04work-prog/Football-Simulation-Game/pull/33
- #34: https://github.com/nguyennhk04work-prog/Football-Simulation-Game/pull/34
- #35: https://github.com/nguyennhk04work-prog/Football-Simulation-Game/pull/35

### PR #33 — CCD correction

- Branch: `fix/ccd-rounded-separating-contact-mainline`
- Head: `1afb38c9fec2633333fce17d46c1e856d1a8e2b0`
- Base: `main` at `49773f7f51d3a85d21612cf36a34d1d087d45bf5`
- PR metadata: OPEN, not merged, DRAFT, mergeable.
- 5 commits, 5 changed files, +63/-7 at snapshot.
- CI run #581, run ID `51278294813`, completed SUCCESS.
- Jobs: Clang, GCC, MSVC. Configure/build/test passed on all three compiler jobs; platform-specific unused setup/configure steps were skipped as expected.
- Scope: rounded initial-overlap/separating-contact handling; rejects capsule exit roots; retains entering roots and later re-contact; adds regressions including unsupported inelastic resting-contact behavior.
- Important scope boundary: this does not implement general resting-contact/manifold support.

### PR #34 — Match Core Lifecycle

- Branch: `feature/match-core-lifecycle`
- Head: `e58df3b13ee096c446c39e626d9fd8fadd93b88c`
- Base: `main` at `49773f7f51d3a85d21612cf36a34d1d087d45bf5`
- PR metadata: OPEN, not merged, DRAFT, mergeable.
- 5 commits, 4 changed files, +181/-0 at snapshot.
- CI run #583, run ID `51278975412`, completed SUCCESS.
- Job `build-and-test`: Configure, Build and Test all SUCCESS.
- Introduces deterministic match lifecycle and clocks:
  - `Scheduled`
  - `FirstHalf`
  - `HalfTime`
  - `SecondHalf`
  - `FullTime`
  - `Abandoned`
- Explicit half duration is supplied by config; no competition-specific duration is silently assumed.
- Match clock and period clock advance deterministically; advancement clamps at period boundary and reports unused time.
- Not included: score/goals, stoppage time, added time, extra time, penalties, rules/referee, player AI, tactics, persistence or presentation.

### PR #35 — Match Simulation Tick Coordinator

- Branch: `feature/match-simulation-tick`
- Head: `a7cc29c9c31b8f6480c9bdaa3272a116906f8e1f`
- Base: `feature/match-core-lifecycle` at `e58df3b13ee096c446c39e626d9fd8fadd93b88c`
- PR metadata on latest snapshot query: OPEN, not merged, DRAFT, mergeable.
- 7 commits, 4 changed files, +339/-0 at snapshot.
- CI run #586, run ID `51280031450`, completed SUCCESS.
- Job `build-and-test`: Configure, Build and Test all SUCCESS.
- New test source was committed and corrected in follow-up commits; the exact final head above is the SHA validated by run #586.
- PR purpose: own `MatchCore` plus world state, call `stepWorld`, advance clocks by the actual accepted world elapsed time, cap at the current half boundary, return unprocessed time and surface world contact events/status.
- PR #35 is intentionally stacked on #34. The base must remain the #34 branch/head until integration strategy is deliberately changed.
- Scope boundary: one ball, translating player capsules, optional infinite static plane; not yet a complete match.

### Dependency graph and integration order

```text
main @ 49773f7
 ├── PR #33: CCD correction (independent)
 └── PR #34: Match Core Lifecycle
       └── PR #35: Match Simulation Tick (stacked on #34)
```

Do not merge #35 before #34. PR #33 is independent. No PR was merged during this work. No direct changes were made to `main`.

### CI links

- #33 run #581: https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51278294813
- #34 run #583: https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51278975412
- #35 run #586: https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51280031450

---

## 3. Current code architecture — verified from GitHub source

### 3.1 MatchCore

Files:
- `Source/FootballSimCore/include/FootballSimCore/MatchCore.h`
- `Source/FootballSimCore/src/MatchCore.cpp`
- `Tests/FootballSimCore/MatchCoreTests.cpp`

Responsibilities:
- Own match phase.
- Own match clock and period clock.
- Validate lifecycle transitions.
- Clamp time advancement to half duration.
- Return advanced and unused seconds.

API observed:
- `MatchCore(MatchCoreConfig)`
- `kickOff()`
- `startSecondHalf()`
- `advance(double deltaSeconds)`
- `abandon()`
- `state()`
- `config()`

`MatchCoreConfig` contains explicit `halfDurationSeconds`. `MatchState` contains `phase`, `matchClockSeconds`, `periodClockSeconds`.

### 3.2 WorldStep

Files:
- `Source/FootballSimCore/include/FootballSimCore/WorldStep.h`
- `Source/FootballSimCore/src/WorldStep.cpp`
- `Tests/FootballSimCore/WorldStepTests.cpp`

Observed input model:
- One `SphereCollider` ball and `CollisionBodyState`.
- A vector of `WorldPlayerBody`, each containing stable ID, `CapsuleCollider`, body velocity/inverse mass and collision filter.
- Restitution, friction, contact iteration budget.
- Ball ID and collision filter.
- Optional infinite `PlaneCollider`.
- Constant ball acceleration.

Observed output model:
- `WorldStepStatus::Completed` or `ContactIterationLimitReached`.
- `elapsedSeconds` and `remainingSeconds`.
- Updated ball geometry/body.
- Updated player bodies/capsules.
- Contact events with timestamp, IDs, geometry, normal/friction impulse and target.

Observed behavior:
- Validates time, coefficients, contact budget, ball geometry, body state, acceleration, player IDs and capsule geometry.
- Player capsules translate linearly from body velocity; no capsule rotation is modeled.
- Ball can use constant acceleration.
- Contact search/resolution is deterministic, with player ID tie-breaking for equal-time contacts.
- Contact iteration exhaustion returns partial progress and remaining time rather than pretending the full requested duration was simulated.
- Some accelerated resting-contact cases are explicitly rejected as unsupported.

Explicit limitations documented in source:
- No angular response.
- No positional correction.
- No finite pitch bounds.
- No 2D-player-to-3D-rig mapping.
- Player capsule translation is linear and orientation does not change.

### 3.3 MatchSimulation

Files:
- `Source/FootballSimCore/include/FootballSimCore/MatchSimulation.h`
- `Source/FootballSimCore/src/MatchSimulation.cpp`
- `Tests/FootballSimCore/MatchSimulationTests.cpp`

Responsibilities:
- Own a `MatchCore`.
- Own persistent ball and player world state.
- Build `WorldStepInput` from current state/config.
- Run `stepWorld`.
- Advance match clocks only by `WorldStepResult.elapsedSeconds`.
- Commit returned world state.
- Return phase transition, status, requested/simulated/unprocessed time and events.

Config fields observed:
- `MatchCoreConfig match`
- `restitution`
- `frictionCoefficient`
- `maxContactIterations`
- `ballId`
- `ballFilter`
- optional `staticPlane`
- `ballAcceleration`

Public API observed:
- constructor with config and initial state
- `kickOff()`
- `startSecondHalf()`
- `tick(double deltaSeconds)`
- `abandon()`
- read-only accessors for match state, ball, ball body and players.

Important transactional design:
- `stepWorld` is called using copied input/state.
- Persistent state is only committed after `stepWorld` returns.
- If `stepWorld` throws during validation, match clock and persistent world state remain unchanged.
- If `stepWorld` returns iteration-limit partial progress, that accepted partial progress is committed and the clocks advance by the same elapsed duration.

### 3.4 Build/test registration

Root `CMakeLists.txt` registers:
- `football_sim_core`
- `match_core_tests`
- `match_simulation_tests`

PR #35 adds `MatchSimulation.cpp` to the core library and registers the match simulation test executable with CTest. Existing compiler warning policy includes warnings-as-errors for GCC/Clang and MSVC.

---

## 4. Test coverage and evidence

### MatchSimulation tests in final PR #35 head

Verified tests include:

1. Scheduled match cannot tick.
2. First-half tick clamps at half-time.
3. Match clock advances by the same duration as world simulation.
4. Ball position advances consistently.
5. Half-time blocks ticking.
6. Second-half continuation preserves world state and accumulates match/period clocks correctly.
7. Zero, negative and infinite delta are rejected.
8. Abandonment changes lifecycle and preserves accumulated clock.
9. Abandoned match cannot tick.
10. Contact iteration budget exhaustion is surfaced.
11. Partial progress is positive and less than requested duration in the constructed contact scenario.
12. Unprocessed duration is reported and conserves requested time with simulated duration.
13. Match clock and period clock advance only by accepted partial world progress.
14. Contact events processed before iteration exhaustion remain available.
15. Invalid player capsule input causes WorldStep rejection.
16. Rejected WorldStep leaves match clock, period clock, ball position, ball velocity and persistent player state unchanged.

### Known coverage gaps — not confirmed defects

These were identified in review and should be considered for later tests:
- Floating-point behavior extremely close to half-time/full-time boundaries.
- Multiple simultaneous contacts and deterministic tie-breaking at the MatchSimulation layer.
- More exhaustive partial-progress scenarios with repeated collisions and different contact budgets.
- Explicit validation of event timestamps against match clock and world elapsed time.
- Long-duration stability and determinism/replay comparisons.

Do not describe these gaps as known bugs. PR #35 final head CI run #586 is green, but tests cannot prove all physical/gameplay behaviors.

### Validation limitations

- Connector-based GitHub workflow: no local build was run in the recorded session.
- CI run #586 is the authoritative validation for PR #35 head `a7cc29c...`.
- Any new commit invalidates the assumption that this CI result validates the new head. Re-fetch the run for the exact SHA.

---

## 5. Work completed in the latest session

1. Re-queried PR #33, #34 and #35 metadata.
2. Verified PR #33/#34/#35 were all OPEN, not merged and DRAFT.
3. Verified PR #35 base is still #34 branch at `e58df3b...`; latest head is `a7cc29c...`.
4. Added MatchSimulation regression coverage for partial progress when contact iteration budget is exhausted.
5. Added rollback regression coverage for rejected WorldStep input.
6. Corrected newline escaping in the test source in a follow-up commit.
7. Re-fetched the test file from GitHub to verify the final text.
8. Re-fetched workflow runs by exact head SHA.
9. Verified #33 run #581, #34 run #583 and #35 run #586 all completed SUCCESS.
10. Inspected workflow job steps:
    - #33: GCC, Clang and MSVC jobs all built and tested successfully.
    - #34: Configure, Build and Test all passed.
    - #35: Configure, Build and Test all passed.
11. Created documentation branch `docs/comprehensive-project-handoff-2026-12-23` from PR #35 head `a7cc29c...` to preserve this handoff without pushing to `main`.

No PR was merged. No code was pushed to main.

---

## 6. Decisions and constraints that must remain stable

1. The simulation core remains engine-independent C++.
2. Match simulation owns authoritative match/world state; presentation consumes state/events.
3. Determinism is a design requirement, not an optional optimization.
4. Time must advance based on accepted simulation elapsed time, not blindly on requested frame delta.
5. Unprocessed time must never silently leak across half-time.
6. Partial progress from an iteration-limited world step must be explicit.
7. Rejected simulation input must not partially mutate persistent state.
8. Keep PR dependency relationships intact.
9. Do not claim the simulation is a playable football match at this stage.
10. Unreal Engine 5.9 integration remains downstream of a stable core loop, following DEC-026.
11. Do not invent competition-specific match duration, football laws, rating formulas, player data schema or production database decisions.
12. Do not replace or weaken existing tests merely to make CI green.
13. Do not silently change public APIs across modules; update callers/tests and record architectural decisions.

---

## 6A. Existing PlayerMotion module — inspected in this session

This is an important correction to the roadmap: **PlayerMotion already exists as a standalone module**. The next task is integration into the match/world tick, not writing a new movement simulator from scratch.

Files:
- `Source/FootballSimCore/include/FootballSimCore/PlayerMotion.h`
- `Source/FootballSimCore/src/PlayerMotion.cpp`
- `Tests/FootballSimCore/PlayerMotionTests.cpp`

Current public types:
- `Vec2 { double x, y; length(); isFinite(); }`
- `PlayerMotionState { Vec2 position; Vec2 velocity; double headingRadians; }`
- `MovementInput { Vec2 requestedAcceleration; optional<double> desiredHeadingRadians; double brakingIntensity; }`
- `MovementConfig { maxAcceleration; maxSpeed; maxTurnRateRadiansPerSecond; maxBrakingDeceleration; }`
- `PlayerMotionSimulator(MovementConfig)`
- `step(state, input, dtSeconds) -> PlayerMotionState`
- `config() const`

Observed movement semantics:
- Semi-implicit Euler: velocity is updated before position.
- Requested acceleration is magnitude-clamped to configured maximum.
- Velocity magnitude is clamped to maximum speed.
- Braking is normalized to [0,1], opposes post-acceleration velocity, and cannot reverse it.
- Desired heading follows the shortest angular path and is clamped by max turn rate times dt.
- All key inputs/configuration are validated; non-finite output throws overflow_error.
- Caller owns the fixed-step schedule; simulator requires positive dt.

Existing PlayerMotion tests cover:
- Semi-implicit integration.
- Acceleration cap.
- Speed cap.
- Zero input preserving momentum.
- Deterministic replay.
- Full and partial braking, no reversal.
- Braking input validation.
- Heading wrap/shortest path, turn-rate limit, no-target behavior.
- Invalid config, dt and non-finite input.

### Integration gap — next task

PlayerMotion is not yet connected to `MatchSimulation` or `WorldStep`. The current world model uses `Vec3` positions/velocities and translating `CapsuleCollider`; PlayerMotion is 2D `Vec2`. Do not silently assume a coordinate mapping or silently overwrite physics results.

Before implementation:
1. Inspect `BallMotion.h` for the canonical `Vec3` definition and coordinate conventions used by existing tests.
2. Define an explicit field-plane mapping for PlayerMotion (likely XY, with capsule Z/height preserved), and document/test it.
3. Add per-player control-intent and movement-config/state ownership to a suitable orchestration layer; avoid storing AI decisions inside the physics body.
4. Compute desired movement deterministically for a fixed dt, then feed resulting planar velocity into WorldStep player bodies.
5. Let WorldStep resolve ball/player collision and update final body velocity/capsule translation. Reconcile the resulting world state back into PlayerMotion state without discarding collision impulses.
6. Ensure capsule endpoints translate consistently with planar displacement; preserve vertical geometry.
7. Decide explicitly how heading affects capsule orientation. Current WorldStep does not rotate capsules, so do not claim heading-driven collision geometry until rotation support exists.
8. Add multi-player integration tests: stable player ID ordering, no-intent momentum, acceleration/speed/braking caps, collision impulse feedback, and deterministic replay.
9. Test failure/rollback semantics across both motion integration and WorldStep before committing state.

Do not merely call PlayerMotion and then discard its state. Do not run PlayerMotion after WorldStep in a way that overwrites collision-resolved velocity. The update order and state reconciliation are the central architectural design questions.

## 7. Immediate next engineering work

### Phase A — close out current match tick foundation

Priority order:

A1. Re-verify PR #35 and exact CI #586 at session start.  
A2. Review the final diff for correctness, especially the newly added contact-budget and rollback tests.  
A3. Inspect `WorldStep` and existing player-motion-related modules/APIs before designing integration. Do not assume filenames or types.  
A4. Add only high-value numerical regressions if review reveals a concrete gap; avoid expanding tests indefinitely without a failure hypothesis.  
A5. Keep #35 stacked on #34; do not merge without user approval.

### Phase B — Player Motion Integration (next major implementation)

Goal: separate player intent/control from physics integration.

Before coding:
- Discover current player-related headers/source/tests and their exact contracts.
- Identify existing velocity, acceleration, movement limits, body state, capsule transform and ID models.
- Avoid duplicating existing math/physics types.
- Define deterministic input/output contract and update order.

Target conceptual flow:

```text
Player State + Control Intent
          |
          v
     Player Motion
          |
          v
  Desired body velocity / movement
          |
          v
       WorldStep
          |
          v
  Updated capsule + body state
          |
          v
      MatchSimulation
```

Expected behavior:
- Control intent is not physics state.
- Motion produces bounded, deterministic movement commands/state.
- Physics/world collision remains authoritative for final positions and velocities.
- No direct transform teleport that bypasses collision.
- Multi-player tests must be deterministic and independent of entity iteration order where practical.
- Add tests for acceleration/deceleration, direction changes, speed caps, zero intent, invalid inputs and interaction with collisions, based on the chosen API.

Do not start Player Decision AI until player motion state and update order are stable.

### Phase C — Player Decision AI

Only after Player Motion is integrated:
- Perception snapshot.
- Decision cadence/scan frequency.
- Context evaluation.
- Action selection.
- Explicit action/intent output.
- Diagnostics/reason codes for deterministic tests.
- No direct mutation of physics state by AI.

### Phase D — Team tactics and match rules

After basic individual behavior:
- Team shape and role constraints.
- Possession/support/pressing/marking principles.
- Rule/event system (goals, out-of-play, fouls, restart) as separate deterministic modules.
- Keep rules from being hidden inside rendering or low-level collision code.

### Phase E — Full vertical slice and Unreal prototype

Only after core match loop is coherent:
- Build match setup and runtime adapter.
- Render 22 players and ball using simulation snapshots.
- Consume match events for presentation/audio/animation.
- Demonstrate kickoff, movement, contacts, AI actions, goals/restarts and full-time.
- Capture runtime evidence before calling it playable.

---

## 8. Definition of done for engineering tasks

A task is not complete merely because a commit exists.

For each implementation:
- Scope and intended invariants stated.
- Existing API and dependency graph inspected.
- Deterministic regression tests added/updated.
- CMake registration correct where applicable.
- CI checked on the exact final commit SHA.
- PR base/head relationship verified.
- No unrelated changes or hidden behavior.
- Handoff updated with commit, files, test evidence, limitations and next action.

For the first playable vertical slice:
- A real executable/runtime session must show the match loop.
- Simulation state must progress independently of presentation frame rate.
- Repeated deterministic runs with same seed/input must produce the same authoritative outcomes.
- At least the essential football loop is observable: match lifecycle, ball movement, player movement, collisions, AI decisions, events and match end.

---

## 9. Session-start checklist

Copy this checklist into the next session and execute it:

- [ ] Read this handoff.
- [ ] Fetch live PR #33/#34/#35 metadata.
- [ ] Fetch live main branch head SHA.
- [ ] Confirm #35 base still points to #34.
- [ ] Fetch workflow run for exact PR #35 head SHA.
- [ ] Inspect current review threads and checks.
- [ ] Inspect player-motion-related source files and tests.
- [ ] Write a bounded implementation plan with concrete acceptance tests.
- [ ] Implement on a correctly based feature branch; never on main.
- [ ] Run/verify CI for exact final SHA.
- [ ] Update this handoff and provide a full user-facing handoff in every response.

---

## 10. Current honest project assessment

**What exists:** deterministic C++ collision/world-step foundations, a match lifecycle/clock, and a coordinator that advances match time and world state together. CI is green on the three open PR heads recorded above.

**What does not yet exist as a verified complete feature:** a full 22-player match simulation, player movement controller integrated into the tick, decision AI, team tactics, complete football rules/events, score/goals/restarts, a production runtime presentation, or a playable Unreal prototype.

**Current highest-value next step:** complete the final review of PR #35, then implement Player Motion Integration using the actual existing player APIs. This moves the project from a ball/world physics demonstrator toward a football match simulation.

---

*End of snapshot. Update this document whenever repository state changes materially. Never rewrite historical CI evidence as if it applies to a later commit.*


---

## 11. Session revalidation addendum — 2026-12-23 (later session)

This addendum supersedes earlier *current-state* statements in this snapshot where they conflict. Historical commit and CI evidence above remains historical evidence.

### 11.1 Fresh GitHub state

Re-queried open PR metadata:

| PR | Head branch / SHA | Base branch / SHA | State |
|---|---|---|---|
| #33 | `fix/ccd-rounded-separating-contact-mainline` / `1afb38c9fec2633333fce17d46c1e856d1a8e2b0` | `main` / `49773f7f51d3a85d21612cf36a34d1d087d45bf5` | OPEN, DRAFT, unmerged, mergeable |
| #34 | `feature/match-core-lifecycle` / `e58df3b13ee096c446c39e626d9fd8fadd93b88c` | `main` / `49773f7f51d3a85d21612cf36a34d1d087d45bf5` | OPEN, DRAFT, unmerged, mergeable |
| #35 | `feature/match-simulation-tick` / `a7cc29c9c31b8f6480c9bdaa3272a116906f8e1f` | `feature/match-core-lifecycle` / `e58df3b13ee096c446c39e626d9fd8fadd93b88c` | OPEN, DRAFT, unmerged, mergeable |
| #36 | `docs/comprehensive-project-handoff-2026-12-23` / `775793d302ea1b2bc9f52266520217d5ac486872` | `feature/match-simulation-tick` / `a7cc29c9c31b8f6480c9bdaa3272a116906f8e1f` | OPEN, DRAFT, unmerged, mergeable |

PR #36's mergeability has changed from the earlier observed `false` to `true` on this fresh query. No merge was attempted. PR #33–#36 have no inline review threads in the fresh review-thread query; PR #36 has no submitted review records. This does not imply approval or readiness to merge.

Fresh workflow-run lookup by exact recorded HEAD returned:
- #33: run #581 / ID `51278294813`, completed SUCCESS.
- #34: run #583 / ID `51278975412`, completed SUCCESS.
- #35: run #586 / ID `51280031450`, completed SUCCESS.
- #36: no workflow run returned for its documentation commit.

The default-branch README was fetched again; its reported blob SHA is `c3ad35daae3cc2fd3797f67fc6bc33e88a47beb5`. The mainline SHA remains the base SHA reported by the current PR #33/#34 metadata above. No branch was changed and no PR was merged.

### 11.2 Player Motion integration — source inspection findings

The existing `PlayerMotion` implementation is a standalone 2D semi-implicit Euler integrator. It updates velocity using requested acceleration and braking, clamps speed, then advances position using the updated velocity; heading follows the shortest angular path under a turn-rate limit.

The current `WorldStep` implementation:
- represents players as 3D translating capsules with a 3D collision-body velocity;
- treats each player's velocity as constant over the remaining WorldStep interval;
- translates capsules by that velocity up to each ball contact and through the remaining interval;
- can stop with `ContactIterationLimitReached` after positive partial elapsed time;
- may change a player's 3D body velocity due to ball/player normal and friction impulses.

Therefore a direct one-call-per-match-tick integration is unsafe: a full-tick PlayerMotion update can be committed even when WorldStep accepts only partial time, and copying PlayerMotion velocity back after WorldStep can erase collision response.

### 11.3 Integration constraints / design gate

Before implementation, the next feature must make these contracts explicit and test them:

1. **Coordinate mapping:** define which world plane maps to PlayerMotion's Vec2 axes; preserve capsule vertical geometry and do not infer capsule rotation from heading.
2. **State ownership:** keep player control intent and PlayerMotion heading/movement state in the match orchestration layer; keep collision-resolved 3D body velocity authoritative after WorldStep.
3. **Time accounting:** use bounded fixed substeps, and commit movement state only for elapsed time accepted by WorldStep. A contact-iteration-limited substep must not advance heading, acceleration state, or match time beyond accepted elapsed time.
4. **Collision feedback:** WorldStep's post-contact body velocity must be fed back into the persistent motion state; never overwrite it with a pre-contact candidate velocity.
5. **Transactional behavior:** rejected WorldStep input must leave match clock, ball, capsules, body velocities, and motion/heading states unchanged.
6. **Determinism:** stable player-ID association, deterministic control-intent order, replay tests, and exact elapsed/unprocessed time conservation.
7. **Geometry scope:** heading currently does not rotate capsules. Any future orientation-aware capsule geometry is a separate physics feature and must not be claimed by this integration.

A critical numerical detail remains: the current PlayerMotion step integrates over the full supplied `dt`, while WorldStep can terminate inside that interval. The implementation must define and test the partial-substep rule before code is merged; merely re-running the integrator for the shorter elapsed duration is not automatically equivalent to the trajectory WorldStep already simulated.

### 11.4 Immediate next action

Implement Player Motion Integration on a new feature branch based on the freshly verified PR #35 head, after settling the fixed-substep / partial-progress contract. Keep PR #34 → #35 dependency order intact. Do not merge PRs or modify `main` as part of this work. After code changes, run CI and verify the exact final head before updating this handoff again.


---

## 12. Deeper Player Motion integration contract — design conclusion (2026-12-23)

After inspecting the complete current `PlayerMotion`, `MatchSimulation`, and `WorldStep` APIs and implementation, the safest first integration strategy is **transactional adaptive fixed substeps**, not committing partial WorldStep progress.

### 12.1 Coordinate mapping

The existing static-plane default normal is +Z and the world uses 3D `Vec3`; the initial planar player-motion adapter will therefore map:
- `PlayerMotionState.position.x` ↔ world X;
- `PlayerMotionState.position.y` ↔ world Y;
- player vertical position / capsule segment endpoints' Z remain owned by the 3D capsule;
- heading is planar metadata only and does not rotate the capsule.

A player's planar reference point should be defined consistently (initial proposal: midpoint of capsule segment endpoints projected onto XY). The implementation must validate the initial motion position against the capsule-derived position or explicitly define one as authoritative; do not silently accept disagreement.

### 12.2 Substep / partial-progress rule

For each requested tick, use a configured maximum fixed substep (h). For each substep attempt:

1. Snapshot all persistent match, world, and player-motion state.
2. Compute candidate PlayerMotion states for duration (h), using the current control intent.
3. Build WorldStep player bodies using candidate planar velocities while preserving vertical velocity and capsule geometry.
4. Run WorldStep for (h).
5. If WorldStep returns `Completed`, commit the whole substep atomically:
   - use the WorldStep capsules and collision-resolved body velocities as authoritative world state;
   - reconcile persistent PlayerMotion planar position/velocity from that committed world state;
   - commit candidate heading;
   - advance MatchCore by exactly (h).
6. If WorldStep returns `ContactIterationLimitReached`, discard the entire attempted substep (including its partial ball/player/event output), halve (h), and retry from the exact pre-attempt snapshot.
7. Enforce a configured minimum substep and bounded retry count. If still unable to complete, stop the tick without committing that attempted substep; report prior fully committed time and the remainder as unprocessed, while surfacing the iteration-limit status.

This avoids the mathematically inconsistent case where PlayerMotion has integrated a full interval but WorldStep has advanced only a fraction using the full-interval candidate velocity. It also avoids committing a partially simulated contact event whose corresponding player-motion state cannot be reconstructed exactly.

### 12.3 Determinism and semantics

- Retry order and subdivision rule must be deterministic (halve the attempted interval; no wall-clock or random adaptation).
- Events from failed attempts must never leak into committed tick results.
- A successful retry commits only its successful WorldStep events, with event timestamps offset by already committed substep time in the enclosing tick.
- The requested time must be conserved: `simulatedSeconds + unprocessedSeconds == requestedSeconds` within the established floating-point tolerance, including period-boundary clamping.
- A period boundary must cap the final substep exactly; never simulate beyond half-time.
- The fixed-step size, minimum step and retry limit must be validated configuration, not hidden constants.
- Collision-resolved 3D velocity is authoritative after commit. Motion state must be reconciled from it before the next substep, so impulses are not overwritten.
- This strategy may return less progress when the minimum substep is reached; that is preferable to silently corrupting synchronized state.

### 12.4 Implementation boundary

The first integration should add per-player movement configuration/state and a way to provide control intent to MatchSimulation, keyed by stable player ID. Reject duplicate or missing player IDs deterministically. Preserve existing MatchSimulation construction/use when no motion controllers are configured, or make the new mode explicit and validated.

Required tests before opening a PR:
- planar XY mapping and preserved capsule Z endpoints;
- semi-implicit movement over a completed substep;
- speed/acceleration/braking/turn-rate constraints remain those of PlayerMotion;
- WorldStep collision impulse is reconciled into persistent motion velocity;
- failed partial attempt is fully discarded (including events and clock);
- adaptive retry completes a case that fails at the initial substep size;
- minimum-substep exhaustion leaves the failed attempt unchanged;
- deterministic replay with stable IDs and reversed input/player vector order;
- exact period-boundary clamping and requested/simulated/unprocessed time conservation;
- invalid input/configuration rollback.

No PlayerMotion integration code has been committed yet. This is the approved engineering direction for the implementation branch, subject to the existing project rule that material architectural changes remain traceable in the PR and tests.


---

## 13. Player Motion integration implementation started — PR #37 (2026-12-23)

### 13.1 PR and branch

- PR #37: https://github.com/nguyennhk04work-prog/Football-Simulation-Game/pull/37
- Title: Integrate player motion into match simulation
- Branch: `feature/player-motion-match-integration`
- Base: `feature/match-simulation-tick` at `a7cc29c9c31b8f6480c9bdaa3272a116906f8e1f`
- HEAD at creation / latest verified compare: `1a64f4db9e33938e314c0496e66b1bd30eeff90c`
- OPEN, DRAFT, not merged.
- GitHub initially reported `mergeable=false`; no merge attempted. This may be transient or indicate conflict and must be rechecked.
- Six commits ahead of base, zero behind; three changed files, +311/-27.
- No workflow run was returned yet for exact HEAD `1a64f4d...`. Do not claim CI pass or local build.

### 13.2 Files changed

1. `Source/FootballSimCore/include/FootballSimCore/MatchSimulation.h`
2. `Source/FootballSimCore/src/MatchSimulation.cpp`
3. `Tests/FootballSimCore/MatchSimulationTests.cpp`

### 13.3 Implemented API / behavior

- Added optional `PlayerMotionControllerConfig` keyed by stable player ID.
- Added max/min player-motion substep and bounded retry configuration.
- Added `setPlayerMovementInput(playerId, input)`.
- Added read-only `playerMotionState(playerId)`.
- When no motion controllers are configured, legacy MatchSimulation tick path remains in use.
- When controllers are configured:
  - derive initial planar position from capsule segment midpoint XY;
  - derive planar velocity from 3D body velocity XY;
  - preserve capsule Z geometry;
  - compute candidate PlayerMotion state;
  - pass candidate XY velocity to WorldStep;
  - commit only when WorldStep reports Completed for the entire attempted substep;
  - on iteration-limit partial progress, discard the entire attempt and halve dt;
  - reconcile persistent position and velocity from committed capsule/body state;
  - commit heading only with a completed substep;
  - offset committed contact event timestamps by prior committed substep duration.
- Controller runtimes are sorted by player ID for deterministic iteration.
- Unknown player IDs and duplicate controlled IDs are rejected.

### 13.4 Tests added

- Controlled player acceleration and semi-implicit displacement.
- Heading respects turn-rate limit.
- Capsule lower/upper Z endpoints remain unchanged.
- Motion state position/velocity reconcile from committed world state.
- Setting input for an uncontrolled player is rejected.

### 13.5 Immediate review concerns / test gaps

This is an initial implementation slice, not yet validated by CI. Review carefully:
1. Add a test proving adaptive retry actually succeeds after the initial larger substep hits the contact iteration limit.
2. Add a test proving failed partial attempts leak neither world state nor contact events.
3. Add a collision-impulse feedback test proving reconciled velocity uses WorldStep output.
4. Add deterministic replay and reversed input/player-vector order tests.
5. Validate controller input in the constructor, not only when the first tick occurs.
6. Confirm period-boundary behavior and exact time conservation with multiple successful substeps.
7. Check the floating-point termination conditions for tiny positive remaining durations.
8. Revisit whether initial motion position should be validated against capsule midpoint or derived as implemented; current implementation derives it.
9. Review exception safety if a post-WorldStep invariant check throws during commit. The commit path should not partially mutate persistent state before all lookups/validation succeed.
10. Recheck GitHub mergeability and CI on the exact final HEAD.

No CI success is established for PR #37 yet. Do not merge. Continue tests and source review before considering it ready.


---

## 14. PR #37 CI result and refreshed state — 2026-12-23

- PR #37 remains OPEN and DRAFT.
- Latest queried mergeability: `true`.
- HEAD remains `1a64f4db9e33938e314c0496e66b1bd30eeff90c`.
- Base remains PR #35 HEAD `a7cc29c9c31b8f6480c9bdaa3272a116906f8e1f`.
- GitHub Actions run #587, ID `51281568767`, completed SUCCESS for the exact PR #37 HEAD.
- Job `build-and-test`: Configure SUCCESS, Build SUCCESS, Test SUCCESS.
- This establishes compile and current automated test success for this exact commit only. It does not establish gameplay completeness or runtime playability.
- No PR was merged.
- Handoff document update itself is on the documentation branch; it does not alter PR #37 runtime HEAD.

### Next engineering step

Do not immediately merge PR #37. Strengthen its tests before considering it ready:
1. Adaptive retry success after a larger attempted substep returns partial progress.
2. Discarded partial-attempt world changes and contact events are not observable.
3. Collision response is reconciled into persistent player velocity.
4. Deterministic replay under reversed initial player vector / controller order.
5. Constructor validation for initial control intents.
6. Multi-substep period-boundary and time-conservation regression.
7. Review transaction exception safety and floating-point loop termination.

Current honest status: PlayerMotion is integrated in an initial form and its first PR CI is green; the deeper retry/collision/determinism cases remain to be added and reviewed.


---

## 15. PR #37 follow-up hardening — current HEAD update (2026-12-23)

PR #37 received additional implementation hardening after the first green CI run:
- Constructor now validates each configured initial movement input before accepting the controller.
- Motion reconciliation is staged and validated against the WorldStep result before persistent ball/player/motion state is committed, reducing the chance of partial mutation if a controlled player is unexpectedly absent.
- Added a constructor regression test for invalid initial braking input.
- Corrected the test to avoid an unused local variable under warnings-as-errors.

Current PR #37 state at latest query:
- HEAD: `22e664644d2f7e7903fd838a6d7aa8bd86f5081a`
- Base: `a7cc29c9c31b8f6480c9bdaa3272a116906f8e1f`
- OPEN, DRAFT, unmerged.
- GitHub latest mergeability field: `false`; recheck before diagnosing, no merge attempted.
- Eight commits ahead, zero behind at the compare immediately before the last small test-only commit.
- The prior CI #587 PASS applies to earlier HEAD `1a64f4d...` only. No CI run had yet been returned for current HEAD `22e6646...` at this update. Do not claim current HEAD is green.

Next: fetch workflow runs for the exact current HEAD; if no run appears, inspect PR checks/workflow trigger. Continue with adaptive-retry, discarded-attempt, collision-feedback and deterministic replay tests. No merge.


---

## 16. Current CI monitoring — PR #37 HEAD 22e6646 (2026-12-23)

Exact current PR #37 HEAD `22e664644d2f7e7903fd838a6d7aa8bd86f5081a` has GitHub Actions run #590 (ID `51281841691`).
Latest job poll:
- Set up job: SUCCESS
- Checkout: SUCCESS
- Configure: SUCCESS
- Build: IN_PROGRESS
- Test: PENDING

No final conclusion yet. Do not carry forward run #587's success from the earlier SHA as evidence for this new HEAD. Poll run #590 and record the final Configure / Build / Test result against this exact SHA.


---

## 17. PR #37 exact-head CI completed — 2026-12-23

The CI poll completed for current PR #37 HEAD `22e664644d2f7e7903fd838a6d7aa8bd86f5081a`:

- Run #590 / ID `51281841691`: COMPLETED SUCCESS.
- Configure: SUCCESS.
- Build: SUCCESS.
- Test: SUCCESS.
- Final PR metadata re-query: OPEN, DRAFT, unmerged, `mergeable=true`.
- Base remains `feature/match-simulation-tick` at `a7cc29c9c31b8f6480c9bdaa3272a116906f8e1f`.

This supersedes the in-progress status recorded in section 16. CI green is for exact HEAD `22e6646...`. PR #37 is still not to be merged yet: adaptive retry, discarded partial-attempt isolation, collision feedback and deterministic-order tests remain important review gates. No merge was attempted.


---

## 18. PR #37 expanded regression coverage — 2026-12-23

Current implementation branch HEAD:
`d4daca504b9dfb07e949b3d77bac93bdc55c690a`

Added test scenarios to `Tests/FootballSimCore/MatchSimulationTests.cpp`:
1. Collision-resolved velocity feeds back into PlayerMotion state.
2. Deterministic replay remains invariant when controller configuration order and initial player vector order are reversed.
3. Adaptive retry scenario with a dynamic sequence of player contact then static-plane contact:
   - maximum contact iteration budget is one;
   - full-size attempt encounters more than one contact and is discarded;
   - halved substeps complete;
   - only committed events are returned (no duplicate leaked event);
   - event timestamps are offset into the enclosing tick;
   - full requested tick time and match clock are conserved.

Explicit standard-library includes were added for algorithm and fixed-width integer usage.

Latest queried PR #37:
- OPEN, DRAFT, unmerged.
- HEAD `d4daca504b9dfb07e949b3d77bac93bdc55c690a`.
- Base `a7cc29c9c31b8f6480c9bdaa3272a116906f8e1f`.
- Mergeable was true on latest query.

CI for exact HEAD:
- Run #593, ID `51282582460`.
- Configure SUCCESS.
- Build was still IN_PROGRESS at the latest poll.
- Test PENDING.
- Do not claim this HEAD has passed CI until the run concludes successfully.

Next:
- Poll run #593 to completion.
- If tests fail, inspect the exact failure and correct the test or implementation.
- Add controlled-player period-boundary/time-conservation coverage.
- Review WorldStep/MatchSimulation numerical and transaction semantics again.
- Do not merge PR #37.


---

## 19. Adaptive retry regression found and fixed — 2026-12-23

CI run #593 for HEAD `d4daca504b9dfb07e949b3d77bac93bdc55c690a`:
- Configure: PASS.
- Build: PASS.
- Test: FAIL, specifically:
  `halved substeps complete after the full-size attempt exhausts contact budget`.

The new adaptive scenario exposed a real status propagation bug:
- Initial full-duration attempt hit the contact iteration limit and was correctly discarded.
- Smaller retries successfully committed and simulated the complete requested tick.
- However, the aggregate tick result retained `ContactIterationLimitReached` from the discarded attempt.

Fix committed:
- HEAD: `7decc6be9dcc3630b868c7779cd93e98386a3e32`
- On each successfully committed substep, reset aggregate status to `Completed`.
- A later terminal failure still sets `ContactIterationLimitReached`; successful retry attempts no longer leave a stale failure status.

CI for exact fix HEAD had not yet appeared at the immediate first poll. Poll GitHub Actions and verify exact SHA before claiming green.

PR #37 remains OPEN, DRAFT, unmerged. No merge.


### Section 19 follow-up — exact fix commit CI queued/in progress

- Current PR #37 HEAD: `7decc6be9dcc3630b868c7779cd93e98386a3e32`.
- Exact-head CI run #594, ID `51282784804`.
- Configure: SUCCESS.
- Build: IN_PROGRESS at latest poll.
- Test: PENDING.
- PR #37 remains OPEN, DRAFT, mergeable, unmerged.
- The failed run #593 is retained as historical evidence; do not erase or misreport it. Run #594 is the validation of the status fix.


### Section 19 final CI result — PR #37 retry fix validated

Run #594 / ID `51282784804` completed SUCCESS for exact HEAD `7decc6be9dcc3630b868c7779cd93e98386a3e32`:
- Configure: PASS.
- Build: PASS.
- Test: PASS.

This confirms the regression and status fix pass the repository's current automated suite. PR #37 remains OPEN and DRAFT; do not merge. Continue extending coverage for controlled-player period boundaries and additional collision/rollback edge cases.


---

## 20. Controlled-player period-boundary and retry-exhaustion coverage — 2026-12-23

PR #37 implementation branch now includes two further regression tests.

Current implementation HEAD:
`48d5f1af4e689eb6ca0853b4e907051c34cda881`

Added:
1. `testControlledMotionClampsExactlyAtHalfTimeAndResumesSecondHalf`
   - Controlled simulation uses multiple committed substeps to reach first-half boundary.
   - Tick overshoot is returned as unprocessed time.
   - Match clock and period clock clamp exactly at half-time.
   - Player motion/world position persist across half-time.
   - Second-half period clock resets and controlled motion resumes.
2. `testControlledMotionMinimumSubstepExhaustionDoesNotCommitFailedAttempt`
   - Contact iteration exhaustion at the minimum substep is surfaced.
   - No failed partial attempt is committed to ball, player capsule, motion state, or match clock.
   - Entire requested duration remains unprocessed when no substep can be committed.

Latest PR #37:
- OPEN, DRAFT, unmerged.
- HEAD `48d5f1af4e689eb6ca0853b4e907051c34cda881`.
- Base `a7cc29c9c31b8f6480c9bdaa3272a116906f8e1f`.
- Mergeable true at latest query.

Exact-head CI:
- Run #596, ID `51283133352`.
- Configure SUCCESS.
- Build IN_PROGRESS at latest poll.
- Test PENDING.
- Do not claim green until completed.

Next:
- Poll run #596 to completion.
- If tests fail, inspect logs and correct the test or implementation.
- Continue numerical/transactional review; in particular examine tiny positive remaining durations and behavior when the retry-count budget is exhausted.
- Do not merge PR #37.


### Section 20 CI follow-up — fixture correction and rerun

Run #596 / ID `51283133352` completed FAILURE:
- Configure: PASS.
- Build: PASS.
- Test: FAIL only in the newly added minimum-substep exhaustion scenario; the initial fixture did not actually trigger contact iteration exhaustion, so its expected rollback assertions were invalid.

Corrective test-only commit:
- HEAD: `96295d7b141e9c832051ca0c928ff4b6a2b64911`.
- Reused the established two-contact adaptive-retry geometry.
- Set minimum substep to 0.75 seconds, above the known required 0.5-second retry, to deterministically force the configured minimum threshold to reject retry before any commit.
- Kept assertions for no ball/player/motion/clock mutation.

Exact-head validation:
- Run #597, ID `51283270830`.
- Queued then started; latest poll showed checkout in progress, Configure/Build/Test pending.
- Do not claim pass until run #597 completes.

PR #37 remains OPEN, DRAFT, unmerged. No merge.


### Section 20 final CI result and exception-safety hardening

Run #597 / ID `51283270830` completed SUCCESS for exact HEAD `96295d7b141e9c832051ca0c928ff4b6a2b64911`:
- Configure: PASS.
- Build: PASS.
- Test: PASS.
- This validates the controlled-player half-time/second-half test and deterministic minimum-substep threshold rollback test.

A subsequent implementation hardening commit was added:
- Current HEAD: `a98139d79089889648f3bfc290f33c7eef830a74`.
- Before mutating MatchCore/world/motion state, the substep now stages the player vector and builds the next committed event vector, including timestamp offsets and required allocations.
- Only after staging succeeds does it advance MatchCore and move the prepared vectors into persistent state.
- Purpose: prevent allocation failures during vector copy/event append from splitting a substep transaction after the clock or world state has already mutated.

Exact-head CI for `a98139d...`:
- Run #598 / ID `51283390622`.
- Queued at latest poll; no final result yet.
- Do not claim this newest HEAD has passed CI until run #598 completes.

PR #37 remains OPEN, DRAFT, unmerged. Latest mergeability true. No merge.


---

## 21. Adaptive retry-count semantics correction — 2026-12-23

CI #598 / run ID `51283390622` completed SUCCESS on exact HEAD `a98139d79089889648f3bfc290f33c7eef830a74`:
- Configure PASS.
- Build PASS.
- Test PASS.

Further review found an off-by-one interpretation:
- `maximumPlayerMotionRetries` was used as the total number of attempts, including the initial attempt.
- The field name and API contract mean retries *after* the initial attempt.

Correction:
- Commit `f351b75bdd137ca5d191fe7c69722ecdfa5c2b2c` changes the loop to permit the initial attempt plus up to the configured number of retries.
- Regression test commit `20d98549311e9419e7d7e8cc5b4eff39650830f5` sets the known adaptive-retry scenario to exactly one retry. It must complete after one failed full-size attempt and one successful half-size retry.

Current PR #37:
- HEAD `20d98549311e9419e7d7e8cc5b4eff39650830f5`.
- OPEN, DRAFT, mergeable, unmerged.
- Exact-head CI had not appeared yet at latest poll (no check run / workflow run returned).
- Do not claim this HEAD passed CI until exact-head workflow completes.

Next:
1. Poll exact-head CI for `20d98549311e9419e7d7e8cc5b4eff39650830f5`.
2. Verify the one-retry regression test passes.
3. Continue numerical review, especially tiny positive substeps and bounded total tick work.
4. Keep PR #37 open/draft; do not merge.


### Section 21 exact-head CI update

Run #600 / ID `51284438274` is now present for exact HEAD:
`20d98549311e9419e7d7e8cc5b4eff39650830f5`.

Latest poll:
- Configure PASS.
- Build IN_PROGRESS.
- Test PENDING.

PR #37 HEAD remains `20d98549311e9419e7d7e8cc5b4eff39650830f5`, OPEN, DRAFT, mergeable, unmerged.

The adaptive retry test now explicitly configures one retry, proving the intended interpretation: one initial attempt plus one retry. Wait for run #600 completion before claiming this correction validated.


---

## 22. Bounded controlled-tick work and progress invariants — 2026-12-23

PR #37 follow-up implementation (work-budget hardening):

- Added `MatchSimulationConfig::maximumPlayerMotionWorkUnitsPerTick`, default 4096; it counts every `WorldStep` attempt, including discarded retry attempts.
- Zero work budget is rejected when controlled PlayerMotion integration is enabled.
- Added `MatchSimulationTickStatus` to distinguish ordinary completion, contact-iteration exhaustion, total tick work-budget exhaustion, and floating-point progress-invariant failure. The existing `worldStatus` remains available and retains its WorldStep-specific meaning.
- Controlled ticks stop before starting a WorldStep attempt once the configured work budget is consumed. Already committed substeps remain committed; the failed/unstarted remainder is returned as unprocessed time.
- Before committing a completed substep, the coordinator verifies positive elapsed time, strictly increasing accumulated simulated time, and strictly decreasing remaining requested time. If representable progress is impossible, it returns `ProgressInvariantViolation` without committing that attempt.
- Added regression coverage for exact work-budget exhaustion, preservation of committed player/world/clock state, time conservation, invalid zero-budget configuration, and a deliberately extreme large-request/tiny-substep case where floating-point subtraction cannot represent a decrease in remaining time.
- Failed-attempt contact status is cleared if a later retry succeeds; the new tick-level status follows the final outcome rather than retaining a discarded attempt's failure.

Validation still required:
- Re-fetch the branch and inspect exact resulting source/test contents.
- Verify branch HEAD and compare against the recorded base SHA.
- Run GitHub Actions for the exact final HEAD and inspect Configure/Build/Test.
- This section documents intended implementation; it is not a CI pass claim.


---

## 23. Exact bounded-tick implementation head and CI — 2026-12-23

Current PR #37:
- URL: https://github.com/nguyennhk04work-prog/Football-Simulation-Game/pull/37
- Branch: `feature/player-motion-match-integration`
- HEAD: `4bf20ecd9f48ea4df038dab2c70e8fd4f313790e`
- Base: `feature/match-simulation-tick` at `a7cc29c9c31b8f6480c9bdaa3272a116906f8e1f`
- 25 commits ahead of base, zero behind.
- OPEN, DRAFT, mergeable, unmerged.
- Three changed files. No main update and no merge.

Bounded-tick additions:
- Default cap: 4096 WorldStep attempts per controlled tick, counting failed retries.
- Explicit tick status: Completed, ContactIterationLimitReached, WorkBudgetExhausted, ProgressInvariantViolation.
- A completed substep is rejected before commit unless elapsed time is positive, accumulated simulated time increases, and represented remaining time strictly decreases.
- Budget exhaustion preserves earlier committed substeps and returns the remainder.
- New tests cover budget exhaustion, zero budget rejection, and extreme floating-point progress failure with no state/clock commit.

CI:
- Run #603 / ID `51285343525` completed SUCCESS for preceding HEAD `0d7cf402a993bb65d633116f68308d6df3576132`: Configure PASS, Build PASS, Test PASS.
- Run #604 / ID `51285520002` completed SUCCESS for exact current HEAD `4bf20ecd9f48ea4df038dab2c70e8fd4f313790e`: Configure PASS, Build PASS, Test PASS.
- Run #603 remains historical validation of the immediately preceding HEAD only; run #604 is the authoritative CI evidence for the current implementation.

PR description was refreshed to include the bounded-work contract and exact CI distinction. Do not merge.

### Section 23 final exact-head CI confirmation

Run #604 / ID `51285520002` has completed SUCCESS for exact PR #37 HEAD `4bf20ecd9f48ea4df038dab2c70e8fd4f313790e`:
- Configure: SUCCESS.
- Build: SUCCESS.
- Test: SUCCESS.
- Final PR metadata: OPEN, DRAFT, mergeable, unmerged.
- Base SHA remains `a7cc29c9c31b8f6480c9bdaa3272a116906f8e1f`.
- PR remains 25 commits ahead of base and zero behind.
- No merge and no main update.

Bounded controlled-tick work and floating-point progress regression coverage now pass the repository's current CI suite. This is build/test evidence only; no claim of complete or playable football gameplay is made.

### Next development phase — PR #38

Move from simulation stability hardening to gameplay intelligence. First slice: deterministic PlayerPerception / spatial awareness, built on the stable player IDs and motion state already available. Inspect existing ball/player observation APIs before defining new types. Keep PR #38 stacked on PR #37's branch; do not merge either PR without explicit authorization. Follow with decision/action selection, possession, passing and shooting.


---

## 24. Gameplay AI foundation started — PR #38 PlayerPerception (2026-12-23)

### PR and dependency
- PR #38: https://github.com/nguyennhk04work-prog/Football-Simulation-Game/pull/38
- Title: Add deterministic player perception and spatial awareness
- Branch: `feature/player-perception-ai`
- Exact current HEAD: `e2c5179f953575613e329c3269c8d795696cb3d3`
- Base: `feature/player-motion-match-integration` at `4bf20ecd9f48ea4df038dab2c70e8fd4f313790e`
- Compare: 9 commits ahead, zero behind; 4 changed files.
- PR OPEN, DRAFT, mergeable, unmerged.
- PR #37 remains its dependency and is itself OPEN/DRAFT/unmerged. No merge and no main update.

### Implemented files
1. `Source/FootballSimCore/include/FootballSimCore/PlayerPerception.h`
2. `Source/FootballSimCore/src/PlayerPerception.cpp`
3. `Tests/FootballSimCore/PlayerPerceptionTests.cpp`
4. `CMakeLists.txt`

### API and behavior
- Pure deterministic `perceivePlayer(config, input)` query.
- Observer carries stable player ID, team ID and PlayerMotion planar state.
- Input includes ball position/velocity and other-player observations with stable IDs/team IDs.
- Config supplies explicit view distance and field-of-view radians.
- Ball/player observations expose relative position, relative velocity, distance and heading-relative bearing.
- Visible players are ordered by distance, then stable player ID.
- Nearest teammate and nearest opponent are selected deterministically.
- Rejects invalid view/FOV configuration, non-finite input and derived relative velocity, duplicate observed IDs, and including the observer in its own observation list.
- Visibility is currently range/FOV only. No occlusion, visual attributes, role/position knowledge, possession inference or action selection yet.

### Regression tests
Eight tests currently cover:
1. Ball and player relative kinematics.
2. Range and field-of-view filtering, including the FOV boundary.
3. Stable ID tie-breaking for equal-distance players.
4. Nearest teammate and opponent selection.
5. Observer self-inclusion rejection.
6. Duplicate player ID rejection.
7. Invalid configuration and non-finite observations.
8. Overflow in derived relative velocity from finite input values.

### CI
- Run #607 / ID `51286052374` is QUEUED for exact current HEAD `e2c5179f953575613e329c3269c8d795696cb3d3`.
- Poll run #607 and inspect Configure, Build and Test. Do not claim success from PR #37's run #604; it validates a different branch/commit.
- PR #38 description now reflects eight tests and the exact dependency/CI state.

### Next
- If CI fails, inspect exact failing job and correct source/test.
- After CI passes, inspect whether perception should be exposed through MatchSimulation and how team identity should be represented in WorldPlayerBody/controller config without breaking aggregate compatibility.
- Then implement deterministic player decision/action selection on top of perception.
- Do not merge PR #37 or #38 without explicit user approval.


### Section 24 CI failure and fixture correction

Run #607 / ID `51286052374` for HEAD `e2c5179f953575613e329c3269c8d795696cb3d3`:
- Configure: PASS.
- Build: PASS.
- Test: FAIL (9/10 CTest targets passed; only `player_perception_tests` failed).
- Failure: `testEqualDistanceOrderingUsesStablePlayerId` reused `playerId=10` from the shared fixture while also observing a player with ID 10. Production code correctly rejected the observer appearing in its own observation list. This was a test-fixture defect, not a perception algorithm defect.

Correction:
- Commit `674e89e6b26f976e63fb9f3bab924d087aee087b` sets the observer ID to 1 in the equal-distance tie-break fixture, leaving observed IDs 10, 20 and 30 unique and distinct from the observer.
- Current PR #38 remains OPEN, DRAFT, mergeable, unmerged; base remains PR #37 branch at `4bf20ecd9f48ea4df038dab2c70e8fd4f313790e`.
- Re-fetch exact-head workflow for corrected commit and require all 10 CTest targets to pass before proceeding.


### Section 24 final corrected CI confirmation

Run #608 / ID `51286209205` completed SUCCESS for exact PR #38 HEAD `674e89e6b26f976e63fb9f3bab924d087aee087b`:
- Configure: SUCCESS.
- Build: SUCCESS.
- Test: SUCCESS.
- All 10 CTest targets passed, including the new `player_perception_tests`.
- PR #38 final metadata re-query: OPEN, DRAFT, mergeable, unmerged.
- PR #38 remains 9 commits ahead of its PR #37 base and zero behind.
- PR #37 remains OPEN, DRAFT, mergeable, unmerged; exact bounded-tick HEAD `4bf20ecd9f48ea4df038dab2c70e8fd4f313790e` was validated by CI run #604.
- No merge and no direct main update.

### Next engineering action

Proceed with the next gameplay integration slice: add team identity to world/player controller state in a backward-compatible way and expose a MatchSimulation perception query that builds PlayerPerceptionInput from the authoritative committed world/motion state. Then add deterministic PlayerDecision action selection using those observations. Keep each slice in a PR stacked on the previous validated branch. Do not merge without explicit approval.


---

## 25. MatchSimulation-integrated player perception — PR #39 (2026-12-23)

### PR and dependency
- PR #39: https://github.com/nguyennhk04work-prog/Football-Simulation-Game/pull/39
- Title: Integrate player perception with authoritative match state
- Branch: `feature/match-player-perception`
- HEAD: `c32c60e8c0113e7e42a279209fdd25ae88a9c112`
- Base: `feature/player-perception-ai` at `674e89e6b26f976e63fb9f3bab924d087aee087b`
- Compare: 4 commits ahead, zero behind; 4 files changed.
- OPEN, DRAFT, mergeable, unmerged.
- PR #38 remains OPEN, DRAFT, mergeable, unmerged. PR #37 remains OPEN, DRAFT, mergeable, unmerged. No merges.

### Changes
- Appended `teamId` to `WorldPlayerBody` after existing aggregate fields, preserving source compatibility for existing four-field aggregate initializers.
- Added read-only `MatchSimulation::perceptionForPlayer(playerId, config)`.
- Builds perception input from the authoritative committed ball state and player world bodies.
- Uses the configured PlayerMotion runtime for controlled observer position, velocity and heading.
- Uses capsule midpoint, planar body velocity and neutral +X heading for uncontrolled observers.
- Carries stable team IDs into teammate/opponent classification.
- Unknown observer IDs throw `std::out_of_range`; perception input/config validation is delegated to PlayerPerception.
- No match/world mutation occurs during perception query.

### Regression coverage
- MatchSimulation perception uses authoritative ball position and velocity.
- Controlled observer heading changes relative ball bearing.
- Team IDs identify nearest teammate and nearest opponent.
- Unknown observer ID is rejected.

### CI
- Run #609 / ID `51286543945` completed SUCCESS for exact HEAD `c32c60e8c0113e7e42a279209fdd25ae88a9c112`.
- Configure PASS, Build PASS, Test PASS.
- PR #39 remains OPEN, DRAFT, mergeable, unmerged.
- Compare against PR #38 base: 4 ahead, 0 behind.
- Main remains unchanged at the recorded common base `49773f7f51d3a85d21612cf36a34d1d087d45bf5`; PR #39 is stacked on PR #38, not on main.

### Next
- Implement deterministic PlayerDecision action selection using PlayerPerception, with explicit context/config and no invented player ratings or football-law assumptions.
- Begin with a small action vocabulary (hold, move-to-ball, support, press) and deterministic priority/tie-break rules; passing/shooting should follow only after possession/action primitives are ready.
- Add regression tests for each decision branch and input-order determinism.
- Keep all PRs open/draft until explicit merge approval.


---

## 26. Deterministic PlayerDecision AI baseline — PR #40 (2026-12-23)

### PR and dependency
- PR #40: https://github.com/nguyennhk04work-prog/Football-Simulation-Game/pull/40
- Title: Add deterministic player decision and action selection
- Branch: `feature/player-decision-ai`
- HEAD: `3fa81869a2040f01100b3c53693aa71522ba174a`
- Base: `feature/match-player-perception` at `c32c60e8c0113e7e42a279209fdd25ae88a9c112`
- Compare: 6 commits ahead, zero behind; 4 files changed.
- PR OPEN, DRAFT, mergeable, unmerged.
- PR #39 remains OPEN/DRAFT/unmerged; dependency chain is preserved.

### Files
- `Source/FootballSimCore/include/FootballSimCore/PlayerDecision.h`
- `Source/FootballSimCore/src/PlayerDecision.cpp`
- `Tests/FootballSimCore/PlayerDecisionTests.cpp`
- `CMakeLists.txt`

### API
- `PlayerDecisionAction`: HoldPosition, MoveToBall, Support, PressOpponent.
- `PlayerDecisionContext`: team ID, optional possession team ID, current world position, caller-supplied support destination.
- `PlayerDecision`: selected action, world-space target position, optional stable target player ID.
- Pure function: `decidePlayerAction(context, perception)`.
- No simulation mutation and no movement/physics execution.

### Initial deterministic policy
1. Own team possession -> Support at explicit caller-supplied tactical destination.
2. Opponent possession -> Press nearest perceived opponent; if none visible -> HoldPosition.
3. Possession unknown/contested -> MoveToBall if ball visible; otherwise HoldPosition.
- Possession is explicit context, not inferred by this PR.
- No passing/shooting, role selection, tactical formation or player ratings yet.

### Validation and regression
- Nine tests cover all four action outcomes, target reconstruction, stable target ID, input-order independence, invalid/non-finite data, team-classification consistency and target overflow.
- CMake registers source in football_sim_core and executable player_decision_tests in CTest.
- Exact HEAD: `3fa81869a2040f01100b3c53693aa71522ba174a`.
- CI state at handoff preparation: query exact-head pull_request workflow; previous lookup returned no run yet. Do not claim CI pass until exact HEAD run is completed and Configure/Build/Test are all PASS.

### Next actions
- Poll exact-head CI for PR #40. Fix any compiler/test failures and re-run on corrected HEAD.
- Review action semantics and tests after CI.
- Next slice: deterministic possession state/claim model, separating authoritative possession from perception; then integrate decision output into MatchSimulation as read-only decision query before action execution.
- After that implement controlled action execution through PlayerMotion, then passing/shooting primitives.
- Keep PRs #37–#40 open/draft; do not merge without explicit user approval.


### PR #40 CI correction status

Run #610 / ID `51287048676` on initial HEAD `3fa81869a2040f01100b3c53693aa71522ba174a`:
- Configure PASS.
- Build FAIL because two new regression test calls were in main() but the function definitions were missing.
- Test SKIPPED.
- The production library compiled and linked successfully; failure was in PlayerDecisionTests.cpp.

Correction:
- Added definitions for `testDecisionRejectsInconsistentTeamClassification` and `testDecisionRejectsOverflowedWorldTarget`.
- Corrected exact branch HEAD: `00931a865f15e895710c705c0af49fef83696204`.
- CI for the corrected SHA must complete Configure, Build and Test before PR #40 can be reported green.


### PR #40 corrected exact-head CI confirmation

Run #611 / ID `51287198337` completed SUCCESS for exact corrected HEAD `00931a865f15e895710c705c0af49fef83696204`:
- Configure: PASS.
- Build: PASS.
- Test: PASS.
- PR #40 remains OPEN, DRAFT, mergeable, unmerged.
- Compare to PR #39 base: 7 commits ahead, zero behind.
- Run #610 remains recorded as a historical failed run on the prior SHA; run #611 is the authoritative exact-head green CI.
- No merge and no main update.


---

## 27. Deterministic ball possession model — PR #41 (2026-12-23)

### PR and dependency
- PR #41: https://github.com/nguyennhk04work-prog/Football-Simulation-Game/pull/41
- Branch: `feature/player-possession-model`
- Exact HEAD: `4fa1c3e3737b684653ce5214305a96f4387ba344`
- Base: `feature/player-decision-ai` at `00931a865f15e895710c705c0af49fef83696204`
- Compare: 5 commits ahead, zero behind; 4 files changed.
- OPEN, DRAFT, not merged. PR #40 remains OPEN/DRAFT/unmerged.
- No merge and no main update.

### Implementation
- New files: `BallPossession.h`, `BallPossession.cpp`, `BallPossessionTests.cpp`; CMake updated.
- Pure deterministic `updateBallPossession(config, input)`.
- State stores optional owner player ID, owner team ID and possession duration.
- Acquisition requires an explicit committed physical-contact signal and caller-configured distance, relative-speed and minimum contact-impulse thresholds.
- Retention uses wider caller-configured hysteresis distance/speed limits and does not require a new contact event.
- Competing acquisition candidates rank by relative speed, then distance, then stable player ID.
- Transitions: None, Acquired, Retained, Transferred, Lost.
- Rejects invalid config, invalid prior state, invalid candidate measurements, duplicate IDs, negative/non-finite time and possession-duration overflow.
- No possession is inferred from proximity alone.
- This is not yet wired to WorldStep/MatchSimulation; candidate generation from committed world/contact events is next integration task.
- Nine tests cover acquisition, non-contact rejection, threshold rejection, hysteresis retention, transfer, loss, candidate permutation, invalid inputs and duration overflow.

### CI
- Exact HEAD: `4fa1c3e3737b684653ce5214305a96f4387ba344`.
- Poll exact-head pull_request CI and require Configure/Build/Test all PASS.
- Do not infer PR #41 CI from PR #40 run #611.

### Next
- Integrate possession candidates from committed MatchSimulation state and committed WorldContactEvents. Use actual post-step ball/player positions and velocities; contact event is only an acquisition signal, not sufficient by itself.
- Ensure failed/retried substeps cannot leak uncommitted contact events into possession.
- Feed authoritative possession team ID into PlayerDecision context.
- Then add MatchSimulation decision query and later action execution through PlayerMotion/BallInteraction.
- Keep PRs #37–#41 open/draft; no merge without explicit approval.


### PR #41 exact-head CI confirmation

Run #612 / ID `51287558701` completed SUCCESS for exact HEAD `4fa1c3e3737b684653ce5214305a96f4387ba344`:
- Configure PASS.
- Build PASS.
- Test PASS.
- PR #41 remains OPEN, DRAFT, mergeable, unmerged; 5 commits ahead of PR #40 base, zero behind.
- PR #40 exact HEAD `00931a865f15e895710c705c0af49fef83696204` remains validated by run #611.
- No merge and no main update.


---

## 28. MatchSimulation possession integration — PR #42 (2026-12-23)

### PR and dependency
- PR #42: https://github.com/nguyennhk04work-prog/Football-Simulation-Game/pull/42
- Branch: `feature/match-possession-integration`
- Exact HEAD: `fb07b7f8d6728f4f4d776c734220c1314085ab62`
- Base: `feature/player-possession-model` at `4fa1c3e3737b684653ce5214305a96f4387ba344`
- Compare: 6 commits ahead, zero behind; 3 files changed.
- OPEN, DRAFT, not merged. PR #41 remains OPEN/DRAFT/unmerged.
- No merge and no main update.

### Implementation
- Optional `MatchSimulationConfig::ballPossession`; possession tracking is opt-in.
- MatchSimulation builds possession candidates from committed post-step ball/player geometry and relative velocities.
- Acquisition contact signal comes only from committed WorldContactEvent records targeting a player and matching configured ball ID.
- Failed/retried attempts are discarded before possession candidate generation; they cannot leak into possession state.
- Surface distance is measured between ball sphere and player capsule in 3D.
- Possession state updates are staged before commit alongside world/clock/motion state in controlled substeps.
- Exposes `ballPossessionState()` and per-tick possession transition events.
- Event timestamps are committed-substep boundary times relative to current tick, not exact collision impact times.
- No default physical thresholds are assumed; caller must supply acquisition/retention calibration.
- Two integration regressions: committed physical contact acquires and retains possession; proximity without contact does not acquire.

### CI
- Exact HEAD: `fb07b7f8d6728f4f4d776c734220c1314085ab62`.
- Poll exact-head pull_request workflow and require Configure/Build/Test all PASS.
- Do not infer PR #42 CI from PR #41 run #612.

### Next
- Integrate PlayerDecision as a MatchSimulation read-only query using authoritative perception and possession team ID. Add explicit support destination as input; do not invent tactical targets.
- Then implement action execution: MoveToBall/PressOpponent/Support via PlayerMotion inputs; HoldPosition by zeroing/holding input. Add bounded target-following and ensure decision does not bypass PlayerMotion constraints.
- After movement execution, implement ball action selection and pass/shot targeting through BallInteraction with explicit caller parameters.
- Keep PRs #37–#42 open/draft; no merge without explicit approval.


### PR #42 exact-head CI confirmation

Run #613 / ID `51288080820` completed SUCCESS for exact HEAD `fb07b7f8d6728f4f4d776c734220c1314085ab62`:
- Configure PASS.
- Build PASS.
- Test PASS.
- PR #42 remains OPEN, DRAFT, mergeable, unmerged; 6 commits ahead of PR #41 base, zero behind.
- PR #41 exact HEAD `4fa1c3e3737b684653ce5214305a96f4387ba344` remains validated by run #612.
- No merge and no main update.


---

## 29. MatchSimulation-integrated PlayerDecision query — PR #43 (2026-12-23)

### PR and dependency
- PR #43: https://github.com/nguyennhk04work-prog/Football-Simulation-Game/pull/43
- Branch: `feature/match-player-decisions`
- Exact HEAD: `7876b54a4ebf3c629aaf2697fca215687e857be2`
- Base: `feature/match-possession-integration` at `fb07b7f8d6728f4f4d776c734220c1314085ab62`
- Compare: 3 commits ahead, zero behind; 3 files changed.
- OPEN, DRAFT, not merged. PR #42 remains OPEN/DRAFT/unmerged.
- No merge and no main update.

### Implementation
- Added read-only `MatchSimulation::decisionForPlayer(playerId, perceptionConfig, supportPosition)`.
- Context uses authoritative player team ID, current world position and committed possession team ID.
- Reuses authoritative MatchSimulation perception and pure PlayerDecision module.
- Caller supplies support destination explicitly; no tactical target is invented.
- Unknown player IDs rejected.
- Query does not mutate world, match, possession or motion state.
- Decision output is not yet executed through PlayerMotion/BallInteraction.

### Regression
- Unknown possession + visible ball -> MoveToBall with world-space target.
- Opponent possession -> PressOpponent with perceived stable opponent ID.
- Own-team possession -> Support with explicit support target.
- Unknown player rejection.

### CI
- Exact HEAD: `7876b54a4ebf3c629aaf2697fca215687e857be2`.
- Poll exact-head PR CI and require Configure/Build/Test PASS.
- PR #42 exact HEAD `fb07b7f8d6728f4f4d776c734220c1314085ab62` passed Run #613.
- PR #41 exact HEAD `4fa1c3e3737b684653ce5214305a96f4387ba344` passed Run #612.
- PR #40 exact HEAD `00931a865f15e895710c705c0af49fef83696204` passed Run #611.


### PR #43 exact-head CI confirmation

Run #614 / ID `51288385447` completed SUCCESS for exact HEAD `7876b54a4ebf3c629aaf2697fca215687e857be2`:
- Configure PASS.
- Build PASS.
- Test PASS.
- PR #43 remains OPEN, DRAFT, mergeable, unmerged; 3 commits ahead of PR #42 base, zero behind.
- PR #42 exact HEAD `fb07b7f8d6728f4f4d776c734220c1314085ab62` passed Run #613.
- No merge and no main update.


---

## 30. Player decision execution through PlayerMotion — PR #44 (2026-12-23)

### PR and dependency
- PR #44: https://github.com/nguyennhk04work-prog/Football-Simulation-Game/pull/44
- Branch: `feature/player-decision-execution`
- Exact HEAD: `2fd9c9bb5f8fe3bf52fff744659886891cca121d`
- Base: `feature/match-player-decisions` at `7876b54a4ebf3c629aaf2697fca215687e857be2`
- Compare: 4 commits ahead, zero behind; 3 files changed.
- OPEN, DRAFT, not merged. PR #43 remains OPEN/DRAFT/unmerged.
- No merge and no main update.

### Implementation
- Added `MatchSimulation::executePlayerDecision` for players with configured PlayerMotion controllers.
- Converts world-space action target into a MovementInput; never directly teleports position or writes velocity.
- Far targets request acceleration in target direction, capped by configured `MovementConfig::maxAcceleration`.
- Near targets use explicit caller-supplied `arrivalRadius` and `brakingDistance` to ramp braking.
- Desired heading is derived from target direction.
- HoldPosition target equals current position and therefore applies braking.
- PlayerMotion remains authoritative for speed, acceleration, turn-rate and braking constraints.
- Returns selected PlayerDecision plus generated MovementInput for observability.
- No invented player movement attributes or default arrival/braking distances.
- Ball kick/pass/trap execution is not included yet.

### Regression
- Far target -> bounded acceleration and actual velocity advancement through PlayerMotion.
- Near target -> calibrated braking ramp and reduced velocity.
- Reject missing controller and invalid distance calibration.
- Existing perception, possession and decision integration regressions remain.

### CI
- Exact HEAD: `2fd9c9bb5f8fe3bf52fff744659886891cca121d`.
- Poll exact-head PR CI and require Configure/Build/Test PASS.
- PR #43 exact HEAD `7876b54a4ebf3c629aaf2697fca215687e857be2` passed Run #614.
- PR #42 exact HEAD `fb07b7f8d6728f4f4d776c734220c1314085ab62` passed Run #613.


### PR #44 initial CI failure and fixture correction

- Run #615 / ID `51288727526` validated initial HEAD `2fd9c9bb5f8fe3bf52fff744659886891cca121d`.
- Configure PASS and Build PASS.
- Test FAIL in `match_simulation_tests`: two new movement-execution tests called tick() while the match remained Scheduled. The production decision/movement code compiled; the test fixture omitted kickoff.
- Corrected both fixtures to call `simulation.kickOff()` before tick.
- Corrected exact branch HEAD: `a5538ba9544edf72d168d01f2f83fd130c72c3b1`.
- Re-run CI on this exact SHA; require Configure, Build and Test PASS.


### PR #44 corrected exact-head CI confirmation

Run #616 / ID `51288943363` completed SUCCESS for exact corrected HEAD `a5538ba9544edf72d168d01f2f83fd130c72c3b1`:
- Configure PASS.
- Build PASS.
- Test PASS.
- PR #44 remains OPEN, DRAFT, mergeable, unmerged; 4 commits ahead of PR #43 base, zero behind.
- Run #615 is retained as historical failure caused by test fixtures missing kickoff; run #616 is authoritative for current HEAD.
- No merge and no main update.


---

## PR #45 — Authorized Match Ball Action Execution (2026-12-23)

- URL: https://github.com/nguyennhk04work-prog/Football-Simulation-Game/pull/45
- Branch: `feature/match-ball-action-execution`
- Exact HEAD: `4ced53117a0b4e3e8d0d28da1fadc27dbf3b61ee`
- Base: `feature/player-decision-execution` at `a5538ba9544edf72d168d01f2f83fd130c72c3b1`
- Compare: 4 commits ahead, zero behind; 3 files changed.
- OPEN, DRAFT, not merged. PR #44 remains OPEN/DRAFT/unmerged.
- No merge and no main update.

### Implementation
- Added `MatchSimulation::executeBallAction(playerId, actionType, strikeImpulse, ballMass, trapVelocityRetention)`.
- Requires configured possession tracking and exact authoritative owner player ID.
- Ball/player state is read from current MatchSimulation world; no caller-supplied stale kinematics.
- Existing `applyBallAction` primitive executes Kick, Pass or Trap.
- Applied velocity is written to authoritative ball-body velocity only; ball position/collider are unchanged.
- Applied Kick/Pass immediately clear stale possession and return explicit `Lost` transition plus previous owner ID.
- Trap damps relative ball/player velocity and preserves owner.
- Zero-impulse Kick/Pass are no-ops and preserve possession.
- Caller explicitly supplies impulse, mass and trap retention. No physical calibration is invented.
- This is authorized physical action integration, not yet pass/shot target selection, foot-contact validation, animation or full gameplay AI.

### Regression coverage
- Authorized kick velocity delta, no teleport, possession loss and former-owner rejection.
- Trap velocity synchronization and possession retention.
- Reject absent possession configuration and unowned player.
- Zero impulse does not clear possession.

### CI
- Exact HEAD: `4ced53117a0b4e3e8d0d28da1fadc27dbf3b61ee`.
- CI status at handoff: see current workflow run for exact SHA; Configure/Build/Test must all pass before this PR is considered validated.
- PR #44 exact HEAD `a5538ba9544edf72d168d01f2f83fd130c72c3b1` passed Run #616.


### PR #45 exact-head CI confirmation

Run #617 / ID `51289478262` completed SUCCESS for exact HEAD `4ced53117a0b4e3e8d0d28da1fadc27dbf3b61ee`:
- Configure PASS.
- Build PASS.
- Test PASS.
- PR #45 remains OPEN, DRAFT, mergeable, unmerged; 4 commits ahead of PR #44 base, zero behind.
- PR #44 exact HEAD `a5538ba9544edf72d168d01f2f83fd130c72c3b1` passed Run #616.
- Main remains `49773f7f51d3a85d21612cf36a34d1d087d45bf5`; no merge and no main update.


---

## PR #46 — Deterministic Pass Target Selection (2026-12-23)

- URL: https://github.com/nguyennhk04work-prog/Football-Simulation-Game/pull/46
- Branch: `feature/pass-target-selection`
- Exact HEAD: `f3f97ae41a0a63aabab49a5458d1ce3c21125dc8`
- Base: `feature/match-ball-action-execution` at `4ced53117a0b4e3e8d0d28da1fadc27dbf3b61ee`
- Compare: 5 commits ahead, zero behind; 4 files changed.
- OPEN, DRAFT, not merged. PR #45 remains OPEN/DRAFT/unmerged.
- No merge and no main update.

### Implementation
- Added pure `selectPassTarget(config, teamId, passerPosition, perception)`.
- Candidate set is currently visible teammates only.
- Explicit caller calibration: attack direction, minimum/maximum pass distance, minimum forward progress and minimum opponent clearance.
- Deterministic lexicographic ranking: greatest forward progress, then greatest nearest visible-opponent clearance, then shortest pass distance, then lowest stable player ID.
- Reconstructs world-space receiver position from passer position plus perceived relative position.
- No visible opponent is represented as unknown; no fabricated clearance value.
- No eligible teammate returns no selection.
- Invalid config, zero attack direction, non-finite observations and overflow are rejected.
- Added dedicated CMake library source and pass-selection regression executable.
- Does not yet calculate pass impulse, execute the pass or predict trajectory/interception.

### Regression coverage
- Forward-progress ranking and world target reconstruction.
- Opponent-clearance filtering.
- No-visible-opponent semantics.
- Stable-ID tie breaking and input permutation invariance.
- Distance/forward-progress constraints.
- Invalid config/observation rejection.

### CI
- Exact HEAD: `f3f97ae41a0a63aabab49a5458d1ce3c21125dc8`.
- CI run is pending/being checked; Configure, Build and Test must all pass before considering this PR validated.
- PR #45 exact HEAD `4ced53117a0b4e3e8d0d28da1fadc27dbf3b61ee` passed Run #617.


### PR #46 exact-head CI confirmation

Run #618 / ID `51289921020` completed SUCCESS for exact HEAD `f3f97ae41a0a63aabab49a5458d1ce3c21125dc8`:
- Configure PASS.
- Build PASS.
- Test PASS.
- PR #46 remains OPEN, DRAFT, mergeable, unmerged; 5 commits ahead of PR #45 base, zero behind.
- PR #45 exact HEAD `4ced53117a0b4e3e8d0d28da1fadc27dbf3b61ee` passed Run #617.
- Main remains `49773f7f51d3a85d21612cf36a34d1d087d45bf5`; no merge and no main update.


---

## PR #47 — Authoritative Match Pass Execution (2026-12-23)

- URL: https://github.com/nguyennhk04work-prog/Football-Simulation-Game/pull/47
- Branch: `feature/match-pass-execution`
- Exact HEAD at implementation handoff: `da7a6d34432a97525fa1b5d48f9a0cf5b10f1bbe`
- Base: `feature/pass-target-selection` at `f3f97ae41a0a63aabab49a5458d1ce3c21125dc8` (PR #46 exact HEAD).
- PR metadata: OPEN, DRAFT, not merged. The PR creation response reported mergeable=false while GitHub computes mergeability; re-fetch before any integration decision.
- CI: no workflow run was returned yet for exact HEAD `da7a6d34432a97525fa1b5d48f9a0cf5b10f1bbe`. Do not claim validation until a new exact-head run completes Configure/Build/Test.
- Main remains unchanged; no PR merged.

### Implementation
- Added `PassExecutionConfig` and `MatchPassExecutionResult`.
- Added `MatchSimulation::executePass(playerId, config)`.
- Requires configured authoritative possession and exact current owner.
- Derives passer team and position from current WorldPlayerBody state.
- Builds perception internally through `perceptionForPlayer`; caller cannot supply a receiver ID or spoof a team.
- Uses PR #46 deterministic `selectPassTarget` against visible teammate observations.
- Revalidates selected receiver against authoritative world state and same-team identity; rejects self-target.
- Computes horizontal pass direction from current ball position toward selected receiver world position.
- Horizontal impulse magnitude, vertical loft impulse, ball mass, perception range/FOV and tactical selection calibration are explicit caller-supplied values.
- Routes the physical action through existing `executeBallAction` / `applyBallAction` (BallInteraction).
- Authoritative ball velocity is updated only by the applied impulse; ball position is not teleported.
- Possession is released only when a non-zero pass impulse is successfully applied.
- No eligible receiver returns an empty selection and no state mutation.
- No pass trajectory, flight-time interception, receiver trapping/catching or pass reception is included yet.

### Regression tests
- Successful same-team receiver selection and pass execution.
- Horizontal impulse divided by explicit ball mass.
- Explicit loft impulse.
- Ball position unchanged (no teleport).
- Possession release on successful pass.
- Unauthorized passer rejection with velocity/possession unchanged.
- No eligible receiver no-op.
- Opponent-clearance obstruction rejection with no mutation.
- Invalid negative impulse calibration rejection with no mutation.
- Additional deterministic input-permutation coverage already exists in PR #46 PassSelection tests.

### Next actions
1. Poll workflow runs for exact PR #47 HEAD `da7a6d34432a97525fa1b5d48f9a0cf5b10f1bbe`; require Configure, Build and Test PASS.
2. If CI fails, inspect exact failed job/log, fix only on `feature/match-pass-execution`, and validate the corrected SHA with a fresh run.
3. Re-fetch PR #47 metadata and exact-head workflow after validation.
4. Update this handoff with the final validated SHA and run ID, then fetch it back to verify.
5. Next planned feature after PR #47: deterministic shooting target selection (PR #48), followed by shooting execution (PR #49).


### PR #47 initial CI failure, fixture correction and exact-head validation

- Initial HEAD: `da7a6d34432a97525fa1b5d48f9a0cf5b10f1bbe`.
- Run #619 / ID `51291142772`: Configure PASS, Build PASS, Test FAIL.
- Failure was isolated to the new opponent-obstruction test fixture: the configured minimum clearance (1.0) was lower than the actual perceived receiver-to-opponent clearance (1.2), so the production selector correctly accepted the receiver. No production-code defect was indicated by this failure.
- Corrected only the regression fixture threshold from 1.0 to 1.5; no production logic changed.
- Corrected exact HEAD: `33f2d3ed10e93bee76de7df21e3095727dbfc9f2`.
- Run #620 / ID `51291296511` completed SUCCESS for that exact corrected HEAD:
  - Configure: PASS.
  - Build: PASS.
  - Test: PASS.
  - All 14 CTest targets passed, including `match_pass_execution_tests`.
- PR #47 remains OPEN, DRAFT, mergeable, unmerged; base remains PR #46 exact HEAD `f3f97ae41a0a63aabab49a5458d1ce3c21125dc8`.
- PR #46 remains OPEN/DRAFT/unmerged; no merge and no main update.
- The authoritative current PR #47 HEAD is `33f2d3ed10e93bee76de7df21e3095727dbfc9f2`; do not use the initial SHA for any future validation claim.


---

## PR #48 — Deterministic Shooting Target Selection (2026-12-23)

- URL: https://github.com/nguyennhk04work-prog/Football-Simulation-Game/pull/48
- Branch: `feature/shooting-target-selection`
- HEAD at initial PR creation: `ee6fb6c0b32476759e35d4affe991cd7680ad4c2`
- Base: `feature/match-pass-execution` at PR #47 exact validated HEAD `33f2d3ed10e93bee76de7df21e3095727dbfc9f2`.
- PR #48: OPEN, DRAFT, not merged. Re-fetch mergeability and exact head before any later operation.
- CI for exact HEAD: pending discovery at handoff; no run was returned by the initial two exact-SHA workflow queries. Do not claim Configure/Build/Test PASS until a run for the current exact HEAD completes.

### Implementation
- Added `ShootingSelection.h/.cpp` with pure API `selectShootingTarget(config, shooterTeamId, shooterPosition, perception)`.
- Goal-mouth endpoints, attack direction, shot-distance limits, forward-progress threshold, opponent clearance and sample count are all explicit caller inputs.
- Samples evenly spaced target points, including both caller-supplied goal endpoints.
- Filters targets by shot distance and forward progress.
- Measures visible opponents' geometric distance to the straight shot segment; applies caller-supplied minimum clearance.
- Deterministic ranking: greatest opponent lane clearance, then closest to goal-mouth center, then shortest shot distance, then lowest stable sample index.
- No visible opponent is represented as absent optional clearance, not fabricated infinity.
- All visible opponents are treated uniformly as blockers; the implementation does not infer goalkeeper role.
- No invented pitch/goal dimensions, player attributes, shot power, scoring probability or trajectory parameters.
- This is target selection only; no shot execution, ball trajectory or interception simulation.

### Regression coverage
- Empty lane chooses center target.
- Visible opponent blocks central shot lane and open alternative is selected.
- Clearance threshold rejects all candidate lanes.
- Shot-distance and forward-progress filters.
- Perception input permutation determinism.
- Invalid sample count, degenerate goal mouth, zero attack direction and non-finite opponent observations.
- CMake registers `shooting_selection_tests`.

### Next actions
1. Poll workflow runs for exact PR #48 HEAD; require Configure, Build and Test PASS.
2. On failure, inspect exact job logs, fix on `feature/shooting-target-selection`, and validate corrected SHA.
3. Re-fetch PR #48 metadata and exact-head workflow.
4. Update this handoff with final SHA/run ID and fetch it back.
5. Next feature: PR #49 Shooting Execution, stacked on validated PR #48.


### PR #48 exact-head CI validation

- Exact HEAD validated: `ee6fb6c0b32476759e35d4affe991cd7680ad4c2`.
- CI Run #621 / ID `51292053906`: completed SUCCESS on that exact SHA.
- Configure: PASS.
- Build: PASS.
- Test: PASS.
- PR #48 re-fetch at validation: OPEN, DRAFT, MERGEABLE, not merged.
- Base branch: `feature/match-pass-execution`; base SHA: `33f2d3ed10e93bee76de7df21e3095727dbfc9f2`.
- PR #47 remains the validated dependency; no PR merged and main unchanged.
- PR #49 (shooting execution) is the next planned work item.


---

## PR #49 — Authoritative Match Shooting Execution (2026-12-23)

- URL: https://github.com/nguyennhk04work-prog/Football-Simulation-Game/pull/49
- Branch: `feature/match-shooting-execution`
- HEAD at initial PR creation: `89a53b3e5ce24ac345452186ba948fdce8aa633c`
- Base: `feature/shooting-target-selection` at exact PR #48 HEAD `ee6fb6c0b32476759e35d4affe991cd7680ad4c2`.
- PR metadata re-fetched after creation: OPEN, DRAFT, mergeable, not merged.
- Exact-head CI Run #622 (ID `51293287275`) completed SUCCESS on exact HEAD `89a53b3e5ce24ac345452186ba948fdce8aa633c`. Configure, Build and Test all completed successfully. This is verified exact-head CI evidence.

### Implementation

- Added `ShotExecutionConfig` and `MatchShotExecutionResult`.
- Added `MatchSimulation::executeShot(playerId, config)`.
- Requires configured authoritative possession and exact current owner.
- Derives shooter team, position and perception from authoritative match/world state; caller cannot spoof team identity or perception observations.
- Invokes PR #48 deterministic `selectShootingTarget` using explicit caller-provided goal endpoints, attack direction, distance/progress/clearance constraints and sample count.
- Computes horizontal shot direction from current ball position to selected target.
- Horizontal impulse magnitude, loft impulse and ball mass remain explicit caller calibration.
- Reuses existing `BallActionType::Kick` and BallInteraction physical impulse path; no new physical action enum is introduced.
- Updates authoritative ball velocity only; does not teleport ball position.
- Possession is released only when the non-zero kick impulse is successfully applied.
- No eligible target returns a no-mutation result. Invalid calibration/target direction rejects before physical mutation. Zero impulse remains a no-op and preserves possession.

### Regression coverage added

- Successful shot uses selected target and explicit impulse/mass calibration.
- Authoritative ball velocity receives computed impulse.
- Ball position does not teleport.
- Successful shot releases possession and reports transition.
- Unauthorized shooter rejects without mutation.
- No eligible target preserves velocity and possession.
- Invalid negative impulse calibration rejects without mutation.
- Zero impulse preserves velocity and possession.

### Scope boundary

- This is instantaneous impulse execution only.
- Ball flight/trajectory, spin, interception, goalkeeper behavior, save probability, goal detection and scoring are not implemented by PR #49.
- No pitch/goal dimensions, player attributes, shot power or trajectory constants are invented.

### Next actions

1. PR #49 exact-head CI verified: Run #622 / ID `51293287275`, SHA `89a53b3e5ce24ac345452186ba948fdce8aa633c`; Configure, Build and Test all PASS.
2. Re-fetch PR #49 metadata and confirm OPEN/DRAFT/NOT MERGED; compare against PR #48 base.
3. Handoff update and fetch-back verification completed after CI confirmation.
4. Next planned work unit: PR #50 Ball Control / Trapping Integration, then pass reception and off-ball movement.

PR #49 remains OPEN/DRAFT/unmerged. No PR was merged and no direct change was made to `main`.


---

## PR #50 — Authoritative Match Ball Control / Trapping (2026-12-23)

- URL: https://github.com/nguyennhk04work-prog/Football-Simulation-Game/pull/50
- Branch: `feature/match-ball-control-trapping`
- HEAD at PR creation: `2c6ce78cc094e1a0ed87c34255476d16d67d2d09`
- Base: `feature/match-shooting-execution` at exact PR #49 HEAD `89a53b3e5ce24ac345452186ba948fdce8aa633c`.
- PR metadata re-fetched: OPEN, DRAFT, mergeable, not merged.
- Exact-head workflow query initially returned no run. Do not claim PR #50 CI PASS until a workflow run on the exact latest PR #50 HEAD completes Configure, Build and Test.

### PR #49 completion checkpoint

- Exact HEAD: `89a53b3e5ce24ac345452186ba948fdce8aa633c`.
- CI Run #622 / ID `51293287275`: completed SUCCESS on that exact SHA.
- Configure, Build and Test all PASS.
- PR #49 remains OPEN / DRAFT / not merged.

### PR #50 implementation

- Added `TrapExecutionConfig`.
- Added `MatchSimulation::executeTrap(playerId, config)`.
- Uses existing `BallActionType::Trap` / `applyBallAction` relative-velocity response.
- Requires the current authoritative possession owner; player velocity is read from authoritative world state.
- Ball mass and trap velocity retention are explicit caller calibration. Retention is validated in [0,1].
- Updates authoritative ball velocity only; position and collision shape are preserved.
- Trap retains possession and emits no possession transition.
- Retention 1.0 is a no-op; retention 0.0 matches ball velocity to the player's velocity.

### PR #50 regression coverage

- Relative velocity damping uses authoritative player velocity.
- Ball velocity updates; ball position does not teleport.
- Possession owner remains unchanged; no possession transition.
- Non-owner cannot invoke owner-control trap.
- Invalid retention and non-positive mass reject without mutation.
- Full retention is a no-op.

### Scope boundary

- PR #50 models ball control by the existing possessor only.
- It does not model pass reception, interception, opponent possession acquisition, foot-contact geometry or trapping animation.
- Reception and acquisition remain separate future work; do not conflate an in-possession trap with receiving a pass.

### Next actions

1. Poll exact-head workflow runs for PR #50 HEAD `2c6ce78cc094e1a0ed87c34255476d16d67d2d09`.
2. Require Configure, Build and Test PASS. If a fix is needed, change only `feature/match-ball-control-trapping` and validate the corrected exact SHA.
3. Re-fetch PR #50 metadata, base/head SHA and exact-head CI.
4. Update and fetch-back this handoff with the final validated SHA/run ID.
5. Next gameplay work after PR #50: pass reception / controlled first touch, then off-ball movement.

PR #50 remains OPEN/DRAFT/unmerged. No PR has been merged and no direct change has been made to `main`.
