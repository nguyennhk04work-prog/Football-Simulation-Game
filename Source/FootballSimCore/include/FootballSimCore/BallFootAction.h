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

// Sweeps a ball sphere from startPosition to endPosition against a capsule foot
// proxy with optional linear translation. The action is evaluated at earliest hit;
// on a miss, the returned ball position is endPosition and velocity is unchanged.
struct SweptBallFootActionInput {
    BallActionInput action{};
    Vec3 startPosition{};
    Vec3 endPosition{};
    CapsuleCollider foot{};
    double ballRadius{};
    // Linear world-space foot translation over the same normalized step; no rotation.
    Vec3 footDisplacement{};
    // When positive, use exact constant-acceleration CCD over this physical duration.
    // Zero preserves the original linear start/end sweep contract.
    Vec3 ballAcceleration{};
    double durationSeconds{};
};

struct SweptBallFootActionResult {
    std::optional<SweptSphereHit> hit{};
    BallActionResult action{};
};

[[nodiscard]] SweptBallFootActionResult applySweptBallFootAction(
    const SweptBallFootActionInput& input
);

}  // namespace footballsim
