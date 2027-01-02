# MatchRuntime Representative Workload and Allocation Attribution Plan v0.1

**Status:** engineering plan; no new performance claim or acceptance threshold.  
**Date:** 2026-12-31  
**Scope:** extend the existing diagnostic benchmark without changing simulation semantics or treating microbenchmark output as a whole-match performance result.

## 1. Verified baseline and limits

The current `MatchRuntimeBenchmark.cpp` constructs one deterministic 22-player state and 22 commands, warms up, and measures repeated one-substep calls. It separates allocation-counting passes from wall-clock timing passes and reports median and nearest-rank p95 timing. It also compares zero-substep call/setup allocations with one-substep allocations.

This is useful as a narrow diagnostic. It is not representative of a full match: it exercises one fixed state/command pattern, one substep per call, and one benchmark thread. Its global `operator new` shim counts scalar/array allocations on that benchmark thread; aligned allocations are excluded. The estimated difference between zero- and one-substep counts is not subsystem attribution and can be affected by sample variance or setup-path differences.

No per-subsystem allocation numbers, production workload profile, whole-match frame budget, or platform performance target is established by this plan.

## 2. Workload corpus requirements

Add deterministic, named workload fixtures. Every fixture must preserve the invariant of exactly 22 active players (11 per team) unless a separately approved test explicitly targets malformed-input rejection. Record fixture version/hash, state hash, command hash, seed, compiler, build mode and benchmark parameters with every result.

Initial fixture candidates (only implement scenarios supported by current MatchRuntime inputs; mark unsupported scenarios as deferred rather than simulating missing systems):

| Fixture ID | State/command characteristics | Purpose |
|---|---|---|
| MRW-01-neutral | Existing deterministic baseline, low event density | Regression anchor |
| MRW-02-dense-movement | All 22 players receive distinct legal movement commands | Player iteration and movement cost |
| MRW-03-close-proximity | Legal positions produce frequent near-player interactions where supported | Contact/collision hot path |
| MRW-04-ball-interaction | Ball trajectory and player positions exercise supported ball/player interactions | Ball update and event generation |
| MRW-05-high-event | Deterministic state chosen to produce a high but valid contact/event density | Event-buffer growth and output cost |
| MRW-06-zero-substep | Same input with zero elapsed time | Call/setup floor; not a gameplay scenario |
| MRW-07-substep-sweep | Same fixture at several elapsed-time values and configured substep caps | Cost scaling and cap behavior |

Do not label a fixture “press”, “counterattack”, “corner”, “penalty” or “full match” unless the underlying simulation contract actually represents that mechanic. Tactical intent labels belong in a higher-level integration benchmark, not in a fabricated MatchRuntime fixture.

## 2A. API feasibility review against current MatchRuntime (2026-12-31)

Reviewed the current `MatchRuntime.h`, `MatchRuntime.cpp`, `MatchRuntimeTests.cpp` and existing benchmark on `main`. The fixture names below are constrained by the actual public inputs and outputs:

| Candidate | API evidence | Decision |
|---|---|---|
| MRW-01-neutral | 22-player roster, 22 optional commands, fixed-step advance | Supported baseline |
| MRW-02-dense-movement | Per-player `MovementInput` commands for all 22 players | Supported; vary legal command vectors while retaining deterministic roster |
| MRW-03-close-proximity | Runtime builds player bodies for WorldStep, but current WorldStep contract does not implement player-player collision response | Defer as a collision workload; close spacing alone may be used only as a geometry-neutral roster-layout fixture and must not claim contact work |
| MRW-04-ball-interaction | Ball flight, ball-player contacts, possession updates and one optional `BallFootActionInput` per advance are represented | Supported as separate subfixtures; do not conflate a possession acquisition with a successful foot action |
| MRW-05-high-event | Result exposes contact, trajectory, possession, ball-action and goal-crossing outputs; caller-defined goals are supported | Supported only when fixture construction demonstrates the intended output cardinality; never assume high event density from its label |
| MRW-06-zero-substep | `elapsedSeconds=0` returns without fixed-step execution after validation/setup | Supported setup-floor diagnostic |
| MRW-07-substep-sweep | Accumulator, fixed-step duration and maximum substep cap are explicit API inputs | Supported; record requested elapsed time, executed substeps and retained accumulator |

Important constraints observed in source:
- Exactly 22 players and exactly 11 players per team are mandatory.
- Commands are optional per player, must reference known unique player IDs, and at most one ball action may be supplied per advance call.
- Commands remain constant for every fixed substep in one call; a ball action is consumed at most once during that call.
- Player-player collision, tactical AI, rules, and finite pitch boundaries are explicitly outside the current MatchRuntime slice.
- Goal crossings depend on configured goal geometry; they are events, not evidence of player-player or tactical mechanics.

This review is an API feasibility check, not a performance result. The next implementation must keep unsupported workload candidates deferred and add fixture-level correctness assertions before timing.

## 3. Measurement protocol

For each fixture:
1. Validate the input and record the exact player/command counts.
2. Warm up using a fixed documented count.
3. Run allocation instrumentation and timing as separate passes.
4. Use independent batches and report median, nearest-rank p95, max, sample count and raw per-batch values.
5. Record substeps executed, contact events, trajectory segments, and any other output cardinalities that the API exposes.
6. Verify a deterministic output checksum/hash so the benchmark cannot silently time an optimized-away or behaviorally different path.
7. Repeat in Release builds for GCC, Clang and MSVC; retain compiler and machine metadata. Cross-compiler values are not directly comparable unless machine and build conditions are controlled.

Never infer whole-match cost by multiplying a single-substep number without accounting for the actual fixed-step schedule, pauses, catch-up behavior, output consumption and orchestration overhead.

## 4. Allocation attribution: staged evidence, not false precision

**Stage A — global diagnostic:** retain the existing allocation shim, clearly label its coverage (scalar/array new on benchmark thread; aligned allocations excluded), and report total allocations/bytes per call for each fixture.

**Stage B — call-path attribution:** add scoped allocation counters only at stable subsystem boundaries where ownership is explicit. A subsystem counter must count allocations requested by that subsystem, including allocations made through its owned containers/allocator. Do not attribute an allocation merely to whichever function happened to be on the stack when global new ran.

**Stage C — allocator-backed attribution:** where practical, inject named allocators/resources into independently owned scratch/output buffers. Report allocator identity, allocation count, requested bytes, peak live bytes and retained capacity separately. Do not force allocator plumbing into public simulation APIs solely to obtain benchmark numbers.

**Stage D — production confirmation:** compare benchmark findings with representative end-to-end profiling from an actual match/session integration. Keep instrumentation overhead measured and documented. No Stage B/C result is accepted until paired with an uninstrumented timing run and an attribution-coverage statement.

A counter must never mutate simulation state or alter allocation strategy. Allocation tracking must remain disabled in timing passes.

## 5. Correctness and regression safeguards

- Re-run deterministic replay/output equivalence for each fixture before comparing performance.
- Assert exactly 22 unique player IDs, 11 per team, and valid command ownership.
- Verify substep cap behavior and event/output cardinality bounds.
- Keep malformed-input tests separate from valid performance fixtures.
- Do not add hard CI thresholds until stable runners, repeated baseline distributions and an agreed regression policy exist.
- Treat any optimization as a separate change with before/after fixture results and correctness evidence.

## 6. Acceptance gates

- **W0 — fixture validity:** fixture metadata, deterministic hashes and input invariants reviewed.
- **W1 — workload breadth:** at least the supported movement, ball-interaction, event-density and substep-sweep fixtures exist; unsupported scenarios are explicitly deferred.
- **W2 — measurement quality:** raw batch data, median/p95 method, output cardinalities and machine/compiler metadata are emitted.
- **W3 — attribution validity:** subsystem ownership and instrumentation coverage are reviewed; no stack-based guesswork is presented as attribution.
- **W4 — integration correlation:** representative session profiling is compared against the diagnostic corpus.
- **W5 — performance gate:** thresholds are approved only after repeatability and target-platform budgets are established.

Current status: existing one-fixture diagnostic is a baseline only. W0-W5 are not passed by this document. No gameplay or simulation behavior is changed.
