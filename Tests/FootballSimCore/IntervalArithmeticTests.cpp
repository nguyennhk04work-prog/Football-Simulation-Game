#include "FootballSimCore/IntervalArithmetic.h"

#include <cfenv>
#include <cmath>
#include <iostream>
#include <limits>
#include <string_view>

#if defined(_M_X64) || defined(__x86_64__) || defined(__SSE__) || \
    (defined(_M_IX86_FP) && _M_IX86_FP >= 1)
#include <xmmintrin.h>
#define FOOTBALLSIM_TEST_HAS_MXCSR 1
#endif

using footballsim::detail::NumericInterval;
using footballsim::detail::intervalAdd;
using footballsim::detail::intervalEnvironmentSupported;
using footballsim::detail::intervalFpcrEnvironmentSupported;
using footballsim::detail::intervalMxcsrEnvironmentSupported;
using footballsim::detail::intervalX87PrecisionControlSupported;
using footballsim::detail::intervalDivide;
using footballsim::detail::intervalMultiply;
using footballsim::detail::intervalSqrt;
using footballsim::detail::intervalSubtract;
using footballsim::detail::makeInterval;
using footballsim::detail::roundDownToDouble;
using footballsim::detail::roundUpToDouble;

namespace {
int failures = 0;

void expect(bool condition, std::string_view message) {
    if (!condition) {
        ++failures;
        std::cerr << "FAIL: " << message << '\n';
    }
}

void testConstructionRejectsInvalidBounds() {
    expect(makeInterval(-1.0L, 1.0L).has_value(), "finite ordered interval is accepted");
    expect(!makeInterval(1.0L, -1.0L), "reversed interval is rejected");
    expect(!makeInterval(0.0L, std::numeric_limits<long double>::infinity()),
           "infinite interval endpoint is rejected");
    expect(!makeInterval(std::numeric_limits<long double>::quiet_NaN(), 1.0L),
           "NaN interval endpoint is rejected");
}

void testAdditionAndSubtractionEncloseExactValues() {
    const NumericInterval a{0.1L, 0.2L};
    const NumericInterval b{0.3L, 0.4L};
    const auto sum = intervalAdd(a, b);
    const auto difference = intervalSubtract(b, a);
    expect(sum && sum->contains(0.4L) && sum->contains(0.6L),
           "addition encloses endpoint sums");
    expect(difference && difference->contains(0.1L) && difference->contains(0.3L),
           "subtraction encloses endpoint differences");
}

void testExactlyRepresentableOperationsKeepPointIntervals() {
    const auto sum = intervalAdd({-0.5L, -0.5L}, {0.5L, 0.5L});
    const auto difference = intervalSubtract({2.0L, 2.0L}, {0.5L, 0.5L});
    const auto product = intervalMultiply({-4.0L, -4.0L}, {0.375L, 0.375L});
    expect(sum && sum->lower == 0.0L && sum->upper == 0.0L,
           "exact dyadic addition retains an exact zero enclosure");
    expect(difference && difference->lower == 1.5L && difference->upper == 1.5L,
           "exact dyadic subtraction retains a point enclosure");
    expect(product && product->lower == -1.5L && product->upper == -1.5L,
           "exact dyadic multiplication retains a point enclosure");

    const auto inexact = intervalAdd({0.1L, 0.1L}, {0.2L, 0.2L});
    expect(inexact && inexact->lower <= 0.1L + 0.2L &&
           inexact->upper >= 0.1L + 0.2L,
           "non-exact addition remains outward enclosed");
}

void testMultiplicationHandlesSignsAndZero() {
    const auto mixed = intervalMultiply({-2.0L, 3.0L}, {-4.0L, 5.0L});
    expect(mixed && mixed->contains(-12.0L) && mixed->contains(15.0L),
           "multiplication encloses extrema across mixed signs");
    const auto zero = intervalMultiply({0.0L, 0.0L}, {-1.0L, 1.0L});
    expect(zero && zero->containsZero(), "signed-zero multiplication remains enclosed");
}

void testDivisionRejectsZeroAndEnclosesQuotients() {
    expect(!intervalDivide({1.0L, 2.0L}, {-1.0L, 1.0L}),
           "division by interval containing zero is uncertain");
    const auto quotient = intervalDivide({2.0L, 4.0L}, {2.0L, 4.0L});
    expect(quotient && quotient->contains(0.5L) && quotient->contains(2.0L),
           "division encloses all endpoint quotient extrema");
}

void testSquareRootRejectsNegativeAndEnclosesBounds() {
    expect(!intervalSqrt({-1.0L, 4.0L}), "sqrt rejects interval with negative values");
    const auto root = intervalSqrt({0.0L, 9.0L});
    expect(root && root->contains(0.0L) && root->contains(3.0L),
           "sqrt encloses non-negative endpoint roots");
}

void testOverflowAndSubnormalAreNotSilent() {
    const long double huge = std::numeric_limits<long double>::max();
    expect(!intervalAdd({huge, huge}, {huge, huge}),
           "addition overflow is reported as unsupported arithmetic");
    expect(!intervalMultiply({huge, huge}, {2.0L, 2.0L}),
           "multiplication overflow is reported as unsupported arithmetic");
    expect(!intervalAdd({huge, huge}, {0.0L, 0.0L}),
           "outward expansion that would become infinite is rejected");
    const long double tiny = std::numeric_limits<long double>::denorm_min();
    if (tiny > 0.0L) {
        const auto product = intervalMultiply({tiny, tiny}, {0.5L, 0.5L});
        expect(product && product->contains(0.0L) && product->contains(tiny * 0.5L),
               "underflowed subnormal product remains conservatively enclosed");
    }
}

void testOutwardExpansionOverflowFailsClosed() {
    const long double maximum = std::numeric_limits<long double>::max();
    const auto subtraction = intervalSubtract({maximum, maximum}, {0.0L, 0.0L});
    const auto multiplication = intervalMultiply({maximum, maximum}, {1.0L, 1.0L});
    const auto division = intervalDivide({maximum, maximum}, {1.0L, 1.0L});

    expect(subtraction && subtraction->lower == maximum &&
           subtraction->upper == maximum,
           "exact subtraction at the finite limit needs no outward expansion");
    expect(multiplication && multiplication->lower == maximum &&
           multiplication->upper == maximum,
           "exact multiplication at the finite limit needs no outward expansion");
    expect(!division,
           "division rejects an infinite endpoint created by outward expansion");

    const auto negativeSubtraction =
        intervalSubtract({-maximum, -maximum}, {0.0L, 0.0L});
    const auto negativeMultiplication =
        intervalMultiply({maximum, maximum}, {-1.0L, -1.0L});
    const auto negativeDivision =
        intervalDivide({maximum, maximum}, {-1.0L, -1.0L});
    expect(negativeSubtraction && negativeSubtraction->lower == -maximum &&
           negativeSubtraction->upper == -maximum,
           "exact negative subtraction needs no outward expansion");
    expect(negativeMultiplication && negativeMultiplication->lower == -maximum &&
           negativeMultiplication->upper == -maximum,
           "exact negative multiplication needs no outward expansion");
    expect(!negativeDivision,
           "division rejects negative infinity created by outward expansion");
}

void testMalformedOperandsFailClosed() {
    expect(!intervalAdd({1.0L, -1.0L}, {0.0L, 0.0L}),
           "reversed interval operand is rejected");
    expect(!intervalMultiply({0.0L, std::numeric_limits<long double>::infinity()},
                             {1.0L, 1.0L}),
           "non-finite interval operand is rejected");
}

void testLongDoubleToDoubleConversionRoundsOutward() {
    const long double positive = 1.0L + std::ldexp(1.0L, -60);
    const auto positiveLower = roundDownToDouble(positive);
    const auto positiveUpper = roundUpToDouble(positive);
    expect(positiveLower && positiveUpper &&
           static_cast<long double>(*positiveLower) <= positive &&
           static_cast<long double>(*positiveUpper) >= positive,
           "TOI lower/upper conversion encloses a positive long-double value");

    const long double negative = -1.0L - std::ldexp(1.0L, -60);
    const auto negativeLower = roundDownToDouble(negative);
    const auto negativeUpper = roundUpToDouble(negative);
    expect(negativeLower && negativeUpper &&
           static_cast<long double>(*negativeLower) <= negative &&
           static_cast<long double>(*negativeUpper) >= negative,
           "TOI lower/upper conversion encloses a negative long-double value");

    if constexpr (std::numeric_limits<long double>::digits >
                  std::numeric_limits<double>::digits) {
        expect(positiveLower && *positiveLower == 1.0,
               "lower conversion rounds down when nearest double is below the value");
        expect(positiveUpper &&
               *positiveUpper == std::nextafter(1.0, 2.0),
               "upper conversion rounds up when nearest double is below the value");
        expect(negativeLower &&
               *negativeLower == std::nextafter(-1.0, -2.0),
               "negative lower conversion rounds toward negative infinity");
        expect(negativeUpper && *negativeUpper == -1.0,
               "negative upper conversion rounds toward positive infinity");
    }
    expect(!roundDownToDouble(std::numeric_limits<long double>::infinity()),
           "non-finite lower conversion is rejected");
    expect(!roundUpToDouble(std::numeric_limits<long double>::quiet_NaN()),
           "NaN upper conversion is rejected");
    if constexpr (std::numeric_limits<long double>::max() >
                  static_cast<long double>(std::numeric_limits<double>::max())) {
        expect(!roundUpToDouble(std::numeric_limits<long double>::max()),
               "out-of-range upper conversion is rejected");
    } else {
        const auto maximum = roundUpToDouble(std::numeric_limits<long double>::max());
        expect(maximum && *maximum == std::numeric_limits<double>::max(),
               "largest exactly representable long double converts to double");
    }
}

void testSubnormalControlModesFailClosed() {
    expect(intervalX87PrecisionControlSupported(3U << 8U),
           "x87 extended 64-bit precision control is supported");
    expect(!intervalX87PrecisionControlSupported(2U << 8U),
           "x87 53-bit precision control is rejected");
    expect(!intervalX87PrecisionControlSupported(0U),
           "x87 24-bit precision control is rejected");
    expect(intervalMxcsrEnvironmentSupported(0U),
           "MXCSR gradual-underflow round-to-nearest mode is supported");
    expect(!intervalMxcsrEnvironmentSupported(1U << 15U),
           "MXCSR FTZ mode is rejected");
    expect(!intervalMxcsrEnvironmentSupported(1U << 6U),
           "MXCSR DAZ mode is rejected");
    expect(!intervalMxcsrEnvironmentSupported(1U << 13U),
           "non-nearest MXCSR rounding mode is rejected");

    expect(intervalFpcrEnvironmentSupported(0U),
           "FPCR gradual-underflow round-to-nearest mode is supported");
    expect(!intervalFpcrEnvironmentSupported(1ULL << 24U),
           "AArch64 FPCR FZ mode is rejected");
    expect(!intervalFpcrEnvironmentSupported(1ULL << 0U),
           "AArch64 FPCR FIZ mode is rejected");
    expect(!intervalFpcrEnvironmentSupported(1ULL << 22U),
           "non-nearest AArch64 FPCR rounding mode is rejected");
}

void testRuntimeFlushToZeroModeFailsClosed() {
#if defined(FOOTBALLSIM_TEST_HAS_MXCSR)
    struct MxcsrRestore {
        unsigned int value;
        ~MxcsrRestore() { _mm_setcsr(value); }
    } restore{_mm_getcsr()};

    const unsigned int flushToZero = 1U << 15U;
    _mm_setcsr(restore.value | flushToZero);
    const bool rejectedEnvironment = !intervalEnvironmentSupported();
    const bool rejectedArithmetic =
        !intervalAdd({1.0L, 1.0L}, {2.0L, 2.0L}).has_value();
    expect(rejectedEnvironment && rejectedArithmetic,
           "runtime MXCSR FTZ mode makes interval arithmetic fail closed");

    const unsigned int denormalsAreZero = 1U << 6U;
    _mm_setcsr(restore.value | denormalsAreZero);
    const bool rejectedDazEnvironment = !intervalEnvironmentSupported();
    const bool rejectedDazArithmetic =
        !intervalMultiply({1.0L, 1.0L}, {2.0L, 2.0L}).has_value();
    expect(rejectedDazEnvironment && rejectedDazArithmetic,
           "runtime MXCSR DAZ mode makes interval arithmetic fail closed");
#endif
}

void testRuntimeX87PrecisionControlFailsClosed() {
#if (defined(__i386__) || defined(__x86_64__)) && \
    (defined(__GNUC__) || defined(__clang__))
    if constexpr (std::numeric_limits<long double>::digits == 64) {
        const bool baselineSupported = intervalEnvironmentSupported();
        expect(baselineSupported,
               "default x87 extended-precision control mode is supported");
        if (!baselineSupported) return;

        unsigned short originalControlWord = 0U;
        asm volatile("fnstcw %0" : "=m"(originalControlWord));
        constexpr unsigned short precisionMask = 3U << 8U;
        const unsigned short reducedPrecisionModes[] = {
            static_cast<unsigned short>(0U << 8U),
            static_cast<unsigned short>(2U << 8U)
        };
        for (const unsigned short mode : reducedPrecisionModes) {
            const unsigned short reducedControlWord =
                static_cast<unsigned short>((originalControlWord & ~precisionMask) |
                                            mode);
            asm volatile("fldcw %0" : : "m"(reducedControlWord));
            const bool rejected = !intervalEnvironmentSupported();
            asm volatile("fldcw %0" : : "m"(originalControlWord));
            expect(rejected,
                   "reduced x87 precision control makes interval arithmetic fail closed");
        }
    }
#endif
}

void testUnsupportedRoundingModeFailsClosed() {
    if (!intervalEnvironmentSupported()) return;
    const int previous = std::fegetround();
    if (std::fesetround(FE_UPWARD) == 0) {
        expect(!intervalAdd({1.0L, 1.0L}, {2.0L, 2.0L}),
               "non-nearest rounding mode is rejected");
        expect(!intervalSubtract({2.0L, 2.0L}, {1.0L, 1.0L}),
               "subtraction also rejects non-nearest rounding mode");
        expect(!intervalMultiply({2.0L, 2.0L}, {3.0L, 3.0L}),
               "multiplication also rejects non-nearest rounding mode");
        expect(!intervalDivide({2.0L, 2.0L}, {1.0L, 1.0L}),
               "division also rejects non-nearest rounding mode");
        expect(!intervalSqrt({4.0L, 4.0L}),
               "square root also rejects non-nearest rounding mode");
        (void)std::fesetround(previous);
    } else {
        expect(false, "test platform can switch floating-point rounding mode");
    }
}

}  // namespace

int main() {
    testConstructionRejectsInvalidBounds();
    testAdditionAndSubtractionEncloseExactValues();
    testExactlyRepresentableOperationsKeepPointIntervals();
    testMultiplicationHandlesSignsAndZero();
    testDivisionRejectsZeroAndEnclosesQuotients();
    testSquareRootRejectsNegativeAndEnclosesBounds();
    testOverflowAndSubnormalAreNotSilent();
    testOutwardExpansionOverflowFailsClosed();
    testMalformedOperandsFailClosed();
    testLongDoubleToDoubleConversionRoundsOutward();
    testSubnormalControlModesFailClosed();
    testRuntimeFlushToZeroModeFailsClosed();
    testRuntimeX87PrecisionControlFailsClosed();
    testUnsupportedRoundingModeFailsClosed();
    if (failures != 0) {
        std::cerr << failures << " interval arithmetic test(s) failed\n";
        return 1;
    }
    std::cout << "All interval arithmetic tests passed\n";
    return 0;
}
