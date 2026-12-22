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
    if (!std::isfinite(input.ballRadius) || input.ballRadius <= 0.0) {
        throw std::invalid_argument("ballRadius must be finite and positive");
    }

    const auto hit = sweepSphereAgainstTranslatingCapsule(
        input.startPosition,
        input.endPosition,
        input.ballRadius,
        input.foot,
        input.footDisplacement
    );

    SweptBallFootActionResult result{};
    result.hit = hit;
    result.action.type = input.action.type;
    result.action.ball = input.action.ball;
    result.action.ball.position = input.endPosition;

    if (!hit) {
        (void)applyBallAction(input.action);
        return result;
    }

    const long double time = static_cast<long double>(hit->timeFraction);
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
