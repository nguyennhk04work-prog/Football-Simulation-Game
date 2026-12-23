#include "FootballSimCore/PlayerMotion.h"

#include <algorithm>
#include <cmath>
#include <limits>

namespace footballsim {
namespace {

[[nodiscard]] bool finite(double value) noexcept {
    return std::isfinite(value);
}

[[nodiscard]] Vec2 clampMagnitude(Vec2 value, double maximum) noexcept {
    const double componentScale = std::max(std::abs(value.x), std::abs(value.y));
    if (componentScale == 0.0 || maximum == 0.0) {
        return {};
    }

    // Normalize before computing the norm. hypot(DBL_MAX, DBL_MAX) is
    // mathematically larger than DBL_MAX and would otherwise become infinity,
    // making the usual maximum / magnitude scaling collapse to zero or NaN.
    const Vec2 normalized{value.x / componentScale, value.y / componentScale};
    const double normalizedMagnitude = std::hypot(normalized.x, normalized.y);
    if (componentScale <= maximum / normalizedMagnitude) {
        return value;
    }
    const double scale = maximum / normalizedMagnitude;
    return {normalized.x * scale, normalized.y * scale};
}

[[nodiscard]] double multiplyFiniteOrThrow(double lhs, double rhs, const char* label) {
    if (lhs != 0.0 && rhs != 0.0 &&
        std::abs(lhs) > std::numeric_limits<double>::max() / std::abs(rhs)) {
        throw std::overflow_error(label);
    }
    const double result = lhs * rhs;
    if (!finite(result)) {
        throw std::overflow_error(label);
    }
    return result;
}

[[nodiscard]] double addFiniteOrThrow(double lhs, double rhs, const char* label) {
    const double maximum = std::numeric_limits<double>::max();
    if ((rhs > 0.0 && lhs > maximum - rhs) ||
        (rhs < 0.0 && lhs < -maximum - rhs)) {
        throw std::overflow_error(label);
    }
    const double result = lhs + rhs;
    if (!finite(result)) {
        throw std::overflow_error(label);
    }
    return result;
}

void validateVector(const Vec2& value, const char* label) {
    if (!value.isFinite()) {
        throw std::invalid_argument(label);
    }
}

}  // namespace

double Vec2::length() const noexcept {
    return std::hypot(x, y);
}

bool Vec2::isFinite() const noexcept {
    return finite(x) && finite(y);
}

PlayerMotionSimulator::PlayerMotionSimulator(MovementConfig config)
    : config_(config) {
    if (!finite(config_.maxAcceleration) || config_.maxAcceleration < 0.0) {
        throw std::invalid_argument("maxAcceleration must be finite and non-negative");
    }
    if (!finite(config_.maxSpeed) || config_.maxSpeed < 0.0) {
        throw std::invalid_argument("maxSpeed must be finite and non-negative");
    }
    if (!finite(config_.maxTurnRateRadiansPerSecond) || config_.maxTurnRateRadiansPerSecond < 0.0) {
        throw std::invalid_argument("maxTurnRateRadiansPerSecond must be finite and non-negative");
    }
    if (!finite(config_.maxBrakingDeceleration) || config_.maxBrakingDeceleration < 0.0) {
        throw std::invalid_argument("maxBrakingDeceleration must be finite and non-negative");
    }
}

PlayerMotionState PlayerMotionSimulator::step(
    const PlayerMotionState& state,
    const MovementInput& input,
    double dtSeconds
) const {
    if (!finite(dtSeconds) || dtSeconds <= 0.0) {
        throw std::invalid_argument("dtSeconds must be finite and positive");
    }
    validateVector(state.position, "position must be finite");
    validateVector(state.velocity, "velocity must be finite");
    validateVector(input.requestedAcceleration, "requested acceleration must be finite");
    if (!finite(state.headingRadians)) {
        throw std::invalid_argument("headingRadians must be finite");
    }
    if (input.desiredHeadingRadians && !finite(*input.desiredHeadingRadians)) {
        throw std::invalid_argument("desired heading must be finite");
    }
    if (!finite(input.brakingIntensity) || input.brakingIntensity < 0.0 || input.brakingIntensity > 1.0) {
        throw std::invalid_argument("brakingIntensity must be finite and within [0, 1]");
    }

    const Vec2 acceleration = clampMagnitude(
        input.requestedAcceleration,
        config_.maxAcceleration
    );

    const double accelerationDeltaX = multiplyFiniteOrThrow(
        acceleration.x, dtSeconds, "acceleration integration overflowed");
    const double accelerationDeltaY = multiplyFiniteOrThrow(
        acceleration.y, dtSeconds, "acceleration integration overflowed");
    Vec2 nextVelocity{
        addFiniteOrThrow(state.velocity.x, accelerationDeltaX,
                         "velocity integration overflowed"),
        addFiniteOrThrow(state.velocity.y, accelerationDeltaY,
                         "velocity integration overflowed")
    };
    nextVelocity = clampMagnitude(nextVelocity, config_.maxSpeed);

    // Braking opposes the post-acceleration velocity and cannot reverse it.
    // This keeps the prototype's braking semantics explicit and deterministic.
    if (input.brakingIntensity > 0.0) {
        const double speedBeforeBraking = nextVelocity.length();
        const double effectiveDeceleration =
            config_.maxBrakingDeceleration * input.brakingIntensity;
        // Compare against stopping time before multiplying by dt. This avoids
        // overflow for very large finite timesteps while preserving the
        // no-reversal braking contract.
        const double stoppingTime = effectiveDeceleration > 0.0
            ? speedBeforeBraking / effectiveDeceleration
            : std::numeric_limits<double>::infinity();
        const double speedAfterBraking = dtSeconds >= stoppingTime
            ? 0.0
            : speedBeforeBraking - effectiveDeceleration * dtSeconds;
        if (speedBeforeBraking > 0.0) {
            const double scale = speedAfterBraking / speedBeforeBraking;
            nextVelocity = {nextVelocity.x * scale, nextVelocity.y * scale};
        }
    }

    double nextHeading = state.headingRadians;
    if (input.desiredHeadingRadians) {
        constexpr double twoPi = 6.28318530717958647692;
        // Reduce each finite angle before subtraction so opposite-sign,
        // near-DBL_MAX inputs cannot overflow the angular difference.
        const double desired = std::remainder(*input.desiredHeadingRadians, twoPi);
        const double current = std::remainder(state.headingRadians, twoPi);
        const double shortestDelta = std::remainder(desired - current, twoPi);
        const double turnRate = config_.maxTurnRateRadiansPerSecond;
        const double absoluteDelta = std::abs(shortestDelta);
        // Compare time-to-target before multiplying. The product turnRate * dt
        // may overflow even though the correct bounded angular result is finite.
        const double timeToTarget = turnRate > 0.0
            ? absoluteDelta / turnRate
            : std::numeric_limits<double>::infinity();
        const double appliedTurn = dtSeconds >= timeToTarget
            ? shortestDelta
            : std::copysign(turnRate * dtSeconds, shortestDelta);
        nextHeading = std::remainder(current + appliedTurn, twoPi);
    }

    // Semi-implicit Euler: update velocity first, then position.
    const double displacementX = multiplyFiniteOrThrow(
        nextVelocity.x, dtSeconds, "position integration overflowed");
    const double displacementY = multiplyFiniteOrThrow(
        nextVelocity.y, dtSeconds, "position integration overflowed");
    const PlayerMotionState next{
        {
            addFiniteOrThrow(state.position.x, displacementX,
                             "position integration overflowed"),
            addFiniteOrThrow(state.position.y, displacementY,
                             "position integration overflowed")
        },
        nextVelocity,
        nextHeading
    };

    if (!next.position.isFinite() || !next.velocity.isFinite() || !finite(next.headingRadians)) {
        throw std::overflow_error("motion step produced a non-finite state");
    }
    return next;
}

const MovementConfig& PlayerMotionSimulator::config() const noexcept {
    return config_;
}

}  // namespace footballsim
