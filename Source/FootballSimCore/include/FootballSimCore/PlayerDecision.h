#pragma once

#include "FootballSimCore/PlayerPerception.h"

#include <cstdint>
#include <optional>

namespace footballsim {

enum class PlayerDecisionAction {
    HoldPosition,
    MoveToBall,
    Support,
    PressOpponent
};

struct PlayerDecisionContext {
    std::uint32_t teamId{};
    // No value means team possession is unknown or contested.
    std::optional<std::uint32_t> possessionTeamId{};
    Vec2 playerPosition{};
    // Caller-supplied tactical destination when this team has possession.
    Vec2 supportPosition{};
};

struct PlayerDecision {
    PlayerDecisionAction action{PlayerDecisionAction::HoldPosition};
    Vec2 targetPosition{};
    std::optional<std::uint64_t> targetPlayerId{};
};

// Deterministic first-stage action selection. This does not mutate simulation
// state or execute movement; it only returns an explicit action and target.
[[nodiscard]] PlayerDecision decidePlayerAction(
    const PlayerDecisionContext& context,
    const PlayerPerceptionSnapshot& perception
);

}  // namespace footballsim
