# DOC-132 — MatchRuntime scoped allocation attribution plan

**Status:** Design proposal; implementation and measurement are NOT_STARTED.  
**Scope:** Simulation Core & Performance.  
**Related evidence:** PR #339 benchmark instrumentation; PR #347/#349 workload corpus.

## 1. Purpose

The existing workload corpus measures elapsed time and deterministic output/event checksums for three fixed 22-player scenarios. It explicitly does not attribute allocations. This document defines a measurement approach that can identify allocation count, requested bytes, peak outstanding bytes and call-site ownership without turning the current microbenchmark into an unsupported performance claim.

The first objective is attribution, not optimization. No runtime behavior, public API, allocator policy or gameplay configuration is changed by this proposal.

## 2. Known allocation boundaries from current source

The current `advanceMatch` implementation has several explicit dynamic-container boundaries:

- `result.state = initialState` copies the player vector into the returned state.
- `commandByPlayer` reserves and stores a sorted copy of the caller's commands.
- Per-call scratch vectors `proposedMotion`, `worldPlayers` and `controlPlayers` reserve for the roster.
- `worldInput.players`, `world.players` and `world.ballTrajectory` reserve/reuse storage across fixed substeps within one call.
- Result event vectors (`contactEvents`, `ballTrajectory`, `possessionEvents`, `ballActionEvents`, `goalCrossings`) may grow as events are appended.
- Other called subsystems may allocate internally; these must be discovered from allocation call stacks rather than assumed from this top-level inventory.

This inventory is not an allocation count. Capacity reservation does not prove zero allocations, and source inspection cannot quantify allocator traffic.

## 3. Measurement contract

For each scenario and each measured `advanceMatch` invocation, report separately:

1. allocation calls;
2. deallocation calls;
3. requested allocation bytes;
4. requested deallocation bytes;
5. peak outstanding requested bytes during the invocation;
6. allocation call-site / stack attribution, where the platform tool supports it;
7. scenario checksum and event cardinalities;
8. elapsed time measured in a separate timing pass.

Do not conflate requested bytes with committed/physical heap size. Do not infer retained capacity from outstanding bytes without allocator-aware evidence. Report whether the measurement includes the returned result's lifetime.

## 4. Isolation and protocol

- Keep the existing neutral, one-player-commanded and all-22-player-commanded fixtures unchanged as the first comparable corpus.
- Add a separate representative workload only after its state, commands, event expectations and deterministic replay are specified and reviewed.
- Build fixtures, command vectors and configuration before the measured region.
- Run warm-up separately. Reset counters immediately before one measured invocation; collect counters immediately after it.
- Keep the returned `MatchAdvanceResult` alive until after the post-call snapshot so its owned vectors are consistently included. Add a second explicitly named measurement only if destruction/retained-result cost needs to be isolated.
- Do not include console output, sorting, checksum aggregation, fixture construction or test harness bookkeeping in the allocation window.
- Repeat enough invocations to report distributions; do not aggregate away per-call outliers.
- Keep timing and allocation-attribution passes separate because stack capture and counter updates perturb timing.
- Validate that instrumentation does not change deterministic checksums or event cardinalities.
- Run the exact same compiler, build mode, runner and workload when comparing before/after observations.

## 5. Instrumentation options and decision gates

### Option A — Platform-native heap profilers (preferred for first call-site discovery)

Use platform-native tools on controlled profiling runs: Windows ETW/Windows Performance Recorder heap tracing; Linux heaptrack or an equivalent allocator-aware profiler. Record tool version, OS, compiler, build flags, sampling/trace mode and capture configuration.

Advantages: call stacks and allocator behavior are available without adding a custom allocator to the public runtime API. Limitations: tools differ by platform; sampling and tracing overhead vary; results are not directly comparable across OSes.

### Option B — Benchmark-only allocation counter

A benchmark-only executable may interpose the global allocation functions to count calls and requested bytes. Before implementation, prove coverage for scalar/array, aligned, sized-delete and nothrow forms on GCC, Clang and MSVC, including matching deallocation behavior and recursion-safe counter bookkeeping.

This option is NOT approved merely by implementing `operator new` and `operator delete` scalar overloads. If complete cross-toolchain coverage cannot be demonstrated, publish the counter as partial/incomplete or do not use it.

### Option C — Allocator injection / PMR conversion

Do not introduce allocator injection or convert public runtime containers to PMR as a measurement shortcut. This changes API and ownership semantics, may alter allocation patterns, and needs a separate design review with compatibility and deterministic-behavior tests.

## 6. Required validation before accepting attribution

- Counter self-tests for each supported allocation/deallocation overload and aligned allocation path.
- Zero-leak / balanced-lifetime checks for the measured harness, with clear treatment of process/runtime allocations outside the invocation window.
- Instrumented vs uninstrumented deterministic checksum parity for every scenario.
- A negative control proving allocations made during fixture setup or output formatting are excluded from the invocation window.
- A known-allocation fixture proving the counter records the expected call count and requested byte total.
- Cross-compiler exact-head CI on GCC, Clang and MSVC for any committed portable instrumentation.
- At least one independent profiler capture with saved configuration and raw artifact before calling any hotspot identified.

## 7. Non-goals and guardrails

- No allocation optimization is proposed here.
- No performance target, frame-rate estimate or full-match performance claim is introduced.
- The current all-22-commanded fixture is not dense collision, full football simulation or a representative match by itself.
- Do not compare raw allocation timings across different hosted runners or toolchains.
- Do not treat the absence of allocations in one scenario as proof that all runtime paths are allocation-free.
- Do not use instrumentation results to justify gameplay behavior changes.

## 8. Exit criteria

This design is ready to move into an implementation PR only when the chosen instrumentation option has a bounded scope, supported overload/tool coverage is explicit, and the measured lifetime contract is implemented in tests. Allocation hotspots may be named only after reproducible call-site evidence is attached. Optimization requires a separate change with before/after correctness and same-environment measurements.

## 9. Current disposition

**NOT_IMPLEMENTED / NOT_MEASURED / NO_HOTSPOT_CLAIM.** This document is a methodology proposal, not evidence that allocations have been counted or attributed.
