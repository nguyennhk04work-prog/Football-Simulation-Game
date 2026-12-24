<!-- DOC-099 | Unreal Engine 5.9 core integration bootstrap | DRAFT | 2026-12-24 -->

# Unreal Engine 5.9 — Simulation Core Integration Bootstrap

## Status

The repository now contains an Unreal project/module bootstrap and the first minimal runtime scene entry point. This is still not a verified Unreal build and does not claim M0 completion.

- Project descriptor: `FootballSim.uproject`
- Engine association: Unreal Engine 5.9
- Runtime module: `FootballSimCore`
- Portable simulation headers: `Source/FootballSimCore/include`
- Portable simulation sources: `Source/FootballSimCore/src`
- Unreal runtime classes: `Source/FootballSimCore/Private`
- `AFootballSimGameMode` spawns a basic 105 m x 68 m pitch slab at runtime.
- The pitch is presentation-only; it is not an alternate simulation state.

## Toolchain dependency

The portable core uses Boost.Multiprecision (`boost/multiprecision/cpp_int.hpp`) and CMake currently requires Boost 1.74 or newer.

Before generating project files/building with Unreal Build Tool, make Boost headers available and configure one of:

- `BOOST_INCLUDEDIR`: directory containing the `boost/` folder; or
- `BOOST_ROOT`: Boost installation root containing `include/boost/`; or
- repository-local `ThirdParty/boost/include/boost/`.

Do not commit generated Unreal directories (`Binaries`, `Intermediate`, `Saved`, `DerivedDataCache`). Large licensed/third-party binaries must follow project licensing and Git LFS policy.

## Implemented Unreal slice

- GameMode class configured as the project's global default.
- Runtime pitch actor using the engine basic cube mesh as a temporary field surface.
- Pitch dimensions: 105 m x 68 m.
- No player pawn, ball actor, camera, input adapter, markings, map asset, or HUD yet.

## Initial validation checklist

- [ ] Open `FootballSim.uproject` with Unreal Engine 5.9.
- [ ] Confirm Unreal Build Tool discovers both Game and Editor targets.
- [ ] Build the Development Editor target.
- [ ] Resolve compiler/API compatibility issues without changing simulation semantics.
- [ ] Launch the editor and confirm the GameMode spawns the pitch.
- [ ] Close/reopen and rebuild from a clean clone.

## Next implementation slice

1. Add a controllable placeholder pawn and a player controller.
2. Add a camera and map/test startup path.
3. Add ball presentation and a thin input adapter.
4. Connect input snapshots to `GameplayLoop`; apply returned simulation state to presentation actors.
5. Add HUD/debug telemetry and validate a complete short match loop.

Animation, Blueprint and HUD must present simulation state; they must not become an alternate source of match truth.
