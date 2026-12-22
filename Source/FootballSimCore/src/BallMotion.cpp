#include "FootballSimCore/BallMotion.h"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace footballsim {
namespace {

[[nodiscard]] bool finite(double value) noexcept {
    return std::isfinite(value);
}

void validateVector(const Vec3& value, const char* label) {
    if (!value.isFinite()) {
        throw std::invalid_argument(label);
    }
}

}  // namespace

double Vec3::length() const noexcept {
    return std::hypot(std::hypot(x, y), z);
}

bool Vec3::isFinite() const noexcept {
    return finite(x) && finite(y) && finite(z);
}

BallMotionSimulator::BallMotionSimulator(BallMotionConfig config)
    : config_(config) {
    if (!finite(config_.gravityAcceleration) || config_.gravityAcceleration < 0.0) {
        throw std::invalid_argument("gravityAcceleration must be finite and non-negative");
    }
    if (!finite(config_.groundHeight)) {
        throw std::invalid_argument("groundHeight must be finite");
    }
    if (!finite(config_.restitution) || config_.restitution < 0.0 || config_.restitution > 1.0) {
        throw std::invalid_argument("restitution must be finite and within [0, 1]");
    }
    if (!finite(config_.groundTangentialRetention) ||
        config_.groundTangentialRetention < 0.0 ||
        config_.groundTangentialRetention > 1.0) {
        throw std::invalid_argument("groundTangentialRetention must be finite and within [0, 1]");
    }
}

BallMotionState BallMotionSimulator::step(
    const BallMotionState& state,
    double dtSeconds
) const {
    if (!finite(dtSeconds) || dtSeconds <= 0.0) {
        throw std::invalid_argument("dtSeconds must be finite and positive");
    }
    validateVector(state.position, "ball position must be finite");
    validateVector(state.velocity, "ball velocity must be finite");

    Vec3 nextVelocity = state.velocity;
    nextVelocity.z -= config_.gravityAcceleration * dtSeconds;

    Vec3 nextPosition{
        state.position.x + nextVelocity.x * dtSeconds,
        state.position.y + nextVelocity.y * dtSeconds,
        state.position.z + nextVelocity.z * dtSeconds
    };

    // A single horizontal ground plane is the only contact modeled in this slice.
    if (nextPosition.z < config_.groundHeight) {
        nextPosition.z = config_.groundHeight;
        if (nextVelocity.z < 0.0) {
            nextVelocity.z = -nextVelocity.z * config_.restitution;
            nextVelocity.x *= config_.groundTangentialRetention;
            nextVelocity.y *= config_.groundTangentialRetention;
        }
    }

    const BallMotionState next{nextPosition, nextVelocity};
    if (!next.position.isFinite() || !next.velocity.isFinite()) {
        throw std::overflow_error("ball motion step produced a non-finite state");
    }
    return next;
}

const BallMotionConfig& BallMotionSimulator::config() const noexcept {
    return config_;
}

}  // namespace footballsim
