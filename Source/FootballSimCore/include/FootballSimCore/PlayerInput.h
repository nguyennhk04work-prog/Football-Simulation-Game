#pragma once

#include "FootballSimCore/MatchRuntime.h"

#include <cstdint>
#include <optional>

namespace footballsim {

struct PlayerInputSnapshot {
    double moveX{};
    double moveY{};
    double braking{};
    bool sprint{};
    bool dribble{};
    bool pass{};
    bool throughPass{};
    std::optional<std::uint64_t> passReceiverId{};
    bool shoot{};
    Vec3 shotAimPoint{};
    bool tackle{};
    std::optional<std::uint64_t> tackleTargetPlayerId{};
    bool slidingTackle{};
};

struct PlayerInputConfig {
    double passSpeed{13.0};
    double throughPassSpeed{16.0};
    double passLoftAngleRadians{0.35};
    double throughPassLoftAngleRadians{0.55};
    double shotSpeed{24.0};
    double shotLoftAngleRadians{0.25};
    double tackleSkill{0.65};
    double targetControl{0.5};
};

[[nodiscard]] MatchPlayerCommand mapPlayerInput(
    const MatchPlayerState& player,
    const PlayerInputSnapshot& input,
    const PlayerInputConfig& config = {}
);

[[nodiscard]] std::uint64_t validateControlledPlayer(
    const MatchState& state, std::uint64_t playerId, std::uint8_t teamId);
[[nodiscard]] std::uint64_t selectNearestActivePlayer(
    const MatchState& state, std::uint8_t teamId);

}  // namespace footballsim
