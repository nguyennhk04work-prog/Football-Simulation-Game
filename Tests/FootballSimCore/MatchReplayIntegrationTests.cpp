#include "FootballSimCore/EngineAdapterContract.h"
#include "FootballSimCore/PresentationSnapshot.h"

#include <bit>
#include <cmath>
#include <cstdint>
#include <iostream>
#include <vector>

using namespace footballsim;

namespace {
int failures = 0;

void expect(bool condition, const char* message) {
    if (!condition) {
        ++failures;
        std::cerr << "FAIL: " << message << '\n';
    }
}

void hashWord(std::uint64_t& hash, const std::uint64_t value) {
    for (unsigned int shift = 0U; shift < 64U; shift += 8U) {
        hash ^= (value >> shift) & 0xFFU;
        hash *= 1099511628211ULL;
    }
}

void hashDouble(std::uint64_t& hash, const double value) {
    hashWord(hash, std::bit_cast<std::uint64_t>(value));
}

MatchState makeInitialState() {
    MatchState state{};
    state.ball = {99U, {{100.0, 100.0, 0.11}, 0.11}, {0.25, -0.1, 0.0}, 1.0};
    for (std::uint64_t id = 1U; id <= 22U; ++id) {
        MatchPlayerState player{};
        player.id = id;
        player.teamId = static_cast<std::uint8_t>(id <= 11U ? 0U : 1U);
        player.movement = {20.0, 8.0, 8.0, 12.0};
        const auto slot = static_cast<double>((id - 1U) % 11U);
        player.motion.position = {
            10.0 + slot * 3.0,
            id <= 11U ? 8.0 + slot : 32.0 + slot
        };
        player.motion.headingRadians = id <= 11U ? 0.0 : 3.14159265358979323846;
        state.players.push_back(player);
    }
    return state;
}

std::uint64_t stateChecksum(const MatchState& state) {
    std::uint64_t hash = 14695981039346656037ULL;
    hashWord(hash, state.players.size());
    hashWord(hash, state.ball.id);
    hashWord(hash, state.possession.playerId.has_value() ? 1U : 0U);
    if (state.possession.playerId) hashWord(hash, *state.possession.playerId);
    hashDouble(hash, state.ball.sphere.radius);
    hashDouble(hash, state.timeSeconds);
    hashDouble(hash, state.accumulatedSeconds);
    hashDouble(hash, state.ball.sphere.center.x);
    hashDouble(hash, state.ball.sphere.center.y);
    hashDouble(hash, state.ball.sphere.center.z);
    hashDouble(hash, state.ball.velocity.x);
    hashDouble(hash, state.ball.velocity.y);
    hashDouble(hash, state.ball.velocity.z);
    for (const auto& player : state.players) {
        hashWord(hash, player.id);
        hashWord(hash, player.teamId);
        hashDouble(hash, player.motion.position.x);
        hashDouble(hash, player.motion.position.y);
        hashDouble(hash, player.motion.velocity.x);
        hashDouble(hash, player.motion.velocity.y);
        hashDouble(hash, player.motion.headingRadians);
    }
    return hash;
}

std::uint64_t runTenSecondReplay() {
    constexpr double fixedStep = 1.0 / 60.0;
    constexpr std::size_t tickCount = 600U;
    MatchRuntimeConfig config{};
    config.fixedStepSeconds = fixedStep;
    config.maxSubstepsPerAdvance = 4U;
    config.gravityAcceleration = 0.0;

    MatchState state = makeInitialState();
    for (std::size_t tick = 0U; tick < tickCount; ++tick) {
        std::vector<MatchPlayerCommand> commands;
        commands.reserve(22U);
        for (const auto& player : state.players) {
            const double direction = player.teamId == 0U ? 1.0 : -1.0;
            const double lane = static_cast<double>(player.id % 5U) - 2.0;
            commands.push_back({
                player.id,
                {{direction * (2.0 + 0.1 * lane), 0.25 * lane}, std::nullopt, 0.0},
                std::nullopt
            });
        }

        const auto plan = planFixedStepFrame(
            state.accumulatedSeconds, fixedStep, fixedStep, config.maxSubstepsPerAdvance);
        const auto advanced = advanceMatch(state, fixedStep, commands, config);
        expect(advanced.substepsExecuted == plan.substepsToExecute,
               "frame plan agrees with authoritative MatchRuntime fixed-step execution");
        expect(advanced.substepsExecuted == 1U,
               "each 60 Hz input frame advances exactly one authoritative tick");
        state = advanced.state;

        if ((tick + 1U) % 60U == 0U) {
            const auto snapshot = makePresentationSnapshot(state);
            expect(snapshot.players.size() == 22U,
                   "periodic presentation snapshot preserves all 22 player identities");
            expect(snapshot.ball.ballId == 99U,
                   "periodic presentation snapshot preserves authoritative ball identity");
        }
    }

    expect(std::abs(state.timeSeconds - 10.0) < 1e-10,
           "600 fixed ticks advance exactly ten seconds of simulation time");
    expect(state.players.size() == 22U,
           "authoritative replay retains the complete 22-player roster");
    const auto initial = makeInitialState();
    std::size_t movedPlayers = 0U;
    for (std::size_t index = 0U; index < state.players.size(); ++index) {
        if (state.players[index].motion.position.x != initial.players[index].motion.position.x ||
            state.players[index].motion.position.y != initial.players[index].motion.position.y) {
            ++movedPlayers;
        }
    }
    expect(movedPlayers == 22U,
           "all 22 roster actors receive commands and move during the replay");
    return stateChecksum(state);
}

void deterministicTenSecondScenarioReplaysWithStableChecksum() {
    const auto first = runTenSecondReplay();
    const auto second = runTenSecondReplay();
    expect(first == second,
           "same 22-player and ball scenario produces an identical replay checksum");
}
}  // namespace

int main() {
    deterministicTenSecondScenarioReplaysWithStableChecksum();
    if (failures != 0) {
        std::cerr << failures << " match replay integration assertion(s) failed\n";
        return 1;
    }
    std::cout << "Ten-second 22-player replay integration: all tests passed\n";
    return 0;
}
