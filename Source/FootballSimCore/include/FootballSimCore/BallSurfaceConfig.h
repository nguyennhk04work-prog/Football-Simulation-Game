#pragma once

#include "FootballSimCore/BallMotion.h"
#include "FootballSimCore/WorldStep.h"

namespace footballsim {

// Shared authoring surface for ball-ground interaction. These parameters are
// intentionally distinct: tangential impact retention and rolling speed loss
// belong to BallMotion; Coulomb friction belongs to impulse-based WorldStep.
struct BallSurfaceConfig {
    double restitution{};
    double impactTangentialRetention{};
    double rollingDeceleration{};
    double dynamicFrictionCoefficient{};
};

// Explicit adapters preserve the legacy aggregate layouts and their semantics.
[[nodiscard]] inline BallMotionConfig makeBallMotionConfig(
    const BallSurfaceConfig& surface,
    double gravityAcceleration,
    double groundHeight
) noexcept {
    return {
        gravityAcceleration,
        groundHeight,
        surface.restitution,
        surface.impactTangentialRetention,
        surface.rollingDeceleration
    };
}

[[nodiscard]] inline WorldStepInput applyBallSurfaceConfig(
    WorldStepInput input,
    const BallSurfaceConfig& surface
) noexcept {
    input.restitution = surface.restitution;
    input.frictionCoefficient = surface.dynamicFrictionCoefficient;
    return input;
}

}  // namespace footballsim
