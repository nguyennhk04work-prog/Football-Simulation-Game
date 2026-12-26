#pragma once
#include "FootballSimCore/BallInteraction.h"
#include <cstdint>
namespace footballsim {
enum class PassType { Ground, Lofted };
enum class PassEventType { None, GroundPass, LoftedPass };
struct BallPassInput {
 std::uint64_t passerId{}, receiverId{};
 PassType type{PassType::Ground};
 Vec3 passerPosition{}, receiverPosition{}, ballPosition{}, ballVelocity{}, passerVelocity{};
 double ballMass{0.43}, launchSpeed{12.0}, loftAngleRadians{0.35};
};
struct BallPassResult {
 BallMotionState ball{};
 PassEventType event{PassEventType::None};
 std::uint64_t passerId{}, receiverId{};
 Vec3 launchVelocity{};
};
[[nodiscard]] BallPassResult applyBallPass(const BallPassInput& input);
} // namespace footballsim
