# DOC-113 — Exact Numerical Kernel Foundation

- **Version:** 1.0.0
- **Status:** IMPLEMENTED NUMERICAL FOUNDATION — GCC/CLANG/MSVC CI VERIFIED; BROAD SIMULATION INTEGRATION OPEN
- **Scope:** Binary64 representation, bounded exact dyadic arithmetic and integer-only binary64 encoding.

## Purpose

Record the isolated numerical foundation integrated into FootballSimCore. The implementation provides exact representation and selected finite arithmetic primitives; it is not a complete IEEE-754 execution environment.

## Components

- `Binary64.h`: decode finite binary64 values exactly, classify infinities and NaNs, preserve raw bits and expose representation metadata.
- `ExactDyadic.h`: represent finite dyadic values as signed arbitrary-precision integer significands and integer powers of two, preserve signed zero, and provide bounded normalization, addition, subtraction, multiplication and fused multiply-add.
- `Binary64Encoder.h`: encode finite exact dyadic values using round-to-nearest-ties-to-even, toward-zero, toward-positive and toward-negative modes; report inexact, underflow and overflow status.

## Arithmetic and resource contract

- Finite nonzero dyadics are represented as `(-1)^negative * significand * 2^exponent2`; canonical nonzero significands are odd.
- Exact addition/subtraction align powers of two; multiplication computes the exact integer product; FMA computes the exact product and sum without intermediate binary floating-point rounding.
- Public resource-bounded operations accept limits for materialized shifts, significand width and exponent width.
- Operations return explicit numerical status for resource-limit, allocation and invalid-argument failures.
- General division, NaN/infinity arithmetic propagation and a full IEEE exception environment are not implemented.
- The legacy convenience normalization API is retained for trusted, already-bounded inputs; untrusted sizes should use the resource-bounded API.

## Integration and validation record

- PR #153 isolated the Binary64 decoder. Exact-head run **52487091182 SUCCESS** (GCC, Clang and MSVC).
- PR #155/#156 integrated bounded ExactDyadic arithmetic and Windows dependency/build corrections. Final exact-head run **52493450345 SUCCESS** (GCC, Clang and MSVC).
- PR #160 integrated the integer-only Binary64 encoder. Exact-head run **52498997899 SUCCESS** (GCC, Clang and MSVC).

## Limitations and gates

- This module has not been migrated throughout the full simulation core.
- Callers must select workload-appropriate numerical policies and resource limits.
- Exact arithmetic APIs are not a substitute for application-level numerical contracts, collision/CCD correctness, gameplay calibration or end-to-end simulation validation.
- Boost packaging and compiler/toolchain behavior must remain covered by the repository CI workflow.
- C++ CI success does not establish Unreal build/runtime or product acceptance. Unreal technical HOLD remains in force.
