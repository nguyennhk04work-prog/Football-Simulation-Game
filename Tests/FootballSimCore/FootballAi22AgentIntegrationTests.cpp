#include "FootballSimCore/EntityPredictor.h"
#include "FootballSimCore/FootballCommandAdapter.h"
#include "FootballSimCore/FootballDecision.h"
#include "FootballSimCore/PerceptionSensor.h"
#include "FootballSimCore/TeamCoordination.h"

#include <algorithm>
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
    definition.profileId = "integration.22-agent-scenario";
    definition.schemaVersion = 1U;
    definition.revision = 1U;
    definition.level = DifficultyLevel::Level4;
    definition.policy = {
        0.6, 0.6, 0.7, 0.8, 0.6, 0.5, 0.8, 0.7,
        0.25, 0.5, 8U, 64U, 0U
    };
    return DifficultyProfile::create(definition);
}

struct Actor {
    std::uint64_t id{};
    std::uint8_t team{};
    Vec2 position{};
};

struct ScenarioResult {
    std::size_t observedBeliefs{};
    std::size_t generatedCandidates{};
    std::size_t coordinationSignals{};
    std::size_t pressSignals{};
    std::size_t movedActors{};
    std::uint64_t checksum{};
};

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
    for (const auto& player : state.players) {
        mix(player.id);
        mix(player.teamId);
        mix(static_cast<std::uint64_t>(std::llround(player.motion.position.x * 1000000.0)));
        mix(static_cast<std::uint64_t>(std::llround(player.motion.position.y * 1000000.0)));
        mix(static_cast<std::uint64_t>(std::llround(player.motion.velocity.x * 1000000.0)));
        mix(static_cast<std::uint64_t>(std::llround(player.motion.velocity.y * 1000000.0)));
    }
    mix(static_cast<std::uint64_t>(std::llround(state.ball.sphere.center.x * 1000000.0)));
    mix(static_cast<std::uint64_t>(std::llround(state.ball.sphere.center.y * 1000000.0)));
    return hash;
}

ScenarioResult runScenario() {
    const auto profile = makeProfile();
    const PerceptionSensor sensor({120.0, 6.2831853071795864769});
    const FootballCandidateConfig candidateConfig{
        0.2, 2.0, 45.0, 18.0, 8.0, 7.0, 4.0, 28.0, 1.5, 20.0
    };
    const MovementConfig movement{20.0, 8.0, 8.0, 12.0, false, 0.0};
    const FootballCommandAdapterConfig adapter{0.5, 2.0};

    std::vector<Actor> actors;
    actors.reserve(22U);
    for (std::uint64_t id = 1U; id <= 22U; ++id) {
        const auto slot = static_cast<double>((id - 1U) % 11U);
        const auto team = static_cast<std::uint8_t>(id <= 11U ? 0U : 1U);
        const double x = team == 0U ? 10.0 + slot * 3.5 : 95.0 - slot * 3.5;
        const double y = 10.0 + static_cast<double>((id - 1U) % 6U) * 9.0;
        actors.push_back({id, team, {x, y}});
    }

    std::vector<PerceptionTarget> worldTargets;
    worldTargets.reserve(22U);
    for (const auto& actor : actors) {
        worldTargets.push_back({
            actor.id, actor.team, actor.position,
            actor.team == 0U ? Vec2{0.4, 0.0} : Vec2{-0.4, 0.0}, 0.3
        });
    }

    std::vector<MatchPlayerCommand> commands;
    commands.reserve(22U);
    std::vector<TeamCandidateInput> teamInputs;
    teamInputs.reserve(22U * 8U);
    std::size_t observedBeliefs = 0U;
    std::size_t generatedCandidates = 0U;

    for (const auto& actor : actors) {
        std::vector<PerceptionTarget> targets;
        targets.reserve(21U);
        for (const auto& target : worldTargets) {
            if (target.entityId != actor.id) targets.push_back(target);
        }

        PerceptionMemory memory;
        const auto observations = sensor.observe(
            {actor.id, actor.position, actor.team == 0U ? 0.0 : 3.14159265358979323846},
            targets, {}, 1.0);
        memory.update(1.0, observations);
        observedBeliefs += memory.beliefs().size();
        expect(memory.beliefs().size() == 21U,
               "each agent receives a distinct 21-entity observer-limited perception set");

        const Vec2 attackDirection = actor.team == 0U ? Vec2{1.0, 0.0} : Vec2{-1.0, 0.0};
        const Vec2 ownGoal = actor.team == 0U ? Vec2{0.0, 34.0} : Vec2{105.0, 34.0};
        const FootballDecisionContext context{
            {actor.id, actor.team, actor.position},
            {52.5, 34.0},
            ownGoal,
            attackDirection,
            1.0
        };
        const auto candidates = generateFootballActionCandidates(
            profile, context, memory.beliefs(), candidateConfig);
        generatedCandidates += candidates.size();
        expect(!candidates.empty(),
               "every one of the 22 agents generates tactical candidates");

        for (const auto& candidate : candidates) {
            teamInputs.push_back({actor.team, actor.id, candidate});
        }

        const auto* selected = bestMovementCandidate(candidates);
        expect(selected != nullptr,
               "every agent has at least one legal movement-intent candidate");
        if (selected != nullptr) {
            const FootballCommandAdapterContext commandContext{
                actor.id, actor.position,
                actor.team == 0U ? 0.0 : 3.14159265358979323846,
                movement, adapter, false
            };
            commands.push_back(translateFootballCandidate(*selected, commandContext));
        }
    }

    expect(commands.size() == 22U,
           "one legal MatchPlayerCommand is generated for every roster actor");

    const auto signals = planTeamCoordinationSignals(profile, teamInputs);
    std::set<std::pair<std::uint8_t, std::uint64_t>> pressedTargets;
    std::size_t pressSignals = 0U;
    for (const auto& signal : signals) {
        if (signal.role != TeamCoordinationRole::PressTarget) continue;
        ++pressSignals;
        expect(pressedTargets.emplace(signal.teamId, signal.targetEntityId).second,
               "team coordination never assigns duplicate pressers to the same target");
    }
    expect(!signals.empty(),
           "22-agent candidate set produces team-level coordination signals");

    MatchState initial{};
    initial.ball = {99U, {{52.5, 34.0, 0.11}, 0.11}, {}, 1.0};
    initial.players.reserve(22U);
    for (const auto& actor : actors) {
        MatchPlayerState player{};
        player.id = actor.id;
        player.teamId = actor.team;
        player.motion.position = actor.position;
        player.movement = movement;
        initial.players.push_back(player);
    }

    MatchRuntimeConfig runtimeConfig{};
    runtimeConfig.gravityAcceleration = 0.0;
    const auto advanced = advanceMatch(initial, 1.0 / 60.0, commands, runtimeConfig);
    expect(advanced.substepsExecuted == 1U,
           "authoritative MatchRuntime advances exactly one fixed substep");
    expect(advanced.state.players.size() == 22U,
           "authoritative runtime preserves the complete 22-player roster");

    std::size_t movedActors = 0U;
    for (std::size_t index = 0U; index < actors.size(); ++index) {
        const auto& before = actors[index];
        const auto& after = advanced.state.players[index];
        if (std::hypot(after.motion.position.x - before.position.x,
                       after.motion.position.y - before.position.y) > 1e-9) {
            ++movedActors;
        }
    }
    expect(movedActors >= 16U,
           "at least 16 of 22 agents execute visible movement in the one-tick scenario");

    return {
        observedBeliefs, generatedCandidates, signals.size(), pressSignals,
        movedActors, checksum(advanced.state)
    };
}

void allTwentyTwoAgentsRunTheSharedPerceptionDecisionAndCommandPipeline() {
    const auto first = runScenario();
    const auto second = runScenario();
    expect(first.observedBeliefs == 22U * 21U,
           "scenario exercises 462 observer-target belief relationships");
    expect(first.generatedCandidates >= 22U,
           "scenario exercises candidate generation for every agent");
    expect(first.coordinationSignals > 0U,
           "scenario emits team coordination output");
    expect(first.movedActors >= 16U,
           "scenario produces multi-agent movement in authoritative runtime");
    expect(first.checksum == second.checksum,
           "complete 22-agent pipeline is deterministic across identical replays");
    expect(first.observedBeliefs == second.observedBeliefs &&
           first.generatedCandidates == second.generatedCandidates &&
           first.coordinationSignals == second.coordinationSignals &&
           first.pressSignals == second.pressSignals &&
           first.movedActors == second.movedActors,
           "perception, decisions, coordination and execution counts replay identically");
}

}  // namespace

int main() {
    allTwentyTwoAgentsRunTheSharedPerceptionDecisionAndCommandPipeline();
    if (failures != 0) {
        std::cerr << failures << " 22-agent integration assertion(s) failed\n";
        return 1;
    }
    std::cout << "22-agent perception/decision/coordination integration: all tests passed\n";
    return 0;
}
