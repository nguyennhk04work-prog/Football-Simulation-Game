# Tactical System Design — Architecture Baseline v0.1

- Project: Pitch's Legends / Football Simulation Game
- Status: DESIGN BASELINE — owner-approved scope; detailed contracts remain under design
- Date: 2026-12-30 (UTC+7)
- Authority: Project Owner approval in Project Control conversation
- Scope: offline and future online-capable football match simulation; AI-vs-AI and Human-vs-AI
- Non-goal: this document does not authorize Unreal Engine 5.9 work (UE remains HOLD).

## 1. Purpose and design principles

Define a coherent tactical system spanning team strategy, formation/shape, player roles, individual instructions, matchday assignments, in-match controls and set pieces. Tactical intent must be interpreted by the existing Perception → Prediction → Evaluation → Decision → Execution pipeline and coordinated with TeamCoordination. It must not become teleportation, scripted outcomes, omniscient AI or direct mutation of authoritative simulation state by presentation.

Principles:
1. Separate **Position**, **Player Role**, **Individual Instruction**, **Matchday Assignment** and **temporary Tactical Command**.
2. Tactical configuration is intent/constraints; AI still perceives and decides under incomplete information.
3. Player DNA, skills, traits, stamina, body orientation, pressure, match context and team familiarity influence execution; no automatic stat buffs.
4. Changes are validated, versioned, deterministic where required, and applied at explicit simulation boundaries.
5. Human choices have priority over optional AI recommendations; mandatory eligibility failures trigger safe fallback.
6. Preserve missing / null / unknown / zero distinctions and historical snapshots.
7. Avoid unsupported numeric presets, utility weights, timings and balance values until calibrated evidence exists.

## 2. System context and ownership

Manager/Team Tactical Profile → Team Tactical System → Formation & Team Shape → Position + Player Role + Individual Instructions → Tactical Intent/Command → AI Perception & Prediction & Decision → TeamCoordination → legal MatchPlayerCommand → MatchRuntime.

Set-piece plans and matchday assignments are consumed by the same AI decision/execution stack under a set-piece context. MatchRuntime remains authoritative for laws, ball/player physics, clock and match events. Presentation displays state and submits validated player intent; it does not write simulation state.

Existing workbook anchors (working taxonomy, not proof of implementation): SYS_AI, SYS_TACTIC; AI_PER, AI_ANT, AI_EVAL, AI_DEC, AI_EXEC, AI_MEM, AI_TEAM; MGR_DNA, MGR_FORM, MGR_BUILD, MGR_PRESS, MGR_DEF, MGR_TRANS, MGR_ATTACK, MGR_SET, MGR_GAME; behavior catalogue 09_HANH_VI_AI. These are source anchors for reconciliation, not new canonical runtime schemas.

## 3. Domain boundaries

### 3.1 Position
A player's tactical starting/nominal slot in a formation (e.g. left centre-back). It is not a behavior archetype and may change during a match.

### 3.2 Player Role
A behavior archetype within a position/phase (e.g. Ball-Playing Defender, Inverted Winger, Deep-Lying Playmaker, Box-to-Box Midfielder, Target Forward, Sweeper Keeper). Role defines tendencies/responsibilities, not a fixed script. Role catalogue and compatibility matrix remain to be specified.

### 3.3 Individual Instructions
Player-specific constraints/preferences (e.g. hold position, overlap, underlap, stay wider, press trigger, mark target, channel run). They may override defaults only within explicit priority and legality rules. Define phase, duration, activation conditions, incompatibilities and fallback.

### 3.4 Matchday Assignments
Named responsibilities for the current match: captain and vice-captains; penalty taker and ordered backups; direct/indirect free-kick takers by side, range/zone or foot profile where supported; left/right corner takers; throw-in takers and long-throw specialist; goalkeeper distribution / goal-kick responsibility where applicable; attacking and defensive set-piece jobs; penalty-shootout order and backups. Assignment is distinct from role and instruction.

### 3.5 Temporary Tactical Commands
Short-lived commands (e.g. press now, hold shape, push forward, overload flank, retain possession, time management) with activation, expiry/cancel conditions, priority and conflict handling. Must not permanently mutate the saved base tactic.

## 4. Team Tactical System

Specify versioned team profiles covering:
- mentality/risk posture;
- formation and phase-specific shape;
- build-up method and goalkeeper involvement;
- attacking width, tempo, progression and chance creation;
- pressing height, triggers, intensity policy and compactness;
- defensive block, line height, marking policy and protection of depth;
- transition after regain/loss;
- positional rotations, support distances and rest-defence;
- game-state/context adaptations.

Values are semantic enums or bounded domain values only after their definitions and legal combinations are documented. No numeric gameplay defaults are approved by this document.

## 5. In-match tactical controls

Controls are grouped into:
- mentality;
- build-up;
- attacking width/tempo/chance creation;
- pressing and defensive line/block;
- transition;
- team shape and overload;
- tactical presets as editable starting configurations;
- quick commands as temporary intents.

A preset is a coherent bundle, not an opaque multiplier. UI commands become validated requests. The tactical runtime resolves conflicts, assigns a monotonic change/version identifier and applies the new intent at a defined decision/tick boundary. Players reposition progressively under acceleration, perception, path/space constraints and coordination. No instant formation teleport.

## 6. Set-piece system

### 6.1 Free kicks
Attacking plans distinguish direct vs indirect, delivery/shot intent, target zone, decoy/runs, short combination, blockers/screens where legal, rebound coverage and rest-defence. Defensive plans distinguish wall composition/placement, goalkeeper view/position, zonal/man/mixed assignments, post protection, marking handoff and counter coverage.

### 6.2 Corners
Attacking plan defines delivery type/trajectory intent, target zone (near post, far post, central/six-yard, penalty spot, edge), taker, runners, screens, short option, second-ball and counter protection. Defensive plan defines zonal/man/mixed scheme, zones/markers, post protection, goalkeeper area, edge-of-box coverage and outlet.

### 6.3 Shared set-piece requirements
- Separate left/right corner and relevant free-kick contexts.
- Store ordered alternatives and eligibility constraints.
- Re-evaluate assignments when players are substituted, dismissed, injured or unavailable.
- The user may change taker and participant assignments before the restart is taken.
- Once the referee/restart state makes the delivery active, freeze the active execution snapshot; changes apply only to a later restart unless the laws permit otherwise.
- If the intended taker becomes unavailable, choose the first eligible backup; if none, resolve a deterministic eligible fallback and expose the reason.
- AI may adapt to observed opponent setup without omniscient knowledge.
- Set-piece movement and contact use ordinary physical/animation execution; no scripted guaranteed outcomes.

## 7. Assignment & Responsibility Manager

Responsibilities:
- pre-match setup;
- live manual reassignment;
- automatic fallback;
- ordered priority/backup lists;
- eligibility validation;
- conflict resolution;
- audit/history and effective tick/event.

Eligibility is contextual: active roster, currently on field, not dismissed, available, correct side/team, valid for current phase and not already committed to an incompatible active action. A substitute is ineligible until officially on field. Preserve historical assignments and effective intervals; never rewrite completed events. Manual choices remain authoritative while eligible. System may override only when invalidated by a mandatory rule and must record why.

Captaincy is a team leadership assignment and must transfer under configured succession when the captain leaves the field; exact rule and ceremony/presentation behavior are separate from gameplay authority. Shootout order is snapshotted before the shootout and changes only before the relevant kick according to competition rules.

## 8. Runtime contracts to define next

Proposed logical records (field names are illustrative, not approved physical schema):
- TeamTacticalProfile { profileId, version, phaseProfiles, presetId? }
- FormationShape { formationId, phase, slots, lane/zone semantics }
- PlayerRoleAssignment { playerId, positionSlotId, roleId, phaseScope }
- IndividualInstruction { instructionId, playerId, phase, condition, priority, duration, parameters }
- MatchdayAssignment { assignmentType, primaryPlayerId, orderedBackupPlayerIds, context, effectiveFromEvent, status }
- SetPiecePlan { restartType, side/context, attackingOrDefending, planVersion, takerAssignment, participantJobs, targetZones, alternatives }
- TacticalCommand { commandId, commandType, scope, activationCondition, expiryCondition, priority, issuer, status }
- TacticalChangeEvent { sequence, oldVersion, newVersion, effectiveTick, reason, issuer }

Define IDs, enum registry, schema versioning, validation, serialization, deterministic ordering, event sourcing/replay behavior, command ownership and adapter boundaries in a follow-up contract. Do not ship these illustrative shapes as production schemas.

## 9. AI and simulation integration

- AI receives tactic/role/instruction/assignment as bounded intent and context, not omniscient world state.
- Perception and prediction remain constrained by sensor/memory.
- Decision evaluation weighs tactic compliance alongside opportunity, risk, fatigue, ability and current situation.
- TeamCoordination arbitrates shared responsibilities and prevents conflicting role signals.
- Translation emits legal MatchPlayerCommand; MatchRuntime validates and executes.
- Human-controlled player input is not overwritten by autonomous AI; team AI coordinates around the human actor.
- Tactical change must not bypass command validation or physics.
- DifficultyProfile may influence perception/decision quality only through existing approved architecture; no eight-level numeric presets or DDA are authorized here.

## 10. Validation and acceptance plan

Required scenario families:
1. Same player/role under different team tactics produces contextually different but physically plausible behavior.
2. Same tactic with different Player DNA yields differentiated behavior without stat inflation.
3. Formation transitions preserve spacing, role coverage and rest-defence without teleportation.
4. Human-vs-AI and AI-vs-AI use the same tactical contracts; human-owned actor is never overwritten.
5. Temporary command activation, expiry, cancellation and conflict arbitration are deterministic and auditable.
6. Manual assignment change applies only at valid boundary; completed events remain immutable.
7. Captain/taker substitution, injury, dismissal and unavailable backup resolve safely.
8. Direct/indirect free-kick and corner attack/defence plans execute with legal movement and fallback.
9. Opponent adaptation uses only perceived/evidenced behavior, not hidden state.
10. Save/load/replay preserves tactical version and assignment history.

Acceptance requires scenario evidence plus football-behavior review; trace determinism alone does not prove intelligence. No numeric thresholds are invented here.

## 11. Dependencies and non-goals

Dependencies: AI Perception/Prediction/Decision/Execution; TeamCoordination; MatchPlayerCommand; MatchRuntime; player roster/substitution/injury/dismissal state; laws/restart state; Player DNA and skill definitions; future match UI.

Out of scope: career mode (deferred); final tactical numeric balance; online authority/netcode design beyond preserving a clean command boundary; final UI art; UE implementation while HOLD; changes to gameplay defaults.

## 12. Next design deliverables

1. Tactical domain dictionary and compatibility/priority matrices.
2. Assignment eligibility and fallback state machine.
3. Tactical command lifecycle and arbitration contract.
4. Free-kick/corner plan schema and scenario catalogue.
5. AI integration mapping and measurable behavior acceptance rubric.
6. Crosswalk to workbook v2.2 and existing code without duplicate taxonomies.
