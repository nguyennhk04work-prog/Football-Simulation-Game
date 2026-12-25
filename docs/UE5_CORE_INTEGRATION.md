# Unreal Engine 5.9 — Simulation Core Integration

## Engine decision and verification status
Unreal Engine 5.9 is the **approved prototype engine** (DEC-011; scope integrated into DEC-026). This approval is already settled and must not be reopened as a pending engine-selection question. It does not mean the engine integration has passed technical verification or that a final commercial engine decision has been made. Unity is a strategic fallback only, not the active implementation target.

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
- HUD aim reticle moves with the normalized shot aim input and is projected from the Core aim target into screen space.
- Pass trajectory preview samples the same Core pass-launch calculation for the selected receiver, ends at the receiver's projected position or first ground contact for lofted passes, and projects 17 presentation-only points into the HUD; it is hidden unless the controlled player owns the ball.
- Receiver world marker is projected from the selected active teammate into screen space.

## Controls
- W/A/S/D or gamepad left stick: move.
- Arrow keys or gamepad right stick: adjust shot aim and HUD reticle.
- Tab / gamepad right shoulder: switch active teammate.
- R / gamepad face top: cycle pass receiver.
- J: ground pass; I: lofted through pass.
- L: standing tackle; O: sliding tackle.
- Left Shift: sprint; Left Control: brake; E: dribble; K: shoot.

## Remaining
Player animations/models/kits, pitch markings, goal nets, startup map, packaged build and runtime verification. Current roster IDs 1–22 and cube meshes are bootstrap placeholders, not authoritative player identities or final art assets.

## Validation scope
The GitHub C++ Simulation Core workflows validate the standalone C++ core only. They do not establish an Unreal Engine 5.9 UBT/UHT build, Editor build, visual runtime success or packaged build.

## Validation checklist
- [ ] Build Development Editor target in Unreal Engine 5.9 with Boost headers.
- [ ] Create and save persistent `Content/Maps/FootballSimArena.umap` in UE 5.9.
- [ ] Set `/Game/Maps/FootballSimArena` as both `EditorStartupMap` and `GameDefaultMap`.
- [ ] Verify 22 pawn representations and AI movement.
- [ ] Verify switching and receiver selection in runtime.
- [ ] Verify pass/tackle/shot commands in Core.
- [ ] Verify ground and lofted pass trajectory previews, including ownership gating, receiver changes, endpoint alignment and first ground-contact cutoff.
- [ ] Verify aim reticle and receiver indicator.
- [ ] Verify HUD and goal notifications.
- [ ] Run a complete human-vs-AI match.
- [ ] Build and launch a packaged Development target from a clean output directory.

## Startup-map / packaging blocker
A fresh recursive tree inspection at current repository HEAD `7a820d6f5ebe1f2fd2e3ca0dc73374d17e6a68e3` found no `.umap` or `.uasset` files. `Config/DefaultEngine.ini` currently selects `FootballSimGameMode`, but does not define `EditorStartupMap` or `GameDefaultMap`. The GameMode can spawn the pitch, ball, goals and PlayerStart once a world is running, but the repository has no authored persistent startup level. Therefore a packaged, double-click-launchable game is not established.

Required editor-side milestone: create and save the persistent arena map in Unreal Engine 5.9, configure both startup map settings, then build the Development Editor target and packaged Development target. Do not fabricate a text `.umap` file and do not mark this complete from C++ Core CI.

The current execution workspace was checked for `UnrealBuildTool`, `UnrealEditor` and `UnrealEditor-Cmd`; none is installed or discoverable. UBT/UHT and editor-side map authoring cannot be executed in this workspace. This is an environment limitation, not a successful build result.
