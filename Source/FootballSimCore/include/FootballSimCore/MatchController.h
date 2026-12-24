#pragma once

#include "FootballSimCore/TacticalAI.h"

#include <cstdint>
#include <vector>

namespace footballsim {

// Combines the deterministic team policy with local human-player commands.
// Every controlled player must provide exactly one command for this advance;
// all remaining active players receive tactical AI commands.
[[nodiscard]] MatchAdvanceResult advanceMatchWithTacticalAI(
    const MatchState& state,
    double elapsedSeconds,
    const std::vector<MatchPlayerCommand>& humanCommands,
    const std::vector<std::uint64_t>& humanControlledPlayerIds,
    const MatchRuntimeConfig& runtimeConfig = {},
    const TacticalAIConfig& tacticalAIConfig = {}
);

}  // namespace footballsim
