#pragma once
#include "FootballSimCore/BallInteraction.h"
#include <cstdint>
namespace footballsim {
enum class TackleType { Standing, Sliding };
enum class TackleEventType { None, Missed, Won, Foul };
struct BallTackleConfig {
 double standingReach{0.9};
 double slidingReach{1.45};
 double maxFacingAngleRadians{1.25};
 double maxOwnerBallDistance{1.6};
 double foulRelativeSpeed{8.5};
 double minSkillAdvantage{-0.15};
 double approachBonusScale{0.05};
 double ballImpulseSpeed{3.8};
};
struct BallTackleInput {
 std::uint64_t tacklerId{}, targetPlayerId{};
 std::uint8_t tacklerTeamId{}, targetTeamId{};
 TackleType type{TackleType::Standing};
 Vec3 tacklerPosition{}, targetPosition{}, ballPosition{}, ballVelocity{};
 Vec3 tacklerVelocity{}, targetVelocity{};
 double tacklerHeadingRadians{};
 double tacklerSkill{0.65}, targetControl{0.5};
 double ballMass{0.43};
 BallTackleConfig config{};
};
struct BallTackleResult {
 BallMotionState ball{};
 TackleEventType event{TackleEventType::None};
 std::uint64_t tacklerId{}, targetPlayerId{};
 double contactDistance{};
 double relativeSpeed{};
 bool successful{};
 bool foul{};
};
[[nodiscard]] BallTackleResult attemptBallTackle(const BallTackleInput& input);
} // namespace footballsim
