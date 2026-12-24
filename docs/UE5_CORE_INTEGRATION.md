# Unreal Engine 5.9 — Simulation Core Integration

## Ownership

Simulation Core owns authoritative player, ball, score, match time and gameplay decisions. Unreal Actors and UMG are presentation only. The HUD reads subsystem getters; it does not own match state. Core coordinates are metres; Unreal presentation coordinates are centimetres.

## Implemented

- UE5.9 project bootstrap, GameMode, pitch, goal frames, player pawn/controller and ball actor.
- Match subsystem bootstraps 22 Core players and 22 pawn representations.
- Core fixed-step loop advances from world ticks and preserves elapsed time across hitches.
- Player and ball presentation transforms synchronize from Core state.
- Native UMG scoreboard, match clock and goal notification.
- Player switching cycles active team-0 players, skips sent-off players and possesses the selected pawn.
- Pass receiver selection cycles through active teammates.
- Ground and lofted/through pass actions use the selected active teammate.
- If no receiver has been manually selected, a valid nearest active teammate is selected automatically.
- Standing and sliding tackle actions target the nearest active opponent.
- Shot aim is now player-controlled on keyboard and gamepad; the target is clamped to the attacking goal corridor rather than hard-coded in the controller.

## Controls

- W/A/S/D or gamepad left stick: move.
- Arrow keys or gamepad right stick: adjust shot aim.
- Tab / gamepad right shoulder: switch active teammate.
- R / gamepad face top: cycle pass receiver.
- J: ground pass to selected receiver.
- I: lofted through pass to selected receiver.
- L: standing tackle.
- O: sliding tackle.
- Left Shift: sprint; Left Control: brake; E: dribble; K: shoot.

## Remaining

Shot aim reticle/target visualization, receiver indicator in HUD, animation/models/kits, pitch markings, goal nets, packaged map and runtime verification.

## Validation

- [ ] Build Development Editor target in Unreal Engine 5.9 with Boost headers.
- [ ] Verify 22 pawn representations and AI movement.
- [ ] Verify switching and receiver selection in runtime.
- [ ] Verify ground and lofted passes issue valid Core commands.
- [ ] Verify standing and sliding tackles issue valid Core commands.
- [ ] Verify shot aim controls change the Core shot target.
- [ ] Verify HUD and goal notifications.
- [ ] Run a complete human-vs-AI match.
