#include "FootballSimCore/MatchController.h"

#include <algorithm>
#include <unordered_set>
#include <stdexcept>

namespace footballsim {

MatchAdvanceResult advanceMatchWithTacticalAI(
    const MatchState& state,
    const double elapsedSeconds,
    const std::vector<MatchPlayerCommand>& humanCommands,
    const std::vector<std::uint64_t>& humanControlledPlayerIds,
    const MatchRuntimeConfig& runtimeConfig,
    const TacticalAIConfig& tacticalAIConfig) {
    TacticalAIConfig effectiveTacticalAIConfig = tacticalAIConfig;
    effectiveTacticalAIConfig.attackDirection = runtimeConfig.attackDirection;
    const auto aiResult = generateTacticalCommands(state, effectiveTacticalAIConfig);
    auto commands = aiResult.commands;

    std::unordered_set<std::uint64_t> controlledIds;
    controlledIds.reserve(humanControlledPlayerIds.size());
    for (const auto playerId : humanControlledPlayerIds) {
        if (!controlledIds.insert(playerId).second) {
            throw std::invalid_argument("duplicate human-controlled player id");
        }
        const auto player = std::find_if(state.players.begin(), state.players.end(),
            [playerId](const MatchPlayerState& candidate) {
                return candidate.id == playerId;
            });
        if (player == state.players.end()) {
            throw std::invalid_argument("human-controlled player is outside the roster");
        }
        if (player->sentOff) {
            throw std::invalid_argument("sent-off player cannot be human-controlled");
        }
    }

    if (humanCommands.size() != controlledIds.size()) {
        throw std::invalid_argument("each human-controlled player must provide exactly one command");
    }

    std::unordered_set<std::uint64_t> suppliedIds;
    suppliedIds.reserve(humanCommands.size());
    for (const auto& humanCommand : humanCommands) {
        if (!controlledIds.contains(humanCommand.playerId)) {
            throw std::invalid_argument("human command targets a player not assigned to human control");
        }
        if (!suppliedIds.insert(humanCommand.playerId).second) {
            throw std::invalid_argument("duplicate human command");
        }
        const auto target = std::find_if(commands.begin(), commands.end(),
            [&humanCommand](const MatchPlayerCommand& command) {
                return command.playerId == humanCommand.playerId;
            });
        if (target == commands.end()) {
            throw std::logic_error("tactical AI omitted a roster player");
        }
        *target = humanCommand;
    }

    return advanceMatch(state, elapsedSeconds, commands, runtimeConfig);
}

}  // namespace footballsim
