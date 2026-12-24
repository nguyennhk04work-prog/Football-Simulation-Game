#pragma once
#include "FootballSimCore/BallInteraction.h"
#include <cstdint>
namespace footballsim {
enum class ShotType { Ground, Lofted };
enum class ShotEventType { None, GroundShot, LoftedShot };
struct BallShotInput {
 std::uint64_t shooterId{};
 ShotType type{ShotType::Ground};
 Vec3 aimPoint{};
 Vec3 ballPosition{};
 Vec3 ballVelocity{};
 Vec3 shooterVelocity{};
 double ballMass{0.43};
 double launchSpeed{24.0};
 double loftAngleRadians{0.0};
 double yawErrorRadians{0.0};
};
struct BallShotResult {
 BallMotionState ball{};
 ShotEventType event{ShotEventType::None};
 std::uint64_t shooterId{};
 Vec3 launchVelocity{};
};
[[nodiscard]] BallShotResult applyBallShot(const BallShotInput& input);
} // namespace footballsim
