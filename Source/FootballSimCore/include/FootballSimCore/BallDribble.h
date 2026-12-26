#pragma once
#include "FootballSimCore/BallMotion.h"
#include "FootballSimCore/PlayerMotion.h"
#include <cstdint>
#include <optional>
namespace footballsim {
enum class BallDribbleEventType { None, Started, Touch, Released, LostControl };
struct BallDribbleConfig {
 double forwardOffset{0.72};
 double lateralOffset{0.0};
 double touchIntervalSeconds{0.18};
 double maxControlDistance{1.6};
 double maxCarrySpeed{9.0};
};
struct BallDribbleState {
 std::optional<std::uint64_t> playerId{};
 double secondsSinceLastTouch{};
};
struct BallDribbleInput {
 BallDribbleState state{};
 bool requested{};
 std::optional<std::uint64_t> ownerId{};
 Vec2 playerPosition{};
 Vec2 playerVelocity{};
 double playerHeadingRadians{};
 Vec3 ballPosition{};
 Vec3 ballVelocity{};
 double ballRadius{0.11};
 double groundHeight{};
 double elapsedSeconds{};
 BallDribbleConfig config{};
};
struct BallDribbleResult {
 BallDribbleState state{};
 Vec3 ballPosition{};
 Vec3 ballVelocity{};
 BallDribbleEventType event{BallDribbleEventType::None};
};
[[nodiscard]] BallDribbleResult updateBallDribbling(const BallDribbleInput& input);
} // namespace footballsim
