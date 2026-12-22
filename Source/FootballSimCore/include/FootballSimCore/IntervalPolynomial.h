#pragma once

#include "FootballSimCore/Interval.h"

#include <array>
#include <cstddef>

namespace footballsim::numeric {

// Coefficients are stored in ascending power order.
template <std::size_t N>
[[nodiscard]] Interval evaluatePolynomial(
    const std::array<Interval, N>& coefficients,
    const Interval& domain
) noexcept {
    static_assert(N > 0U, "a polynomial must have at least one coefficient");
    if (!domain.isValid()) return Interval::invalid();
    Interval value = coefficients[N - 1U];
    for (std::size_t i = N - 1U; i > 0U; --i) {
        value = value * domain + coefficients[i - 1U];
        if (!value.isValid()) return Interval::invalid();
    }
    return value;
}

template <std::size_t N>
[[nodiscard]] Interval evaluatePolynomial(
    const std::array<double, N>& coefficients,
    const Interval& domain
) noexcept {
    std::array<Interval, N> enclosed{};
    for (std::size_t i = 0U; i < N; ++i) {
        enclosed[i] = Interval::point(coefficients[i]);
        if (!enclosed[i].isValid()) return Interval::invalid();
    }
    return evaluatePolynomial(enclosed, domain);
}

template <std::size_t N>
[[nodiscard]] std::array<Interval, (N > 1U ? N - 1U : 1U)> derivativeCoefficients(
    const std::array<Interval, N>& coefficients
) noexcept {
    static_assert(N > 0U, "a polynomial must have at least one coefficient");
    std::array<Interval, (N > 1U ? N - 1U : 1U)> derivative{};
    if constexpr (N > 1U) {
        for (std::size_t i = 1U; i < N; ++i) {
            derivative[i - 1U] = coefficients[i] * Interval::point(static_cast<double>(i));
        }
    } else {
        derivative[0] = Interval::point(0.0);
    }
    return derivative;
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
