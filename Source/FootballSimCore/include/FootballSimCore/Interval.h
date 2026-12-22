#pragma once

#include <algorithm>
#include <cfenv>
#include <cmath>
#include <iterator>
#include <limits>

namespace footballsim::numeric {

// Closed interval with conservative outward-rounded bounds.
// Arithmetic assumes IEC 60559 / IEEE-754 operations in round-to-nearest mode,
// without fast-math reassociation or uncontrolled contraction.
class Interval final {
public:
    constexpr Interval() noexcept = default;

    [[nodiscard]] static Interval point(double value) noexcept {
        if (!std::isfinite(value)) return invalid();
        return Interval(value, value, true);
    }

    [[nodiscard]] static Interval bounds(double lower, double upper) noexcept {
        if (!std::isfinite(lower) || !std::isfinite(upper) || lower > upper) {
            return invalid();
        }
        return Interval(lower, upper, true);
    }

    [[nodiscard]] static constexpr Interval invalid() noexcept {
        return Interval(0.0, 0.0, false);
    }

    [[nodiscard]] static bool environmentSupported() noexcept {
        return std::numeric_limits<double>::is_iec559 &&
               std::fegetround() == FE_TONEAREST;
    }

    [[nodiscard]] constexpr bool isValid() const noexcept { return valid_; }
    [[nodiscard]] constexpr double lower() const noexcept { return lower_; }
    [[nodiscard]] constexpr double upper() const noexcept { return upper_; }
    [[nodiscard]] constexpr bool contains(double value) const noexcept {
        return valid_ && value >= lower_ && value <= upper_;
    }
    [[nodiscard]] constexpr bool containsZero() const noexcept {
        return valid_ && lower_ <= 0.0 && upper_ >= 0.0;
    }
    [[nodiscard]] constexpr bool isPoint() const noexcept {
        return valid_ && lower_ == upper_;
    }

    [[nodiscard]] double midpoint() const noexcept {
        if (!valid_) return std::numeric_limits<double>::quiet_NaN();
        return lower_ * 0.5 + upper_ * 0.5;
    }

    friend Interval operator+(const Interval& a, const Interval& b) noexcept {
        if (!a.valid_ || !b.valid_ || !environmentSupported()) return invalid();
        return outward(a.lower_ + b.lower_, a.upper_ + b.upper_);
    }

    friend Interval operator-(const Interval& a, const Interval& b) noexcept {
        if (!a.valid_ || !b.valid_ || !environmentSupported()) return invalid();
        return outward(a.lower_ - b.upper_, a.upper_ - b.lower_);
    }

    friend Interval operator-(const Interval& value) noexcept {
        if (!value.valid_ || !environmentSupported()) return invalid();
        return bounds(-value.upper_, -value.lower_);
    }

    friend Interval operator*(const Interval& a, const Interval& b) noexcept {
        if (!a.valid_ || !b.valid_) return invalid();
        const double products[] = {
            a.lower_ * b.lower_, a.lower_ * b.upper_,
            a.upper_ * b.lower_, a.upper_ * b.upper_
        };
        for (double value : products) if (!std::isfinite(value)) return invalid();
        const auto [minimum, maximum] = std::minmax_element(
            std::begin(products), std::end(products));
        return outward(*minimum, *maximum);
    }

    friend Interval operator/(const Interval& a, const Interval& b) noexcept {
        if (!a.valid_ || !b.valid_ || !environmentSupported() || b.containsZero()) return invalid();
        const double quotients[] = {
            a.lower_ / b.lower_, a.lower_ / b.upper_,
            a.upper_ / b.lower_, a.upper_ / b.upper_
        };
        for (double value : quotients) if (!std::isfinite(value)) return invalid();
        const auto [minimum, maximum] = std::minmax_element(
            std::begin(quotients), std::end(quotients));
        return outward(*minimum, *maximum);
    }


    [[nodiscard]] friend Interval square(const Interval& value) noexcept {
        if (!value.valid_ || !environmentSupported()) return invalid();
        const double a = value.lower_ * value.lower_;
        const double b = value.upper_ * value.upper_;
        if (!std::isfinite(a) || !std::isfinite(b)) return invalid();
        const double upper = std::nextafter(
            std::max(a, b), std::numeric_limits<double>::infinity());
        if (!std::isfinite(upper)) return invalid();
        const double lower = value.containsZero()
            ? 0.0
            : std::nextafter(std::min(a, b), -std::numeric_limits<double>::infinity());
        if (!std::isfinite(lower)) return invalid();
        return bounds(lower, upper);
    }

    [[nodiscard]] friend Interval sqrt(const Interval& value) noexcept {
        if (!value.valid_ || !environmentSupported() || value.lower_ < 0.0) return invalid();
        const double lower = std::sqrt(value.lower_);
        const double upper = std::sqrt(value.upper_);
        if (!std::isfinite(lower) || !std::isfinite(upper)) return invalid();
        return outward(lower, upper);
    }

private:
    constexpr Interval(double lower, double upper, bool valid) noexcept
        : lower_(lower), upper_(upper), valid_(valid) {}

    [[nodiscard]] static Interval outward(double lower, double upper) noexcept {
        if (!environmentSupported() || !std::isfinite(lower) || !std::isfinite(upper) || lower > upper) {
            return invalid();
        }
        const double down = std::nextafter(lower, -std::numeric_limits<double>::infinity());
        const double up = std::nextafter(upper, std::numeric_limits<double>::infinity());
        if (!std::isfinite(down) || !std::isfinite(up)) return invalid();
        return bounds(down, up);
    }

    double lower_{};
    double upper_{};
    bool valid_{true};
};

}  // namespace footballsim::numeric
