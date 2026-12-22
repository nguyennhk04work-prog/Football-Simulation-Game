#pragma once

#include "FootballSimCore/IntervalPolynomial.h"

#include <array>
#include <cstddef>

namespace footballsim::numeric {

enum class RootIsolationStatus {
    NoRoot,
    RootBracket,
    Uncertain
};

struct RootIsolationResult {
    RootIsolationStatus status{RootIsolationStatus::Uncertain};
    Interval timeBracket{Interval::invalid()};
};

namespace detail {
enum class DefiniteSign { Negative, Positive, ContainsZero, Invalid };

[[nodiscard]] inline DefiniteSign signOf(const Interval& value) noexcept {
    if (!value.isValid()) return DefiniteSign::Invalid;
    if (value.upper() < 0.0) return DefiniteSign::Negative;
    if (value.lower() > 0.0) return DefiniteSign::Positive;
    return DefiniteSign::ContainsZero;
}

template <std::size_t N>
[[nodiscard]] RootIsolationResult isolateMonotonic(
    const std::array<Interval, N>& coefficients,
    double lower,
    double upper,
    double tolerance
) noexcept {
    double lo = lower;
    double hi = upper;
    auto lowValue = signOf(evaluatePolynomial(coefficients, Interval::point(lo)));
    auto highValue = signOf(evaluatePolynomial(coefficients, Interval::point(hi)));
    if (lowValue == DefiniteSign::Invalid || highValue == DefiniteSign::Invalid) {
        return {RootIsolationStatus::Uncertain, Interval::invalid()};
    }
    if (lowValue == DefiniteSign::ContainsZero ||
        highValue == DefiniteSign::ContainsZero) {
        return {RootIsolationStatus::Uncertain, Interval::bounds(lo, hi)};
    }
    if (lowValue == highValue) {
        return {RootIsolationStatus::NoRoot, Interval::invalid()};
    }

    for (unsigned iteration = 0U; iteration < 256U && hi - lo > tolerance; ++iteration) {
        const double mid = lo * 0.5 + hi * 0.5;
        if (!(mid > lo && mid < hi)) {
            return {RootIsolationStatus::Uncertain, Interval::bounds(lo, hi)};
        }
        const auto midValue = signOf(
            evaluatePolynomial(coefficients, Interval::point(mid)));
        if (midValue == DefiniteSign::Invalid) {
            return {RootIsolationStatus::Uncertain, Interval::bounds(lo, hi)};
        }
        if (midValue == DefiniteSign::ContainsZero) {
            return hi - lo <= tolerance
                ? RootIsolationResult{RootIsolationStatus::RootBracket, Interval::bounds(lo, hi)}
                : RootIsolationResult{RootIsolationStatus::Uncertain, Interval::bounds(lo, hi)};
        }
        if (midValue == lowValue) {
            lo = mid;
            lowValue = midValue;
        } else {
            hi = mid;
        }
    }
    if (hi - lo > tolerance) {
        return {RootIsolationStatus::Uncertain, Interval::bounds(lo, hi)};
    }
    return {RootIsolationStatus::RootBracket, Interval::bounds(lo, hi)};
}

template <std::size_t N>
[[nodiscard]] RootIsolationResult isolateRecursive(
    const std::array<Interval, N>& coefficients,
    double lower,
    double upper,
    double tolerance,
    unsigned depth,
    unsigned maxDepth
) noexcept {
    const Interval domain = Interval::bounds(lower, upper);
    const Interval range = evaluatePolynomial(coefficients, domain);
    if (!range.isValid()) return {RootIsolationStatus::Uncertain, Interval::invalid()};
    if (range.upper() < 0.0 || range.lower() > 0.0) {
        return {RootIsolationStatus::NoRoot, Interval::invalid()};
    }

    const auto derivative = derivativeCoefficients(coefficients);
    const Interval slope = evaluatePolynomial(derivative, domain);
    if (!slope.isValid()) return {RootIsolationStatus::Uncertain, Interval::invalid()};
    if (slope.upper() < 0.0 || slope.lower() > 0.0) {
        return isolateMonotonic(coefficients, lower, upper, tolerance);
    }

    if (depth >= maxDepth || upper - lower <= tolerance) {
        return {RootIsolationStatus::Uncertain, domain};
    }
    const double mid = lower * 0.5 + upper * 0.5;
    if (!(mid > lower && mid < upper)) {
        return {RootIsolationStatus::Uncertain, domain};
    }

    const auto left = isolateRecursive(
        coefficients, lower, mid, tolerance, depth + 1U, maxDepth);
    if (left.status != RootIsolationStatus::NoRoot) return left;
    return isolateRecursive(coefficients, mid, upper, tolerance, depth + 1U, maxDepth);
}
template <typename EnclosureFunction>
[[nodiscard]] RootIsolationResult isolateFirstZeroRecursive(
    EnclosureFunction& enclosure,
    double lower,
    double upper,
    double tolerance,
    unsigned depth,
    unsigned maxDepth
) noexcept {
    const Interval domain = Interval::bounds(lower, upper);
    const Interval range = enclosure(domain);
    if (!range.isValid()) return {RootIsolationStatus::Uncertain, Interval::invalid()};
    if (range.lower() > 0.0) {
        return {RootIsolationStatus::NoRoot, Interval::invalid()};
    }
    if (range.upper() < 0.0) {
        return {RootIsolationStatus::Uncertain, domain};
    }

    const auto lowSign = signOf(enclosure(Interval::point(lower)));
    const auto highSign = signOf(enclosure(Interval::point(upper)));
    if (lowSign == DefiniteSign::Invalid || highSign == DefiniteSign::Invalid ||
        lowSign == DefiniteSign::ContainsZero) {
        return {RootIsolationStatus::Uncertain, domain};
    }

    if (lowSign == DefiniteSign::Positive && highSign == DefiniteSign::Negative) {
        if (upper - lower <= tolerance) {
            return {RootIsolationStatus::RootBracket, domain};
        }
    } else if (lowSign == DefiniteSign::Negative) {
        return {RootIsolationStatus::Uncertain, domain};
    }

    if (depth >= maxDepth || upper - lower <= tolerance) {
        return {RootIsolationStatus::Uncertain, domain};
    }
    const double mid = lower * 0.5 + upper * 0.5;
    if (!(mid > lower && mid < upper)) {
        return {RootIsolationStatus::Uncertain, domain};
    }
    const auto left = isolateFirstZeroRecursive(
        enclosure, lower, mid, tolerance, depth + 1U, maxDepth);
    if (left.status != RootIsolationStatus::NoRoot) return left;
    return isolateFirstZeroRecursive(
        enclosure, mid, upper, tolerance, depth + 1U, maxDepth);
}

}  // namespace detail

// Returns NoRoot only when interval evaluation excludes zero over every
// subdomain. A simple sign-changing root is returned as a certified bracket.
// Tangencies, boundary-zero ambiguity and exhausted precision/budget return
// Uncertain; they are never silently classified as NoRoot.
template <std::size_t N>
[[nodiscard]] RootIsolationResult isolateFirstPolynomialRoot(
    const std::array<Interval, N>& coefficients,
    double lower,
    double upper,
    double timeTolerance = 1e-12,
    unsigned maxDepth = 80U
) noexcept {
    static_assert(N > 0U, "a polynomial must have at least one coefficient");
    if (!Interval::environmentSupported() || !std::isfinite(lower) ||
        !std::isfinite(upper) || lower > upper || !std::isfinite(timeTolerance) ||
        timeTolerance <= 0.0 || maxDepth == 0U) {
        return {RootIsolationStatus::Uncertain, Interval::invalid()};
    }
    for (const auto& coefficient : coefficients) {
        if (!coefficient.isValid()) {
            return {RootIsolationStatus::Uncertain, Interval::invalid()};
        }
    }
    if (lower == upper) {
        const auto value = detail::signOf(
            evaluatePolynomial(coefficients, Interval::point(lower)));
        return {value == detail::DefiniteSign::Negative ||
                        value == detail::DefiniteSign::Positive
                    ? RootIsolationStatus::NoRoot
                    : RootIsolationStatus::Uncertain,
                Interval::bounds(lower, upper)};
    }
    return detail::isolateRecursive(
        coefficients, lower, upper, timeTolerance, 0U, maxDepth);
}


template <typename EnclosureFunction>
[[nodiscard]] RootIsolationResult isolateFirstZero(
    EnclosureFunction enclosure,
    double lower,
    double upper,
    double timeTolerance = 1e-12,
    unsigned maxDepth = 80U
) noexcept {
    if (!Interval::environmentSupported() || !std::isfinite(lower) ||
        !std::isfinite(upper) || lower > upper || !std::isfinite(timeTolerance) ||
        timeTolerance <= 0.0 || maxDepth == 0U) {
        return {RootIsolationStatus::Uncertain, Interval::invalid()};
    }
    if (lower == upper) {
        const auto value = detail::signOf(enclosure(Interval::point(lower)));
        return {value == detail::DefiniteSign::Negative ||
                        value == detail::DefiniteSign::Positive
                    ? RootIsolationStatus::NoRoot
                    : RootIsolationStatus::Uncertain,
                Interval::bounds(lower, upper)};
    }
    return detail::isolateFirstZeroRecursive(
        enclosure, lower, upper, timeTolerance, 0U, maxDepth);
}

}  // namespace footballsim::numeric
