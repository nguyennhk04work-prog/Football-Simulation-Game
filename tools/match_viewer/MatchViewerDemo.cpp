#include "FootballSimCore/EnginePresentationAdapter.h"
#include "FootballSimCore/MatchRuntime.h"
#include "FootballSimCore/MatchRuntimeFrameDriver.h"
#include "FootballSimCore/PresentationSnapshot.h"
#include "FootballSimCore/PresentationSnapshotJson.h"

#include <cstdint>
#include <fstream>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

using namespace footballsim;

int main(int argc, char** argv) {
    if (argc > 2) {
        std::cerr << "Usage: match_viewer_demo [output.json]\n";
        return 2;
    }
    const std::string outputPath = argc == 2 ? argv[1] : "match_viewer_demo.json";

    MatchState state{};
    state.ball = {99U, {{0.0, 0.0, 0.11}, 0.11}, {}, 1.0};
    std::uint64_t playerId = 1U;
    for (std::size_t team = 0U; team < 2U; ++team) {
        for (std::size_t index = 0U; index < 11U; ++index) {
            MatchPlayerState player{};
            player.id = playerId++;
            player.teamId = static_cast<std::uint8_t>(team);
            const double column = static_cast<double>(index % 4U);
            const double row = static_cast<double>(index / 4U);
            player.motion.position = team == 0U
                ? Vec2{-24.0 + column * 4.0, -18.0 + row * 9.0}
                : Vec2{24.0 - column * 4.0, 18.0 - row * 9.0};
            player.movement = {20.0, 8.0, 8.0, 12.0};
            state.players.push_back(player);
        }
    }

    MatchRuntimeConfig config{};
    config.expectedTeamPlayerCounts = {11U, 11U};
    config.maxSubstepsPerAdvance = 2U;
    config.gravityAcceleration = 0.0;
    MatchRuntimeFrameDriver driver(state, config);
    std::uint64_t nextCommandId = 1U;

    std::vector<MatchPresentationSnapshot> snapshots;
    snapshots.reserve(31U);
    snapshots.push_back(makePresentationSnapshot(state));
    for (std::size_t renderFrame = 0U; renderFrame < 30U; ++renderFrame) {
        std::vector<std::vector<TickBoundPlayerCommand>> commandBatches;
        commandBatches.reserve(2U);
        for (std::size_t step = 0U; step < 2U; ++step) {
            const std::uint64_t targetTick = driver.currentTick() + step + 1U;
            std::vector<TickBoundPlayerCommand> commands;
            commands.reserve(state.players.size());
            for (const auto& player : state.players) {
                const Vec2 acceleration = player.teamId == 0U
                    ? Vec2{4.0, 0.0} : Vec2{-4.0, 0.0};
                MatchPlayerCommand command{player.id, {acceleration, 0.0, 0.0}, std::nullopt};
                commands.push_back({
                    nextCommandId++, targetTick, player.id,
                    CommandOwner::ArtificialIntelligence, command
                });
            }
            commandBatches.push_back(std::move(commands));
        }

        const auto frame = driver.advanceFrame(
            2.0 * config.fixedStepSeconds, commandBatches);
        if (frame.plannedSubsteps != 2U || frame.ticks.size() != 2U) {
            std::cerr << "Host frame driver did not complete the two planned fixed ticks\n";
            return 1;
        }
        state = driver.state();
        const auto engineSnapshot = makeEnginePresentationSnapshot(
            driver.currentTick(), state, PresentationCoordinateConfig{1.0, {}},
            config.groundHeight);
        if (engineSnapshot.tick != driver.currentTick() ||
            engineSnapshot.players.size() != 22U) {
            std::cerr << "Engine presentation snapshot lost the 22-player host roster\n";
            return 1;
        }
        snapshots.push_back(makePresentationSnapshot(state));
    }

    if (snapshots.size() != 31U ||
        snapshots.back().players.size() != 22U) {
        std::cerr << "Full-roster viewer fixture did not preserve all 22 players\n";
        return 1;
    }

    const auto json = serializePresentationSnapshotSequenceJson(
        snapshots, PresentationSnapshotSequenceKind::ControlledDebugFixture);
    std::ofstream output(outputPath, std::ios::binary);
    if (!output) {
        std::cerr << "Cannot open output file: " << outputPath << '\n';
        return 1;
    }
    output << json << '\n';
    if (!output) {
        std::cerr << "Failed writing output file: " << outputPath << '\n';
        return 1;
    }
    std::cout << "Wrote " << snapshots.size()
              << " full-roster 22-player MatchRuntime host frames to " << outputPath << '\n';
    std::cout << "Each of 30 render frames advanced two tick-bound fixed steps through "
                 "MatchRuntimeFrameDriver; canonical Core snapshots were exported for the viewer.\n";
    return 0;
}
