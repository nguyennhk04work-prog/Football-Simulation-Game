#pragma once

#include "FootballSimCore/PlayerInput.h"
#include "FootballSimCore/MatchController.h"

#include <cstddef>
#include <cstdint>
#include <map>
#include <optional>
#include <vector>

namespace footballsim {

struct ControlledPlayerInput {
    std::uint64_t playerId{};
    PlayerInputSnapshot snapshot{};
};

struct BufferedPlayerActions {
    bool previousPass{};
    bool previousShoot{};
    bool previousTackle{};
    bool passPending{};
    bool throughPassPending{};
    std::optional<std::uint64_t> passReceiverId{};
    bool shootPending{};
    Vec3 shotAimPoint{};
    bool tacklePending{};
    bool slidingTacklePending{};
    std::optional<std::uint64_t> tackleTargetPlayerId{};
    double remainingSeconds{};
};

struct GameplayLoopState {
    double accumulatorSeconds{};
    std::map<std::uint64_t, BufferedPlayerActions> bufferedActions{};
};

struct GameplayLoopConfig {
    MatchRuntimeConfig runtime{};
    TacticalAIConfig tacticalAI{};
    PlayerInputConfig playerInput{};
    std::size_t maxCatchUpSteps{8U};
    double maxFrameDeltaSeconds{0.25};
    double inputBufferSeconds{0.18};
    double sprintSpeedMultiplier{1.35};
};

struct GameplayFrameResult {
    MatchState state{};
    GameplayLoopState loopState{};
    std::size_t simulationSteps{};
    // Each entry is one fixed simulation step; its event vectors are suitable
    // for a HUD/event adapter without coupling the core to presentation code.
    std::vector<MatchAdvanceResult> stepResults{};
};

[[nodiscard]] GameplayFrameResult advanceGameplayFrame(
    const MatchState& state,
    const GameplayLoopState& loopState,
    double elapsedFrameSeconds,
    const std::vector<ControlledPlayerInput>& inputs,
    std::uint8_t humanTeamId,
    const GameplayLoopConfig& config = {}
);

}  // namespace footballsim
