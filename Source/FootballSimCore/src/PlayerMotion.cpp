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

    const Vec2 acceleration = clampMagnitude(
        input.requestedAcceleration,
        config_.maxAcceleration
    );

    Vec2 nextVelocity{
        state.velocity.x + acceleration.x * dtSeconds,
        state.velocity.y + acceleration.y * dtSeconds
    };
    nextVelocity = clampMagnitude(nextVelocity, config_.maxSpeed);

    // Semi-implicit Euler: update velocity first, then position.
    const PlayerMotionState next{
        {
            state.position.x + nextVelocity.x * dtSeconds,
            state.position.y + nextVelocity.y * dtSeconds
        },
        nextVelocity
    };

    if (!next.position.isFinite() || !next.velocity.isFinite()) {
        throw std::overflow_error("motion step produced a non-finite state");
    }
    return next;
}

const MovementConfig& PlayerMotionSimulator::config() const noexcept {
    return config_;
}

}  // namespace footballsim
