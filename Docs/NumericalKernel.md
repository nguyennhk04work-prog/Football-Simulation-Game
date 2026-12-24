# Numerical Kernel Foundation

## Scope

This module provides an integer-only IEEE-754 binary64 representation layer and exact finite dyadic arithmetic. It is a foundation for simulation code; it is not a complete IEEE-754 execution environment.

Public API is in `Source/FootballSimCore/include/FootballSimCore/`:

- `Binary64.h`: `decodeBinary64`, raw-bit preservation, binary64 classifications and status types.
- `ExactDyadic.h`: `ExactDyadic`, resource-bounded `normalizeExact`, compatibility helper `normalize`, `addExact`, `subtractExact`, `multiplyExact`, and `fusedMultiplyAddExact`.
- `Binary64Encoder.h`: `encodeBinary64`.

## Exact representation

A finite nonzero dyadic represents

`(-1)^negative * significand * 2^exponent2`.

`ExactDyadic` stores a signed arbitrary-precision integer significand, an arbitrary-precision integer exponent, and a separate sign bit for zero. Canonical nonzero values have an odd significand. Canonical zero has exponent zero; its sign is retained in `negativeZero`.

The decoder maps finite binary64 values exactly, including subnormals. It also classifies infinities and NaNs and retains the original raw bits and NaN fraction/signaling metadata. `encodeBinary64Raw` is representation-preserving, not arithmetic NaN propagation.

## Arithmetic contract

- Addition and subtraction align powers of two and compute exact integer results.
- Multiplication computes the exact integer product and adds exponents.
- FMA computes the exact product and exact sum without intermediate binary floating-point rounding.
- FMA accepts finite `ExactDyadic` values only. NaN/infinity propagation and an IEEE exception environment are not implemented.
- General division is not provided: a quotient of two dyadic values need not be dyadic.
- Exact arithmetic zero-sign conventions are deterministic but are not a replacement for a complete IEEE-754 operation/rounding environment.

## Binary64 encoding

`encodeBinary64` rounds an exact finite dyadic using:

- nearest, ties to even;
- toward zero;
- toward positive;
- toward negative.

It reports `Inexact`, `Underflow`, and `Overflow` status bits. Tininess is detected after rounding; underflow is reported only for tiny inexact results. Invalid rounding-mode enum values return `InvalidArgument`.

## Resource and failure contract

`normalizeExact` is the resource-bounded public normalization API. It checks input significand and exponent widths before canonicalization, then checks exponent growth caused by removing trailing binary zeros. It returns `NumericalResult<ExactDyadic>` and translates backend length/allocation failures into `NumericalError`. The legacy `normalize` convenience function remains for source compatibility and trusted, already-bounded inputs; callers handling untrusted sizes should use `normalizeExact`.

Every arithmetic/encoding call accepts `ResourceLimits`:

- `maxMaterializedShiftBits`: cap for materialized integer shifts;
- `maxSignificandBits`: cap for exact significand growth;
- `maxExponentBits`: cap for exponent integer width, including derived exponent intermediates used by binary64 encoding.

A failed operation returns `NumericalResult<T>` with one of:

- `None`: success;
- `ResourceLimitExceeded`: configured bound exceeded or an integer backend length limit was reached;
- `AllocationFailure`: allocation failed;
- `InvalidArgument`: invalid enum/API argument.

The default limits are deliberately finite. Callers handling untrusted or unusually large values should provide tighter application-specific limits. A zero value's exponent is mathematically irrelevant; encoding zero preserves its sign without materializing or validating that exponent.

## Validation

The CMake test suite includes dedicated decoder, exact-dyadic, and encoder targets. Coverage includes:

- deterministic raw binary64 decode/encode round trips;
- normal/subnormal, signed-zero, infinity and NaN representation cases;
- exact arithmetic property comparisons against an independent integer oracle;
- bounded normalization, zero-sign preservation, and input/result exponent and significand boundaries;
- FMA cancellation and signed-zero combinations;
- all four rounding modes and important subnormal/normal/overflow boundaries;
- invalid enum values and resource-limit boundaries.

The CI workflow builds with C++20 and strict compiler warnings and runs the repository CTest suite. Changes to this contract document also trigger the numerical CI workflow. A green CI run validates only the exact commit checked out by that run.

## Known limitations / integration gates

This module has not yet been migrated throughout the full simulation core. Before broad use, callers must define the desired numerical policy and resource limits for their workload. Cross-platform Boost packaging, integration with the match runtime, and end-to-end simulation validation remain separate gates. This milestone does not imply that a complete playable match exists.
