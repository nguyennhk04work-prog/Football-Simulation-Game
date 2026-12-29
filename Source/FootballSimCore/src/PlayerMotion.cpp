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
    const double magnitude = value.length();
    if (magnitude <= maximum || magnitude == 0.0) {
        return value;
    }
    const double scale = maximum / magnitude;
    return {value.x * scale, value.y * scale};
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
    if (!finite(config_.naturalDeceleration) || config_.naturalDeceleration < 0.0) {
        throw std::invalid_argument("naturalDeceleration must be finite and non-negative");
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

    Vec2 requestedAcceleration = input.requestedAcceleration;
    if (config_.accelerationUsesHeading) {
        const double cosine = std::cos(state.headingRadians);
        const double sine = std::sin(state.headingRadians);
        requestedAcceleration = {
            requestedAcceleration.x * cosine - requestedAcceleration.y * sine,
            requestedAcceleration.x * sine + requestedAcceleration.y * cosine
        };
    }
    const Vec2 acceleration = clampMagnitude(requestedAcceleration, config_.maxAcceleration);

    Vec2 nextVelocity{
        state.velocity.x + acceleration.x * dtSeconds,
        state.velocity.y + acceleration.y * dtSeconds
    };
    nextVelocity = clampMagnitude(nextVelocity, config_.maxSpeed);

    // Active braking takes precedence over passive damping.
    const double speedBeforeDeceleration = nextVelocity.length();
    double deceleration = 0.0;
    if (input.brakingIntensity > 0.0) {
        deceleration = config_.maxBrakingDeceleration * input.brakingIntensity;
    } else if (input.requestedAcceleration.length() == 0.0) {
        deceleration = config_.naturalDeceleration;
    }
    if (deceleration > 0.0 && speedBeforeDeceleration > 0.0) {
        const double speedAfterDeceleration = std::max(
            0.0, speedBeforeDeceleration - deceleration * dtSeconds);
        const double scale = speedAfterDeceleration / speedBeforeDeceleration;
        nextVelocity = {nextVelocity.x * scale, nextVelocity.y * scale};
    }

    double nextHeading = state.headingRadians;
    if (input.desiredHeadingRadians) {
        constexpr double twoPi = 6.28318530717958647692;
        const double shortestDelta = std::remainder(*input.desiredHeadingRadians - state.headingRadians, twoPi);
        const double maximumTurn = config_.maxTurnRateRadiansPerSecond * dtSeconds;
        const double appliedTurn = std::clamp(shortestDelta, -maximumTurn, maximumTurn);
        nextHeading = std::remainder(state.headingRadians + appliedTurn, twoPi);
    }

    // Semi-implicit Euler: update velocity first, then position.
    const PlayerMotionState next{
        {
            state.position.x + nextVelocity.x * dtSeconds,
            state.position.y + nextVelocity.y * dtSeconds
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
