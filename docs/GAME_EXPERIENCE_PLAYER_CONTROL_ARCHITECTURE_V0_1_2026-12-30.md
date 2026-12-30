# Game Experience & Player Control Systems — Architecture Baseline v0.1

- Project: Pitch's Legends / Football Simulation Game
- Status: DESIGN BASELINE — owner-approved scope; detailed contracts remain under design
- Date: 2026-12-30 (UTC+7)
- Authority: Project Owner approval in Project Control conversation
- Non-goal: this document does not authorize Unreal Engine 5.9 work (UE remains HOLD).

## 1. Purpose and principles

Define match pause/flow and player-facing settings as coherent product systems while preserving simulation authority, deterministic progression, accessibility and safe configuration persistence.

Principles:
1. Simulation state is authoritative; UI/presentation submits requests and renders confirmed state.
2. Pause is a simulation lifecycle transition, not merely a frozen camera or hidden HUD.
3. Offline and online pause semantics are different; never assume one user's pause stops a shared online simulation.
4. Global settings and match-scoped overrides have explicit ownership, precedence and persistence.
5. Every setting declares type, range/options, default provenance, scope, apply policy, platform support and migration behavior.
6. No unsupported gameplay defaults, performance claims or platform features are invented.
7. UE 5.9 remains HOLD; this is engine-independent design only.

## 2. Pause and match-flow system

### 2.1 Pause state machine (offline baseline)
Proposed states:
- Running
- PauseRequested
- Paused
- ResumeRequested
- Finishing/Terminal
- LeavingMatch

Transitions are validated by match mode and lifecycle. Repeated pause/resume inputs are idempotent. Pause/resume events carry sequence and simulation tick so replay/diagnostics can reconstruct transitions. Pause must stop authoritative match clock, player/ball simulation, AI decision progression and gameplay event advancement at a consistent boundary. Rendering/UI/audio presentation may continue under separate policies (menu animation, ambience, accessibility narration), without advancing simulation.

### 2.2 Pause semantics by mode
- Offline Human-vs-AI: owner can pause; full authoritative match simulation and match clock stop at a safe tick boundary.
- Offline AI-vs-AI/watch: pause is available if the mode permits; no hidden simulation advancement.
- Local multiplayer: define shared pause vote/authority and controller ownership; do not allow ambiguous simultaneous state transitions.
- Online multiplayer (future): pause is a negotiated/session policy or local presentation pause only; one client must not unilaterally freeze authoritative shared simulation.
- Replay: separate playback clock controls (pause, seek, speed, camera) from live match pause.
- Training: define pause, reset drill and step controls separately.

### 2.3 Pause menu capabilities
Resume; match overview/statistics; team management/substitutions subject to match rules; tactics and individual instructions; matchday assignments; settings; replay/highlights where available; restart/quit only where mode/save/competition policy permits. Do not assume every menu action is legal in every mode or match state.

### 2.4 Pause invariants
- No ball/player/AI/clock progression while authoritative offline match is paused.
- No queued input is replayed as an unintended gameplay action after resume.
- Resume restores the exact authoritative state and deterministic continuation inputs.
- Pause does not reset AI memory, RNG streams, command queues or match state.
- Commands entered while paused are validated and committed at the defined resume/restart boundary; they do not mutate a running tick retroactively.
- Audio/presentation behavior is separately specified (commentary, crowd, UI).
- Restart/quit is guarded by confirmation and mode-specific consequences.

## 3. Settings domain and taxonomy

### 3.1 Global/profile settings
- Controls: keyboard/mouse/controller mappings, presets, sensitivity, deadzone, vibration, hold/toggle preferences.
- Camera defaults: camera preset, zoom/height/angle/tracking and motion options.
- Graphics/display: resolution, display mode, frame cap, V-sync, quality tiers, effects and upscaling where supported.
- Audio: master, music, commentary, crowd, effects and UI levels; language tracks only when available.
- Accessibility: subtitles, text/UI scale, contrast, color-vision options, reduced camera motion, audio cues and simplified control options.
- Language/region: interface/commentary language where available, date/time and unit preferences.
- Interface/HUD: radar, player indicators, stamina/name labels, HUD visibility/scale/placement.
- Gameplay assistance: pass/shot/defence assistance, switching assistance, goalkeeper control and other supported assists.
- Difficulty selection: reference existing DifficultyProfile; no duplicate difficulty model and no uncalibrated numerical presets.

### 3.2 Match-scoped settings
Match duration/half length, match speed, allowed rules/competition options, camera override, HUD override, gameplay assistance override and difficulty override only where the game mode allows. Settings not legal to change after kickoff must be locked or explicitly staged for next match.

### 3.3 Scope and precedence
Proposed precedence: platform capability constraints → mode/competition locked rules → explicit match override → user profile preference → product fallback. Exact order must be reviewed for each setting class. A match override does not overwrite the user's global preference unless the user explicitly chooses “save as default”.

## 4. Setting metadata contract

Each setting definition must specify:
- stable setting key and schema version;
- category and data type;
- legal values/range and validation;
- default source (platform/product/user/mode) and whether approved;
- scope (device, account/profile, save, match, session);
- apply policy (immediate, on confirmation, next match, restart required);
- platform/capability constraints;
- persistence and migration policy;
- accessibility/input discoverability where relevant;
- telemetry/privacy classification if telemetry is later approved.

Do not encode an illustrative list as production defaults until each value is approved and tested.

## 5. Apply / cancel / revert / safe recovery

- Immediate settings apply transactionally and support revert.
- Display mode/resolution changes use a confirmation countdown with automatic rollback if not confirmed.
- Restart-required settings clearly identify the requirement and do not partially apply.
- Apply/Cancel/Revert semantics are consistent across categories.
- Reset category and reset all require clear confirmation; user profile data and save data must never be erased by a settings reset.
- Invalid, missing or unsupported stored values fall back safely with a diagnostic; preserve unknown future fields during migration where feasible.
- Save atomically or with recoverable versioning; protect against interrupted writes.
- Settings load failure must not prevent reaching a usable menu/game state.

## 6. Persistence and profile model

Logical scopes to evaluate (not physical schema):
- device-local preferences (graphics/display/input hardware);
- user profile preferences (gameplay assistance, camera, audio, accessibility, UI);
- save-slot/game-mode preferences where required;
- match-session overrides (ephemeral unless explicitly saved).

Avoid storing device-specific graphics/display options in portable save data unless there is a deliberate cross-device policy. Define conflict resolution for multiple controllers/users and cloud sync later.

## 7. Input and UI contracts

- Input mapping has stable action identifiers separate from physical keys/buttons.
- Detect duplicate/conflicting bindings and provide reset/recovery path.
- Ensure menu navigation remains possible after remapping; protect essential pause/back/confirm recovery.
- Settings UI exposes current effective value, source/scope, apply state and unsupported/locked reason.
- UI sends typed setting-change requests; a settings service validates, applies, persists and reports confirmed result.
- Pause UI requests state transitions; it does not directly stop simulation internals.

## 8. Validation and acceptance plan

Pause scenarios:
1. Pause at varied simulation ticks; verify no authoritative state or clock advancement while paused.
2. Resume from each valid state; verify deterministic continuation and no duplicated/lost command.
3. Repeated/concurrent pause/resume requests are idempotent and ordered.
4. Substitutions/tactics/assignments made while paused apply at the correct boundary.
5. AI-vs-AI and Human-vs-AI behavior is consistent with ownership rules.
6. Replay pause/seek/speed never mutates live match state.
7. Local/online mode policy prevents unauthorized global pause.
8. Quit/restart confirmation and consequences match mode rules.

Settings scenarios:
1. Validate every setting's type, legal values, scope and apply policy.
2. Apply/cancel/revert and reset category/all behave consistently.
3. Display rollback recovers from unconfirmed or invalid display mode.
4. Remapping cannot strand the user without navigation/recovery.
5. Unsupported platform settings are hidden/disabled with explanation, not falsely applied.
6. Profile/device/match overrides resolve deterministically and do not leak across profiles.
7. Interrupted persistence and schema migration recover safely.
8. Gameplay setting changes do not bypass simulation validation or silently alter unrelated simulation state.
9. Replay/save determinism policy is explicit for settings that affect gameplay input or simulation.
10. Difficulty setting references the existing DifficultyProfile contract.

Acceptance requires platform-specific testing and offline/online mode review; no such runtime tests are claimed here.

## 9. Dependencies and non-goals

Dependencies: MatchRuntime pause boundary; simulation clock/tick scheduler; input abstraction; match mode/session authority; roster/substitution services; tactical request boundary; save/profile persistence; presentation/UI and platform capabilities.

Out of scope: career mode (deferred); final visual UI design; platform-specific implementation; online netcode/consensus implementation; exact graphics presets/performance targets; changes to gameplay defaults; UE 5.9 implementation while HOLD.

## 10. Next design deliverables

1. Pause state transition table and mode authority matrix.
2. Settings catalogue with keys, types, scopes, apply policies and default provenance.
3. Settings persistence/migration and profile precedence contract.
4. Input remapping conflict/recovery specification.
5. Match UI request/response contract and MatchRuntime dependency map.
6. Automated test matrix and platform validation plan.
