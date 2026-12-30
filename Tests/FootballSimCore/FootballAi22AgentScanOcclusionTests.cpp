#include "FootballSimCore/FootballCommandAdapter.h"
#include "FootballSimCore/FootballDecision.h"
#include "FootballSimCore/PerceptionSensor.h"
#include "FootballSimCore/TeamCoordination.h"

#include <algorithm>
#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <iostream>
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
    definition.profileId = "integration.22-agent-scan-occlusion";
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

struct ScenarioResult {
    std::size_t scans{};
    std::size_t observedRelationships{};
    std::size_t staleBeliefs{};
    std::size_t candidateEvaluations{};
    std::size_t coordinationSignals{};
    std::size_t movedActors{};
    std::uint64_t checksum{};
};

std::uint64_t stateChecksum(const MatchState& state) {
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
        mix(std::bit_cast<std::uint64_t>(player.motion.headingRadians));
    }
    mix(std::bit_cast<std::uint64_t>(state.ball.sphere.center.x));
    mix(std::bit_cast<std::uint64_t>(state.ball.sphere.center.y));
    return hash;
}

ScenarioResult runOneSecondScenario() {
    constexpr std::size_t actorCount = 22U;
    constexpr std::size_t tickCount = 60U;
    constexpr double fixedStep = 1.0 / 60.0;
    const auto profile = makeProfile();
    const PerceptionSensor sensor({120.0, 4.7123889803846898577});
    const std::vector<PerceptionOccluder> occluders{{{52.5, 34.0}, 4.5}};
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
    memories.reserve(actorCount);
    schedulers.reserve(actorCount);
    for (std::size_t index = 0U; index < actorCount; ++index) {
        memories.emplace_back(PerceptionMemoryConfig{2.0, 0.5, 0.5});
        schedulers.emplace_back(profile);
    }

    ScenarioResult result{};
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
        teamInputs.reserve(actorCount * 8U);

        for (std::size_t index = 0U; index < actorCount; ++index) {
            const auto& actor = state.players[index];
            const bool scan = schedulers[index].shouldScan(now);
            std::vector<EntityObservation> observations;
            if (scan) {
                std::vector<PerceptionTarget> targets;
                targets.reserve(actorCount - 1U);
                for (const auto& target : worldTargets) {
                    if (target.entityId != actor.id) targets.push_back(target);
                }
                observations = sensor.observe(
                    {actor.id, actor.motion.position, actor.motion.headingRadians},
                    targets, occluders, now);
                ++result.scans;
                result.observedRelationships += observations.size();
            }
            memories[index].update(now, observations);

            for (const auto& belief : memories[index].beliefs()) {
                if (!belief.currentlyObserved && now > belief.lastObservedAtSeconds) {
                    ++result.staleBeliefs;
                }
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
                profile, context, memories[index].beliefs(), candidateConfig);
            result.candidateEvaluations += candidates.size();
            expect(!candidates.empty(),
                   "every agent continues generating decisions between perception scans");
            for (const auto& candidate : candidates) {
                teamInputs.push_back({actor.teamId, actor.id, candidate});
            }

            const auto* selected = bestMovementCandidate(candidates);
            expect(selected != nullptr,
                   "every agent retains a legal movement candidate");
            if (selected != nullptr) {
                const FootballCommandAdapterContext commandContext{
                    actor.id, actor.motion.position, actor.motion.headingRadians,
                    movement, adapter, false
                };
                commands.push_back(translateFootballCandidate(*selected, commandContext));
            }
        }

        const auto signals = planTeamCoordinationSignals(profile, teamInputs);
        result.coordinationSignals += signals.size();
        expect(!signals.empty(), "team coordination continues on every simulation tick");

        const auto advanced = advanceMatch(state, fixedStep, commands);
        expect(advanced.substepsExecuted == 1U,
               "one fixed simulation tick executes per 60 Hz scenario step");
        state = advanced.state;
    }

    expect(std::abs(state.timeSeconds - 1.0) < 1e-10,
           "60 fixed steps advance exactly one second");
    expect(result.scans == actorCount * 4U,
           "each of 22 agents follows the 0.25-second perception scan cadence");
    expect(result.observedRelationships > 0U &&
           result.observedRelationships < result.scans * (actorCount - 1U),
           "range/FOV/occlusion filtering removes hidden observer-target relationships");
    expect(result.staleBeliefs > 0U,
           "memory retains stale observer-limited beliefs between scans");
    expect(result.candidateEvaluations >= actorCount * tickCount,
           "decision generation continues across all agents and all 60 ticks");

    for (std::size_t index = 0U; index < actorCount; ++index) {
        const auto& before = initial.players[index];
        const auto& after = state.players[index];
        if (std::hypot(after.motion.position.x - before.motion.position.x,
                       after.motion.position.y - before.motion.position.y) > 1e-9) {
            ++result.movedActors;
        }
    }
    expect(result.movedActors >= 16U,
           "at least 16 of 22 actors execute movement over the one-second scenario");
    result.checksum = stateChecksum(state);
    return result;
}

void multiTickPerceptionAndDecisionReplayIsDeterministic() {
    const auto first = runOneSecondScenario();
    const auto second = runOneSecondScenario();
    expect(first.checksum == second.checksum,
           "same scan/occlusion/memory scenario produces identical authoritative replay checksum");
    expect(first.scans == second.scans &&
           first.observedRelationships == second.observedRelationships &&
           first.staleBeliefs == second.staleBeliefs &&
           first.candidateEvaluations == second.candidateEvaluations &&
           first.coordinationSignals == second.coordinationSignals &&
           first.movedActors == second.movedActors,
           "all perception, memory, decision and coordination workload counts replay identically");
}

}  // namespace

int main() {
    multiTickPerceptionAndDecisionReplayIsDeterministic();
    if (failures != 0) {
        std::cerr << failures << " multi-tick AI integration assertion(s) failed\n";
        return 1;
    }
    std::cout << "22-agent one-second scan/occlusion AI integration: all tests passed\n";
}
