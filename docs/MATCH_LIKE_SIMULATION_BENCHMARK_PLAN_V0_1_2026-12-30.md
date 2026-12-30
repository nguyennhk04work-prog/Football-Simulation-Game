# Match-like Simulation Benchmark Plan v0.1

Date: 2026-12-30

## Objective

Extend isolated WorldStep/BallPossession/CCD microbenchmarks toward reproducible match-like workloads without presenting synthetic results as whole-game performance.

## Workload matrix

- Free movement: 22 actors, varied headings/speeds, fixed-step updates.
- Dense movement: clustered actors, crossing paths, varied acceleration and braking.
- Contact: repeated player-player capsule overlap and resolution with changing geometry.
- Ball interaction: free flight, rolling, bounce, player contact, possession acquisition/release.
- CCD: sparse and dense moving capsules with mixed heights and changing sweep directions.
- Mixed match slice: 22 actors + ball + bounded contact/CCD events, deterministic scripted input.

Each workload declares entity count, active contacts, substeps, fixed dt, warm-up count, measured iterations, compiler/build flags and seed. Do not silently change workload geometry between baseline and candidate.

## Measurement protocol

Measure allocations/call, bytes/call, median and p95 ns/step, throughput, and deterministic output checksum. Separate cold-start from warmed steady-state. Keep allocator counter limitations explicit, including aligned allocation coverage. Use repeated samples and report variance; do not compare unlike CI hosts.

## Correctness gates

Paired baseline/candidate runs must use identical inputs and produce matching authoritative state checksums within the contract's exact/tolerance policy. Include geometry-changing regression cases. Any optimization that changes contact ordering, collision outcome or deterministic replay requires separate review.

## Reporting

Publish raw workload parameters and per-sample values with compiler, CPU/runner, commit SHA and workflow ID. A zero-contact or zero-checksum workload is not a valid dense-contact benchmark. A zero-allocation claim is scoped only to measured allocation operators and warmed path.

## Non-goals

No target FPS promise, whole-match performance claim, or gameplay behavior change from benchmark work alone.