# Tactical and Player Experience — Existing-Code Gap Audit v0.1

- Date: 2026-12-30 (UTC+7)
- Status: REPOSITORY INSPECTION — source-backed; no implementation changes in this audit
- Base inspected: `main` at `7e1853134dcb7c26b6712bd2abd62cc80c0e7a60`
- Scope: current portable C++ source/tests and existing workbook v2.2 anchors
- Unreal Engine 5.9: HOLD; no UE project/engine access used.

## 1. Repository footprint

The current source tree contains one portable C++ library, `Source/FootballSimCore`, with tests under `Tests/FootballSimCore`. Relevant existing modules include:
- `MatchRuntime.h/.cpp`
- `TeamCoordination.h/.cpp`
- `FootballDecision.h/.cpp`, `OnBallDecision.h/.cpp`
- `PerceptionSensor.h/.cpp`, `PerceptionMemory.h/.cpp`, `EntityPredictor.h/.cpp`
- `FootballCommandAdapter.h/.cpp`
- `PresentationSnapshot.h/.cpp`

No dedicated Application, Settings, Input, Pause, Match Rules/Referee, Roster/Substitution, Formation/Tactical Profile, Player Role/Instruction, Matchday Assignment, Free Kick, Corner, Set-Piece or UI module is present in the inspected source tree. This is a statement about the current inspected tree, not a claim that no design material exists elsewhere.

## 2. Direct findings and constraints

### 2.1 MatchRuntime
- `MatchRuntime.h` exposes `advanceMatch(state, elapsedSeconds, commands, config)` and returns a new `MatchAdvanceResult`; it is a value-in/value-out stepping function, not an application-level match session controller.
- `MatchState` currently carries time, accumulated time, ball, players and possession. It has no explicit pause state, match phase/restart state, score/rules, substitution or tactical profile.
- State validation currently requires exactly 22 players, 11 per team.
- The header explicitly excludes player-player collision, tactical AI, rules, goals and finite pitch boundaries from this runtime slice (goal-crossing support exists as a separate optional result/config path).
- Commands passed to one `advanceMatch` call remain constant for all substeps executed by that call.
- Therefore, pause should first be implemented at a higher-level match-session/orchestration boundary by not advancing authoritative ticks while paused; do not add a cosmetic-only pause or mutate the physics stepper without a defined lifecycle contract.
- Tactical changes should be submitted as validated application/domain requests and translated into legal per-tick commands. Do not make `MatchRuntime` responsible for tactical UI or assignment management.

### 2.2 TeamCoordination and AI
- `TeamCoordinationRole` currently has only `PressTarget`, `CoverThreat`, `OfferSupport` and `RecoverShape`.
- `planTeamCoordinationSignals` consumes already-selected local candidates and emits bounded coordination suggestions; its header says it does not inspect `MatchState` or issue `MatchPlayerCommand`.
- This is not a full position-specific role catalogue, individual instruction engine, set-piece planner or matchday assignment manager.
- Existing Perception/Prediction/Decision/Execution modules provide integration points, but tactical intent and role/instruction semantics are not yet a complete domain contract.

### 2.3 Settings and player experience
- No settings catalogue/service, profile persistence, input mapping abstraction, pause/session controller, menu or presentation UI is present in the inspected portable C++ source tree.
- Graphics/audio/display/accessibility settings belong to application/platform infrastructure and presentation adapters, not FootballSimCore.
- Gameplay-affecting settings must become validated inputs to existing simulation/application contracts; do not let a UI setting write arbitrary MatchState or alter physics defaults.
- Difficulty selection must reference the existing `DifficultyProfile` system rather than creating a second difficulty implementation.

### 2.4 Workbook v2.2 reconciliation
- Workbook `01_HE_THONG` already defines SYS_AI, SYS_TACTIC, SYS_MATCH and related dependencies.
- `08_BO_MAY_AI` defines perception, prediction, evaluation, decision, execution, memory, team coordination and error modeling.
- `10_HLV_CHIEN_THUAT` already contains manager tactic field families including formation, build-up, pressing, defence, transition, attack, set-piece and in-match adjustment.
- These workbook rows are taxonomy/working catalogue anchors. They do not prove runtime schema or behavior exists.
- The new design work must extend and reconcile these existing anchors, not create competing top-level systems or duplicate AI layers.

## 3. Recommended implementation boundaries and order

### Tactical System Design
1. Define domain vocabulary and stable identifiers: Position, Role, Instruction, Team Tactical Profile, Tactical Command, Assignment, SetPiecePlan.
2. Define roster/match eligibility and lifecycle contracts with rules/substitution/injury/dismissal owners before implementing live assignment changes.
3. Implement Assignment & Responsibility Manager as an engine-independent domain/application service, with ordered backups, validation, effective event/tick and immutable history.
4. Define restart context and set-piece participant assignments; only then implement free-kick/corner planning and execution intent.
5. Integrate tactical profile/roles/instructions into AI candidate evaluation and TeamCoordination; translate to legal commands. Keep human-owned actor arbitration.
6. Add scenario evidence for both AI-vs-AI and Human-vs-AI.

### Game Experience & Player Control
1. Define MatchSession orchestration boundary above the stateless `advanceMatch` stepper.
2. Implement pause/resume lifecycle at a safe tick boundary with no authoritative tick advancement while paused; keep replay playback separate.
3. Define setting metadata/catalogue, scopes, precedence, apply policies and persistence/migration before building any menu.
4. Implement input mapping/recovery and profile settings in application/infrastructure layers.
5. Add presentation/UI adapters only after typed request/response contracts are stable.

## 4. Explicit non-actions

- No C++ source, CMake, tests, gameplay defaults, settings defaults, difficulty values or physics parameters were changed by this audit.
- No test, build, benchmark or runtime acceptance is claimed.
- No Unreal Engine build/editor/runtime or UE project/config/source operation was performed.
- Do not implement Pause by merely stopping rendering; do not implement global settings by mutating simulation state; do not implement tactical roles as aliases for the four existing coordination signals.

## 5. Next engineering work package

The first code-facing slice should be an engine-independent **Match Session Control Contract** (pause/resume request, mode policy, state transition, tick-boundary semantics) alongside the **Assignment Eligibility Contract**. These are separable and testable without UI or Unreal. However, assignment implementation must wait until a minimal authoritative roster/availability model is agreed with the current fixed 22-player MatchRuntime slice; do not invent substitutions or injury state inside MatchRuntime.
