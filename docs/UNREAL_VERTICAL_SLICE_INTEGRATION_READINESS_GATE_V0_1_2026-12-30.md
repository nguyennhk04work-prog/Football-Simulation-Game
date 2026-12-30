# Unreal Vertical Slice — Integration Readiness Gate v0.1

- Project: Pitch's Legends
- Date: 2026-12-30 (UTC+7)
- Status: PROPOSED ENGINE-AGNOSTIC ACCEPTANCE GATE
- Authority: Project Control; UE 5.9 remains HOLD until this gate is explicitly opened.
- Scope: prepare a minimal, observable 3D vertical slice without making Unreal authoritative.

## 1. Purpose

The first Unreal return must answer one question: can the authoritative FootballSimCore state be presented as a coherent, inspectable 22-player football scene while commands flow into the Core without duplicate simulation?

This gate is intentionally narrower than full gameplay, production animation, final character assets, complete tactical AI, or release readiness. Passing it authorizes a controlled UE integration experiment only; it does not accept the product.

## 2. Non-negotiable architecture

- FootballSimCore owns match state, fixed-step progression, rules, contacts and outcomes.
- Unreal is an input/presentation host. It may collect player intent and render snapshots; it must not independently advance a second authoritative ball/player simulation.
- PresentationSnapshot is a copied value boundary. No mutable MatchState references or engine types cross it.
- Presentation interpolation is visual only. It must never be written back into MatchState.
- Engine coordinate conversion is an explicit adapter with documented handedness, axis mapping, units, origin and rotation convention. No implicit scale/axis assumptions.
- If a command is rejected or delayed, the adapter must preserve command identity/tick association and surface the rejection; it must not silently invent a replacement action.

## 3. Gate A — prerequisites before any UE build/editor/runtime work

All rows are mandatory.

| ID | Requirement | Evidence required |
|---|---|---|
| IR-01 | Portable Core builds and tests on GCC, Clang and MSVC at the exact reviewed commit | Exact-head CI links and job conclusions |
| IR-02 | A deterministic 22-player + ball scenario advances for a declared fixed-step duration | Scenario source, seed, tick count and replay checksum |
| IR-03 | Snapshot capture is read-only and stable-ID sorted | Unit test proving source MatchState is unchanged |
| IR-04 | Snapshot validation rejects invalid roster, duplicate IDs, non-finite transforms, invalid ball and invalid possession owner | Negative tests |
| IR-05 | Coordinate contract specifies Core units/axes/origin and UE conversion in both directions | Written mapping plus round-trip tests |
| IR-06 | Command contract specifies actor/player identity, target simulation tick, command ownership and rejection semantics | Typed contract and tests |
| IR-07 | Fixed-step accumulator policy handles variable render delta, bounded catch-up and overload without changing simulation dt | Engine-agnostic scheduler tests |
| IR-08 | Presentation interpolation is strictly one-way and cannot mutate authoritative state | API boundary and regression test |
| IR-09 | One deterministic scenario can be replayed and compared using authoritative state checksum | Paired replay evidence |
| IR-10 | Build/runtime ownership is explicit: only Core advances match time; UE ticks presentation and submits commands | Integration design review |

A missing result is NOT_MET, not assumed PASS. Documentation alone does not satisfy executable requirements where tests are required.

## 4. Gate B — first UE vertical slice

After Gate A is reviewed and explicitly opened:

1. Empty UE 5.9 test map with pitch markings and goal geometry.
2. One non-authoritative visual actor per Core player ID (22 total), plus one ball visual.
3. Core fixed-step simulation runs outside Chaos authority; no duplicate movement/ball physics.
4. Snapshot adapter maps Core coordinates into UE coordinates; debug overlays expose player IDs, team, velocity, heading, ball velocity and simulation tick.
5. Human input creates a MatchPlayerCommand for the controlled player; Core decides the resulting motion.
6. AI commands continue through the existing Core pipeline for all non-human-controlled actors.
7. Interpolation smooths rendered poses without changing Core state.
8. Pause, slow-motion presentation and frame-rate variation do not alter deterministic Core replay.
9. A diagnostic capture records Core tick, snapshot timestamp, render frame, command tick and checksum.

Acceptance requires visible 22-player/ball motion, stable identity mapping, reproducible Core checksums, no double simulation and no unexplained state divergence. Placeholder capsules/mannequins are acceptable; final art is not a prerequisite.

## 5. Gate C — gameplay feel and presentation

Only after Gate B:

- AI-vs-AI scenario observation with off-ball movement, support, pressing and cover evidence.
- Human-controlled-player scenario with AI teammates/opponents continuing the same pipeline.
- Ball contact, pass, shot and possession presentation compared with authoritative Core events.
- Animation and camera evaluated as presentation layers; they cannot repair or conceal incorrect simulation.
- Performance profiled separately for Core, adapter, animation and rendering.

A visually plausible scene is not proof of football intelligence. A deterministic trace is not proof of good gameplay. Both behavioral review and runtime evidence are required.

## 6. Explicit exclusions

This gate does not require eight numeric difficulty presets, all tactical behaviors, completed Player DNA/OVR, production character topology, final kits, Season Card artwork, Career Mode, online play or release content. These workstreams continue in parallel.

Do not run UE 5.9 build, UBT/UHT, Editor, Play, packaged runtime or UE-specific tests while HOLD remains active. Do not modify the UE project/config/module as part of this preparation gate.

## 7. Current evidence ledger (2026-12-30)

| Area | Current evidence | Gate status |
|---|---|---|
| Portable Core compiler matrix | PR #264 post-merge workflow 52715592119: GCC, Clang and MSVC PASS | MET |
| Value-only snapshot | PresentationSnapshot.h/.cpp merged in #264 | PARTIAL — tests exist; expanded integration evidence pending |
| 22-player snapshot validation | 22-player, 11v11 validation in implementation | PARTIAL — scenario replay evidence pending |
| Coordinate mapping | No signed Core-to-UE axis/unit/origin contract recorded in this gate | NOT MET |
| Command tick/ownership/rejection contract | MatchPlayerCommand exists; UE adapter contract not yet verified | NOT MET |
| Fixed-step accumulator under render jitter/overload | Core fixed-step exists; UE-facing scheduler test evidence not recorded | NOT MET |
| Snapshot one-way boundary | Value-only copy and interpolation implemented | PARTIAL — add explicit no-writeback regression |
| Deterministic long scenario replay | Existing paired AI integration is a small scripted fixture | NOT MET |
| UE runtime | Deliberately not run | HOLD |

## 8. Exit decision

Gate A opens only when every mandatory row has evidence and Project Control explicitly records the decision. The intended sequence is to close portable Core/adapter contracts first, then conduct a minimal UE vertical slice. The target is the next few implementation cycles, not a calendar promise and not an automatic authorization.

No gameplay defaults, DifficultyProfile numeric values, Player DNA, OVR, physics or competitive-balance values are changed by this gate.
