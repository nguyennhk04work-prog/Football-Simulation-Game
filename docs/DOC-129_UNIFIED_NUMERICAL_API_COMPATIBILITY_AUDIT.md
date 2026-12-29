# DOC-129 — Unified Numerical API Compatibility Audit

- **Version:** 1.0.0
- **Status:** ENGINEERING AUDIT / API BOUNDARY — IMPLEMENTED SUBSET VERIFIED; FULL IEEE-754 COMPATIBILITY AND BROAD INTEGRATION NOT CLAIMED
- **Related documents:** DOC-113 Exact Numerical Kernel Foundation; DOC-111 Match Runtime Foundation; DOC-092 Accelerated CCD; DEC-028 (where applicable).
- **Authority:** This document records implementation boundaries and open engineering policy. It does not approve a new architecture decision or gameplay behavior.

## 1. Executive summary

The repository now contains an isolated numerical foundation with three implemented layers:

1. Binary64 representation decoding and raw-bit classification.
2. Resource-bounded exact finite dyadic arithmetic.
3. Integer-only conversion of finite exact dyadics back to binary64 under four rounding modes.

These layers are useful foundations, but they do not constitute a complete IEEE-754 arithmetic environment. In particular, general division, arithmetic NaN propagation, a complete floating-point exception environment, and broad migration of simulation subsystems are not implemented by this milestone.

The numerical kernel remains separate from the simulation's ordinary `double` APIs. Collision/CCD, WorldStep, MatchRuntime and gameplay code must not be described as globally using exact arithmetic.

## 2. Verified implementation and CI evidence

| Layer | Current implementation | Exact-head CI |
|---|---|---|
| Binary64 decoder | `Binary64.h`: finite decode, signed zero, infinity/NaN classification, raw-bit and NaN metadata preservation | PR #153, run **52487091182 SUCCESS** |
| Exact finite arithmetic | `ExactDyadic.h`: canonical dyadic representation, bounded normalization and arithmetic with explicit resource/error results | PR #155/#156, final run **52493450345 SUCCESS** |
| Binary64 encoder | `Binary64Encoder.h`: integer-only rounding of finite dyadics in four rounding modes, with inexact/underflow/overflow status | PR #160, run **52498997899 SUCCESS** |

Each listed run completed the GCC, Clang and MSVC jobs successfully on its exact tested commit. These runs are implementation evidence for the corresponding isolated changes, not a single end-to-end certification of every numerical behavior described below.

## 3. Representation and operation boundaries

### 3.1 Exact finite dyadic values

A finite dyadic is represented mathematically as:

`x = (-1)^{negative} \times significand \times 2^{exponent2}`

The canonical nonzero significand is odd. Zero is canonicalized while its sign is represented separately. The exact layer uses arbitrary-precision integer representation and applies explicit resource limits to prevent unbounded intermediate materialization.

Exact addition/subtraction align powers of two; multiplication computes an exact integer product; the integrated arithmetic API includes a fused multiply-add primitive. Resource limits and allocation/argument failures are operational results, not IEEE overflow flags.

### 3.2 Binary64 decode and encode

The decoder is a representation boundary:
- finite normal and subnormal values are represented exactly;
- signed zero is retained;
- infinity and NaN classes are identified;
- raw bits and NaN representation metadata are preserved for representation-level handling.

The encoder converts finite exact dyadics using:
- round-to-nearest, ties-to-even;
- round-toward-zero;
- round-toward-positive;
- round-toward-negative.

It reports inexact, underflow and overflow status. Tininess is detected after rounding; underflow is reported for tiny inexact results. This is a conversion contract, not a general IEEE arithmetic implementation.

### 3.3 Keep representation, arithmetic status and operational errors separate

The following must not be conflated:
- exact mathematical value;
- binary64 representation metadata;
- rounding status such as inexact/underflow/overflow;
- operational failures such as resource-limit, allocation or invalid-argument errors.

A resource failure must not be converted into a numeric zero, infinity, max-finite or NaN. An inexact conversion is not an operational failure.

## 4. Compatibility audit

| Topic | Current position | Remaining gate |
|---|---|---|
| Finite exact representation | Implemented for dyadic values | Workload-specific resource policy |
| Signed zero | Preserved at representation boundary and represented explicitly in exact layer | Continue cross-operation signed-zero regression coverage |
| NaN raw representation | Decoder preserves raw representation metadata | No arithmetic propagation contract |
| Infinity | Classified at binary64 representation boundary | No complete special-value arithmetic |
| Four rounding modes | Implemented for finite exact-dyadic encoding | Continue boundary/property coverage |
| Underflow/overflow status | Implemented for encoder conversion | Do not generalize to unimplemented arithmetic |
| Resource limits | Explicit bounded arithmetic contract | Tune limits per caller and workload |
| Allocation failure | Translated at safe numerical API boundaries | Continue failure-path and exception-guarantee audit |
| Division | Not implemented | Separate operation proposal |
| NaN arithmetic propagation | Not implemented | Separate policy decision |
| Host `fenv` integration | Not part of the core contract | Separate adapter only if required |
| Full simulation migration | Not implemented | Independent architecture and performance gate |

## 5. Cross-operation invariants to preserve

1. Canonical normalization must produce one canonical representation for each finite nonzero dyadic value.
2. Signed zero must not be inferred solely from a numeric zero comparison.
3. Decode/encode representation round trips must preserve finite binary64 values under the specified nearest-even conversion and preserve special raw representations only where the representation API explicitly promises that behavior.
4. Integer-only rounding decisions must not depend on the ambient host rounding mode.
5. Directed rounding must respect the requested direction relative to the exact finite input.
6. `inexact` indicates a rounded result differs from the exact input; it is not an error.
7. Resource-limit and allocation failures must remain distinguishable from IEEE conversion status.
8. Failure must not partially mutate caller-owned operands or state.
9. Exact arithmetic grouping is mathematically associative when both execution paths complete; a bounded implementation may legitimately reject one grouping for resource reasons.
10. A successful C++ CI run validates only the exact tested commit and its configured fixtures.

## 6. Open compatibility and policy questions

These are audit items, not approvals:

- Whether a future arithmetic layer should define NaN operand selection, signaling-NaN quieting, generated NaN payloads and invalid-operation status.
- Whether division is required and, if so, whether it should return an exact rational representation or a rounded binary64 result.
- Whether host floating-point environment integration is needed. The core currently returns explicit status and does not claim to manage ambient `fenv`.
- Whether resource budgets should vary by subsystem, input trust level or real-time constraints.
- Whether any CCD or WorldStep operation should use exact arithmetic, interval arithmetic or a hybrid approach. This requires separate numerical proof obligations and performance measurements.
- Whether the exact layer should be adopted by additional simulation subsystems. No global migration is implied.

## 7. Validation plan

Future compatibility work should retain:
- deterministic boundary tests for normal/subnormal transitions, signed zero, infinity and NaN raw representation;
- integer-oracle/property tests for exact dyadic arithmetic;
- rounding tests for ties, directed modes, overflow and underflow;
- explicit resource-limit and allocation-failure tests;
- cross-platform GCC/Clang/MSVC CI on exact commit heads;
- tests proving that operational errors do not masquerade as IEEE status.

Any future test report must identify the exact commit, workflow run, compiler matrix and test scope. Historical prototype sample counts from earlier handoffs are not re-stated here as current CI evidence.

## 8. Acceptance boundary

This audit does not:
- declare full IEEE-754 arithmetic compatibility;
- approve NaN arithmetic propagation, division or a host exception environment;
- claim that all simulation code uses exact dyadic arithmetic;
- approve gameplay calibration or alter collision/CCD behavior;
- establish full match simulation, Unreal build/runtime or product acceptance.

DOC-129 is an engineering compatibility record. Any expansion of the API or adoption by additional runtime subsystems requires its own contract, tests and review. Unreal technical HOLD remains in force; Career remains DEFERRED.
