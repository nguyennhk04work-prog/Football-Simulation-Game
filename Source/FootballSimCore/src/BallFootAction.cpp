#include "FootballSimCore/BallFootAction.h"

#include <cmath>
#include <stdexcept>

namespace footballsim {

BallFootActionResult applyBallFootAction(const BallFootActionInput& input) {
    if (!std::isfinite(input.ballRadius) || input.ballRadius <= 0.0) {
        throw std::invalid_argument("ballRadius must be finite and positive");
    }

    const SphereCollider ballCollider{input.action.ball.position, input.ballRadius};
    const auto contact = querySphereCapsuleContact(ballCollider, input.foot);

    BallFootActionResult result{};
    result.contact = contact;
    result.action.type = input.action.type;
    result.action.ball = input.action.ball;

    // Validate and compute the candidate response through the existing action API.
    // It is returned only when geometric foot contact is present.
    const BallActionResult candidate = applyBallAction(input.action);
    if (!contact) {
        return result;
    }

    result.action = candidate;
    return result;
}

SweptBallFootActionResult applySweptBallFootAction(
    const SweptBallFootActionInput& input
) {
    if (!std::isfinite(input.ballRadius) || input.ballRadius <= 0.0 ||
        !std::isfinite(input.durationSeconds) || input.durationSeconds < 0.0 ||
        !input.ballAcceleration.isFinite() ||
        !input.startPosition.isFinite() || !input.endPosition.isFinite() ||
        !input.footDisplacement.isFinite()) {
        throw std::invalid_argument("swept foot-action geometry and timing must be finite and valid");
    }

    SweptBallFootActionResult result{};
    result.action.type = input.action.type;
    result.action.ball = input.action.ball;

    if (input.durationSeconds > 0.0) {
        const BallMotionState startState{input.startPosition, input.action.ball.velocity};
        const Vec3 footVelocity{
            input.footDisplacement.x / input.durationSeconds,
            input.footDisplacement.y / input.durationSeconds,
            input.footDisplacement.z / input.durationSeconds
        };
        if (!footVelocity.isFinite()) {
            throw std::overflow_error("swept foot proxy velocity overflowed");
        }
        result.hit = sweepAcceleratedSphereAgainstTranslatingCapsule(
            input.startPosition, input.action.ball.velocity, input.ballAcceleration,
            input.durationSeconds, input.ballRadius, input.foot, footVelocity
        );
        const BallMotionState endState = integrateConstantAcceleration(
            startState, input.ballAcceleration, input.durationSeconds
        );
        result.action.ball = endState;
        if (!result.hit) {
            (void)applyBallAction(input.action);
            return result;
        }
        const double impactSeconds =
            input.durationSeconds * result.hit->timeFraction;
        BallActionInput impactAction = input.action;
        impactAction.ball = integrateConstantAcceleration(
            startState, input.ballAcceleration, impactSeconds
        );
        if (!impactAction.ball.position.isFinite() ||
            !impactAction.ball.velocity.isFinite()) {
            throw std::overflow_error("accelerated swept ball impact state overflowed");
        }
        result.action = applyBallAction(impactAction);
        return result;
    }

    result.hit = sweepSphereAgainstTranslatingCapsule(
        input.startPosition, input.endPosition, input.ballRadius,
        input.foot, input.footDisplacement
    );
    result.action.ball.position = input.endPosition;
    if (!result.hit) {
        (void)applyBallAction(input.action);
        return result;
    }

    const long double time = static_cast<long double>(result.hit->timeFraction);
    const auto interpolate = [time](double start, double end) {
        return static_cast<double>(
            static_cast<long double>(start) +
            (static_cast<long double>(end) - start) * time
        );
    };
    BallActionInput impactAction = input.action;
    impactAction.ball.position = {
        interpolate(input.startPosition.x, input.endPosition.x),
        interpolate(input.startPosition.y, input.endPosition.y),
        interpolate(input.startPosition.z, input.endPosition.z)
    };
    if (!impactAction.ball.position.isFinite()) {
        throw std::overflow_error("swept ball impact position overflowed");
    }
    result.action = applyBallAction(impactAction);
    return result;
}

}  // namespace footballsim
