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

## 7. Current evidence ledger (2026-12-30; refreshed after PRs #267–#270)

| ID | Current evidence | Gate status |
|---|---|---|
| IR-01 | PR #268 exact-head C++ workflow 52718658671: GCC, Clang and MSVC PASS. Post-merge C++ workflow 52719429876: all three compiler jobs PASS. | MET |
| IR-02 | PR #267 adds a deterministic 22-player + ball replay of 600 fixed ticks / 10 simulation seconds, with all 22 player commands and periodic snapshots. PR #278 strengthens this with a moving-ball/player-contact path, authoritative contact and trajectory counts, ten periodic snapshots and repeated final-state checksum. Both scenarios are replayed twice. | MET |
| IR-03 | PR #264 snapshot copies/sorts by stable player ID; PR #267 strengthens checks that player order/poses, clock, ball and possession in source MatchState remain unchanged. | MET |
| IR-04 | Snapshot tests reject duplicate player IDs, ball/player identity collision, non-finite player/ball transforms and a possession owner outside the roster; roster/team-count and ball validation remain enforced. | MET |
| IR-05 | Project Owner approved the coordinate convention on 2026-12-30: Core metres; +X pitch length, +Y pitch width, +Z up; identity mapping to Unreal X/Y/Z; 100 cm per Core metre; pitch-centred recommended origin with caller-supplied offset; provisional same-sign yaw. Portable round-trip tests exist. | MET — owner decision/design-contract level; UE-side behavior remains unverified in Gate B |
| IR-06 | PR #267 adds TickBoundPlayerCommand with command ID, target tick, player ID, Human/AI owner and explicit validation statuses; tests cover accepted owners, mismatched identity and wrong tick. | MET — transport contract only; actual UE queue/acknowledgement remains Gate B |
| IR-07 | PR #267 adds a pure fixed-step frame planner with variable render delta, bounded catch-up, retained backlog and invalid-input checks. It never advances MatchRuntime or changes fixed dt. | MET |
| IR-08 | PR #270 adds direct regression coverage that interpolation leaves both source snapshots unchanged and that mutating the returned value cannot write back. Exact-head C++ workflow 52719623331: GCC, Clang and MSVC PASS; artwork validation 52719623474 PASS. | MET |
| IR-09 | PR #267 and #278 replay 10-second 22-player scenarios and compare authoritative state checksums; #278 includes moving-ball contact and trajectory evidence. PR #268 adds a deterministic 22-agent pipeline scenario with 462 observer-target belief relationships and one command per actor; #273 adds 60 ticks of scan cadence, FOV/occlusion and stale-belief execution. | MET — scenario evidence, not a full match or intelligence acceptance |
| IR-10 | The gate architecture, pure frame planner and command envelope keep FootballSimCore as the only simulation authority; no UE-side simulation code has been introduced. | MET at design/portable-contract level; no-double-simulation must still be verified in Gate B |
| UE runtime | Deliberately not run. | HOLD |

Additional workstream evidence:
- PR #267 merged at `eb5143aa1b5a1a6d22ffe613a7664ad11b0e2a3a`. Exact-head C++ matrix passed. The first post-merge MSVC attempt hit a transient vcpkg `z-applocal` file-lock error; rerun completed PASS. Post-merge artwork validation passed.
- PR #268 merged at `e689bf0281db86e010ee3289e5ebb84bfba3a310`. Exact-head GCC/Clang/MSVC and artwork validation passed; post-merge GCC/Clang/MSVC and artwork validation passed.
- PR #269 merged at `81e3a0c741aece1fa273abdee166bde80e3c3050`. Adds a 72-slot editable SVG scale-preview board (18 family-edition candidates × four display sizes), with monochrome outer-silhouette-only previews. All slots remain NOT_REVIEWED; the preview is not rasterized device evidence or visual acceptance.
- PR #270 merged at `36002af4a293cf353163ca064f93f73aa059b47b`. Adds explicit interpolation no-writeback regression; exact-head and post-merge compiler matrices passed.
- PR #275 merged at `357dde95645190606c849dc486b7e0f2ca7cd70c`; strengthens invalid command-envelope rejection and verifies 5 seconds of jittered render deltas conserve 40 fixed ticks plus backlog. Exact-head and post-merge GCC/Clang/MSVC passed.
- PR #278 merged at `3dae03ae1e8a04b4f04e38841a643365d7a2587f`; adds 10-second moving-ball contact replay. Exact-head GCC/Clang/MSVC passed; post-merge C++ workflow `52723154559` GCC, Clang and MSVC all PASS. Post-merge artwork validation `52723154566` PASS.
- PR #279 merged at `76c4768ae79fc188ddd2f25cf2ca8902ef64aa2c`; corrects the monochrome preview to a high-contrast solid silhouette and adds regression assertions. Exact-head and post-merge artwork validation passed.
- PR #289 remains open as a proposal for Core-to-UE axes, metre/centimetre scale, origin and yaw sign. It does not constitute owner approval; IR-05 remains PARTIAL until signed.
- PR #271 merged at `7c0bb22699c86e571d44294da18812bdc550072f`; corrected exact head `7e49fb7f4720a3ddba48ea7a7b0a9f421bdeee65`; artwork CI run `52720648183` PASS. It adds a connected facial surface-relief study, not production topology and not Gate A evidence.

The project owner approved the provisional coordinate convention in PR #289 on 2026-12-30. Gate A IR-05 is therefore MET at the owner-decision/design-contract level. Gate A overall remains CLOSED until Project Control reviews the complete evidence set; this approval alone does not authorize UE execution. UE 5.9 remains HOLD. If the owner separately resumes UE work, Gate B begins with the narrow coordinate-verification experiment and must validate actual Unreal basis/yaw behavior before gameplay integration.

## 8. Exit decision

Gate A opens only when every mandatory row has evidence and Project Control explicitly records the decision. The intended sequence is to close portable Core/adapter contracts first, then conduct a minimal UE vertical slice. The target is the next few implementation cycles, not a calendar promise and not an automatic authorization.

No gameplay defaults, DifficultyProfile numeric values, Player DNA, OVR, physics or competitive-balance values are changed by this gate.


## 9. Owner approval addendum (2026-12-30)

The project owner explicitly approved the Core-to-Unreal coordinate convention recorded in PR #289. IR-05 is MET at the owner-decision/design-contract level. The same-sign yaw mapping remains provisional until observed in Unreal. Gate B is NOT_RUN. UE 5.9 remains HOLD; this approval does not authorize build, UBT/UHT, Editor, Play, packaged runtime, UE-specific tests, or modifications to Unreal project/source/config files. A separate explicit owner instruction is required to resume UE work.
