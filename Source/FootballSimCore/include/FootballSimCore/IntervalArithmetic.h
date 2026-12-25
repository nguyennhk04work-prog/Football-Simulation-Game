#pragma once

#include <algorithm>
#include <cfenv>
#include <cmath>
#include <cstdint>
#include <limits>
#include <optional>

#if defined(_M_X64) || defined(__x86_64__) || defined(__SSE__) || \
    (defined(_M_IX86_FP) && _M_IX86_FP >= 1)
#include <xmmintrin.h>
#define FOOTBALLSIM_DETAIL_HAS_MXCSR 1
#endif

namespace footballsim::detail {

// MXCSR control bits used by x86 SSE/AVX arithmetic. The pure predicate is
// separately testable without changing the process floating-point state.
[[nodiscard]] constexpr bool intervalMxcsrEnvironmentSupported(
    std::uint32_t mxcsr) noexcept {
    constexpr std::uint32_t flushToZero = 1U << 15U;
    constexpr std::uint32_t denormalsAreZero = 1U << 6U;
    constexpr std::uint32_t roundingControl = 3U << 13U;
    return (mxcsr & (flushToZero | denormalsAreZero | roundingControl)) == 0U;
}

// AArch64 FPCR: FZ (bit 24), FIZ (bit 0, when FEAT_AFP is implemented),
// and RMode (bits 23:22). Unknown control modes must not be treated as proof.
[[nodiscard]] constexpr bool intervalFpcrEnvironmentSupported(
    std::uint64_t fpcr) noexcept {
    constexpr std::uint64_t flushToZero = 1ULL << 24U;
    constexpr std::uint64_t flushInputsToZero = 1ULL << 0U;
    constexpr std::uint64_t roundingControl = 3ULL << 22U;
    return (fpcr & (flushToZero | flushInputsToZero | roundingControl)) == 0ULL;
}

[[nodiscard]] inline bool intervalSubnormalEnvironmentSupported() noexcept {
#if defined(FOOTBALLSIM_DETAIL_HAS_MXCSR)
    return intervalMxcsrEnvironmentSupported(
        static_cast<std::uint32_t>(_mm_getcsr()));
#elif defined(__aarch64__) && (defined(__GNUC__) || defined(__clang__))
    std::uint64_t fpcr = 0U;
    __asm__ volatile("mrs %0, fpcr" : "=r"(fpcr));
    return intervalFpcrEnvironmentSupported(fpcr);
#else
    // No verified floating-point control-register inspection for this target.
    // Certified interval queries therefore fail closed on unknown platforms.
    return false;
#endif
}

#ifdef FOOTBALLSIM_DETAIL_HAS_MXCSR
#undef FOOTBALLSIM_DETAIL_HAS_MXCSR
#endif

// x87 precision-control bits: 00 = 24-bit, 10 = 53-bit,
// 11 = 64-bit extended precision. Interval operations use long double and
// therefore require the full significand precision when this format is active.
[[nodiscard]] constexpr bool intervalX87PrecisionControlSupported(
    std::uint16_t controlWord) noexcept {
    constexpr std::uint16_t precisionControl = 3U << 8U;
    return (controlWord & precisionControl) == precisionControl;
}

[[nodiscard]] inline bool intervalX87EnvironmentSupported() noexcept {
#if (defined(__i386__) || defined(__x86_64__)) && \
    (defined(__GNUC__) || defined(__clang__))
    if constexpr (std::numeric_limits<long double>::digits == 64) {
        std::uint16_t controlWord = 0U;
        __asm__ volatile("fnstcw %0" : "=m"(controlWord));
        return intervalX87PrecisionControlSupported(controlWord);
    }
    return true;
#elif defined(__i386__) || defined(__x86_64__) || \
      defined(_M_IX86) || defined(_M_X64)
    // An x86 target with extended long double but no verified control-word
    // reader cannot establish the required precision and must fail closed.
    return std::numeric_limits<long double>::digits != 64;
#else
    // x87 precision control does not govern arithmetic on non-x86 targets.
    return true;
#endif
}

// Conservative finite interval for strict IEEE-754 arithmetic.
// Every arithmetic operation expands its rounded endpoint by one representable
// value. FTZ/DAZ (or the AArch64 FZ/FIZ modes) can invalidate that enclosure for
// subnormal operands/results, so those modes are explicitly rejected.
// This remains a guarded engineering primitive, not a cross-platform proof.
[[nodiscard]] inline bool intervalEnvironmentSupported() noexcept {
    return std::numeric_limits<long double>::is_iec559 &&
           std::fegetround() == FE_TONEAREST &&
           intervalSubnormalEnvironmentSupported() &&
           intervalX87EnvironmentSupported();
}

struct NumericInterval {
    long double lower{};
    long double upper{};

    [[nodiscard]] bool isValid() const noexcept {
        return std::isfinite(lower) && std::isfinite(upper) && lower <= upper;
    }

    [[nodiscard]] bool contains(long double value) const noexcept {
        return lower <= value && value <= upper;
    }

    [[nodiscard]] bool containsZero() const noexcept {
        return lower <= 0.0L && upper >= 0.0L;
    }

    [[nodiscard]] long double width() const noexcept {
        return upper - lower;
    }
};

[[nodiscard]] inline long double roundDown(long double value) noexcept {
    return std::nextafter(value, -std::numeric_limits<long double>::infinity());
}

[[nodiscard]] inline long double roundUp(long double value) noexcept {
    return std::nextafter(value, std::numeric_limits<long double>::infinity());
}

[[nodiscard]] inline std::optional<double> roundDownToDouble(long double value) noexcept {
    if (!std::isfinite(value)) return std::nullopt;
    double rounded = static_cast<double>(value);
    if (!std::isfinite(rounded)) return std::nullopt;
    if (static_cast<long double>(rounded) > value) {
        rounded = std::nextafter(rounded, -std::numeric_limits<double>::infinity());
    }
    if (!std::isfinite(rounded)) return std::nullopt;
    return rounded;
}

[[nodiscard]] inline std::optional<double> roundUpToDouble(long double value) noexcept {
    if (!std::isfinite(value)) return std::nullopt;
    double rounded = static_cast<double>(value);
    if (!std::isfinite(rounded)) return std::nullopt;
    if (static_cast<long double>(rounded) < value) {
        rounded = std::nextafter(rounded, std::numeric_limits<double>::infinity());
    }
    if (!std::isfinite(rounded)) return std::nullopt;
    return rounded;
}

[[nodiscard]] inline std::optional<NumericInterval> makeInterval(
    long double lower, long double upper) noexcept {
    if (!std::isfinite(lower) || !std::isfinite(upper) || lower > upper) {
        return std::nullopt;
    }
    return NumericInterval{lower, upper};
}

// Error-free residual checks are used only away from underflow/overflow.
// When exactness cannot be established, callers retain the conservative
// one-ULP outward expansion.
[[nodiscard]] inline bool isNormalOrZero(long double value) noexcept {
    return value == 0.0L || std::fpclassify(value) == FP_NORMAL;
}

[[nodiscard]] inline bool additionIsExact(
    long double a, long double b, long double sum) noexcept {
    if (a == 0.0L || b == 0.0L) return true;
    if (!isNormalOrZero(a) || !isNormalOrZero(b) ||
        !isNormalOrZero(sum)) return false;
    const long double bVirtual = sum - a;
    const long double aVirtual = sum - bVirtual;
    const long double bRoundoff = b - bVirtual;
    const long double aRoundoff = a - aVirtual;
    return (aRoundoff + bRoundoff) == 0.0L;
}

[[nodiscard]] inline bool multiplicationIsExact(
    long double a, long double b, long double product) noexcept {
    if (a == 0.0L || b == 0.0L) return product == 0.0L;
    if (!isNormalOrZero(a) || !isNormalOrZero(b) ||
        !isNormalOrZero(product) || product == 0.0L) return false;
    // Keep the FMA residual far enough above the subnormal floor that a
    // non-zero exact residual cannot underflow to zero and fake exactness.
    const int safeExponent =
        std::numeric_limits<long double>::min_exponent +
        std::numeric_limits<long double>::digits;
    if (std::ilogb(std::fabs(product)) < safeExponent) return false;
    return std::fma(a, b, -product) == 0.0L;
}

[[nodiscard]] inline long double outwardLower(
    long double value, bool exact) noexcept {
    return exact ? value : roundDown(value);
}

[[nodiscard]] inline long double outwardUpper(
    long double value, bool exact) noexcept {
    return exact ? value : roundUp(value);
}

[[nodiscard]] inline std::optional<NumericInterval> outwardInterval(
    long double lower, long double upper) noexcept {
    return makeInterval(roundDown(lower), roundUp(upper));
}

[[nodiscard]] inline std::optional<NumericInterval> intervalAdd(
    const NumericInterval& a, const NumericInterval& b) noexcept {
    if (!intervalEnvironmentSupported() || !a.isValid() || !b.isValid()) return std::nullopt;
    const long double lo = a.lower + b.lower;
    const long double hi = a.upper + b.upper;
    if (!std::isfinite(lo) || !std::isfinite(hi)) return std::nullopt;
    const bool loExact = additionIsExact(a.lower, b.lower, lo);
    const bool hiExact = additionIsExact(a.upper, b.upper, hi);
    return makeInterval(outwardLower(lo, loExact), outwardUpper(hi, hiExact));
}

[[nodiscard]] inline std::optional<NumericInterval> intervalSubtract(
    const NumericInterval& a, const NumericInterval& b) noexcept {
    if (!intervalEnvironmentSupported() || !a.isValid() || !b.isValid()) return std::nullopt;
    const long double lo = a.lower - b.upper;
    const long double hi = a.upper - b.lower;
    if (!std::isfinite(lo) || !std::isfinite(hi)) return std::nullopt;
    const bool loExact = additionIsExact(a.lower, -b.upper, lo);
    const bool hiExact = additionIsExact(a.upper, -b.lower, hi);
    return makeInterval(outwardLower(lo, loExact), outwardUpper(hi, hiExact));
}

[[nodiscard]] inline std::optional<NumericInterval> intervalMultiply(
    const NumericInterval& a, const NumericInterval& b) noexcept {
    if (!intervalEnvironmentSupported() || !a.isValid() || !b.isValid()) return std::nullopt;
    const long double products[] = {
        a.lower * b.lower, a.lower * b.upper,
        a.upper * b.lower, a.upper * b.upper
    };
    long double lo = products[0];
    long double hi = products[0];
    for (const long double value : products) {
        if (!std::isfinite(value)) return std::nullopt;
        if (value < lo) lo = value;
        if (value > hi) hi = value;
    }
    const bool allProductsExact =
        multiplicationIsExact(a.lower, b.lower, products[0]) &&
        multiplicationIsExact(a.lower, b.upper, products[1]) &&
        multiplicationIsExact(a.upper, b.lower, products[2]) &&
        multiplicationIsExact(a.upper, b.upper, products[3]);
    if (allProductsExact) return makeInterval(lo, hi);
    return outwardInterval(lo, hi);
}

[[nodiscard]] inline std::optional<NumericInterval> intervalDivide(
    const NumericInterval& numerator, const NumericInterval& denominator) noexcept {
    if (!intervalEnvironmentSupported() || !numerator.isValid() || !denominator.isValid()) return std::nullopt;
    if (denominator.containsZero()) return std::nullopt;
    const long double quotients[] = {
        numerator.lower / denominator.lower,
        numerator.lower / denominator.upper,
        numerator.upper / denominator.lower,
        numerator.upper / denominator.upper
    };
    long double lo = quotients[0];
    long double hi = quotients[0];
    for (const long double value : quotients) {
        if (!std::isfinite(value)) return std::nullopt;
        if (value < lo) lo = value;
        if (value > hi) hi = value;
    }
    return outwardInterval(lo, hi);
}

[[nodiscard]] inline std::optional<NumericInterval> intervalSqrt(
    const NumericInterval& value) noexcept {
    if (!intervalEnvironmentSupported() || !value.isValid()) return std::nullopt;
    if (value.lower < 0.0L) return std::nullopt;
    const long double lo = std::sqrt(value.lower);
    const long double hi = std::sqrt(value.upper);
    if (!std::isfinite(lo) || !std::isfinite(hi)) return std::nullopt;
    return makeInterval(std::max(0.0L, roundDown(lo)), roundUp(hi));
}

}  // namespace footballsim::detail
