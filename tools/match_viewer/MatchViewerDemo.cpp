#include "FootballSimCore/MatchRuntime.h"
#include "FootballSimCore/PresentationSnapshot.h"
#include "FootballSimCore/PresentationSnapshotJson.h"

#include <fstream>
#include <iostream>
#include <string>
#include <vector>

using namespace footballsim;

int main(int argc, char** argv) {
    if (argc > 2) {
        std::cerr << "Usage: match_viewer_demo [output.json]\n";
        return 2;
    }
    const std::string outputPath = argc == 2 ? argv[1] : "match_viewer_demo.json";

    MatchState state{};
    state.ball = {99U, {{0.0, 0.0, 0.11}, 0.11}, {0.0, 0.0, 0.0}, 1.0};
    MatchPlayerState home{};
    home.id = 1U;
    home.teamId = 0U;
    home.motion.position = {-2.0, 0.0};
    home.movement = {20.0, 8.0, 8.0, 12.0};
    MatchPlayerState away{};
    away.id = 2U;
    away.teamId = 1U;
    away.motion.position = {2.0, 0.0};
    away.movement = {20.0, 8.0, 8.0, 12.0};
    state.players = {home, away};

    MatchRuntimeConfig config{};
    config.expectedTeamPlayerCounts = {1U, 1U};
    config.maxSubstepsPerAdvance = 1U;

    std::vector<MatchPresentationSnapshot> snapshots;
    snapshots.reserve(31U);
    snapshots.push_back(makePresentationSnapshot(state));
    for (std::size_t tick = 1U; tick <= 180U; ++tick) {
        const std::vector<MatchPlayerCommand> commands{
            {1U, {{6.0, 0.0}, 0.0, 0.0}},
            {2U, {{-6.0, 0.0}, 3.14159265358979323846, 0.0}}
        };
        const auto result = advanceMatch(state, config.fixedStepSeconds, commands, config);
        state = result.state;
        if (tick % 6U == 0U) {
            snapshots.push_back(makePresentationSnapshot(state));
        }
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
              << " controlled MatchRuntime debug frames to " << outputPath << '\n';
    std::cout << "Open tools/match_viewer/index.html and load this JSON file.\n";
    return 0;
}
