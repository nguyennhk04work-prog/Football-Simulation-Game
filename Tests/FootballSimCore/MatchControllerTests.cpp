#include "FootballSimCore/MatchController.h"

#include <exception>
#include <iostream>
#include <string_view>

using namespace footballsim;

namespace {
int failures = 0;

void expect(bool value, std::string_view message) {
    if (!value) {
        ++failures;
        std::cerr << "FAIL: " << message << '\n';
    }
}

template <typename F>
void throws(F&& function, std::string_view message) {
    try {
        function();
        expect(false, message);
    } catch (const std::exception&) {
    }
}

MatchState makeState() {
    MatchState state{};
    state.ball = {99U, {{-20.0, -20.0, 0.5}, 0.11}, {0.0, 0.0, 0.0}, 1.0};
    for (std::uint64_t i = 0; i < 22U; ++i) {
        MatchPlayerState player{};
        player.id = i + 1U;
        player.teamId = static_cast<std::uint8_t>(i / 11U);
        player.motion.position = {static_cast<double>(i % 11U) * 3.0,
                                  static_cast<double>(i / 11U) * 18.0};
        player.movement = {20.0, 8.0, 8.0, 12.0};
        state.players.push_back(player);
    }
    return state;
}
}

int main() {
    const auto state = makeState();
    MatchPlayerCommand human{};
    human.playerId = 1U;
    human.movement.requestedAcceleration = {20.0, 0.0};

    const auto result = advanceMatchWithTacticalAI(state, 1.0 / 60.0,
        {human}, {1U});
    expect(result.substepsExecuted == 1U, "orchestrator advances the fixed-step runtime");
    expect(result.state.players.front().motion.position.x >
        state.players.front().motion.position.x,
        "human command overrides tactical AI for the controlled player");
    expect(result.state.players[1].motion.position.x != state.players[1].motion.position.x ||
        result.state.players[1].motion.position.y != state.players[1].motion.position.y,
        "tactical AI continues controlling an unassigned teammate");
    expect(result.state.players[11].motion.position.x != state.players[11].motion.position.x ||
        result.state.players[11].motion.position.y != state.players[11].motion.position.y,
        "tactical AI controls the opposing team");

    const auto aiOnly = advanceMatchWithTacticalAI(state, 1.0 / 60.0, {}, {});
    expect(aiOnly.substepsExecuted == 1U, "AI-only match can advance without human commands");

    throws([&] {
        (void)advanceMatchWithTacticalAI(state, 1.0 / 60.0, {human}, {});
    }, "rejects human command without human control assignment");
    throws([&] {
        (void)advanceMatchWithTacticalAI(state, 1.0 / 60.0, {}, {1U});
    }, "requires one command for every human-controlled player");
    throws([&] {
        (void)advanceMatchWithTacticalAI(state, 1.0 / 60.0, {human}, {1U, 1U});
    }, "rejects duplicate human control assignment");
    throws([&] {
        (void)advanceMatchWithTacticalAI(state, 1.0 / 60.0, {human}, {999U});
    }, "rejects controlled player outside roster");

    auto dismissed = state;
    dismissed.players.front().sentOff = true;
    throws([&] {
        (void)advanceMatchWithTacticalAI(dismissed, 1.0 / 60.0, {human}, {1U});
    }, "rejects human control assignment to sent-off player");

    if (failures != 0) {
        std::cerr << failures << " test assertion(s) failed\n";
        return 1;
    }
    std::cout << "Match controller: all tests passed\n";
    return 0;
}
