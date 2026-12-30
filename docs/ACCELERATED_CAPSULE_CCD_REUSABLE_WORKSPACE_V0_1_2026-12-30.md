# Reusable Accelerated Capsule CCD Workspace — v0.1

## Motivation

The first 22-query accelerated capsule CCD diagnostic run on Ubuntu/GCC Release CI reported 244 scalar/array allocations, 7,440 bytes and 27,660.1 ns per 22-query operation. The harness warms the workload, but the API created a fresh root-solver workspace and interval partition vector on every individual query.

## Change

- Adds caller-owned `AcceleratedCapsuleCcdWorkspace` with reusable root buffers, recursive partition buffers and top-level interval cuts.
- Adds an overload that accepts this workspace.
- Preserves the original API as a convenience overload that creates a local workspace and delegates, retaining source compatibility.
- Requires one workspace per simulation worker/thread; concurrent sharing is not supported.
- Reuses vector capacity across repeated calls and clears logical contents before use. No global/static mutable state is introduced.

## Correctness

Regression tests compare reusable-workspace and convenience-overload hit/miss results, TOI, normal and contact point over repeated calls, then alternate miss and hit queries to verify stale roots do not leak between operations.

## Measurement

The layered benchmark now prints both:
- `accelerated_capsule_ccd_22`: convenience overload, fresh local workspace per query.
- `accelerated_capsule_ccd_reused_workspace_22`: one caller-owned workspace reused across the 22-query operation and warmed samples.

The initial GCC CI baseline is a reference point only. Re-measure the new branch on exact-head CI; do not claim zero allocations or a speedup until output confirms it. This is not a performance gate and does not replace numerical CCD regression tests.

## Initial measured baseline

The exact-head C++ workflow `52699612649` (Ubuntu/GCC Release job `163095556375`) reported the convenience workload:

- 244 scalar/array allocations per 22-query operation;
- 7,440 bytes per 22-query operation;
- 27,660.1 ns median per 22-query operation;
- checksum `-339.9`.

This is one GitHub Actions runner measurement, not a universal hardware baseline. It is included to make the optimization hypothesis falsifiable. Compare the reused-workspace result only from the same workflow family and keep the workload/checksum equivalent.


## Exact-head paired measurement

The exact-head C++ workflow `52700963300`, Ubuntu/GCC Release job `163099995582`, measured both variants in the same process, with the same deterministic 22-query geometry, five-sample median harness and warm-up:

| Variant | Allocations / 22 queries | Bytes / 22 queries | Median ns / 22 queries | Checksum |
|---|---:|---:|---:|---:|
| Convenience overload (fresh local workspace per query) | 266 | 7,792 | 29,291.5 | -339.9 |
| Caller-owned reusable workspace | 0 | 0 | 25,742.9 | -339.9 |

Observed in this single CI run:
- scalar/array allocations fell to zero after warm-up for the reusable-workspace workload;
- measured median time was approximately 12.1% lower than the convenience workload;
- matching checksums confirm both workloads produced the same aggregate hit/contact result for this fixture.

This is a narrow microbenchmark result on one Ubuntu/GCC Release runner. It does not establish a whole-match improvement, does not count aligned allocations, and does not guarantee zero allocations for different geometry distributions or insufficiently warmed workspaces. Keep one workspace per worker/thread and continue profiling representative collision workloads.
