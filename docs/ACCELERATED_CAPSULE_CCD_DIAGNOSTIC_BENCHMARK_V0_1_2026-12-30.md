# Accelerated Capsule CCD Diagnostic Benchmark — v0.1

## Scope

Adds a deterministic diagnostic workload for `sweepAcceleratedSphereAgainstTranslatingCapsule` to the existing layered benchmark. Each operation executes 22 accelerated sphere-vs-translating-capsule queries: one near-lane impact and 21 separated lanes.

## Measurements

The existing five-sample median harness reports:
- scalar/array allocations per call;
- bytes allocated per call;
- nanoseconds per call;
- a result checksum to keep query work observable.

The workload is warmed before measurement and uses the same deterministic geometry every sample. The benchmark is not a performance gate.

## What this measures

This exercises the accelerated constant-acceleration sphere vs linearly translating capsule API, including its piecewise closest-point/quartic root-isolation path and a mixture of contact/miss cases.

## What this does not measure

- Whole-match or WorldStep collision-heavy performance.
- Player-player collision scheduling or animated/rotating capsules.
- Formal numerical correctness, false-negative rate or robustness proof.
- Aligned allocations (the existing global new counter does not count them).
- Per-call stack attribution or per-root-solver allocation attribution.
- A performance improvement versus a prior baseline; no before/after baseline is claimed.

## Interpretation

Treat the output as a reproducible diagnostic baseline for later profiling. Compare builds on the same compiler, machine, optimization flags and workload revision. Record multiple runs and distributions before making optimization claims. Any optimization must preserve existing CCD regression behavior and exact-head GCC/Clang/MSVC CI.
