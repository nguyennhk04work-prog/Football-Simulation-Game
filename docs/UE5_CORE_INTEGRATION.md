<!-- DOC-099 | Unreal Engine 5.9 core integration bootstrap | DRAFT | 2026-12-24 -->

# Unreal Engine 5.9 — Simulation Core Integration Bootstrap

## Status

This change adds the first Unreal C++ project/module skeleton. It is not yet a verified Unreal build and does not claim M0 completion.

- Project descriptor: `FootballSim.uproject`
- Engine association: Unreal Engine 5.9
- Runtime module: `FootballSimCore`
- Existing portable C++ sources remain in `Source/FootballSimCore/src`.
- Existing public headers remain in `Source/FootballSimCore/include`.
- Unreal module rules compile the existing module tree as one module so core symbols do not require cross-module export annotations.

## Toolchain dependency

The portable core uses Boost.Multiprecision (`boost/multiprecision/cpp_int.hpp`) and CMake currently requires Boost 1.74 or newer.

Before generating project files/building with Unreal Build Tool, make Boost headers available and configure one of:

- `BOOST_INCLUDEDIR`: directory containing the `boost/` folder; or
- `BOOST_ROOT`: Boost installation root containing `include/boost/`; or
- repository-local `ThirdParty/boost/include/boost/`.

Do not commit generated Unreal directories (`Binaries`, `Intermediate`, `Saved`, `DerivedDataCache`). Large licensed/third-party binaries must follow project licensing and Git LFS policy.

## Initial validation checklist

- [ ] Open `FootballSim.uproject` with Unreal Engine 5.9.
- [ ] Confirm Unreal Build Tool discovers both Game and Editor targets.
- [ ] Build the Development Editor target.
- [ ] Resolve any compiler/API compatibility issues without changing simulation semantics.
- [ ] Launch the editor and create an empty test map.
- [ ] Close/reopen and rebuild from a clean clone.

## Next implementation slice

1. Add a thin Unreal-facing adapter in this same module (keep simulation types authoritative).
2. Add a minimal GameMode and test map.
3. Add a pitch actor, one controllable placeholder player, camera and debug telemetry.
4. Connect input snapshots to `GameplayLoop`; apply returned simulation state to presentation actors.
5. Add ball presentation and compare physics-driven vs hybrid behavior.

Animation, Blueprint and HUD must present simulation state; they must not become an alternate source of match truth.
