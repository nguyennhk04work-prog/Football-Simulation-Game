<!-- DOC-099 | Unreal Engine 5.9 core integration bootstrap | DRAFT | 2026-12-24 -->

# Unreal Engine 5.9 — Simulation Core Integration Bootstrap

## Status

The Unreal world subsystem owns authoritative portable Simulation Core `MatchState` and `GameplayLoopState`. It bootstraps 22 players, consumes local controller input, advances the Core fixed-step loop, and synchronizes player and ball presentation actors from Core state. A native UMG HUD displays the Core score and match clock and briefly announces score changes. Player switching now cycles through active teammates and possesses their presentation pawns. Unreal Engine 5.9/UBT has not been run in this environment.

## Ownership and coordinate contract

- Simulation Core owns player, ball, score, match clock and gameplay decisions.
- Unreal Actors and UMG are presentation only; player floating movement and ball collision/physics are disabled.
- HUD reads score and time through `UFootballSimMatchSubsystem`; it does not own or mutate match state.
- Core coordinates are metres; Unreal presentation coordinates are centimetres.
- Player IDs are 1–22; ball ID is 99.
- Local human controls one active player on team 0. All remaining players remain Tactical AI controlled.
- Player and ball transforms are written from Core state each subsystem tick.

## Controls

- W/A/S/D or gamepad left stick: move.
- Tab or gamepad right shoulder: switch to next active teammate.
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
- Match subsystem creates/adopts 22 pawn representations.
- Human controller sends PlayerInputSnapshot data to Core.
- Core fixed-step loop advances from world ticks.
- Player transforms synchronize from Core player positions and heading.
- Ball transform synchronizes from Core ball position and velocity.
- Score and match clock are exposed by subsystem.
- Native UMG HUD creates itself for the local player controller.
- Scoreboard shows HOME/AWAY score and elapsed Core match time.
- Goal notification appears briefly when either Core score increments.
- Player switching cycles through active team-0 players, skips sent-off players, resets held input, and possesses the selected pawn.

## Not implemented yet

- Receiver-targeted pass UI.
- Shot aim reticle and shot direction input.
- Through-pass and sliding-tackle input mappings.
- Animation, player models, kits and pitch markings.
- Unreal functional tests and packaged map.

## Validation checklist

- [ ] Open project in Unreal Engine 5.9.
- [ ] Build Development Editor target with Boost headers available.
- [ ] Verify exactly 22 pawn representations appear.
- [ ] Verify human movement changes the currently controlled Core player and AI moves remaining players.
- [ ] Verify player switching changes possession and skips sent-off players.
- [ ] Verify pass, shoot, tackle, sprint and brake affect Core state.
- [ ] Verify ball actor follows Core ball position and velocity.
- [ ] Verify Actor transforms match Core coordinates.
- [ ] Verify HUD score, clock and goal notification.
- [ ] Run from clean clone.

All presentation must consume Simulation Core state; no second gameplay authority may be introduced.
