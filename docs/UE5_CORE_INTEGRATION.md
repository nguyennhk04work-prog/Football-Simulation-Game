<!-- DOC-099 | Unreal Engine 5.9 core integration bootstrap | DRAFT | 2026-12-24 -->

# Unreal Engine 5.9 — Simulation Core Integration Bootstrap

## Status

The project now has an initial runtime scene, a temporary controllable player pawn, a third-person follow camera, and keyboard/gamepad movement bindings. This is source implementation only; Unreal Engine 5.9/UBT has not yet been run in this environment.

- Project descriptor: `FootballSim.uproject`
- Engine association: Unreal Engine 5.9
- Runtime module: `FootballSimCore`
- Portable simulation headers: `Source/FootballSimCore/include`
- Portable simulation sources: `Source/FootballSimCore/src`
- Unreal runtime classes: `Source/FootballSimCore/Private`
- `AFootballSimGameMode` spawns a pitch and a runtime player start for empty test maps.
- `AFootballSimPlayerPawn` provides a capsule, placeholder cube body, floating movement and follow camera.
- `AFootballSimPlayerController` maps MoveForward/MoveRight axis input to pawn movement.

## Controls

- W / S: move forward / backward.
- A / D: move left / right.
- Gamepad left stick: move.

The camera follows from a fixed elevated third-person angle. Camera orbit and football actions are not implemented yet.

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

## Not implemented yet

- Football simulation state creation/roster bootstrap in Unreal.
- Input snapshot adapter to `PlayerInput`.
- `GameplayLoop` ticking and state-to-actor presentation.
- Ball actor, goal frames, field markings and HUD.
- Camera orbit, sprint, pass, shoot and tackle inputs.
- Packaged test map or automated Unreal functional test.

## Validation checklist

- [ ] Open `FootballSim.uproject` with Unreal Engine 5.9.
- [ ] Confirm Unreal Build Tool discovers Game and Editor targets.
- [ ] Build Development Editor target.
- [ ] Resolve compiler/API compatibility issues without changing simulation semantics.
- [ ] Launch an empty map and confirm GameMode spawns pitch and player.
- [ ] Verify WASD and gamepad movement.
- [ ] Close/reopen and rebuild from a clean clone.

Animation, Blueprint and HUD must present simulation state; they must not become an alternate source of match truth.
