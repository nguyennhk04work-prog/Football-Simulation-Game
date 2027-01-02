#include "FootballSimCore/MatchRuntime.h"

#include <algorithm>
#include <array>
#include <chrono>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <utility>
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

MatchPlayerCommand makeCommand(const MatchPlayerState& player) {
    MatchPlayerCommand command{};
    command.playerId = player.id;
    const double direction = (player.id % 2U == 1U) ? 1.0 : -1.0;
    command.movement.requestedAcceleration = {
        direction * 1.5, (player.teamId == 0U) ? 0.2 : -0.2
    };
    return command;
}

std::vector<MatchPlayerCommand> makeSparseCommand(const MatchState& state) {
    return {makeCommand(state.players.front())};
}

std::vector<MatchPlayerCommand> makeFullRosterCommands(const MatchState& state) {
    std::vector<MatchPlayerCommand> commands;
    commands.reserve(state.players.size());
    for (const auto& player : state.players) {
        commands.push_back(makeCommand(player));
    }
    return commands;
}

struct Measurement {
    std::array<double, kSamples> nsPerSubstep{};
    double checksum{};
    std::size_t executedSubsteps{};
    std::size_t contactEvents{};
    std::size_t trajectorySegments{};
    std::size_t possessionEvents{};
    std::size_t ballActionEvents{};
    std::size_t goalCrossings{};
};

bool validFixture(
    const MatchState& initial,
    const std::vector<MatchPlayerCommand>& commands) {
    if (initial.players.size() != 22U) return false;
    std::vector<std::uint64_t> rosterIds;
    rosterIds.reserve(initial.players.size());
    std::size_t teamCounts[2]{};
    for (const auto& player : initial.players) {
        if (player.id == 0U || player.id == initial.ball.id ||
            player.teamId > 1U ||
            std::find(rosterIds.begin(), rosterIds.end(), player.id) != rosterIds.end()) {
            return false;
        }
        rosterIds.push_back(player.id);
        ++teamCounts[player.teamId];
    }
    if (teamCounts[0] != 11U || teamCounts[1] != 11U) return false;

    std::vector<std::uint64_t> commandIds;
    commandIds.reserve(commands.size());
    for (const auto& command : commands) {
        if (command.playerId == 0U || command.playerId == initial.ball.id ||
            std::find(commandIds.begin(), commandIds.end(), command.playerId) != commandIds.end() ||
            std::find(rosterIds.begin(), rosterIds.end(), command.playerId) == rosterIds.end()) {
            return false;
        }
        commandIds.push_back(command.playerId);
    }
    return true;
}

void validateFixtureGuards() {
    const auto valid = makeInitialState();
    const std::vector<MatchPlayerCommand> noCommands;
    if (!validFixture(valid, noCommands)) {
        throw std::runtime_error("valid baseline fixture was rejected");
    }

    auto duplicateRosterId = valid;
    duplicateRosterId.players[1U].id = duplicateRosterId.players[0U].id;
    auto wrongTeamAssignment = valid;
    wrongTeamAssignment.players[0U].teamId = 1U;

    auto arbitraryStableIds = valid;
    for (std::size_t index = 0U; index < arbitraryStableIds.players.size(); ++index) {
        arbitraryStableIds.players[index].id = 1000U + (index * 17U);
        arbitraryStableIds.players[index].teamId = static_cast<std::uint8_t>(
            1U - (index / 11U));
    }
    const auto arbitraryIdCommands = makeFullRosterCommands(arbitraryStableIds);
    if (validFixture(duplicateRosterId, noCommands) ||
        validFixture(wrongTeamAssignment, noCommands) ||
        !validFixture(arbitraryStableIds, arbitraryIdCommands)) {
        throw std::runtime_error("invalid roster fixture passed validation or arbitrary stable IDs were rejected");
    }

    const std::vector<MatchPlayerCommand> duplicateCommands{
        makeCommand(valid.players[0U]), makeCommand(valid.players[0U])};
    MatchPlayerState unknownPlayer = valid.players[0U];
    unknownPlayer.id = 5000U;
    const std::vector<MatchPlayerCommand> unknownPlayerCommand{
        makeCommand(unknownPlayer)};
    MatchPlayerState ballIdentity = valid.players[0U];
    ballIdentity.id = valid.ball.id;
    const std::vector<MatchPlayerCommand> ballIdentityCommand{
        makeCommand(ballIdentity)};
    if (validFixture(valid, duplicateCommands) ||
        validFixture(valid, unknownPlayerCommand) ||
        validFixture(valid, ballIdentityCommand)) {
        throw std::runtime_error("invalid command fixture passed validation");
    }
}

double resultChecksum(const MatchAdvanceResult& result) {
    double checksum = result.state.timeSeconds;
    checksum += static_cast<double>(result.substepsExecuted);
    for (const auto& player : result.state.players) {
        checksum += static_cast<double>(player.id) * 1.0e-12;
        checksum += player.motion.position.x * 1.0e-9;
        checksum += player.motion.position.y * 1.0e-9;
        checksum += player.motion.velocity.x * 1.0e-10;
        checksum += player.motion.velocity.y * 1.0e-10;
    }
    checksum += result.state.ball.sphere.center.x * 1.0e-9;
    checksum += result.state.ball.sphere.center.y * 1.0e-9;
    checksum += result.state.ball.sphere.center.z * 1.0e-9;
    checksum += static_cast<double>(result.contactEvents.size()) * 1.0e-6;
    checksum += static_cast<double>(result.ballTrajectory.size()) * 1.0e-7;
    checksum += static_cast<double>(result.possessionEvents.size()) * 1.0e-8;
    checksum += static_cast<double>(result.ballActionEvents.size()) * 1.0e-9;
    checksum += static_cast<double>(result.goalCrossings.size()) * 1.0e-10;
    return checksum;
}

Measurement measure(
    const MatchState& initial,
    const std::vector<MatchPlayerCommand>& commands,
    const MatchRuntimeConfig& config,
    const bool carryStateAcrossCalls = false) {
    if (!validFixture(initial, commands)) {
        throw std::runtime_error("invalid workload fixture: roster or command ownership");
    }
    const auto preflightA = advanceMatch(
        initial, config.fixedStepSeconds, commands, config);
    const auto preflightB = advanceMatch(
        initial, config.fixedStepSeconds, commands, config);
    if (resultChecksum(preflightA) != resultChecksum(preflightB)) {
        throw std::runtime_error("workload fixture failed deterministic preflight");
    }
    auto reversedCommands = commands;
    std::reverse(reversedCommands.begin(), reversedCommands.end());
    const auto reorderedPreflight = advanceMatch(
        initial, config.fixedStepSeconds, reversedCommands, config);
    if (resultChecksum(preflightA) != resultChecksum(reorderedPreflight)) {
        throw std::runtime_error(
            "workload fixture output depends on caller command ordering");
    }

    Measurement measurement{};
    MatchState warmupState = initial;
    for (int warmup = 0; warmup < 100; ++warmup) {
        auto result = advanceMatch(
            carryStateAcrossCalls ? warmupState : initial,
            config.fixedStepSeconds, commands, config);
        if (carryStateAcrossCalls) {
            warmupState = std::move(result.state);
        }
    }

    for (std::size_t sample = 0; sample < kSamples; ++sample) {
        std::size_t steps = 0U;
        MatchState evolvingState = initial;
        const auto start = Clock::now();
        for (std::size_t call = 0; call < kCallsPerSample; ++call) {
            auto result = advanceMatch(
                carryStateAcrossCalls ? evolvingState : initial,
                config.fixedStepSeconds, commands, config);
            steps += result.substepsExecuted;
            measurement.checksum += resultChecksum(result);
            measurement.contactEvents += result.contactEvents.size();
            measurement.trajectorySegments += result.ballTrajectory.size();
            measurement.possessionEvents += result.possessionEvents.size();
            measurement.ballActionEvents += result.ballActionEvents.size();
            measurement.goalCrossings += result.goalCrossings.size();
            if (carryStateAcrossCalls) {
                evolvingState = std::move(result.state);
            }
        }
        const auto elapsed = std::chrono::duration_cast<std::chrono::nanoseconds>(
            Clock::now() - start).count();
        measurement.executedSubsteps += steps;
        measurement.nsPerSubstep[sample] =
            steps == 0U ? 0.0 : static_cast<double>(elapsed) / steps;
    }
    const auto expectedSubsteps = kSamples * kCallsPerSample;
    if (measurement.executedSubsteps != expectedSubsteps) {
        throw std::runtime_error("workload fixture executed an unexpected substep count");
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
              << " contact_events=" << measurement.contactEvents
              << " trajectory_segments=" << measurement.trajectorySegments
              << " possession_events=" << measurement.possessionEvents
              << " ball_action_events=" << measurement.ballActionEvents
              << " goal_crossings=" << measurement.goalCrossings
              << " checksum=" << measurement.checksum << '\n';
}
}  // namespace

int main() {
    using namespace footballsim;
    static_assert(kP95Index < kSamples);

    validateFixtureGuards();
    const MatchState initial = makeInitialState();
    const std::vector<MatchPlayerCommand> noCommands;
    const auto sparseCommand = makeSparseCommand(initial);
    const auto fullRosterCommands = makeFullRosterCommands(initial);

    if (!validFixture(initial, noCommands) ||
        !validFixture(initial, sparseCommand) ||
        !validFixture(initial, fullRosterCommands)) {
        throw std::runtime_error("workload corpus contains an invalid fixture");
    }

    MatchRuntimeConfig config{};
    config.maxSubstepsPerAdvance = 1U;
    config.gravityAcceleration = 0.0;

    const auto neutral = measure(initial, noCommands, config);
    const auto sparse = measure(initial, sparseCommand, config);
    const auto commanded = measure(initial, fullRosterCommands, config);
    const auto neutralSequence = measure(initial, noCommands, config, true);
    const auto sparseSequence = measure(initial, sparseCommand, config, true);
    const auto commandedSequence = measure(initial, fullRosterCommands, config, true);

    std::cout << "MatchRuntime workload comparison (diagnostic; not a performance gate)\n"
              << "scope=22-player fixed-step runtime; no player-player collision, tactical AI, rules, or full-match orchestration\n"
              << "players=22 fixed_hz=60 samples=" << kSamples
              << " calls_per_sample=" << kCallsPerSample << '\n';
    printMeasurement("neutral_no_player_commands", neutral);
    printMeasurement("one_player_commanded", sparse);
    printMeasurement("all_22_players_commanded", commanded);
    std::cout << "stateful_sequence=each call consumes the previous call's returned MatchState\\n";
    printMeasurement("neutral_stateful_sequence", neutralSequence);
    printMeasurement("one_player_stateful_sequence", sparseSequence);
    printMeasurement("all_22_players_stateful_sequence", commandedSequence);
    std::cout << "note=reset scenarios restart from identical initial state per call; stateful scenarios advance one evolving match state across calls; sparse workload commands player 1 only; no pitch boundaries, rules, tactical AI, or full-match orchestration; wall-clock only; no allocation attribution; compare on the same machine/build configuration\\n";
    return 0;
}
