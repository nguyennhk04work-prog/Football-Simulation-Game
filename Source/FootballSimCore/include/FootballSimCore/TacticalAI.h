#pragma once
#include "FootballSimCore/MatchRuntime.h"
#include <array>
#include <cstddef>
#include <cstdint>
#include <vector>
namespace footballsim {
struct TacticalAIConfig {
 double pitchHalfLength{52.5};
 double pitchHalfWidth{34.0};
 double formationBlend{0.32};
 double movementGain{5.0};
 double velocityDamping{2.2};
 double supportForwardOffset{8.0};
 double supportLateralSpacing{7.0};
 double pressRadius{18.0};
 double tackleReach{1.25};
 double shootingRange{20.0};
 double shotSpeed{23.0};
 double passSpeed{13.0};
 double dribbleSpeed{7.0};
 double tackleSkill{0.65};
 double targetControl{0.55};
 std::array<int, 2> attackDirection{{1, -1}};
};
struct TacticalAIResult {
 std::vector<MatchPlayerCommand> commands{};
 std::size_t playersAssigned{};
 std::size_t pressingPlayers{};
 std::size_t supportPlayers{};
};
[[nodiscard]] TacticalAIResult generateTacticalCommands(
 const MatchState& state, const TacticalAIConfig& config = {});
} // namespace footballsim
