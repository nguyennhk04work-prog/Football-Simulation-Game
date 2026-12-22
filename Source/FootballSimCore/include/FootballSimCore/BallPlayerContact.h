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

struct SweptBallPlayerContactResult {
    std::optional<SweptSphereHit> hit{};
    CollisionImpulseResult normalResponse{};
    CollisionImpulseResult frictionResponse{};
    Vec3 ballVelocity{};
    Vec3 playerVelocity{};
};

// Resolves one swept sphere-versus-translating-capsule impact.
// The ball is the first body; the capsule/player is the second body.
// Body velocities must correspond to the same simulation interval as the
// supplied capsule displacement. Contact is resolved at earliest time of impact;
// no positional correction is performed because the sweep reports zero-depth impact.
[[nodiscard]] SweptBallPlayerContactResult resolveSweptBallPlayerContact(
    const Vec3& ballStart,
    const Vec3& ballEnd,
    double ballRadius,
    const CapsuleCollider& playerStart,
    const Vec3& playerDisplacement,
    const CollisionBodyState& ballBody,
    const CollisionBodyState& playerBody,
    double restitution,
    double frictionCoefficient
);

}  // namespace footballsim
