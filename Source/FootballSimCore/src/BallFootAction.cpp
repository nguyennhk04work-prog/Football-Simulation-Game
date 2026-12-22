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

}  // namespace footballsim
