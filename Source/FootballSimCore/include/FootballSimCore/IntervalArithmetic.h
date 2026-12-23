#pragma once

#include <algorithm>
#include <cfenv>
#include <cmath>
#include <limits>
#include <optional>

namespace footballsim::detail {

// Conservative finite interval for strict IEEE-754 arithmetic.
// Every arithmetic operation expands its rounded endpoint by one representable
// value. Unsupported/non-finite arithmetic is reported as nullopt, never as a
// finite interval that could be mistaken for a proof.
// This first implementation slice is a guarded engineering primitive, not yet
// a cross-platform proof. Callers fail closed unless the platform advertises
// IEC 60559 long double and the active rounding mode is round-to-nearest.
[[nodiscard]] inline bool intervalEnvironmentSupported() noexcept {
    return std::numeric_limits<long double>::is_iec559 &&
           std::fegetround() == FE_TONEAREST;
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
    return outwardInterval(lo, hi);
}

[[nodiscard]] inline std::optional<NumericInterval> intervalSubtract(
    const NumericInterval& a, const NumericInterval& b) noexcept {
    if (!intervalEnvironmentSupported() || !a.isValid() || !b.isValid()) return std::nullopt;
    const long double lo = a.lower - b.upper;
    const long double hi = a.upper - b.lower;
    if (!std::isfinite(lo) || !std::isfinite(hi)) return std::nullopt;
    return NumericInterval{roundDown(lo), roundUp(hi)};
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
    return NumericInterval{roundDown(lo), roundUp(hi)};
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
    return NumericInterval{roundDown(lo), roundUp(hi)};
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
