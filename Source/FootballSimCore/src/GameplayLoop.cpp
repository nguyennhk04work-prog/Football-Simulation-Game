#include "FootballSimCore/GameplayLoop.h"

#include <algorithm>
#include <cmath>
#include <limits>
#include <stdexcept>

namespace footballsim {
namespace {

void validateLoopConfig(const GameplayLoopConfig& config) {
    if (config.maxCatchUpSteps == 0U ||
        !std::isfinite(config.maxFrameDeltaSeconds) ||
        config.maxFrameDeltaSeconds <= 0.0 ||
        !std::isfinite(config.inputBufferSeconds) ||
        config.inputBufferSeconds < 0.0 ||
        !std::isfinite(config.sprintSpeedMultiplier) ||
        config.sprintSpeedMultiplier < 1.0) {
        throw std::invalid_argument("gameplay loop configuration is invalid");
    }
}

MatchPlayerState& findPlayer(MatchState& state, const std::uint64_t id) {
    const auto it = std::find_if(state.players.begin(), state.players.end(),
        [id](const MatchPlayerState& player) { return player.id == id; });
    if (it == state.players.end()) {
        throw std::logic_error("validated controlled player disappeared");
    }
    return *it;
}

const MatchPlayerState& findPlayer(const MatchState& state, const std::uint64_t id) {
    const auto it = std::find_if(state.players.begin(), state.players.end(),
        [id](const MatchPlayerState& player) { return player.id == id; });
    if (it == state.players.end()) {
        throw std::logic_error("validated controlled player disappeared");
    }
    return *it;
}

}  // namespace

GameplayFrameResult advanceGameplayFrame(
    const MatchState& initialState,
    const GameplayLoopState& initialLoopState,
    const double elapsedFrameSeconds,
    const std::vector<ControlledPlayerInput>& inputs,
    const std::uint8_t humanTeamId,
    const GameplayLoopConfig& config) {
    validateLoopConfig(config);
    if (humanTeamId > 1U ||
        !std::isfinite(elapsedFrameSeconds) ||
        elapsedFrameSeconds < 0.0 ||
        elapsedFrameSeconds > config.maxFrameDeltaSeconds ||
        !std::isfinite(initialLoopState.accumulatorSeconds) ||
        initialLoopState.accumulatorSeconds < 0.0 ||
        initialLoopState.accumulatorSeconds >= config.runtime.fixedStepSeconds) {
        throw std::invalid_argument("gameplay frame timing or team is invalid");
    }

    GameplayFrameResult output{};
    output.state = initialState;
    output.loopState = initialLoopState;
    output.loopState.accumulatorSeconds += elapsedFrameSeconds;
    if (!std::isfinite(output.loopState.accumulatorSeconds)) {
        throw std::overflow_error("gameplay frame accumulator overflowed");
    }

    std::map<std::uint64_t, PlayerInputSnapshot> currentInputs;
    std::vector<std::uint64_t> controlledIds;
    controlledIds.reserve(inputs.size());
    for (const auto& entry : inputs) {
        validateControlledPlayer(initialState, entry.playerId, humanTeamId);
        if (!currentInputs.emplace(entry.playerId, entry.snapshot).second) {
            throw std::invalid_argument("duplicate controlled player input");
        }
        controlledIds.push_back(entry.playerId);
    }

    for (auto& [playerId, buffered] : output.loopState.bufferedActions) {
        (void)playerId;
        buffered.remainingSeconds -= elapsedFrameSeconds;
        if (buffered.remainingSeconds <= 0.0) {
            buffered.passPending = false;
            buffered.shootPending = false;
            buffered.tacklePending = false;
            buffered.remainingSeconds = 0.0;
        }
    }

    for (const auto& [playerId, snapshot] : currentInputs) {
        auto& buffered = output.loopState.bufferedActions[playerId];
        if (snapshot.pass && !buffered.previousPass) {
            buffered.passPending = true;
            buffered.throughPassPending = snapshot.throughPass;
            buffered.passReceiverId = snapshot.passReceiverId;
            buffered.remainingSeconds = config.inputBufferSeconds;
        }
        if (snapshot.shoot && !buffered.previousShoot) {
            buffered.shootPending = true;
            buffered.shotAimPoint = snapshot.shotAimPoint;
            buffered.remainingSeconds = config.inputBufferSeconds;
        }
        if (snapshot.tackle && !buffered.previousTackle) {
            buffered.tacklePending = true;
            buffered.slidingTacklePending = snapshot.slidingTackle;
            buffered.tackleTargetPlayerId = snapshot.tackleTargetPlayerId;
            buffered.remainingSeconds = config.inputBufferSeconds;
        }
        buffered.previousPass = snapshot.pass;
        buffered.previousShoot = snapshot.shoot;
        buffered.previousTackle = snapshot.tackle;
    }

    while (output.loopState.accumulatorSeconds + 1e-12 >= config.runtime.fixedStepSeconds &&
           output.simulationSteps < config.maxCatchUpSteps) {
        MatchState workingState = output.state;
        std::vector<MovementConfig> originalMovement;
        originalMovement.reserve(workingState.players.size());
        for (auto& player : workingState.players) {
            originalMovement.push_back(player.movement);
        }

        std::vector<MatchPlayerCommand> humanCommands;
        humanCommands.reserve(currentInputs.size());
        for (const auto& [playerId, snapshot] : currentInputs) {
            auto effective = snapshot;
            const auto bufferedIt = output.loopState.bufferedActions.find(playerId);
            if (bufferedIt != output.loopState.bufferedActions.end()) {
                const auto& buffered = bufferedIt->second;
                effective.pass = buffered.passPending;
                effective.throughPass = buffered.throughPassPending;
                effective.passReceiverId = buffered.passReceiverId;
                effective.shoot = buffered.shootPending;
                effective.shotAimPoint = buffered.shotAimPoint;
                effective.tackle = buffered.tacklePending;
                effective.slidingTackle = buffered.slidingTacklePending;
                effective.tackleTargetPlayerId = buffered.tackleTargetPlayerId;
            }
            auto& player = findPlayer(workingState, playerId);
            if (snapshot.sprint) {
                player.movement.maxSpeed *= config.sprintSpeedMultiplier;
                if (!std::isfinite(player.movement.maxSpeed)) {
                    throw std::overflow_error("sprint speed configuration overflowed");
                }
            }
            humanCommands.push_back(mapPlayerInput(player, effective, config.playerInput));
        }

        MatchRuntimeConfig runtimeConfig = config.runtime;
        runtimeConfig.maxSubstepsPerAdvance = 1U;
        const auto step = advanceMatchWithTacticalAI(
            workingState, runtimeConfig.fixedStepSeconds, humanCommands,
            controlledIds, runtimeConfig, config.tacticalAI);

        output.state = step.state;
        for (std::size_t i = 0; i < output.state.players.size(); ++i) {
            output.state.players[i].movement = originalMovement[i];
        }
        output.stepResults.push_back(step);
        ++output.simulationSteps;
        output.loopState.accumulatorSeconds -= config.runtime.fixedStepSeconds;

        for (auto& [playerId, buffered] : output.loopState.bufferedActions) {
            (void)playerId;
            buffered.passPending = false;
            buffered.shootPending = false;
            buffered.tacklePending = false;
        }
    }

    return output;
}

}  // namespace footballsim
