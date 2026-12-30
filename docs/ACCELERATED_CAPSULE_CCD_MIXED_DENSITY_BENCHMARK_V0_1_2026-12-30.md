# Accelerated Capsule CCD Mixed-Density Benchmark — v0.1

Extends the layered diagnostic benchmark with a second workload that submits 22 accelerated sphere-vs-translating-capsule queries per call across dense, moving, mixed-height lanes. It measures the convenience overload and a caller-owned reusable workspace under the same generated geometry and checksum.

The original sparse-lane workload remains unchanged, so results can distinguish the existing one-near-lane distribution from a denser distribution. Both are diagnostic only; the benchmark reports allocations, bytes and median time but is not a CI performance gate.

The collision test suite also compares reusable-workspace and convenience-overload results across 32 changing geometry/velocity/acceleration combinations, including hit/miss, time-of-impact, penetration and normal equivalence.

Limitations: the benchmark's scalar/array `new` counter excludes aligned allocations; the dense synthetic layout is not a calibrated full-match collision distribution; no whole-match performance claim follows from these measurements.
