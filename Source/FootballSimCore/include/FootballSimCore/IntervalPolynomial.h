#pragma once

#include "FootballSimCore/Interval.h"

#include <array>
#include <cstddef>

namespace footballsim::numeric {

// Coefficients are stored in ascending power order:
// c[0] + c[1] * x + ... + c[N-1] * x^(N-1).
template <std::size_t N>
[[nodiscard]] Interval evaluatePolynomial(
    const std::array<double, N>& coefficients,
    const Interval& domain
) noexcept {
    static_assert(N > 0U, "a polynomial must have at least one coefficient");
    if (!domain.isValid()) return Interval::invalid();
    Interval value = Interval::point(coefficients[N - 1U]);
    for (std::size_t i = N - 1U; i > 0U; --i) {
        value = value * domain + Interval::point(coefficients[i - 1U]);
        if (!value.isValid()) return Interval::invalid();
    }
    return value;
}

template <std::size_t N>
[[nodiscard]] std::array<double, (N > 1U ? N - 1U : 1U)> derivativeCoefficients(
    const std::array<double, N>& coefficients
) noexcept {
    static_assert(N > 0U, "a polynomial must have at least one coefficient");
    std::array<double, (N > 1U ? N - 1U : 1U)> derivative{};
    if constexpr (N > 1U) {
        for (std::size_t i = 1U; i < N; ++i) {
            derivative[i - 1U] = static_cast<double>(i) * coefficients[i];
        }
    }
    return derivative;
}

}  // namespace footballsim::numeric
