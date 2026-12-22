#include "FootballSimCore/BallInteraction.h"

#include <cmath>
#include <stdexcept>

namespace footballsim {
namespace {

[[nodiscard]] bool finite(double value) noexcept {
    return std::isfinite(value);
}

}  // namespace

BallActionResult applyBallAction(const BallActionInput& input) {
    if (!input.ball.position.isFinite() || !input.ball.velocity.isFinite() ||
        !input.playerVelocity.isFinite() || !input.strikeImpulse.isFinite()) {
        throw std::invalid_argument("ball, player velocity and strike impulse must be finite");
    }
    if (!finite(input.ballMass) || input.ballMass <= 0.0) {
        throw std::invalid_argument("ballMass must be finite and positive");
    }

    BallActionResult result{};
    result.type = input.type;
    result.ball = input.ball;

    if (input.type == BallActionType::Kick || input.type == BallActionType::Pass) {
        const BallMotionSimulator simulator({0.0, 0.0, 0.0, 1.0});
        result.ball = simulator.applyImpulse(input.ball, input.strikeImpulse, input.ballMass);
        result.velocityChange = {
            result.ball.velocity.x - input.ball.velocity.x,
            result.ball.velocity.y - input.ball.velocity.y,
            result.ball.velocity.z - input.ball.velocity.z
        };
        result.applied = input.strikeImpulse.length() > 0.0;
        return result;
    }

    if (input.type == BallActionType::Trap) {
        if (!finite(input.trapVelocityRetention) ||
            input.trapVelocityRetention < 0.0 || input.trapVelocityRetention > 1.0) {
            throw std::invalid_argument("trapVelocityRetention must be within [0, 1]");
        }
        const Vec3 relativeVelocity{
            input.ball.velocity.x - input.playerVelocity.x,
            input.ball.velocity.y - input.playerVelocity.y,
            input.ball.velocity.z - input.playerVelocity.z
        };
        const Vec3 nextVelocity{
            input.playerVelocity.x + relativeVelocity.x * input.trapVelocityRetention,
            input.playerVelocity.y + relativeVelocity.y * input.trapVelocityRetention,
            input.playerVelocity.z + relativeVelocity.z * input.trapVelocityRetention
        };
        if (!nextVelocity.isFinite()) {
            throw std::overflow_error("trap response produced a non-finite velocity");
        }
        result.ball.velocity = nextVelocity;
        result.velocityChange = {
            nextVelocity.x - input.ball.velocity.x,
            nextVelocity.y - input.ball.velocity.y,
            nextVelocity.z - input.ball.velocity.z
        };
        result.applied = input.trapVelocityRetention < 1.0;
        return result;
    }

    throw std::invalid_argument("unsupported ball action type");
}

}  // namespace footballsim
