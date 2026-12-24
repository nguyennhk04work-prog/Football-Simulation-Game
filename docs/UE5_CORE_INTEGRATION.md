# Unreal Engine 5.9 — Simulation Core Integration

## Ownership
Simulation Core owns authoritative player, ball, score, match time and gameplay decisions. Unreal Actors and UMG are presentation only. The HUD reads subsystem getters; it does not own match state. Core coordinates are metres; Unreal presentation coordinates are centimetres.

## Implemented
- UE5.9 project bootstrap, GameMode, pitch, goal frames, player pawn/controller and ball actor.
- Match subsystem bootstraps 22 Core players and 22 pawn representations.
- Core fixed-step loop advances from world ticks and preserves elapsed time across hitches.
- Player and ball presentation transforms synchronize from Core state.
- Native UMG scoreboard, match clock and goal notification.
- Player switching cycles active team-0 players and skips sent-off players.
- Pass receiver selection cycles active teammates; HUD shows the selected receiver ID.
- Ground and lofted/through passes use the selected active teammate.
- Standing and sliding tackles target the nearest active opponent.
- Keyboard/gamepad shot aim controls update the Core shot target.
- HUD aim reticle moves with the normalized shot aim input.
- Pass trajectory preview samples the same Core pass-launch calculation for the selected receiver, ends the preview at the receiver's projected position or first ground contact for lofted passes, and projects presentation-only points into the HUD; it is hidden unless the controlled player owns the ball.

## Controls
- W/A/S/D or gamepad left stick: move.
- Arrow keys or gamepad right stick: adjust shot aim and HUD reticle.
- Tab / gamepad right shoulder: switch active teammate.
- R / gamepad face top: cycle pass receiver.
- J: ground pass; I: lofted through pass.
- L: standing tackle; O: sliding tackle.
- Left Shift: sprint; Left Control: brake; E: dribble; K: shoot.

## Remaining
World-projected aim target, receiver world marker, player animations/models/kits, pitch markings, goal nets, packaged map and runtime verification.

## Validation
- [ ] Build Development Editor target in Unreal Engine 5.9 with Boost headers.
- [ ] Verify 22 pawn representations and AI movement.
- [ ] Verify switching and receiver selection in runtime.
- [ ] Verify pass/tackle/shot commands in Core.
- [ ] Verify ground and lofted pass trajectory previews, including ownership gating, receiver changes, endpoint alignment and first ground-contact cutoff.
- [ ] Verify aim reticle and receiver indicator.
- [ ] Verify HUD and goal notifications.
- [ ] Run a complete human-vs-AI match.
