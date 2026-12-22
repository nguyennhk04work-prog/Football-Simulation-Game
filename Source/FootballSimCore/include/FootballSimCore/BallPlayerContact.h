#pragma once

#include "FootballSimCore/CollisionResponse.h"

#include <optional>

namespace footballsim {

struct BallPlayerContactResult {
    std::optional<ContactGeometry> contact{};
    CollisionImpulseResult normalResponse{};
    CollisionImpulseResult frictionResponse{};
    PositionalCorrectionResult positionalCorrection{};
    Vec3 ballVelocity{};
    Vec3 playerVelocity{};
};

// Resolves one ball-sphere versus player-capsule contact.
// The ball is the first body and the player capsule is the second body.
// All physical coefficients and inverse masses are supplied by the caller.
// Position offsets are returned for the caller to apply; input states are not mutated.
[[nodiscard]] BallPlayerContactResult resolveBallPlayerContact(
    const SphereCollider& ball,
    const CapsuleCollider& player,
    const CollisionBodyState& ballBody,
    const CollisionBodyState& playerBody,
    double restitution,
    double frictionCoefficient,
    double penetrationSlop,
    double correctionPercentage
);

}  // namespace footballsim
