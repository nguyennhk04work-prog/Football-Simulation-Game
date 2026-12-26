#include "FootballSimCore/GameplayLoop.h"

#include <cmath>
#include <iostream>

using namespace footballsim;

namespace {
MatchState makeScenario() {
    MatchState state{};
    state.ball = {99U, {{-200.0, -200.0, 0.11}, 0.11}, {}, 1.0};
    for (std::uint64_t i = 0; i < 22U; ++i) {
        MatchPlayerState player{};
        player.id = i + 1U;
        player.teamId = static_cast<std::uint8_t>(i / 11U);
        player.motion.position = {
            static_cast<double>(i % 11U) * 3.0 - 15.0,
            static_cast<double>(i / 11U) * 18.0 - 9.0
        };
        player.movement = {20.0, 7.5, 8.0, 12.0};
        state.players.push_back(player);
    }
    return state;
}

bool finiteState(const MatchState& state) {
    if (!std::isfinite(state.timeSeconds) ||
        !std::isfinite(state.ball.sphere.center.x) ||
        !std::isfinite(state.ball.sphere.center.y) ||
        !std::isfinite(state.ball.sphere.center.z)) return false;
    for (const auto& player : state.players) {
        if (!std::isfinite(player.motion.position.x) ||
            !std::isfinite(player.motion.position.y) ||
            !std::isfinite(player.motion.velocity.x) ||
            !std::isfinite(player.motion.velocity.y)) return false;
    }
    return true;
}

MatchState runHumanVsAI() {
    auto state = makeScenario();
    GameplayLoopState loop{};
    GameplayLoopConfig config{};
    config.maxCatchUpSteps = 4U;
    config.runtime.gravityAcceleration = 0.0;
    config.runtime.maxContactIterations = 256U;
    for (int frame = 0; frame < 120; ++frame) {
        PlayerInputSnapshot input{};
        input.moveX = frame < 60 ? 0.6 : -0.25;
        input.moveY = 0.15;
        input.sprint = frame >= 30 && frame < 70;
        input.dribble = frame >= 40 && frame < 90;
        auto result = advanceGameplayFrame(state, loop, 1.0 / 60.0,
            {{1U, input}}, 0U, config);
        if (result.simulationSteps != 1U || !finiteState(result.state)) return {};
        state = std::move(result.state);
        loop = std::move(result.loopState);
    }
    return state;
}

MatchState runAiOnly() {
    auto state = makeScenario();
    GameplayLoopState loop{};
    GameplayLoopConfig config{};
    config.runtime.gravityAcceleration = 0.0;
    config.runtime.maxContactIterations = 256U;
    for (int frame = 0; frame < 120; ++frame) {
        auto result = advanceGameplayFrame(state, loop, 1.0 / 60.0, {}, 0U, config);
        if (result.simulationSteps != 1U || !finiteState(result.state)) return {};
        state = std::move(result.state);
        loop = std::move(result.loopState);
    }
    return state;
}
}

int main() {
    const auto first = runHumanVsAI();
    const auto replay = runHumanVsAI();
    if (!finiteState(first) || first.timeSeconds < 1.9 ||
        first.players.size() != 22U) {
        std::cerr << "Human-vs-AI scenario failed to advance a complete roster\n";
        return 1;
    }
    if (first.players.front().motion.position.x != replay.players.front().motion.position.x ||
        first.players.front().motion.position.y != replay.players.front().motion.position.y ||
        first.ball.sphere.center.x != replay.ball.sphere.center.x ||
        first.ball.sphere.center.y != replay.ball.sphere.center.y) {
        std::cerr << "Identical input replay was not deterministic\n";
        return 1;
    }
    const auto aiOnly = runAiOnly();
    if (!finiteState(aiOnly) || aiOnly.timeSeconds < 1.9 ||
        aiOnly.players.size() != 22U) {
        std::cerr << "AI-only scenario failed to advance\n";
        return 1;
    }
    std::cout << "Playable scenarios: human-vs-AI, AI-only and deterministic replay passed\n";
    return 0;
}
