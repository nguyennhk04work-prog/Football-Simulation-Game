#include "FootballSimCore/MatchRuntime.h"

#include <algorithm>
#include <array>
#include <chrono>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <string_view>
#include <vector>

namespace {
using namespace footballsim;
using Clock = std::chrono::steady_clock;
constexpr std::size_t kSamples = 21U;
constexpr std::size_t kCallsPerSample = 500U;
constexpr std::size_t kP95Index = (kSamples * 95U + 99U) / 100U - 1U;

MatchState makeInitialState() {
    MatchState state{};
    state.ball = {99U, {{0.5, 0.0, 0.11}, 0.11}, {}, 1.0};
    state.players.reserve(22U);
    for (std::uint64_t i = 0; i < 22U; ++i) {
        MatchPlayerState player{};
        player.id = i + 1U;
        player.teamId = static_cast<std::uint8_t>(i / 11U);
        player.motion.position = {
            static_cast<double>(i % 11U) * 4.0,
            static_cast<double>(i / 11U) * 20.0
        };
        player.movement = {20.0, 8.0, 8.0, 12.0};
        state.players.push_back(player);
    }
    return state;
}

MatchPlayerCommand makeCommand(const std::uint64_t playerId) {
    MatchPlayerCommand command{};
    command.playerId = playerId;
    const double direction = (playerId % 2U == 1U) ? 1.0 : -1.0;
    command.movement.requestedAcceleration = {
        direction * 1.5, (playerId <= 11U) ? 0.2 : -0.2
    };
    return command;
}

std::vector<MatchPlayerCommand> makeSparseCommand() {
    return {makeCommand(1U)};
}

std::vector<MatchPlayerCommand> makeFullRosterCommands() {
    std::vector<MatchPlayerCommand> commands;
    commands.reserve(22U);
    for (std::uint64_t i = 1U; i <= 22U; ++i) {
        commands.push_back(makeCommand(i));
    }
    return commands;
}

struct Measurement {
    std::array<double, kSamples> nsPerSubstep{};
    double checksum{};
    std::size_t executedSubsteps{};
};

Measurement measure(
    const MatchState& initial,
    const std::vector<MatchPlayerCommand>& commands,
    const MatchRuntimeConfig& config) {
    Measurement measurement{};
    for (int warmup = 0; warmup < 100; ++warmup) {
        (void)advanceMatch(initial, config.fixedStepSeconds, commands, config);
    }

    for (std::size_t sample = 0; sample < kSamples; ++sample) {
        std::size_t steps = 0U;
        const auto start = Clock::now();
        for (std::size_t call = 0; call < kCallsPerSample; ++call) {
            const auto result = advanceMatch(
                initial, config.fixedStepSeconds, commands, config);
            steps += result.substepsExecuted;
            measurement.checksum += result.state.timeSeconds;
            for (const auto& player : result.state.players) {
                measurement.checksum += player.motion.position.x * 1.0e-9;
                measurement.checksum += player.motion.position.y * 1.0e-9;
            }
        }
        const auto elapsed = std::chrono::duration_cast<std::chrono::nanoseconds>(
            Clock::now() - start).count();
        measurement.executedSubsteps += steps;
        measurement.nsPerSubstep[sample] =
            steps == 0U ? 0.0 : static_cast<double>(elapsed) / steps;
    }
    std::sort(measurement.nsPerSubstep.begin(), measurement.nsPerSubstep.end());
    return measurement;
}

void printMeasurement(
    std::string_view label,
    const Measurement& measurement) {
    std::cout << "scenario=" << label
              << " calls=" << kCallsPerSample * kSamples
              << " executed_substeps=" << measurement.executedSubsteps
              << " ns_per_substep_median=" << std::fixed << std::setprecision(1)
              << measurement.nsPerSubstep[kSamples / 2U]
              << " ns_per_substep_p95_nearest_rank="
              << measurement.nsPerSubstep[kP95Index]
              << " checksum=" << measurement.checksum << '\n';
}
}  // namespace

int main() {
    using namespace footballsim;
    static_assert(kP95Index < kSamples);

    const MatchState initial = makeInitialState();
    const std::vector<MatchPlayerCommand> noCommands;
    const auto sparseCommand = makeSparseCommand();
    const auto fullRosterCommands = makeFullRosterCommands();

    MatchRuntimeConfig config{};
    config.maxSubstepsPerAdvance = 1U;
    config.gravityAcceleration = 0.0;

    const auto neutral = measure(initial, noCommands, config);
    const auto sparse = measure(initial, sparseCommand, config);
    const auto commanded = measure(initial, fullRosterCommands, config);

    std::cout << "MatchRuntime workload comparison (diagnostic; not a performance gate)\n"
              << "scope=22-player fixed-step runtime; no player-player collision, tactical AI, rules, or full-match orchestration\n"
              << "players=22 fixed_hz=60 samples=" << kSamples
              << " calls_per_sample=" << kCallsPerSample << '\n';
    printMeasurement("neutral_no_player_commands", neutral);
    printMeasurement("one_player_commanded", sparse);
    printMeasurement("all_22_players_commanded", commanded);
    std::cout << "note=three separate scenarios from identical initial state; sparse workload commands player 1 only; wall-clock only; no allocation attribution; compare on the same machine/build configuration\n";
    return 0;
}
