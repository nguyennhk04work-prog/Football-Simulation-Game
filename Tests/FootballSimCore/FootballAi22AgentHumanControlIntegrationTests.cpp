#include "FootballSimCore/EngineAdapterContract.h"
#include "FootballSimCore/FootballCommandAdapter.h"
#include "FootballSimCore/FootballDecision.h"
#include "FootballSimCore/PerceptionSensor.h"
#include "FootballSimCore/TeamCoordination.h"

#include <algorithm>
#include <bit>
#include <cmath>
#include <cstdint>
#include <iostream>
#include <set>
#include <string_view>
#include <vector>

using namespace footballsim;

namespace {
int failures = 0;

void expect(bool value, std::string_view message) {
    if (!value) {
        ++failures;
        std::cerr << "FAIL: " << message << '\n';
    }
}

DifficultyProfile makeProfile() {
    DifficultyProfileDefinition definition{};
    definition.profileId = "integration.22-agent-human-owned-actor";
    definition.schemaVersion = 1U;
    definition.revision = 1U;
    definition.level = DifficultyLevel::Level4;
    definition.policy = {
        0.6, 0.6, 0.7, 0.8, 0.6, 0.5, 0.8, 0.7,
        0.25, 0.5, 8U, 64U, 0U
    };
    return DifficultyProfile::create(definition);
}

const FootballActionCandidate* bestMovementCandidate(
    const std::vector<FootballActionCandidate>& candidates) {
    const auto found = std::find_if(candidates.begin(), candidates.end(),
        [](const auto& candidate) {
            return candidate.intent == FootballIntentType::Support ||
                candidate.intent == FootballIntentType::Press ||
                candidate.intent == FootballIntentType::Cover ||
                candidate.intent == FootballIntentType::Recover;
        });
    return found == candidates.end() ? nullptr : &*found;
}

std::uint64_t checksum(const MatchState& state) {
    std::uint64_t hash = 14695981039346656037ULL;
    const auto mix = [&hash](std::uint64_t value) {
        for (unsigned int shift = 0U; shift < 64U; shift += 8U) {
            hash ^= (value >> shift) & 0xFFU;
            hash *= 1099511628211ULL;
        }
    };
    mix(state.players.size());
    mix(state.ball.id);
    mix(std::bit_cast<std::uint64_t>(state.timeSeconds));
    for (const auto& player : state.players) {
        mix(player.id);
        mix(player.teamId);
        mix(std::bit_cast<std::uint64_t>(player.motion.position.x));
        mix(std::bit_cast<std::uint64_t>(player.motion.position.y));
        mix(std::bit_cast<std::uint64_t>(player.motion.velocity.x));
        mix(std::bit_cast<std::uint64_t>(player.motion.velocity.y));
    }
    return hash;
}

struct ScenarioResult {
    MatchState state{};
    std::size_t humanCommands{};
    std::size_t aiCommands{};
    std::size_t aiDecisionCalls{};
    std::size_t aiObservedHuman{};
    std::size_t coordinationSignals{};
    std::size_t movedAiPlayers{};
};

ScenarioResult runHumanOwnedActorScenario() {
    constexpr std::size_t actorCount = 22U;
    constexpr std::size_t humanPlayerId = 1U;
    constexpr std::size_t tickCount = 60U;
    constexpr double fixedStep = 1.0 / 60.0;
    const auto profile = makeProfile();
    const PerceptionSensor sensor({120.0, 6.2831853071795864769});
    const FootballCandidateConfig candidateConfig{
        0.2, 2.0, 45.0, 18.0, 8.0, 7.0, 4.0, 28.0, 1.5, 20.0
    };
    const MovementConfig movement{20.0, 8.0, 8.0, 12.0, false, 0.0};
    const FootballCommandAdapterConfig adapter{0.5, 2.0};

    MatchState state{};
    state.ball = {99U, {{52.5, 34.0, 0.11}, 0.11}, {}, 1.0};
    state.players.reserve(actorCount);
    for (std::uint64_t id = 1U; id <= actorCount; ++id) {
        const auto slot = static_cast<double>((id - 1U) % 11U);
        const auto team = static_cast<std::uint8_t>(id <= 11U ? 0U : 1U);
        MatchPlayerState player{};
        player.id = id;
        player.teamId = team;
        player.movement = movement;
        player.motion.position = {
            team == 0U ? 10.0 + slot * 3.5 : 95.0 - slot * 3.5,
            10.0 + static_cast<double>((id - 1U) % 6U) * 9.0
        };
        player.motion.headingRadians = team == 0U ? 0.0 : 3.14159265358979323846;
        state.players.push_back(player);
    }
    const auto initial = state;

    std::vector<PerceptionMemory> memories;
    std::vector<PerceptionScanScheduler> schedulers;
    memories.reserve(actorCount - 1U);
    schedulers.reserve(actorCount - 1U);
    for (std::size_t index = 0U; index < actorCount - 1U; ++index) {
        memories.emplace_back(PerceptionMemoryConfig{2.0, 0.5, 0.5});
        schedulers.emplace_back(profile);
    }

    ScenarioResult result{};
    std::uint64_t commandId = 1U;
    for (std::size_t tick = 0U; tick < tickCount; ++tick) {
        const double now = state.timeSeconds;
        std::vector<PerceptionTarget> worldTargets;
        worldTargets.reserve(actorCount);
        for (const auto& player : state.players) {
            worldTargets.push_back({
                player.id, player.teamId, player.motion.position,
                player.motion.velocity, player.capsuleRadius
            });
        }

        std::vector<MatchPlayerCommand> commands;
        commands.reserve(actorCount);
        std::vector<TeamCandidateInput> teamInputs;
        teamInputs.reserve((actorCount - 1U) * 8U);
        std::set<std::uint64_t> commandPlayers;

        for (std::size_t index = 0U; index < actorCount; ++index) {
            const auto& actor = state.players[index];
            MatchPlayerCommand command{};
            CommandOwner owner = CommandOwner::ArtificialIntelligence;

            if (actor.id == humanPlayerId) {
                owner = CommandOwner::Human;
                command = {
                    actor.id,
                    {{0.0, 1.5}, std::nullopt, 0.0},
                    std::nullopt
                };
                ++result.humanCommands;
            } else {
                const std::size_t memoryIndex = index - 1U;
                std::vector<EntityObservation> observations;
                if (schedulers[memoryIndex].shouldScan(now)) {
                    std::vector<PerceptionTarget> targets;
                    targets.reserve(actorCount - 1U);
                    for (const auto& target : worldTargets) {
                        if (target.entityId != actor.id) targets.push_back(target);
                    }
                    observations = sensor.observe(
                        {actor.id, actor.motion.position, actor.motion.headingRadians},
                        targets, {}, now);
                }
                memories[memoryIndex].update(now, observations);
                if (memories[memoryIndex].find(humanPlayerId) != nullptr) {
                    ++result.aiObservedHuman;
                }

                const Vec2 attackDirection = actor.teamId == 0U
                    ? Vec2{1.0, 0.0} : Vec2{-1.0, 0.0};
                const Vec2 ownGoal = actor.teamId == 0U
                    ? Vec2{0.0, 34.0} : Vec2{105.0, 34.0};
                const FootballDecisionContext context{
                    {actor.id, actor.teamId, actor.motion.position},
                    {52.5, 34.0}, ownGoal, attackDirection, now
                };
                const auto candidates = generateFootballActionCandidates(
                    profile, context, memories[memoryIndex].beliefs(), candidateConfig);
                ++result.aiDecisionCalls;
                for (const auto& candidate : candidates) {
                    teamInputs.push_back({actor.teamId, actor.id, candidate});
                }
                const auto* selected = bestMovementCandidate(candidates);
                expect(selected != nullptr,
                       "every AI teammate/opponent retains a legal movement candidate");
                if (selected != nullptr) {
                    const FootballCommandAdapterContext commandContext{
                        actor.id, actor.motion.position, actor.motion.headingRadians,
                        movement, adapter, false
                    };
                    command = translateFootballCandidate(*selected, commandContext);
                }
                ++result.aiCommands;
            }

            TickBoundPlayerCommand envelope{};
            envelope.commandId = commandId++;
            envelope.targetTick = static_cast<std::uint64_t>(tick + 1U);
            envelope.playerId = actor.id;
            envelope.owner = owner;
            envelope.command = command;
            expect(validateCommandEnvelope(
                envelope, static_cast<std::uint64_t>(tick + 1U)) ==
                    CommandEnvelopeStatus::Accepted,
                "Human and AI commands both satisfy the same tick-bound transport contract");
            expect(commandPlayers.insert(envelope.playerId).second,
                   "each player receives exactly one owner-assigned command per tick");
            commands.push_back(envelope.command);
        }

        const auto signals = planTeamCoordinationSignals(profile, teamInputs);
        result.coordinationSignals += signals.size();
        expect(!signals.empty(),
               "AI teammates/opponents continue team coordination around human-owned actor");
        expect(commands.size() == actorCount && commandPlayers.size() == actorCount,
               "each tick contains exactly 22 uniquely owned commands");

        const auto advanced = advanceMatch(state, fixedStep, commands);
        expect(advanced.substepsExecuted == 1U,
               "authoritative MatchRuntime advances exactly one fixed tick");
        state = advanced.state;
    }

    expect(std::abs(state.timeSeconds - 1.0) < 1e-10,
           "60 fixed ticks advance exactly one second");
    expect(result.humanCommands == tickCount,
           "human-owned actor receives one human command per tick");
    expect(result.aiCommands == (actorCount - 1U) * tickCount,
           "the other 21 agents receive AI commands on every tick");
    expect(result.aiDecisionCalls == result.aiCommands,
           "the human-owned actor is never passed through autonomous decision generation");
    expect(result.aiObservedHuman == (actorCount - 1U) * tickCount,
           "all 21 AI agents retain perception of the human-controlled actor");
    expect(result.coordinationSignals > 0U,
           "AI coordination remains active in human-controlled mode");

    const auto& humanBefore = initial.players.front();
    const auto& humanAfter = state.players.front();
    expect(humanAfter.motion.position.y > humanBefore.motion.position.y + 0.05,
           "human-owned actor executes the human movement command");

    for (std::size_t index = 1U; index < actorCount; ++index) {
        const auto& before = initial.players[index];
        const auto& after = state.players[index];
        if (std::hypot(after.motion.position.x - before.motion.position.x,
                       after.motion.position.y - before.motion.position.y) > 1e-9) {
            ++result.movedAiPlayers;
        }
    }
    expect(result.movedAiPlayers >= 16U,
           "AI teammates and opponents remain active around the human-controlled actor");
    result.state = state;
    return result;
}

void humanControlledActorModeReplaysDeterministically() {
    const auto first = runHumanOwnedActorScenario();
    const auto second = runHumanOwnedActorScenario();
    expect(checksum(first.state) == checksum(second.state),
           "same human-owned actor scenario produces identical authoritative replay checksum");
    expect(first.humanCommands == second.humanCommands &&
           first.aiCommands == second.aiCommands &&
           first.aiDecisionCalls == second.aiDecisionCalls &&
           first.aiObservedHuman == second.aiObservedHuman &&
           first.coordinationSignals == second.coordinationSignals &&
           first.movedAiPlayers == second.movedAiPlayers,
           "human/AI ownership, perception, coordination and execution counts replay identically");
}

}  // namespace

int main() {
    humanControlledActorModeReplaysDeterministically();
    if (failures != 0) {
        std::cerr << failures << " human-owned actor integration assertion(s) failed\n";
        return 1;
    }
    std::cout << "22-agent human-controlled actor integration: all tests passed\n";
}
