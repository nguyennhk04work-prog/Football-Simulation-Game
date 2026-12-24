<!-- DOC-099 | Unreal Engine 5.9 core integration bootstrap | DRAFT | 2026-12-24 -->

# Unreal Engine 5.9 — Simulation Core Integration Bootstrap

## Status

The Unreal world subsystem owns the authoritative portable Simulation Core `MatchState` and `GameplayLoopState`. It bootstraps a deterministic 22-player roster, advances the Core fixed-step gameplay loop, accepts the local controller's movement/action snapshot, and synchronizes 22 pawn representations from Core player positions. Unreal Engine 5.9/UBT has not yet been run in this environment.

## Ownership and coordinate contract

- Simulation Core owns player, ball, score, match clock and gameplay decisions.
- Unreal Actors are presentation only; pawn floating movement is deactivated once assigned a Simulation player ID.
- Core coordinates are metres (X/Y); Unreal presentation coordinates are centimetres (X/Y).
- Player IDs are 1–22; ball ID is 99.
- Local human controls player 1 on team 0. All other players remain Tactical AI controlled.
- Actor transforms are written from Core state every subsystem tick.

## Controls

- W/A/S/D or gamepad left stick: move.
- Left Shift: sprint.
- Left Control: brake.
- E: dribble.
- J: pass.
- K: shoot (prototype aim toward positive X goal).
- L: standing tackle.

Actions are edge-buffered by GameplayLoop. Through pass, target selection, sliding tackle, camera orbit, and aim reticle are not connected yet.

## Implemented Unreal slice

- GameMode spawns pitch, ball, two goals and PlayerStart.
- Player Pawn provides capsule, placeholder body and follow camera.
- Match subsystem creates a 22-player Core roster.
- Match subsystem creates or adopts 22 pawn representations.
- Human controller sends PlayerInputSnapshot data to Core.
- Core fixed-step loop is advanced from world ticks.
- Player pawn transforms are synchronized from Core state.
- Score and match clock are exposed by subsystem.

## Not implemented yet

- Ball Actor synchronization from MatchState.
- Goal-mouth runtime configuration verified against actor geometry.
- HUD, scoreboard and match clock widgets.
- Player selection / nearest-player switching.
- Receiver-targeted pass UI.
- Shot aim reticle and shot direction input.
- Animation, player models, kits and pitch markings.
- Unreal functional tests and packaged map.

## Validation checklist

- [ ] Open project in Unreal Engine 5.9.
- [ ] Build Development Editor target with Boost headers available.
- [ ] Verify exactly 22 pawn representations appear.
- [ ] Verify human movement changes Core player 1 and AI moves remaining players.
- [ ] Verify pass, shoot, tackle, sprint and brake affect Core state.
- [ ] Verify Actor transforms match Core coordinates.
- [ ] Verify match clock and score in a HUD.
- [ ] Run from clean clone.

All presentation must consume Simulation Core state; no second gameplay authority may be introduced.
