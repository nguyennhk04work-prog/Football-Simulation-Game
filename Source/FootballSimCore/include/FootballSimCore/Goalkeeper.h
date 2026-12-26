#pragma once
#include "FootballSimCore/BallInteraction.h"
#include <cstdint>
namespace footballsim {
enum class GoalkeeperAction { Missed, Caught, Parried };
struct GoalkeeperConfig { double standingReach{1.15}, diveReach{2.1}, catchRadius{0.85}, maxCatchSpeed{11.0}, reactionTimeSeconds{0.16}, parrySpeed{9.0}; };
struct GoalkeeperInput { std::uint64_t goalkeeperId{}; std::uint8_t teamId{}; Vec3 goalkeeperPosition{},crossingPosition{},incomingVelocity{}; double ballMass{0.43}; int crossingDirection{1}; GoalkeeperConfig config{}; };
struct GoalkeeperResult { GoalkeeperAction action{GoalkeeperAction::Missed}; std::uint64_t goalkeeperId{}; Vec3 ballPosition{},ballVelocity{}; double lateralReachDistance{},reactionPenalty{}; };
[[nodiscard]] GoalkeeperResult resolveGoalkeeperSave(const GoalkeeperInput& input);
}
