<!-- DOC-099 | Unreal Engine 5.9 core integration bootstrap | DRAFT | 2026-12-24 -->

# Unreal Engine 5.9 — Simulation Core Integration Bootstrap

## Status

The Unreal source now includes a world subsystem that owns an authoritative portable Simulation Core `MatchState` and `GameplayLoopState`. It bootstraps a deterministic 22-player roster and advances the Core fixed-step gameplay loop from world ticks. The subsystem exposes initialization, score and match clock for later HUD binding.

Unreal Engine 5.9/UBT has not yet been run in this environment.

- Project descriptor: `FootballSim.uproject`
- Engine association: Unreal Engine 5.9
- Runtime module: `FootballSimCore`
- Portable simulation headers: `Source/FootballSimCore/include`
- Portable simulation sources: `Source/FootballSimCore/src`
- Unreal runtime classes: `Source/FootballSimCore/Private`
- `UFootballSimMatchSubsystem` owns Core state per Unreal world.
- `AFootballSimGameMode` spawns pitch, ball, goals and a runtime player start.
- `AFootballSimPlayerPawn` provides capsule collision, placeholder body, floating movement and follow camera.
- `AFootballSimPlayerController` maps MoveForward/MoveRight axis input to pawn movement.
- Ball and goal actors remain presentation placeholders.

## Simulation bootstrap

- 22 active players, 11 per team.
- Stable player IDs 1–22; ball ID 99.
- Core coordinates are metres.
- Player prototype movement: max acceleration 20 m/s², max speed 7.5 m/s, max turn rate 8 rad/s, max braking 12 m/s².
- World subsystem calls `advanceGameplayFrame` with a bounded frame delta and fixed-step accumulator.
- Tactical AI controls all 22 players until the human input adapter is connected.
- MatchState and GameplayLoopState remain owned by the subsystem, not Actors.

## Controls

- W / S: move forward / backward.
- A / D: move left / right.
- Gamepad left stick: move.

The current pawn movement is still a standalone presentation prototype. It is not yet wired to the Simulation Core input adapter.

## Toolchain dependency

The portable core uses Boost.Multiprecision (`boost/multiprecision/cpp_int.hpp`) and CMake currently requires Boost 1.74 or newer.

Before generating project files/building with Unreal Build Tool, make Boost headers available and configure one of:

- `BOOST_INCLUDEDIR`: directory containing the `boost/` folder; or
- `BOOST_ROOT`: Boost installation root containing `include/boost/`; or
- repository-local `ThirdParty/boost/include/boost/`.

Do not commit generated Unreal directories (`Binaries`, `Intermediate`, `Saved`, `DerivedDataCache`). Large licensed/third-party binaries must follow project licensing and Git LFS policy.

## Implemented Unreal slice

- GameMode class configured as the project's global default.
- Runtime pitch actor using the engine basic cube mesh as a temporary field surface (105 m x 68 m).
- Runtime PlayerStart at the pitch for an empty test map.
- Controllable placeholder Pawn with capsule collision, visual cube and floating movement.
- Follow camera attached to a spring arm.
- Legacy input bindings for keyboard and gamepad movement.
- Visual ball placeholder (44 cm diameter) at field centre.
- Two placeholder goal frames with 7.32 m opening and 2.44 m height.
- World subsystem bootstraps and ticks a 22-player Simulation Core match.

## Not implemented yet

- PlayerInput snapshot adapter from Unreal controller to Core.
- Simulation-to-Actor synchronization for 22 players.
- Ball presentation synchronized to Core.
- Goal-mouth configuration and goal events connected to goal actors.
- Pitch markings, goal net and complete field presentation.
- HUD, scoreboard and match clock widgets.
- Camera orbit, sprint, pass, shoot and tackle inputs.
- Packaged test map or automated Unreal functional test.

## Validation checklist

- [ ] Open `FootballSim.uproject` with Unreal Engine 5.9.
- [ ] Confirm Unreal Build Tool discovers Game and Editor targets.
- [ ] Build Development Editor target.
- [ ] Resolve compiler/API compatibility issues without changing simulation semantics.
- [ ] Launch an empty map and confirm GameMode spawns pitch, player, ball and goals.
- [ ] Verify world subsystem initializes 22-player Core state and advances the fixed-step clock.
- [ ] Verify WASD and gamepad movement after Core input adapter is connected.
- [ ] Close/reopen and rebuild from a clean clone.

Animation, Blueprint and HUD must present simulation state; they must not become an alternate source of match truth.
