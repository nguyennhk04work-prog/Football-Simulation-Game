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

BallMotionState integrateConstantAcceleration(
    const BallMotionState& state,
    const Vec3& acceleration,
    double dtSeconds
) {
    validateVector(state.position, "ball position must be finite");
    validateVector(state.velocity, "ball velocity must be finite");
    validateVector(acceleration, "acceleration must be finite");
    if (!finite(dtSeconds) || dtSeconds < 0.0) {
        throw std::invalid_argument("dtSeconds must be finite and non-negative");
    }

    const double halfDtSquared = 0.5 * dtSeconds * dtSeconds;
    const BallMotionState next{
        {
            state.position.x + state.velocity.x * dtSeconds + acceleration.x * halfDtSquared,
            state.position.y + state.velocity.y * dtSeconds + acceleration.y * halfDtSquared,
            state.position.z + state.velocity.z * dtSeconds + acceleration.z * halfDtSquared
        },
        {
            state.velocity.x + acceleration.x * dtSeconds,
            state.velocity.y + acceleration.y * dtSeconds,
            state.velocity.z + acceleration.z * dtSeconds
        }
    };
    if (!next.position.isFinite() || !next.velocity.isFinite()) {
        throw std::overflow_error("constant-acceleration integration produced a non-finite state");
    }
    return next;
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
    if (!finite(config_.rollingDeceleration) || config_.rollingDeceleration < 0.0) {
        throw std::invalid_argument("rollingDeceleration must be finite and non-negative");
    }
}

BallMotionState BallMotionSimulator::step(
    const BallMotionState& state,
    double dtSeconds
) const {
    return stepWithEvents(state, dtSeconds).state;
}

BallMotionState BallMotionSimulator::applyImpulse(
    const BallMotionState& state,
    const Vec3& impulse,
    double mass
) const {
    validateVector(state.position, "ball position must be finite");
    validateVector(state.velocity, "ball velocity must be finite");
    validateVector(impulse, "impulse must be finite");
    if (!finite(mass) || mass <= 0.0) {
        throw std::invalid_argument("mass must be finite and positive");
    }

    const Vec3 nextVelocity{
        state.velocity.x + impulse.x / mass,
        state.velocity.y + impulse.y / mass,
        state.velocity.z + impulse.z / mass
    };
    if (!nextVelocity.isFinite()) {
        throw std::overflow_error("impulse application produced a non-finite velocity");
    }
    return {state.position, nextVelocity};
}

BallMotionStepResult BallMotionSimulator::stepWithEvents(
    const BallMotionState& state,
    double dtSeconds
) const {
    if (!finite(dtSeconds) || dtSeconds <= 0.0) {
        throw std::invalid_argument("dtSeconds must be finite and positive");
    }
    validateVector(state.position, "ball position must be finite");
    validateVector(state.velocity, "ball velocity must be finite");

    Vec3 nextVelocity = state.velocity;
    Vec3 nextPosition{};

    // Resting contact is handled separately from impact so gravity does not
    // create a repeated artificial bounce on every fixed step.
    const bool restingOnGround =
        state.position.z <= config_.groundHeight && state.velocity.z <= 0.0;
    bool groundImpact = false;
    GroundImpactEvent impactEvent{};
    if (restingOnGround) {
        nextPosition.z = config_.groundHeight;
        nextVelocity.z = 0.0;

        const double horizontalSpeed = std::hypot(nextVelocity.x, nextVelocity.y);
        const double speedAfterRolling =
            std::max(0.0, horizontalSpeed - config_.rollingDeceleration * dtSeconds);
        if (horizontalSpeed > 0.0) {
            const double scale = speedAfterRolling / horizontalSpeed;
            nextVelocity.x *= scale;
            nextVelocity.y *= scale;
        }
    } else {
        nextVelocity.z -= config_.gravityAcceleration * dtSeconds;
        nextPosition = {
            state.position.x + nextVelocity.x * dtSeconds,
            state.position.y + nextVelocity.y * dtSeconds,
            state.position.z + nextVelocity.z * dtSeconds
        };

        // A single horizontal ground plane is the only impact surface modeled.
        if (nextPosition.z <= config_.groundHeight) {
            nextPosition.z = config_.groundHeight;
            if (nextVelocity.z < 0.0) {
                groundImpact = true;
                impactEvent.contactPoint = nextPosition;
                impactEvent.incomingVelocity = nextVelocity;
                nextVelocity.z = -nextVelocity.z * config_.restitution;
                nextVelocity.x *= config_.groundTangentialRetention;
                nextVelocity.y *= config_.groundTangentialRetention;
                impactEvent.outgoingVelocity = nextVelocity;
                impactEvent.normalVelocityChange =
                    nextVelocity.z - impactEvent.incomingVelocity.z;
            }
        }
    }

    const BallMotionState next{nextPosition, nextVelocity};
    if (!next.position.isFinite() || !next.velocity.isFinite()) {
        throw std::overflow_error("ball motion step produced a non-finite state");
    }
    return {next, groundImpact, restingOnGround, impactEvent};
}

const BallMotionConfig& BallMotionSimulator::config() const noexcept {
    return config_;
}

}  // namespace footballsim
