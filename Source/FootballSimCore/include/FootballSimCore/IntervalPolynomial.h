#pragma once

#include "FootballSimCore/IntervalArithmetic.h"
#include "FootballSimCore/ExactDyadic.h"

#include <array>
#include <optional>

namespace footballsim::detail {

using IntervalPolynomial = std::array<NumericInterval, 5>;

// Exact sign evaluation for point-valued coefficients and a point argument.
// If any coefficient is an interval rather than a point, or the bounded exact
// arithmetic budget is exceeded, no sign is claimed.
[[nodiscard]] inline std::optional<int> evaluatePolynomialPointExactSign(
    const IntervalPolynomial& coefficients,
    long double x,
    const numerics::ResourceLimits& limits = {}) {
    using numerics::ExactDyadic;
    using numerics::fromLongDoubleExact;
    using numerics::multiplyExact;
    using numerics::addExact;

    const auto exactX = fromLongDoubleExact(x, limits);
    if (!exactX.hasValue()) return std::nullopt;

    auto exactResult = fromLongDoubleExact(coefficients[4].lower, limits);
    if (!exactResult.hasValue() ||
        coefficients[4].lower != coefficients[4].upper) return std::nullopt;

    for (int i = 3; i >= 0; --i) {
        const auto& coefficient = coefficients[static_cast<std::size_t>(i)];
        if (!coefficient.isValid() || coefficient.lower != coefficient.upper) {
            return std::nullopt;
        }
        const auto exactCoefficient = fromLongDoubleExact(coefficient.lower, limits);
        if (!exactCoefficient.hasValue()) return std::nullopt;

        const auto product = multiplyExact(exactResult.value, exactX.value, limits);
        if (!product.hasValue()) return std::nullopt;
        exactResult = addExact(product.value, exactCoefficient.value, limits);
        if (!exactResult.hasValue()) return std::nullopt;
    }

    if (exactResult.value.significand < 0) return -1;
    if (exactResult.value.significand > 0) return 1;
    return 0;
}

// Horner enclosure for a polynomial of degree at most four.
// Coefficients are stored in ascending power order: c[0] + c[1]x + ... + c[4]x^4.
// The returned interval is conservative; dependency overestimation is expected.
[[nodiscard]] inline std::optional<NumericInterval> evaluatePolynomialInterval(
    const IntervalPolynomial& coefficients, const NumericInterval& x) noexcept {
    NumericInterval result = coefficients[4];
    for (int i = 3; i >= 0; --i) {
        const auto product = intervalMultiply(result, x);
        if (!product) return std::nullopt;
        const auto sum = intervalAdd(*product, coefficients[static_cast<std::size_t>(i)]);
        if (!sum) return std::nullopt;
        result = *sum;
    }
    return result;
}

[[nodiscard]] inline std::optional<IntervalPolynomial> derivativePolynomialInterval(
    const IntervalPolynomial& coefficients) noexcept {
    IntervalPolynomial derivative{};
    derivative[0] = {0.0L, 0.0L};
    for (std::size_t i = 1; i < coefficients.size(); ++i) {
        if (coefficients[i].lower == 0.0L &&
            coefficients[i].upper == 0.0L) {
            derivative[i - 1] = {0.0L, 0.0L};
            continue;
        }
        const NumericInterval multiplier{static_cast<long double>(i),
                                         static_cast<long double>(i)};
        const auto scaled = intervalMultiply(coefficients[i], multiplier);
        if (!scaled) return std::nullopt;
        derivative[i - 1] = *scaled;
    }
    return derivative;
}

}  // namespace footballsim::detail
