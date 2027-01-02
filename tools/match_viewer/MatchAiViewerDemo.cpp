#include "FootballSimCore/FootballCommandAdapter.h"
#include "FootballSimCore/OnBallDecision.h"
#include "FootballSimCore/PerceptionMemory.h"
#include "FootballSimCore/PerceptionSensor.h"
#include "FootballSimCore/PresentationSnapshot.h"
#include "FootballSimCore/PresentationSnapshotJson.h"
#include "FootballSimCore/MatchRuntime.h"
#include "FootballSimCore/MatchRuntimeFrameDriver.h"
#include "FootballSimCore/EnginePresentationAdapter.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

using namespace footballsim;

namespace {

DifficultyProfile makeFixtureProfile() {
    DifficultyProfileDefinition definition{};
    definition.profileId = "fixture.observer-limited-1v1";
    definition.schemaVersion = 1U;
    definition.revision = 1U;
    definition.level = DifficultyLevel::Level4;
    // Synthetic fixture policy only; these values are not production difficulty presets.
    definition.policy = {
        0.6, 0.6, 0.7, 0.8, 0.6, 0.5, 0.8, 0.7,
        0.25, 0.5, 8U, 8U, 0U
    };
    return DifficultyProfile::create(definition);
}

const FootballActionCandidate* findIntent(
    const std::vector<FootballActionCandidate>& candidates,
    const FootballIntentType intent
) {
    const auto found = std::find_if(candidates.begin(), candidates.end(),
        [intent](const FootballActionCandidate& candidate) {
            return candidate.intent == intent;
        });
    return found == candidates.end() ? nullptr : &*found;
}

}  // namespace

int main(int argc, char** argv) {
    if (argc > 2) {
        std::cerr << "Usage: match_ai_viewer_demo [output.json]\n";
        return 2;
    }
    const std::string outputPath = argc == 2 ? argv[1] : "match_ai_viewer_demo.json";

    const auto profile = makeFixtureProfile();
    const PerceptionSensor sensor({60.0, 6.2831853071795864769});
    std::array<PerceptionMemory, 2U> memories{
        PerceptionMemory(PerceptionMemoryConfig{}),
        PerceptionMemory(PerceptionMemoryConfig{})
    };
    const FootballCandidateConfig candidateConfig{
        0.2, 2.0, 30.0, 12.0, 8.0, 5.0, 3.0, 22.0, 1.5, 20.0
    };
    const OnBallCandidateConfig onBallConfig{
        20.0, 18.0, 1.0, 0.1, 0.0, 5.0, 0.2
    };
    const MovementConfig movement{1.0, 0.5, 8.0, 1.0, false, 0.0};
    const FootballCommandAdapterConfig adapter{0.01, 0.05};

    MatchState state{};
    state.ball = {99U, {{-0.4, 0.0, 0.11}, 0.11}, {}, 1.0};
    MatchPlayerState home{};
    home.id = 1U;
    home.teamId = 0U;
    home.motion.position = {-1.0, 0.0};
    home.movement = movement;
    MatchPlayerState away{};
    away.id = 2U;
    away.teamId = 1U;
    away.motion.position = {8.0, 0.0};
    away.movement = movement;
    state.players = {home, away};

    MatchRuntimeConfig runtimeConfig{};
    runtimeConfig.expectedTeamPlayerCounts = {1U, 1U};
    runtimeConfig.maxSubstepsPerAdvance = 1U;
    // Keep this intent-pipeline fixture free of uncalibrated free-flight gravity.
    runtimeConfig.gravityAcceleration = 0.0;
    // Synthetic fixture offset only; this exercises the opt-in kinematic carry anchor.
    runtimeConfig.ballCarryAnchor = BallCarryAnchorConfig{{0.6, 0.0}};
    runtimeConfig.possession.reacquisitionCooldownSeconds = 0.5;
    auto runtimeDriver = std::make_unique<MatchRuntimeFrameDriver>(state, runtimeConfig);
    std::uint64_t nextCommandId = 1U;

    std::vector<MatchPresentationSnapshot> snapshots;
    snapshots.reserve(31U);
    snapshots.push_back(makePresentationSnapshot(state));

    std::size_t carryCommands = 0U;
    std::size_t pressCommands = 0U;
    std::size_t possessionTransitions = 0U;
    std::size_t syntheticKickAttempts = 0U;
    std::size_t syntheticKickContacts = 0U;
    bool syntheticKickFixtureEnabled = false;
    bool syntheticKickCompleted = false;
    BallFootActionInput syntheticKick{};
    syntheticKick.action.type = BallActionType::Kick;
    syntheticKick.action.strikeImpulse = {4.0, 0.0, 0.0};
    syntheticKick.action.ballMass = 1.0;
    for (std::size_t tick = 1U; tick <= 180U; ++tick) {
        std::vector<PerceptionTarget> targets;
        targets.reserve(state.players.size() + 1U);
        for (const auto& player : state.players) {
            targets.push_back({
                player.id, player.teamId, player.motion.position,
                player.motion.velocity, player.capsuleRadius
            });
        }
        // The ball enters the AI only through the same geometric sensor and memory path.
        targets.push_back({
            state.ball.id, 0U,
            {state.ball.sphere.center.x, state.ball.sphere.center.y},
            {state.ball.velocity.x, state.ball.velocity.y},
            state.ball.sphere.radius
        });

        std::vector<MatchPlayerCommand> commands;
        commands.reserve(state.players.size());
        for (std::size_t playerIndex = 0U; playerIndex < state.players.size(); ++playerIndex) {
            const auto& player = state.players[playerIndex];
            const auto observations = sensor.observe(
                {player.id, player.motion.position, player.motion.headingRadians},
                targets, {}, state.timeSeconds);
            auto& memory = memories[playerIndex];
            memory.update(state.timeSeconds, observations);

            const EntityBelief* ballBelief = memory.find(state.ball.id);
            if (ballBelief == nullptr) continue;

            std::vector<EntityBelief> playerBeliefs;
            playerBeliefs.reserve(memory.beliefs().size());
            for (const auto& belief : memory.beliefs()) {
                if (belief.entityId != state.ball.id) playerBeliefs.push_back(belief);
            }

            const bool hasPossession =
                state.possession.playerId == player.id;
            const Vec2 attackDirection = player.teamId == 0U
                ? Vec2{1.0, 0.0} : Vec2{-1.0, 0.0};
            const Vec2 opponentGoal = player.teamId == 0U
                ? Vec2{20.0, 0.0} : Vec2{-20.0, 0.0};

            FootballActionCandidate selected{};
            bool hasSelected = false;
            if (hasPossession) {
                const OnBallDecisionContext context{
                    {player.id, player.teamId, player.motion.position},
                    ballBelief->estimatedPosition,
                    opponentGoal,
                    attackDirection,
                    state.timeSeconds,
                    true
                };
                const auto candidates = generateOnBallCandidates(
                    profile, context, playerBeliefs, onBallConfig);
                if (const auto* carry = findIntent(candidates, FootballIntentType::Carry)) {
                    selected = *carry;
                    hasSelected = true;
                    ++carryCommands;
                }
            } else {
                const Vec2 ownGoal = player.teamId == 0U
                    ? Vec2{-20.0, 0.0} : Vec2{20.0, 0.0};
                const FootballDecisionContext context{
                    {player.id, player.teamId, player.motion.position},
                    ballBelief->estimatedPosition,
                    ownGoal,
                    attackDirection,
                    state.timeSeconds,
                    false
                };
                const auto candidates = generateFootballActionCandidates(
                    profile, context, playerBeliefs, candidateConfig);
                const auto* press = findIntent(candidates, FootballIntentType::Press);
                const auto* recover = findIntent(candidates, FootballIntentType::Recover);
                const auto* support = findIntent(candidates, FootballIntentType::Support);
                const auto* choice = press != nullptr ? press
                    : (recover != nullptr ? recover : support);
                if (choice != nullptr) {
                    selected = *choice;
                    hasSelected = true;
                    if (selected.intent == FootballIntentType::Press) ++pressCommands;
                }
            }

            if (!hasSelected) continue;
            const FootballCommandAdapterContext commandContext{
                player.id,
                player.motion.position,
                player.motion.headingRadians,
                player.movement,
                adapter,
                hasPossession
            };
            auto command = translateFootballCandidate(selected, commandContext);
            if (!syntheticKickCompleted && player.id == home.id &&
                hasPossession && tick >= 30U) {
                if (!syntheticKickFixtureEnabled) {
                    // Switch immutable runtime configuration at a tick boundary.
                    // Preserve the authoritative state, tick index and backlog.
                    runtimeConfig.ballCarryAnchor.reset();
                    constexpr double footLeadAngle = 0.4;
                    runtimeConfig.ballFootProxy = BallFootProxyConfig{
                        {0.6 * std::cos(footLeadAngle),
                         0.6 * std::sin(footLeadAngle)},
                        0.11, 0.0, 0.1
                    };
                    runtimeDriver = std::make_unique<MatchRuntimeFrameDriver>(
                        state, runtimeConfig, runtimeDriver->currentTick(),
                        runtimeDriver->accumulatedSeconds());
                    syntheticKickFixtureEnabled = true;
                }
                command.movement.desiredHeadingRadians = -0.4;
                command.ballAction = syntheticKick;
                ++syntheticKickAttempts;
            }
            commands.push_back(command);
        }

        std::vector<TickBoundPlayerCommand> tickCommands;
        tickCommands.reserve(commands.size());
        const std::uint64_t targetTick = runtimeDriver->currentTick() + 1U;
        for (const auto& command : commands) {
            tickCommands.push_back({
                nextCommandId++, targetTick, command.playerId,
                CommandOwner::ArtificialIntelligence, command
            });
        }
        const auto frame = runtimeDriver->advanceFrame(
            runtimeConfig.fixedStepSeconds, {tickCommands});
        if (frame.plannedSubsteps != 1U || frame.ticks.size() != 1U) {
            std::cerr << "Host frame driver did not complete exactly one fixture tick\n";
            return 1;
        }
        const auto& advanced = frame.ticks.front().advance;
        possessionTransitions += advanced.possessionEvents.size();
        if (!syntheticKickCompleted &&
            std::any_of(advanced.ballActionEvents.begin(), advanced.ballActionEvents.end(),
                [](const BallFootActionResult& event) {
                    return event.contact.has_value() && event.action.applied;
                })) {
            ++syntheticKickContacts;
            syntheticKickCompleted = true;
        }
        state = advanced.state;
        const auto engineSnapshot = makeEnginePresentationSnapshot(
            frame.ticks.front().tick, state, PresentationCoordinateConfig{1.0, {}},
            runtimeConfig.groundHeight);
        if (engineSnapshot.tick != frame.ticks.front().tick ||
            engineSnapshot.players.size() != state.players.size()) {
            std::cerr << "Engine presentation snapshot lost its tick or roster identity\n";
            return 1;
        }

        if (tick % 6U == 0U) {
            snapshots.push_back(makePresentationSnapshot(state));
        }
    }

    if (snapshots.size() != 31U || carryCommands == 0U ||
        pressCommands == 0U || possessionTransitions == 0U ||
        syntheticKickAttempts == 0U || syntheticKickContacts == 0U) {
        std::cerr << "AI fixture did not exercise the expected possession, Carry, Press and snapshot paths\n";
        return 1;
    }

    const auto json = serializePresentationSnapshotSequenceJson(
        snapshots, PresentationSnapshotSequenceKind::ObserverLimitedAiFixture);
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
              << " observer-limited AI MatchRuntime frames to " << outputPath << '\n';
    std::cout << "AI commands: Carry=" << carryCommands
              << ", Press=" << pressCommands
              << ", possession transitions=" << possessionTransitions << '\n';
    std::cout << "Synthetic moving-foot Kick: attempts=" << syntheticKickAttempts
              << ", verified contacts=" << syntheticKickContacts << '\n';
    std::cout << "Synthetic 1v1 fixture only: carry and foot proxies use caller-authored "
                 "fixture geometry; one scripted Kick exercises swept contact. No production "
                 "calibration, physical dribble, player data or full football rules are implied.\n";
    return 0;
}
