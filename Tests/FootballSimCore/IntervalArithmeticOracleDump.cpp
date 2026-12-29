#include "FootballSimCore/IntervalArithmetic.h"

#include <cmath>
#include <initializer_list>
#include <iostream>
#include <limits>
#include <string_view>

using footballsim::detail::NumericInterval;
using footballsim::detail::intervalAdd;
using footballsim::detail::intervalDivide;
using footballsim::detail::intervalEnvironmentSupported;
using footballsim::detail::intervalMultiply;
using footballsim::detail::intervalSqrt;
using footballsim::detail::intervalSubtract;

namespace {

void emitExactBinary(long double value) {
    if (value == 0.0L) {
        std::cout << (std::signbit(value) ? "-" : "+") << ",0,0";
        return;
    }

    int exponent = 0;
    long double fraction = std::frexp(std::fabs(value), &exponent);
    const int digits = std::numeric_limits<long double>::digits;
    std::cout << (std::signbit(value) ? "-" : "+") << ',';
    for (int bit = 0; bit < digits; ++bit) {
        fraction *= 2.0L;
        if (fraction >= 1.0L) {
            std::cout << '1';
            fraction -= 1.0L;
        } else {
            std::cout << '0';
        }
    }
    std::cout << ',' << (exponent - digits);
}

void emitRecord(std::string_view operation,
                std::initializer_list<long double> values) {
    std::cout << operation;
    for (const long double value : values) {
        std::cout << '|';
        emitExactBinary(value);
    }
    std::cout << '\n';
}

void emitBinary(std::string_view operation, const NumericInterval& a,
                const NumericInterval& b,
                const std::optional<NumericInterval>& result) {
    if (!result || !result->isValid()) {
        std::cout << operation << "|INVALID\n";
        return;
    }
    emitRecord(operation, {a.lower, a.upper, b.lower, b.upper,
                           result->lower, result->upper});
}

void emitSquare(const NumericInterval& value,
                const std::optional<NumericInterval>& result) {
    if (!result || !result->isValid()) {
        std::cout << "square|INVALID\n";
        return;
    }
    emitRecord("square", {value.lower, value.upper,
                          result->lower, result->upper});
}

void emitSqrt(const NumericInterval& value,
              const std::optional<NumericInterval>& result) {
    if (!result || !result->isValid()) {
        std::cout << "sqrt|INVALID\n";
        return;
    }
    emitRecord("sqrt", {value.lower, value.upper,
                        result->lower, result->upper});
}

}  // namespace

int main() {
    if (!intervalEnvironmentSupported()) return 77;

    const NumericInterval a{0.1L, 0.2L};
    const NumericInterval b{0.3L, 0.4L};
    emitBinary("add", a, b, intervalAdd(a, b));
    emitBinary("subtract", b, a, intervalSubtract(b, a));
    emitBinary("multiply_mixed", {-2.0L, 3.0L}, {-4.0L, 5.0L},
               intervalMultiply({-2.0L, 3.0L}, {-4.0L, 5.0L}));
    emitBinary("divide", {2.0L, 4.0L}, {2.0L, 4.0L},
               intervalDivide({2.0L, 4.0L}, {2.0L, 4.0L}));

    const NumericInterval crossingZero{-0.75L, 1.25L};
    emitSquare(crossingZero, intervalMultiply(crossingZero, crossingZero));
    emitSqrt({0.1L, 9.0L}, intervalSqrt({0.1L, 9.0L}));

    const long double tiny = std::numeric_limits<long double>::denorm_min();
    if (tiny > 0.0L) {
        emitBinary("subnormal_product", {tiny, tiny}, {0.5L, 0.5L},
                   intervalMultiply({tiny, tiny}, {0.5L, 0.5L}));
        emitBinary("underflow_product", {tiny, tiny}, {tiny, tiny},
                   intervalMultiply({tiny, tiny}, {tiny, tiny}));
    }

    const NumericInterval narrowA{0.125L, 0.25L};
    const NumericInterval narrowB{0.5L, 0.75L};
    const NumericInterval wideA{0.0L, 0.5L};
    const NumericInterval wideB{0.25L, 1.0L};
    emitBinary("add_narrow", narrowA, narrowB,
               intervalAdd(narrowA, narrowB));
    emitBinary("add_wide", wideA, wideB, intervalAdd(wideA, wideB));
    return 0;
}
