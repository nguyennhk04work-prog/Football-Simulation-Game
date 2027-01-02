# Unreal Engine Test Readiness — Cross-Workstream Gate

Date: 2027-01-02  
Cycle: 45  
Status: **READINESS SPECIFICATION — NOT ENGINE IMPLEMENTATION / NOT UE TESTED**  
Target requested by Project Owner: prepare the complete project for an eventual Unreal Engine test pass.  
Current invariant: **UE 5.9 remains HOLD**. This document does not unlock the engine, select a final engine, or authorize an Unreal-specific implementation.

## 1. Executive finding

The repository currently exposes an engine-independent C++20 simulation library through CMake. The inspected README describes the CMake build/test path and explicitly says the current physics slices are primitives, not a world collision manager, Unreal project, or complete gameplay. The inspected `CMakeLists.txt` builds `football_sim_core` and portable CTest executables. The existing `EngineAdapterContract` is a portable contract: coordinate/velocity/heading conversion, tick-bound command-envelope validation, and a fixed-step frame planner. It contains no Unreal headers, UObject lifecycle, UBT module, Blueprint-facing API, UWorld tick integration, or Unreal Automation/Functional Test target. The envelope validator only checks an externally supplied expected tick; `MatchState` has no authoritative integer tick counter or command queue. `advanceMatch` accepts one command vector per call and applies that vector to every fixed substep executed by that call, so it cannot by itself represent a different command set for each catch-up tick.

Therefore **the project is not yet Unreal-test-ready**. Passing GCC/Clang/MSVC CMake CI is necessary portable evidence, not proof that UnrealBuildTool can compile the code or that the simulation can safely run in a UE world.

The immediate work is to close portable contracts and evidence gaps first. Only after the Owner's UE HOLD is explicitly resumed may a UE module/plugin and engine test project be created and run.

## 2. Required integration shape and ownership

The target architecture must preserve the following ownership boundaries:

1. **Simulation Core owns authoritative football state.** Player/ball state, match time, fixed-step advancement, possession/contact/goal events and legal command execution remain in the portable Core.
2. **Unreal owns presentation and host lifecycle.** Actors/components, meshes, animation, camera, audio, UI, input-device collection and world lifecycle are host concerns. They may submit commands and render snapshots; they must not mutate Core state directly.
3. **One-way state publication.** The host submits tick-addressed commands; Core validates/advances; the host consumes an immutable result/snapshot and presents it. No physics feedback loop may silently become a second authoritative simulation.
4. **Stable identity.** Unreal Actor pointers, UObject addresses, array order and transient network IDs must not become canonical player/entity IDs.
5. **Explicit conversion.** Units, basis/orientation, origin, handedness, angular units, velocity units and timestamp/tick mapping must be explicit and round-trip tested. The existing identity-axis metre-to-centimetre contract is only an initial convention, not a complete pitch/world transform.
6. **No implicit feature completion.** The current MatchRuntime contract explicitly excludes player-player collision, tactical AI, rules and finite pitch boundaries. Unreal collision must not be used to imply those are implemented in Core.
7. **Host boundary errors are explicit.** Unknown enum/capability, missing/null/unknown/zero, invalid IDs, stale ticks, overflow, unsupported platform behavior and failed persistence must remain distinguishable. No silent coercion.
8. **Threading is explicit.** Core mutation is serialized on one authoritative simulation execution context unless a future concurrency design is reviewed. UObject access remains on permitted Unreal threads. No background task may mutate live match state.
9. **Replayability.** Every engine test records build/configuration, fixture version/hash, command stream, fixed-step configuration, seed where applicable, expected outputs and first divergence.

## 3. Nine-workstream Unreal readiness matrix

| Stream | What must be testable in Unreal | Portable prerequisite / current gap | Readiness |
|---|---|---|---|
| 01 AI & Difficulty | 22-agent observation/decision loop; AI command handoff; human-vs-AI ownership; trace capture and replay; explainable first divergence | Need simulator-originated paired traces and independent football-domain adjudication. Record validator alone does not prove AI quality. Do not invent OVR/DDA/difficulty constants. | BLOCKED |
| 02 Simulation Core & Performance | Fixed-step host driver; stable 11v11 identity; player/ball snapshot presentation; event delivery; replay determinism; packaged-build profiling | Portable per-tick driver #368 and frame scheduler #370 now exist and are tested; host supplies a distinct command batch for each planned tick. Host input/command-queue population, UE lifecycle/scheduling and actor presentation remain unimplemented; no player-player collision, finite pitch boundaries, tactical AI, full rules or full-match orchestration. | PARTIAL / BLOCKED |
| 03 Character Visual Production | Import and render approved skeletal mesh; skeleton/retarget compatibility; skin weights; animation pose/deformation; LOD/material and packaged asset checks | Need approved art direction, connected topology, anatomy/rig references and accepted source assets. Validator-only topology evidence is not production character readiness. | BLOCKED |
| 04 Season Card Design | Import/render the actual card outputs in UI; verify layout, crop, text, badges, clipping, DPI/resolution and asset packaging | Need 72/72 real PNGs, manifest/provenance, rights and blind independent visual review. Validator fixtures are not render evidence. | BLOCKED |
| 05 Project Integration | UBT build, module load, Core↔host conversion, command/tick scheduling, event/snapshot parity, Automation tests, PIE and packaged smoke test | Portable adapter/tick/snapshot/frame contracts are represented by #358/#368/#369/#370; no UE module/Build.cs/Blueprint bridge/Automation target. Gate B still lacks a second supported adapter and machine-readable parity evidence. | BLOCKED — CRITICAL PATH |
| 06 Tactical System Design | Team policy emits legal multi-actor commands; opponent-response scenarios; only commanded actors move; trace/replay | Existing multi-actor runtime scenario is not proof of coordinated team policy or calibrated role/spacing. Need deterministic successful and adversarial fixtures. | BLOCKED |
| 07 Game Experience & Player Controls | Settings UI, pause/resume, replay, profile/global scope, save/load/recovery UX and packaged persistence behavior | SettingsRegistry is in-memory. Durable atomic storage/recovery is not implemented; P0 policy must be translated into code and failure-injection tests. | BLOCKED |
| 08 Artwork Discovery & Player Card Automation | Rights-cleared image ingestion; identity/crop candidate evaluation; asset metadata import; deterministic output and abstention review | Need a verifiable real-player benchmark, rights/provenance and two independent reviewer judgments. Hash/decode validation alone is insufficient. | BLOCKED |
| 09 Input Control & Accessibility | Unreal device/session input maps to semantic Core actions; context changes, remapping, conflict reporting, accessibility and command ownership | Current API validates semantic bindings but does not integrate Unreal Enhanced Input/device/session lifecycle; direction sequences remain unsupported and gesture timing is not specified. | BLOCKED |

### Workstream exit evidence

Each stream must supply both portable CI evidence and the relevant engine-side evidence. A green CMake test cannot substitute for a PIE/Automation test; a PIE screenshot cannot substitute for deterministic Core assertions.

- **01:** source trace → deterministic AI command → MatchRuntime acceptance → replayed equivalent result; independent domain review.
- **02:** same fixture and command stream produce equivalent Core state/events across host frame-rate patterns; bounded catch-up and no lost/duplicated ticks; explicit unsupported-physics tests.
- **03:** approved source mesh → import → skeleton/skin validation → representative animation deformation → packaged asset smoke.
- **04:** 72 accepted card assets → manifest/hash verification → widget render matrix → blind review.
- **05:** UBT compile/load → adapter contract tests → command/snapshot parity → PIE → packaged smoke; machine-readable Gate B report.
- **06:** deterministic team-policy trace → legal commands → opponent response → replay and invariant checks.
- **07:** settings stage/apply/cancel → durable save/load → interrupted-write recovery → scope isolation → UI feedback; platform durability claims only when proven.
- **08:** rights/provenance gate → real image evaluator → candidate/abstention output → dual review and adjudication.
- **09:** physical device event → semantic action/context → command envelope → correct player/tick; conflict/remap/accessibility and unsupported gesture cases.

## 4. Integration deliverables required before UE test execution

### 4.1 Portable contract and CI (must be completed first)

- Complete the supported-adapter inventory. Name each adapter and its exact capability set; do not call a contract a supported adapter unless executable.
- Add canonical fixtures with explicit schema/version and fixture hashes.
- Test stable IDs, coordinate basis/units/origin, heading/angular units, velocity conversion, command owner, target tick, event ordering, snapshot serialization and error propagation.
- Use `MatchRuntimeFrameDriver` (#370) with `MatchRuntimeTickDriver` (#368) to enforce a separate command batch for each planned fixed tick; test catch-up frames, retained overload backlog and partial-frame failure/retry. The host still owns input collection and queue population.
- Add negative fixtures for duplicate/zero IDs, unknown enum, invalid numeric range, stale/future tick, unsupported capability, malformed/missing/null/unknown fields and overflow.
- Ensure the exact-head PR workflow runs for all changed C++ and test paths. PR #358 previously had a missing exact-head C++ PR-event; current live refresh still returns no PR-event run. Push-event success must not be substituted.
- Publish a machine-readable Gate B report with per-check status, fixture count, test count, exact commit SHA, workflow/run/job IDs and explicit `NOT_RUN` values.
- Do not mark Gate B accepted until the required adapter parity exists. A second adapter must be real and supported, not a mock wrapper that duplicates the same implementation.

### 4.2 Unreal host module (only after UE HOLD is resumed)

Create a dedicated host integration module/plugin, isolated from the portable Core. Before implementation, settle and test:

- UBT module structure and exact UE version/toolchain/target platforms.
- C++ standard and compiler flags compatibility.
- Exception policy: the Core uses standard C++ error paths; determine whether the module enables exceptions or translates failures at a well-defined boundary. Do not let C++ exceptions escape into Unreal callbacks/Blueprint.
- STL/UE type conversion policy; no STL containers or `std::variant` cross reflected/UObject/Blueprint boundaries.
- Ownership/lifetime rules for Core state, host snapshots and command buffers.
- Use `MatchRuntimeFrameDriver` (#370) to plan fixed-step catch-up against Unreal frame delta and retain overload backlog; define pause/time dilation/world teardown and engine lifecycle integration.
- Per-tick command queue/consumption semantics: integer tick identity, duplicate/stale/future command policy, one command set per authoritative tick, and explicit behavior when a frame contains multiple catch-up steps. Portable #368 owns monotonic tick identity and one-step execution; #369 carries tick identity into engine-neutral presentation snapshots; #370 owns fixed-step frame accumulation/planning and invokes the tick driver once per planned step. Unreal host still must collect/select/populate a distinct command batch for every catch-up step.
- Coordinate transform and pitch/world origin mapping, including axis orientation; do not assume identity orientation from the current unit conversion helper.
- Thread and task-graph policy.
- Logging/telemetry and deterministic trace capture.
- Clean shutdown, world reload, PIE restart and multiple-world isolation.

### 4.3 Unreal test layers (only after UE HOLD is resumed)

1. **UBT compile gate:** build the host module for the approved editor/game target and platform matrix.
2. **Unreal Automation unit tests:** conversion, identity, command validation, tick planner, serialization and failure mapping.
3. **Functional/PIE tests:** spawn a fixed 22-player fixture and ball; feed deterministic command traces; assert snapshots/events and teardown/restart behavior. Fixture data must be approved and must not fabricate player facts.
4. **Cross-host parity:** replay the same canonical trace through portable harness and Unreal host; compare stable IDs, ticks, numeric outputs within an explicitly justified tolerance, event ordering and error codes.
5. **Presentation tests:** actor transforms, animation driving, camera/UI and card rendering must consume Core outputs without feeding presentation physics back into authoritative state.
6. **Packaged smoke:** build and run the actual target package; editor-only success is insufficient.
7. **Performance/profiling:** capture build configuration, hardware, frame-time distributions, simulation time, allocations and workload identity. No invented budgets; thresholds require evidence and approval under the standing delegation.
8. **Failure/recovery:** invalid data, asset load failure, world teardown, pause/resume, save interruption and unsupported host capability must fail safely and observably.

## 5. Current implementation facts and non-claims

- The inspected root `CMakeLists.txt` builds a C++20 portable library and standalone CTest executables.
- The inspected `EngineAdapterContract` contains coordinate/velocity/heading helpers, tick-bound command-envelope validation and a pure fixed-step frame planner. The envelope check receives expectedTick from its caller; MatchState itself has no integer tick identity, and MatchRuntime applies one supplied command vector to every substep in a call.
- Child PR #368 adds `MatchRuntimeTickDriver`, which owns a monotonic tick counter and invokes MatchRuntime for exactly one fixed step with one validated batch. PR #369 propagates that tick into engine-neutral presentation snapshots. PR #370 composes the fixed-step frame planner with the tick driver, retains overload backlog and preserves uncommitted time after a partial-frame failure. Host input collection and command queue population remain host responsibilities.
- `MatchRuntime` accepts a validated 11-v-11 state and command vector, and returns state plus contact/trajectory/possession/ball-action/goal events. Its documented feature exclusions remain exclusions.
- The README explicitly describes the current physics as primitives and says they are not a world collision manager, Unreal project or complete gameplay.
- Current exact-head PR #349 C++ and Artwork workflows pass; this is portable benchmark/formatting evidence only.
- Current exact-head PR #358 has **no `pull_request` workflow run returned**. Its source changes do not establish UBT or UE behavior.
- Child PR #368 exact head `cc839c279e82ac89c6c1ac85499c10ac502dad34` passes C++ Simulation Core PR run `53238385483` on GCC/Clang/MSVC (40/40 CTest on each) and Artwork Validation run `53238385489`. This is portable CI only, not UBT/UE evidence.
- No Unreal test, UBT build, PIE session, packaged build, Unreal Automation test, or UE performance capture was run or is claimed in this cycle.

## 6. Sequenced execution plan

### Phase A — close portable blockers while UE remains HOLD
1. Stream 05: close Gate B portable adapter inventory, executable fixtures, negative cases, CI trigger reliability and machine-readable report; PR #358 exact-head CI gap remains unresolved.
2. Stream 02: portable per-tick driver #368 and frame accumulator/scheduler #370 are implemented/tested; next implement/verify host command-queue population/selection and catch-up replay contract without importing Unreal dependencies. Add full output-derived replay workloads only where the corresponding simulation features exist.
3. Stream 01 + 06: produce simulator-originated deterministic AI/tactical traces and independent domain review; preserve legal-command boundary.
4. Stream 07 + 09: implement/test portable persistence and semantic input contracts; no guessed device timing or platform durability.
5. Stream 03 + 04 + 08: obtain approved, rights-cleared source assets/references and complete real asset/render evidence.

### Phase B — unlock and implement Unreal integration
1. Obtain explicit Owner action to resume UE 5.9 HOLD and record the exact approved engine/toolchain/target.
2. Implement the UE host module and type/lifetime/thread/error boundaries.
3. Add Automation, Functional/PIE, cross-host parity and packaged smoke tests.
4. Run the full nine-workstream matrix and publish raw logs/artifact links.
5. Keep any failed/unknown check visible; do not promote a workstream based on a green subset.

## 7. Readiness gate

The project may be labelled **READY FOR UE TEST EXECUTION** only when all are true:

- UE HOLD explicitly resumed and target/toolchain identified.
- Gate B accepted with executable portable fixtures and exact-head CI.
- UBT module compiles for the approved target.
- Core/host ownership, tick, coordinate, threading, exception and lifecycle contracts are tested.
- Every workstream has a concrete test fixture and acceptance oracle; blocked content/rights/rig/policy inputs are clearly separated from code readiness.
- Automation + PIE/Functional + cross-host parity + packaged smoke tests run on exact commit.
- No unresolved P0 safety, determinism, data-integrity or authority-boundary defect.
- Independent review and project acceptance evidence are recorded.

Until then the status is **NOT READY — PREPARATION IN PROGRESS**. UE 5.9 remains HOLD.

## 8. Cycle 47–48 portable integration update

Date: 2027-01-02. Status remains **NOT READY — PREPARATION IN PROGRESS**; UE 5.9 HOLD unchanged.

- PR #369 adds an engine-neutral presentation snapshot that carries the exact fixed-step tick identity supplied by MatchRuntimeTickDriver. Its exact-head C++ Simulation Core run 53239885914 and Artwork Validation run 53239885881 both pass; GCC/Clang/MSVC passed on the same head.
- PR #370 adds MatchRuntimeFrameDriver, composing planFixedStepFrame with MatchRuntimeTickDriver. The host supplies one independently prepared command batch for each planned tick. Overload backlog is retained; after a partial-frame failure, completed ticks stay committed and only unprocessed tick time remains for retry.
- Exact-head #370 C++ Simulation Core run 53240676807 passes GCC, Clang and MSVC; each CTest suite is 42/42 and match_runtime_frame_driver_tests passed as test 30/42 on all three. Artwork Validation run 53240676806 passes.
- #370 is a portable scheduling contract, not an Unreal host module. Host command queue population, device input collection, actor lifecycle/presentation, UBT module, Automation/Functional/PIE and packaged smoke remain unimplemented/unrun.
- #358 Gate B remains NOT ACCEPTED; no second supported adapter or machine-readable cross-adapter parity report exists. The #358 exact-head PR-event C++ workflow remains NOT RUN.
- No UBT, Unreal Automation, PIE, packaged build or Unreal runtime test was run. UE 5.9 remains HOLD; no progress percentage is increased.
## 8. Cycle 46 implementation update

Date: 2027-01-02. Status remains **NOT READY — PREPARATION IN PROGRESS**; UE 5.9 HOLD unchanged.

- Implemented portable `MatchRuntimeTickDriver` in child PR #368 based on #358. It enforces monotonic tick identity, one validated command batch per call, exactly one MatchRuntime fixed step and commit-after-success semantics.
- Added tests for different command batches on consecutive ticks, stale/future ticks, duplicate command IDs, duplicate player commands, zero identity, initial non-boundary backlog and tick overflow.
- Exact-head #368 C++ Simulation Core run `53238385483` SUCCESS: GCC `164867652575`, Clang `164867652585`, MSVC `164867652308`; 40/40 CTest passed on each compiler. New test `match_runtime_tick_driver_tests` passed on all three. Artwork Validation run `53238385489` SUCCESS.
- PR #368 is OPEN, DRAFT, UNMERGED, with no independent review. It is a child of #358; it does not close Gate B or retroactively verify #358.
- Remaining immediate integration tasks: portable host frame accumulator/command queue contract, snapshot-to-engine transform parity fixture, UBT host module after explicit UE HOLD release, Automation/PIE and packaged smoke.
- No UBT, Unreal Automation, PIE, packaged build or Unreal runtime test was run. No progress percentage is increased.

## 8. Cycle 45 audit snapshot

Live GitHub refresh at cycle start covered all 21 open PRs (#342–#366, excluding unused numbers), their exact head/base refs, changed-file counts, PR-event workflow runs, review submissions and inline review threads. All 21 remained OPEN/UNMERGED with zero submitted reviews and zero inline review threads. The four open acceptance issues were #351–#354.

Current blockers most directly affecting UE test readiness:
- #342 Input: exact-head PR C++ CI NOT RUN.
- #346 AI: exact-head PR CI NOT RUN.
- #348 Character: exact-head PR CI NOT RUN.
- #358 Integration: exact-head PR C++ CI NOT RUN; Gate B parity incomplete.
- #355 Tactical: exact-head C++ and Artwork CI SUCCESS, but scenario coverage is not a coordinated team policy.
- #343 Persistence policy: Artwork CI SUCCESS; no durable storage implementation.
- #349 Simulation workload: exact-head C++ and Artwork CI SUCCESS, but not full-match/UE evidence.
- #356 Season Card validator: Acceptance Utilities and Artwork CI SUCCESS, but not the 72 real render set.
- #357 Artwork verifier: Artwork CI SUCCESS, but no rights-cleared real-player benchmark.

No workstream completion percentage is increased by this readiness specification.
