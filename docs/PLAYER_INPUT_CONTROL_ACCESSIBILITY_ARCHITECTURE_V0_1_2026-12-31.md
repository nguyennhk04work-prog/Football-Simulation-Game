# Player Input Control & Accessibility Architecture v0.1

- Project: Pitch's Legends / Football Simulation Game
- Date: 2026-12-31 (UTC+7)
- Status: owner-assigned design baseline; implementation and defaults remain gated by tests and product review
- Workstream: 9 — Input Control & Accessibility
- Engine policy: Unreal Engine 5.9 remains HOLD. This contract is engine-independent.

## 1. Objective

Deliver precise, configurable, low-friction football controls for:
1. Gamepad/controller.
2. Keyboard (including keyboard-only; mouse may be used for menus where supported).

The reference products are used as feature research, not as templates to copy verbatim:
- EA SPORTS FC 27: controller and keyboard presets, selected input remapping, analog sprint, switching behavior/sensitivity, player lock, vibration and trigger effects.
- eFootball 2027 / current v6.2 command configuration: detailed command layouts, contextual actions, skill/feint input modes, pass/shot/defence/set-piece command vocabulary. Platform-specific availability must be verified before product claims.
- FC Online: classic keyboard and WASD layouts, keyboard technique combinations/macros, directional skill inputs, tactical hotkeys and controller equivalents.

Primary sources reviewed:
- EA FC 27 Accessibility Resources: https://www.ea.com/games/ea-sports-fc/fc-27/accessibility
- EA FC 27 keyboard/mouse controls: https://help.ea.com/en/articles/ea-sports-fc/mouse-keyboard/
- KONAMI eFootball v6.2.0 update: https://www.konami.com/efootball/en-us/topic/news/6189
- KONAMI eFootball Controls Manual: https://www.konami.com/efootball/en/page/mobile_controller
- Garena FC Online Gameplay 12th: https://fconline.garena.vn/gameplay-moi-12th/
- Garena FC Online WASD setup: https://fconline.garena.vn/big-update-thang-9-da-cung-dong-doi-niem-vui-nhan-doi/

## 2. Product principles

1. Semantic actions are stable; physical keys/buttons are user-configurable bindings.
2. Keyboard and controller expose equivalent gameplay capability. A skill must not be controller-exclusive unless a documented hardware limitation makes equivalence impossible.
3. Context changes interpretation, not the physical binding identity: attack, defence, transition, set piece, penalty, goalkeeper, replay and menus have explicit contexts.
4. The system distinguishes tap, hold, press/release, double-tap, chord and directional sequence. No ambiguous timing shortcuts.
5. Every chord/sequence has a visible input hint, a conflict report, a cancel/timeout rule and a deterministic priority.
6. No input layer mutates MatchRuntime directly. It emits typed player/manager intents; existing authoritative validation and command adapters remain the execution boundary.
7. No hidden gameplay assistance, stat changes, input lag compensation that changes outcomes, or unannounced auto-actions.
8. Settings are profile-scoped unless clearly device-specific; match-only temporary overrides never silently overwrite profile preferences.
9. Input rebinding must never strand the user without Confirm, Back and Pause recovery paths.
10. Accessibility options may simplify execution but must be disclosed and restricted by mode policy where competitive fairness requires it.

## 3. Architecture and data flow

Physical device event
→ Device normalization (keyboard scan code / gamepad logical control)
→ Active Input Profile (preset + user overrides)
→ Gesture/chord/sequence recognizer
→ Context resolver (attack / defence / transition / set piece / penalty / GK / menu)
→ Semantic Input Action
→ Typed request adapter
→ Existing tactical/player-command validation
→ Authoritative simulation at its defined tick boundary
→ Confirmed state returned to presentation.

The input system owns neither player physics nor possession nor player selection truth. It can request a player switch or action; the match/session layer validates and confirms it.

### 3.1 Semantic action families

- Movement: Move, Sprint, ControlledSprint/AnalogSprint, Stop, Shield/Protect, ChangeDirection.
- Attack: ShortPass, ThroughPass, LobPass, Cross, LowCross, Shoot, Finesse/ControlledShot, ChipShot, FirstTimeShot, PassAndMove, CallSupport, PlayerRun, CancelAction.
- Ball control: CloseControl, SprintTouch, SharpTouch, SkillMove, Feint, SkillModifier, DirectionalSkillInput.
- Defence: SwitchPlayer, ManualSwitchDirection, Contain/MatchUp, Pressure, TeammatePressure, Tackle, SlideTackle, Intercept/Block, Clear, Jockey/Shadow, KeeperRush, KeeperMove, KeeperHold.
- Team/tactics: QuickTactic slots, AttackingMentality, DefensiveMentality, OffsideTrap, TeamPress, Width/Overload, HoldShape, TimeManagement.
- Set pieces: SelectTaker, Aim, AdjustPower, SetPieceRoutine, CallShortOption, SelectReceiver, Restart, CancelRestart.
- Goalkeeper: MoveOnLine, Rush, SetPosition, Catch/Punch/Parry intent, ManualSaveDirection.
- Match/system: Pause, Resume, Confirm, Back, MenuNavigation, Replay controls.
- Role assignment and substitution remain in the existing match-management flow; they are not overloaded onto in-play action chords.

This is a semantic catalogue, not a claim that all actions are implemented today.

## 4. Controller specification

### 4.1 Presets and remapping

- Provide at least Classic and Alternate full gameplay presets.
- Provide a fully custom remap profile with action-level remapping and conflict detection.
- A simplified/new-player layout may be evaluated as an accessibility option, but it must be explicit about automated assistance and must not become the competitive default.
- Expose separate gameplay and menu-navigation bindings.
- Provide PlayStation-style and Xbox-style glyph sets, selected from detected controller identity where possible; allow manual override.
- Preserve stable logical control identity across glyphs. Do not bind gameplay directly to vendor-specific glyph strings.

### 4.2 Analog and digital controls

- Left stick: movement with configurable deadzone, outer threshold and response curve.
- Right stick: directional skill input and manual player-switch direction, with configurable sensitivity and input mode.
- Triggers: configurable sprint/precision modifier semantics; analog sprint is optional and only applies when the device reports an analog axis.
- Digital trigger fallback: a clear binary sprint behavior; never pretend a digital trigger provides analog gradation.
- D-pad: tactical slots and contextual set-piece/menu navigation; all mappings remappable.
- Shoulder/face buttons: core action layout from selected preset; action labels are semantic and stable.

### 4.3 Player switching

Provide independently configurable:
- Automatic switching policy (manual / aerial / loose-ball / contextual hybrid).
- Right-stick switching mode (flick-to-switch, preview-then-confirm, adaptive directional selection).
- Reference frame (controlled-player-relative or ball-relative).
- Right-stick sensitivity and deadzone.
- Next-player policy (contextual / goal-side / nearest-to-ball).
- Optional reaction calibration only if playtest evidence shows a consistent input-to-selection latency issue; do not intentionally delay switching by default.
- Optional Player Lock with explicit activation and release semantics.

Do not copy opaque FC switching heuristics. Implement deterministic, inspectable selection policies with testable tie-breaks.

### 4.4 Feedback

- Vibration: Off / Standard / Enhanced (device capability gated), with separate event categories and intensity.
- Trigger resistance: optional and capability gated; fallback must not change gameplay.
- Every feedback setting must be independently disableable. No required haptics.

## 5. Keyboard specification (FC Online-inspired)

### 5.1 Layout families

- Classic keyboard layout.
- WASD movement layout.
- Fully custom key binding.
- Optional left-handed preset (mirror movement/action clusters) after usability review.
- Keyboard-only menu navigation and gameplay must remain possible; mouse is optional, not required.

### 5.2 Key binding and conflict safety

- Bind semantic actions to keys, chords and directional sequences.
- Distinguish physical scan-code identity from displayed key label to support keyboard layouts.
- Detect duplicate bindings, prefix conflicts (e.g. a single key vs a longer chord), reserved OS keys, and impossible simultaneous combinations.
- Conflict resolution UI explains which action wins and why; default is to reject ambiguous mappings rather than silently shadow an action.
- Provide a one-click restore for a preset and an out-of-band safe reset path.
- Test multi-key rollover with the target keyboard event layer; do not assume every keyboard can report every simultaneous key combination.

### 5.3 Technique shortcuts / macro semantics

- Support user-configurable named technique shortcuts where the underlying action is legal and the user still supplies the required timing/direction.
- A shortcut may compress a chord into a single key, inspired by FC Online's documented technique hotkeys, but it must not automate a full multi-step gameplay decision or create an advantage unavailable to controller users.
- No arbitrary scripting, repeated action macros, turbo, frame-perfect automation or hidden input playback.
- Directional skill sequences use normalized pitch-relative directions and a bounded recognition window; sequence cancellation, timeout and context change are explicit.
- If two gestures overlap, deterministic priority is: explicit cancel > safety/system action > longer valid chord/sequence > single-key action, subject to a tested configurable policy. Prefix delays must be measured and minimized.

## 6. Contextual command behavior

The same physical control can have different semantic actions only where the active context is unambiguous and shown in the HUD/tutorial:
- Attack vs defence.
- Open play vs set piece.
- Penalty vs free kick/corner/throw-in.
- Outfield player vs goalkeeper.
- Live match vs pause/menu/replay.

A context transition flushes stale one-shot gameplay intents. Held movement may be re-evaluated from current physical state; queued pass/shot/tackle/skill commands must never fire unexpectedly after pause, resume, menu close, player switch or set-piece transition.

## 7. Settings and profile schema candidates

All keys below are proposals; do not register production defaults until platform support, UI and tests are reviewed.

Controller:
- input.controller.preset
- input.controller.bindings
- input.controller.left_stick.deadzone
- input.controller.left_stick.response_curve
- input.controller.right_stick.deadzone
- input.controller.right_stick.sensitivity
- input.controller.analog_sprint.enabled
- input.controller.switching.auto_policy
- input.controller.switching.right_stick_mode
- input.controller.switching.reference
- input.controller.switching.next_player_policy
- input.controller.switching.player_lock
- input.controller.vibration.mode
- input.controller.vibration.intensity
- input.controller.trigger_effect.enabled

Keyboard:
- input.keyboard.layout (classic / wasd / custom)
- input.keyboard.bindings
- input.keyboard.technique_shortcuts
- input.keyboard.sequence_window
- input.keyboard.left_handed
- input.keyboard.menu_bindings

Shared:
- input.active_device_policy
- input.last_active_device
- input.context_hints.enabled
- input.safe_reset.enabled

Binding profiles should be versioned and migratable. Missing, null, unknown and zero remain distinct. Unknown future fields should be preserved where feasible. A failed or conflicting import must be atomic and must not strand essential controls.

## 8. Device switching and multiplayer policy

- Detect device activity and display the current active device/glyph family.
- Offline modes may switch devices through a deliberate pause/settings action; do not silently change active player control because of a stray mouse movement.
- Online mode locks the session input class according to competition rules at match entry; no mid-match device swapping to bypass restrictions.
- Local multiplayer requires per-player device ownership, independent profiles and collision-free assignment.
- Hot unplug/reconnect must enter a safe state: neutralize held gameplay actions, preserve confirmed match state, offer reconnect/reassign, and never synthesize a button press.

## 9. Acceptance and test matrix

### Mapping and persistence
1. Every semantic action can be mapped, unmapped where safe, reset and exported/imported.
2. Duplicate, prefix, reserved and unsupported bindings are detected.
3. Import is all-or-nothing; malformed/unknown versions do not partially apply.
4. Confirm/Back/Pause recovery always remains reachable.
5. Profile changes do not leak between local players.

### Device behavior
6. Analog axis calibration, deadzone, drift, saturation and response curves are deterministic.
7. Digital triggers use binary fallback; analog sprint never depends on unsupported hardware.
8. Device hot unplug/reconnect cannot create phantom gameplay actions.
9. Glyphs match the selected/detected controller family.

### Gesture recognition
10. Tap/hold/double-tap/chord/sequence boundaries are tested at just-before, exact and just-after timing thresholds.
11. Overlapping chords have deterministic, documented priority.
12. Context changes, pause and resume flush stale one-shot actions.
13. High-frequency repeated input is bounded; no unbounded queue growth.

### Football semantics
14. Pass, through pass, lob, cross, shot, tackle, pressure, switch and skill actions map to distinct semantic intents.
15. Controller and keyboard produce equivalent semantic intents for equivalent gestures.
16. Directional skills normalize to pitch-relative direction regardless of attack direction/camera orientation.
17. Set-piece and penalty contexts do not accidentally trigger open-play actions.
18. Player-switch requests are validated against current team/ownership/state and return confirmed selection.

### Feature normalization, fairness and usability
19. Every adopted reference feature is mapped to one canonical Pitch's Legends action or explicitly classified as distinct/excluded.
20. Gameplay rules and balance parameters are shared across input devices; device-specific action implementations are prohibited.
21. No shortcut automates multi-step decision-making or bypasses action legality.
22. Competitive input policy is deterministic and device-neutral.
23. Accessibility options document their assistance and mode restrictions.
24. Paired tests prove controller and keyboard reach the same canonical action resolver with equivalent legal timing and gameplay parameters.
25. Playtest tasks measure missed inputs, accidental activation, completion time, remap success and comfort across controller and keyboard cohorts.


## 13. Cross-game feature normalization — one Pitch's Legends gameplay model

The references (FC 27, eFootball 2027 and FC Online) are research inputs, not three feature sets to stack together. Their different names, button layouts and special mechanics must be normalized into one coherent Pitch's Legends action model before implementation. Do not let a reference game's unique mechanic become an unreviewed advantage.

### 13.1 Separate gameplay feature from its input gesture

Every candidate must be described in two independent layers:

1. **Gameplay capability** — what the footballer/team is allowed to do, its preconditions, state transitions, execution cost, counterplay and outcomes.
2. **Input invocation** — how the player requests that capability using a controller or keyboard binding, gesture, chord or sequence.

Changing a key/button must never change the capability, action strength, timing window, resource/cooldown, success probability or counterplay. A remap changes only how a legal request is invoked.

### 13.2 Canonical feature catalogue and normalization rules

Maintain one canonical catalogue for Pitch's Legends. For every feature found in any reference game, classify it as:
- **Equivalent capability**: same underlying football/gameplay intent; map to one canonical action and one shared ruleset.
- **Variant of a canonical capability**: different input gesture or presentation for the same underlying intent; preserve one gameplay outcome model and expose only approved invocation variants.
- **Distinct capability**: genuinely different gameplay behavior; do not merge merely because names or buttons look similar. It requires a separate design decision, balance rationale and equivalent access on both devices.
- **Reference-only / excluded**: not adopted into Pitch's Legends; document why, rather than importing it by imitation.

For each canonical action, record: stable Action ID; player/team state preconditions; context; activation and release semantics; wind-up/commit/cancel windows; movement/aim constraints; stamina or other costs if justified; execution and error model; defensive counterplay; cooldown/queue rules; animation/audio/HUD feedback; controller invocation; keyboard invocation; competitive eligibility; automated tests.

### 13.3 Illustrative normalization decisions (proposals, not approved gameplay defaults)

- **Player Lock (FC reference)**: treat as a candidate *off-ball player focus/lock* capability, not as a controller-only convenience. Define one canonical lock state machine: acquire target, enter locked state, issue legal off-ball movement/support intent, release/cancel, and recover to normal control. If included, both controller and keyboard must have the same target-selection precision, lock duration, movement authority, cancellation and information. It must not grant extra control of a second player or bypass team AI/positional constraints.
- **Power Shot (FC reference)**: treat as a candidate *committed/charged shot* action, not merely a special button chord. Define a single shared wind-up, commitment, aim influence, execution risk, telegraph, block/interception opportunity and cancellation rule. Both devices must invoke the same action with equivalent timing windows and feedback. Do not make the shot stronger, faster or more accurate on one input class.
- **FC Online Z-key skill/ball-control action (including the referenced “giật Z” behavior)**: first identify the exact in-game action, context and resulting animation/ball interaction from authoritative controls and controlled observation. Do not assume it is semantically identical to Player Lock, Power Shot or a generic skill. If its football intent matches an existing canonical action, map it to that action; otherwise evaluate it as a distinct capability under the same admission and parity rules. A Z shortcut cannot create a move, cancel window, command cadence or success advantage unavailable through controller input.
- **eFootball command variants**: map passes, shots, feints, defensive and set-piece commands by actual gameplay intent and state effects, not by button names. Multiple gestures that produce the same intent must converge on the same canonical action path.

These examples identify how to reason about references; they do not approve Player Lock, Power Shot or the FC Online Z action for the game.

### 13.4 One shared gameplay ruleset

- Input devices may differ physically, but both must call the same canonical action resolver and authoritative gameplay execution path.
- Balance parameters (wind-up, recovery, stamina cost, accuracy modifiers, legal contexts, cooldowns, cancellation, defensive response) are defined once per canonical action, never duplicated per device.
- Do not create controller-only and keyboard-only versions of the same move.
- Where a hardware-specific feature cannot be reproduced, either provide a semantics-equivalent invocation on the other device or exclude that feature from all competitive play. Do not silently accept asymmetry.
- Any assist or shortcut that changes execution complexity is treated as a gameplay modifier and governed by the same mode eligibility rules, not hidden in input settings.

### 13.5 Required cross-game normalization deliverables

Before Gate C is accepted:
1. Build a source-backed feature inventory for FC 27, eFootball 2027 and FC Online, separating confirmed behavior from unverified observations.
2. Produce a mapping table: Reference Game + Feature → Observed Intent/Effect → Pitch's Legends Canonical Action ID → Adopt / Normalize / Distinct / Exclude → Rationale → Controller Invocation → Keyboard Invocation → Competitive Rule.
3. Review collisions and gaps; no feature is adopted solely because one reference game has it.
4. Define one canonical action specification and balance rules for every adopted capability.
5. Generate paired input tests proving both devices submit the same semantic request and reach the same resolver, with the same legal timing and gameplay parameters.
6. Have football design and competitive fairness review the inventory before implementation defaults or ranked eligibility are approved.

Gate C and Gate E remain blocked until these artifacts and paired tests exist. A matching control map alone does not satisfy cross-game feature normalization.

## 10. Delivery gates

- Gate A — reference audit and semantic action catalogue: this document; source provenance recorded.
- Gate B — portable binding/gesture model: stable action IDs, device-neutral bindings, conflict detection, context cancellation and deterministic gesture tests.
- Gate C — controller profile and keyboard profile: presets, remapping, analog configuration and keyboard chords/sequences.
- Gate D — session integration: typed requests to existing command adapters, no direct MatchRuntime mutation.
- Gate E — usability and fairness validation: matched tasks across devices, latency/error metrics and independent playtest review.
- Gate F — presentation/engine adapter: only after portable gates pass and UE 5.9 is explicitly resumed.

No gate is complete solely because a document or implementation exists. No control defaults, gameplay assist level or competitive restriction is approved by this baseline alone.

## 11. Open decisions (must be evidence-led)

- Final Classic controller action map and Alternate map.
- Default keyboard layout and exact key map; compare classic cluster vs WASD in usability sessions.
- Whether keyboard technique shortcuts ship in ranked/competitive modes, subject to strict semantic parity and fair-play review.
- Analog sprint default and controller response curves.
- Player switching default policy and calibration ranges.
- Which platforms expose trigger effects, vibration zones and analog trigger axes.
- Whether local multiplayer supports mixed controller/keyboard profiles at launch.
