#pragma once

#include "FootballSimCore/BallInteraction.h"
#include "FootballSimCore/Collision.h"

#include <optional>

namespace footballsim {

struct BallFootActionInput {
    BallActionInput action{};
    // Simplified capsule foot/ankle proxy; segment endpoints and radius are caller supplied.
    CapsuleCollider foot{};
    double ballRadius{};
};

struct BallFootActionResult {
    std::optional<ContactGeometry> contact{};
    BallActionResult action{};
};

// Applies a kick/pass/trap only when the ball sphere overlaps or touches the
// supplied capsule foot proxy. The ball collider is centered at action.ball.position.
// Contact normal points from foot proxy toward ball. No limb rig or calibration is implied.
[[nodiscard]] BallFootActionResult applyBallFootAction(
    const BallFootActionInput& input
);

}  // namespace footballsim
