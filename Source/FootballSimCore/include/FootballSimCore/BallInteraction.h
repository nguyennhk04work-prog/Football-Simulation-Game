#pragma once

#include "FootballSimCore/BallMotion.h"

namespace footballsim {

enum class BallActionType {
    Kick,
    Pass,
    Trap
};

struct BallActionInput {
    BallActionType type{BallActionType::Kick};
    BallMotionState ball{};
    Vec3 playerVelocity{};
    // Kick/pass: caller-supplied impulse in consistent world units.
    // Trap: ignored; velocityRetention controls relative-speed damping.
    Vec3 strikeImpulse{};
    double ballMass{};
    // Trap only: 0 matches player velocity immediately; 1 leaves relative
    // velocity unchanged. No default physical calibration is implied.
    double trapVelocityRetention{};
};

struct BallActionResult {
    BallActionType type{BallActionType::Kick};
    BallMotionState ball{};
    Vec3 velocityChange{};
    bool applied{false};
};

// Applies a kick/pass impulse or a velocity-relative trap.
// This is an action primitive, not an animation, foot-contact, aiming,
// goalkeeper, spin, or gameplay decision system.
[[nodiscard]] BallActionResult applyBallAction(const BallActionInput& input);

}  // namespace footballsim
