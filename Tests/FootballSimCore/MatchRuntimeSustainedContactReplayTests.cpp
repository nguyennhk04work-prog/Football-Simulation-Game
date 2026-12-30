#include "FootballSimCore/PresentationSnapshot.h"

#include <bit>
#include <cmath>
#include <cstdint>
#include <iostream>
#include <vector>

using namespace footballsim;

namespace {
int failures = 0;

void expect(bool value, const char* message) {
    if (!value) {
        ++failures;
        std::cerr << "FAIL: " << message << '\n';
    }
}

MatchState makeInitialState() {
    MatchState state{};
    state.ball = {99U, {{0.5, 0.0, 0.5}, 0.11}, {-6.0, 0.0, 0.0}, 1.0};
    state.players.reserve(22U);
    for (std::uint64_t id = 1U; id <= 22U; ++id) {
        MatchPlayerState player{};
        player.id = id;
        player.teamId = static_cast<std::uint8_t>(id <= 11U ? 0U : 1U);
        player.motion.position = {
            static_cast<double>((id - 1U) % 11U) * 4.0,
            static_cast<double>((id - 1U) / 11U) * 20.0
        };
        player.movement = {20.0, 8.0, 8.0, 12.0};
        state.players.push_back(player);
    }
    return state;
}

std::uint64_t checksum(const MatchState& state) {
    std::uint64_t hash = 14695981039346656037ULL;
    const auto mix = [&hash](std::uint64_t value) {
        for (unsigned int shift = 0U; shift < 64U; shift += 8U) {
            hash ^= (value >> shift) & 0xFFU;
            hash *= 1099511628211ULL;
        }
    };
    const auto mixDouble = [&mix](double value) {
        mix(std::bit_cast<std::uint64_t>(value));
    };
    mix(state.players.size());
    mix(state.ball.id);
    mixDouble(state.timeSeconds);
    mixDouble(state.accumulatedSeconds);
    mixDouble(state.ball.sphere.center.x);
    mixDouble(state.ball.sphere.center.y);
    mixDouble(state.ball.sphere.center.z);
    mixDouble(state.ball.velocity.x);
    mixDouble(state.ball.velocity.y);
    mixDouble(state.ball.velocity.z);
    mix(state.possession.playerId.has_value() ? 1U : 0U);
    if (state.possession.playerId) mix(*state.possession.playerId);
    for (const auto& player : state.players) {
        mix(player.id);
        mix(player.teamId);
        mixDouble(player.motion.position.x);
        mixDouble(player.motion.position.y);
        mixDouble(player.motion.velocity.x);
        mixDouble(player.motion.velocity.y);
        mixDouble(player.motion.headingRadians);
    }
    return hash;
}

struct ReplayResult {
    MatchState state{};
    std::size_t contactEvents{};
    std::size_t trajectorySegments{};
    std::size_t snapshots{};
    std::size_t movedPlayers{};
};

ReplayResult runTenSecondContactReplay() {
    constexpr double fixedStep = 1.0 / 60.0;
    constexpr std::size_t tickCount = 600U;
    MatchRuntimeConfig config{};
    config.fixedStepSeconds = fixedStep;
    config.maxSubstepsPerAdvance = 1U;
    config.gravityAcceleration = 0.0;
    config.maxContactIterations = 64U;

    const auto initial = makeInitialState();
    MatchState state = initial;
    ReplayResult result{};
    for (std::size_t tick = 0U; tick < tickCount; ++tick) {
        std::vector<MatchPlayerCommand> commands;
        commands.reserve(22U);
        for (const auto& player : state.players) {
            const double direction = player.id == 1U
                ? -1.0 : (player.teamId == 0U ? 1.0 : -1.0);
            const double lateral = player.id % 2U == 0U ? 0.2 : -0.2;
            commands.push_back({
                player.id,
                {{direction * 1.5, lateral}, std::nullopt, 0.0},
                std::nullopt
            });
        }

        const auto advanced = advanceMatch(state, fixedStep, commands, config);
        expect(advanced.substepsExecuted == 1U,
               "one authoritative fixed tick executes per replay frame");
        result.contactEvents += advanced.contactEvents.size();
        result.trajectorySegments += advanced.ballTrajectory.size();
        state = advanced.state;

        if ((tick + 1U) % 60U == 0U) {
            const auto snapshot = makePresentationSnapshot(state);
            expect(snapshot.players.size() == 22U && snapshot.ball.ballId == 99U,
                   "periodic snapshots preserve all player IDs and ball identity");
            ++result.snapshots;
        }
    }

    expect(std::abs(state.timeSeconds - 10.0) < 1e-10,
           "600 fixed ticks advance exactly ten seconds");
    expect(state.players.size() == 22U,
           "sustained contact replay preserves the complete 22-player roster");
    expect(result.contactEvents > 0U,
           "moving ball produces at least one authoritative contact event");
    expect(result.trajectorySegments > 0U,
           "moving ball produces authoritative trajectory segments");
    expect(result.snapshots == 10U,
           "ten periodic 22-player presentation snapshots are captured");

    for (std::size_t index = 0U; index < state.players.size(); ++index) {
        const auto& before = initial.players[index];
        const auto& after = state.players[index];
        if (std::hypot(after.motion.position.x - before.motion.position.x,
                       after.motion.position.y - before.motion.position.y) > 1e-9) {
            ++result.movedPlayers;
        }
    }
    expect(result.movedPlayers == 22U,
           "all 22 roster players execute movement commands during the replay");
    result.state = state;
    return result;
}

void tenSecondMovingBallContactScenarioReplaysDeterministically() {
    const auto first = runTenSecondContactReplay();
    const auto second = runTenSecondContactReplay();
    expect(checksum(first.state) == checksum(second.state),
           "same ten-second 22-player contact scenario produces identical final checksum");
    expect(first.contactEvents == second.contactEvents &&
           first.trajectorySegments == second.trajectorySegments &&
           first.snapshots == second.snapshots &&
           first.movedPlayers == second.movedPlayers,
           "contact, trajectory, snapshot and movement workload counts replay identically");
}

}  // namespace

int main() {
    tenSecondMovingBallContactScenarioReplaysDeterministically();
    if (failures != 0) {
        std::cerr << failures << " sustained contact replay assertion(s) failed\n";
        return 1;
    }
    std::cout << "Ten-second 22-player moving-ball contact replay: all tests passed\n";
}
