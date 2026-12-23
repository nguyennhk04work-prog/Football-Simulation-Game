#pragma once

#include "FootballSimCore/IntervalArithmetic.h"

#include <array>
#include <optional>

namespace footballsim::detail {

using IntervalPolynomial = std::array<NumericInterval, 5>;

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
        const NumericInterval multiplier{static_cast<long double>(i),
                                         static_cast<long double>(i)};
        const auto scaled = intervalMultiply(coefficients[i], multiplier);
        if (!scaled) return std::nullopt;
        derivative[i - 1] = *scaled;
    }
    return derivative;
}

}  // namespace footballsim::detail
