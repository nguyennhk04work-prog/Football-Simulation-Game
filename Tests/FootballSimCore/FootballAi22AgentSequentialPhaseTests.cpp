#include "FootballSimCore/FootballDecision.h"
#include "FootballSimCore/OnBallDecision.h"
#include "FootballSimCore/PerceptionSensor.h"
#include "FootballSimCore/TeamCoordination.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <iostream>
#include <string_view>
#include <vector>

using namespace footballsim;

namespace {
int failures = 0;

void expect(bool condition, std::string_view message) {
    if (!condition) {
        ++failures;
        std::cerr << "FAIL: " << message << '\n';
    }
}

DifficultyProfile makeProfile() {
    DifficultyProfileDefinition definition{};
    definition.profileId = "integration.22-agent-sequential-phases";
    definition.schemaVersion = 1U;
    definition.revision = 1U;
    definition.level = DifficultyLevel::Level4;
    definition.policy = {
        0.6, 0.6, 0.7, 0.8, 0.6, 0.5, 0.8, 0.7,
        0.25, 0.5, 8U, 64U, 0U
    };
    return DifficultyProfile::create(definition);
}

struct PhaseMetrics {
    std::size_t decisionCalls{};
    std::size_t candidateCount{};
    std::size_t coordinationSignals{};
    std::size_t onBallOptions{};
    std::size_t staleBeliefs{};
    std::size_t refreshedBeliefs{};
};

struct ScenarioResult {
    std::array<PhaseMetrics, 4U> phases{};
    double refreshedConfidence{};
};

using Positions = std::array<Vec2, 22U>;

Positions positionsForPhase(const std::size_t phase) {
    Positions positions{};
    for (std::size_t index = 0U; index < positions.size(); ++index) {
        const auto slot = static_cast<double>(index % 11U);
        const double lateral = 10.0 + static_cast<double>(index % 6U) * 6.0;
        if (index < 11U) {
            positions[index] = {18.0 + slot * 3.0 + phase * 3.0, lateral};
        } else {
            positions[index] = {87.0 - slot * 3.0 - phase * 2.0, lateral};
        }
    }
    return positions;
}

ScenarioResult runScenario() {
    constexpr std::array<double, 4U> times{0.25, 0.50, 0.75, 1.00};
    constexpr std::array<Vec2, 4U> ballPositions{{
        {30.0, 28.0}, {48.0, 30.0}, {62.0, 32.0}, {76.0, 28.0}
    }};
    const auto profile = makeProfile();
    const PerceptionSensor sensor({120.0, 6.2831853071795864769});
    const FootballCandidateConfig candidateConfig{
        0.2, 2.0, 45.0, 18.0, 8.0, 7.0, 4.0, 28.0, 1.5, 20.0
    };
    const OnBallCandidateConfig onBallConfig{
        25.0, 20.0, 2.0, 5.0, 2.0, 10.0, 0.2
    };

    std::vector<PerceptionMemory> memories;
    memories.reserve(22U);
    for (std::size_t index = 0U; index < 22U; ++index) {
        memories.emplace_back(PerceptionMemoryConfig{2.0, 0.5, 0.3});
    }

    ScenarioResult result{};
    for (std::size_t phase = 0U; phase < times.size(); ++phase) {
        const auto positions = positionsForPhase(phase);
        std::vector<PerceptionTarget> world;
        world.reserve(22U);
        for (std::size_t index = 0U; index < positions.size(); ++index) {
            const auto team = static_cast<std::uint8_t>(index < 11U ? 0U : 1U);
            world.push_back({
                static_cast<std::uint64_t>(index + 1U), team, positions[index],
                team == 0U ? Vec2{0.5, 0.0} : Vec2{-0.5, 0.0}, 0.3
            });
        }

        std::vector<TeamCandidateInput> teamInputs;
        teamInputs.reserve(22U * 8U);
        auto& metrics = result.phases[phase];

        for (std::size_t actorIndex = 0U; actorIndex < positions.size(); ++actorIndex) {
            const auto actorId = static_cast<std::uint64_t>(actorIndex + 1U);
            const auto team = static_cast<std::uint8_t>(actorIndex < 11U ? 0U : 1U);
            std::vector<PerceptionTarget> visibleTargets;
            visibleTargets.reserve(21U);
            for (const auto& target : world) {
                if (target.entityId == actorId) continue;
                // Model one explicit temporary occlusion: player 1 cannot observe
                // player 22 during phase 1, so memory must mark it stale.
                if (phase == 1U && actorId == 1U && target.entityId == 22U) continue;
                visibleTargets.push_back(target);
            }

            const auto observations = sensor.observe(
                {actorId, positions[actorIndex],
                 team == 0U ? 0.0 : 3.14159265358979323846},
                visibleTargets, {}, times[phase]);
            auto& memory = memories[actorIndex];
            memory.update(times[phase], observations);

            if (phase == 1U && actorId == 1U) {
                const auto* hidden = memory.find(22U);
                expect(hidden != nullptr && !hidden->currentlyObserved,
                       "temporarily occluded opponent remains explicitly stale in observer memory");
                if (hidden != nullptr && !hidden->currentlyObserved) ++metrics.staleBeliefs;
            }
            if (phase == 2U && actorId == 1U) {
                const auto* reacquired = memory.find(22U);
                expect(reacquired != nullptr && reacquired->currentlyObserved,
                       "reacquired opponent becomes a fresh observation");
                if (reacquired != nullptr && reacquired->currentlyObserved) {
                    ++metrics.refreshedBeliefs;
                    result.refreshedConfidence = reacquired->confidence;
                }
            }

            const bool hasPossession =
                (phase < 2U && actorId == 1U) ||
                (phase >= 2U && actorId == 12U);
            const Vec2 attackDirection = team == 0U ? Vec2{1.0, 0.0} : Vec2{-1.0, 0.0};
            const Vec2 ownGoal = team == 0U ? Vec2{0.0, 34.0} : Vec2{105.0, 34.0};
            const FootballDecisionContext context{
                {actorId, team, positions[actorIndex]},
                ballPositions[phase], ownGoal, attackDirection, times[phase], hasPossession
            };
            const auto candidates = generateFootballActionCandidates(
                profile, context, memory.beliefs(), candidateConfig);
            ++metrics.decisionCalls;
            metrics.candidateCount += candidates.size();
            expect(!candidates.empty(),
                   "each agent generates candidates from its own persistent perception memory");
            for (const auto& candidate : candidates) {
                teamInputs.push_back({team, actorId, candidate});
            }

            if (hasPossession) {
                const Vec2 opponentGoal = team == 0U
                    ? Vec2{105.0, 34.0} : Vec2{0.0, 34.0};
                const OnBallDecisionContext onBallContext{
                    {actorId, team, positions[actorIndex]},
                    ballPositions[phase], opponentGoal, attackDirection,
                    times[phase], true
                };
                const auto onBallCandidates = generateOnBallCandidates(
                    profile, onBallContext, memory.beliefs(), onBallConfig);
                metrics.onBallOptions += onBallCandidates.size();
            }
        }

        const auto signals = planTeamCoordinationSignals(profile, teamInputs);
        metrics.coordinationSignals = signals.size();
        expect(metrics.decisionCalls == 22U,
               "all 22 agents make a decision in every sequential phase");
        expect(!signals.empty(),
               "team coordination is recomputed from current phase candidates");
    }

    expect(result.phases[0].decisionCalls == 22U &&
           result.phases[1].decisionCalls == 22U &&
           result.phases[2].decisionCalls == 22U &&
           result.phases[3].decisionCalls == 22U,
           "four phases retain complete 22-agent decision coverage");
    expect(result.phases[0].onBallOptions > 0U &&
           result.phases[1].onBallOptions > 0U &&
           result.phases[2].onBallOptions > 0U &&
           result.phases[3].onBallOptions > 0U,
           "confirmed possessor receives on-ball options in each phase");
    expect(result.phases[1].staleBeliefs == 1U,
           "one deliberately occluded belief is counted stale");
    expect(result.phases[2].refreshedBeliefs == 1U,
           "the same belief is refreshed when legitimately observed again");
    return result;
}

void sequentialTwentyTwoAgentPhasesAreDeterministic() {
    const auto first = runScenario();
    const auto second = runScenario();
    for (std::size_t phase = 0U; phase < first.phases.size(); ++phase) {
        expect(first.phases[phase].decisionCalls == second.phases[phase].decisionCalls &&
               first.phases[phase].candidateCount == second.phases[phase].candidateCount &&
               first.phases[phase].coordinationSignals == second.phases[phase].coordinationSignals &&
               first.phases[phase].onBallOptions == second.phases[phase].onBallOptions,
               "phase metrics replay identically with persistent per-agent memories");
    }
    expect(first.refreshedConfidence == second.refreshedConfidence,
           "reacquired belief confidence is deterministic");
}

}  // namespace

int main() {
    sequentialTwentyTwoAgentPhasesAreDeterministic();
    if (failures != 0) {
        std::cerr << failures << " sequential 22-agent phase assertion(s) failed\n";
        return 1;
    }
    std::cout << "Sequential 22-agent phase pipeline: all tests passed\n";
    return 0;
}
