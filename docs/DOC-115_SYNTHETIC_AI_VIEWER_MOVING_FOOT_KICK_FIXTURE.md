# DOC-115 — Synthetic AI Viewer Moving-Foot Kick Fixture

- **Version:** 0.1.0
- **Status:** IMPLEMENTED FIXTURE — EXACT-HEAD CI VERIFIED; NOT GAMEPLAY ACCEPTANCE
- **Scope:** Extend the observer-limited synthetic 1v1 MatchRuntime replay with one scripted kick that exercises DOC-114 moving-foot swept contact.

## Fixture sequence

1. The existing perception sensor, memory, candidate generation and command adapter continue to drive synthetic 1v1 Carry/Press movement.
2. Once the home player has possession and the fixture reaches its scripted kick phase, the demo disables the synthetic carry anchor. The ball retains its last authoritative position and velocity.
3. The demo enables a caller-authored vertical foot proxy whose local offset is slightly rotated relative to the previous carry anchor.
4. A deterministic heading command moves the proxy toward the ball. The demo submits the same synthetic Kick request on subsequent fixed steps until a verified swept contact is reported.
5. The existing MatchRuntime prefix/action/suffix path applies the kick at the earliest contact time. The exported PresentationSnapshot sequence records the resulting authoritative ball motion.
6. The smoke target fails unless the fixture records at least one Carry command, one Press command, a possession transition, at least one kick attempt and at least one verified kick contact.

## Verification

- C++ Simulation Core run 53258593340 succeeded on GCC, Clang and MSVC.
- All three compilers passed 41/41 CTest tests, including match_ai_viewer_demo_smoke.
- The smoke test requires a positive "verified contacts" count through CMake PASS_REGULAR_EXPRESSION, so a fixture that never reaches swept contact fails CI.
- Artwork Validation run 53258593352 succeeded.
- This verifies the executable replay fixture only; no browser run is included.

## Explicit fixture-only values

- The local foot offset is derived from a fixed synthetic lead angle and a 0.6 m fixture radius.
- Proxy center height/radius, scripted heading and kick impulse are test-fixture values only. They are not production foot geometry, shot power, player attributes or difficulty tuning.
- The kick is scripted by the demo harness. It does not demonstrate that the AI selected a shot or pass.

## Boundaries

- This fixture verifies the connection from MatchRuntime swept contact to a JSON replay. It does not validate browser rendering; the viewer still requires an actual browser run.
- The 1v1 positions and commands are synthetic. The fixture is not real-player data, an 11v11 match, coordinated team AI, physical dribbling or product acceptance.
- No Unreal integration, player identity, rights clearance, gameplay realism or full-match performance claim is made.
- DOC-114 remains the authoritative contract for moving foot proxy geometry, TOI ordering, prefix/suffix simulation and its limitations.

