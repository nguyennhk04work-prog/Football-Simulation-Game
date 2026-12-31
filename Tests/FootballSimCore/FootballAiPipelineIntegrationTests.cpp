#include "FootballSimCore/EntityPredictor.h"
#include "FootballSimCore/FootballCommandAdapter.h"
#include "FootballSimCore/FootballDecision.h"
#include "FootballSimCore/PerceptionSensor.h"
#include "FootballSimCore/TeamCoordination.h"

#include <algorithm>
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
    definition.profileId = "integration.paired-scenario";
    definition.schemaVersion = 1U;
    definition.revision = 1U;
    definition.level = DifficultyLevel::Level4;
    definition.policy = {
        0.6, 0.6, 0.7, 0.8, 0.6, 0.5, 0.8, 0.7,
        0.25, 0.5, 8U, 8U, 0U
    };
    return DifficultyProfile::create(definition);
}

struct ActorFixture {
    std::uint64_t id{};
    std::uint8_t team{};
    Vec2 position{};
};

struct ScenarioResult {
    Vec2 actorOnePosition{};
    Vec2 actorTwoPosition{};
    std::size_t coordinationSignals{};
    std::size_t actorTwoCandidates{};
};

const FootballActionCandidate* findSupport(
    const std::vector<FootballActionCandidate>& candidates) {
    const auto found = std::find_if(candidates.begin(), candidates.end(),
        [](const auto& candidate) {
            return candidate.intent == FootballIntentType::Support;
        });
    return found == candidates.end() ? nullptr : &*found;
}

ScenarioResult runPairedScenario(const bool humanControlsActorOne) {
    const auto profile = makeProfile();
    const PerceptionSensor sensor({60.0, 6.2831853071795864769});
    const EntityPredictor predictor(profile);
    const FootballCandidateConfig candidateConfig{
        0.2, 2.0, 30.0, 12.0, 8.0, 5.0, 3.0, 22.0, 1.5, 20.0
    };
    const std::vector<ActorFixture> actors{
        {1U, 0U, {10.0, 10.0}},
        {2U, 0U, {8.0, 14.0}}
    };
    const std::vector<PerceptionTarget> worldTargets{
        {1U, 0U, {10.0, 10.0}, {}, 0.3},
        {2U, 0U, {8.0, 14.0}, {}, 0.3},
        {3U, 1U, {14.0, 10.0}, {-0.5, 0.0}, 0.3},
        {4U, 1U, {24.0, 12.0}, {}, 0.3}
    };

    const MovementConfig movement{20.0, 8.0, 8.0, 12.0, false, 0.0};
    const FootballCommandAdapterConfig adapter{0.5, 2.0};
    std::vector<MatchPlayerCommand> commands;
    std::vector<TeamCandidateInput> teamInputs;
    std::vector<std::vector<FootballActionCandidate>> actorCandidates;
    actorCandidates.reserve(actors.size());

    for (const auto& actor : actors) {
        if (humanControlsActorOne && actor.id == 1U) {
            // Human ownership arbitrates only this actor. Teammates and opponents
            // still pass through the exact same AI pipeline.
            continue;
        }

        std::vector<PerceptionTarget> visibleWorld;
        visibleWorld.reserve(worldTargets.size() - 1U);
        for (const auto& target : worldTargets) {
            if (target.entityId != actor.id) visibleWorld.push_back(target);
        }

        PerceptionMemory memory;
        const auto observations = sensor.observe(
            {actor.id, actor.position, 0.0}, visibleWorld, {}, 1.0);
        memory.update(1.0, observations);

        for (const auto& belief : memory.beliefs()) {
            const auto prediction = predictor.predict(belief, 1.0, 0.25);
            expect(prediction.entityId == belief.entityId,
                   "prediction preserves observed entity identity");
            expect(prediction.sourceConfidence == belief.confidence,
                   "prediction does not fabricate confidence");
        }

        const FootballDecisionContext decisionContext{
            {actor.id, actor.team, actor.position},
            {12.0, 10.0},
            {0.0, 10.0},
            {1.0, 0.0},
            1.0
        };
        auto candidates = generateFootballActionCandidates(
            profile, decisionContext, memory.beliefs(), candidateConfig);
        expect(!candidates.empty(), "perceived actor produces tactical candidates");

        for (const auto& candidate : candidates) {
            teamInputs.push_back({actor.team, actor.id, candidate});
        }

        if (actor.id == 2U) {
            const auto* support = findSupport(candidates);
            expect(support != nullptr, "AI teammate has an off-ball support option");
            if (support != nullptr) {
                const FootballCommandAdapterContext commandContext{
                    actor.id, actor.position, 0.0, movement, adapter, false
                };
                commands.push_back(translateFootballCandidate(*support, commandContext));
            }
        } else {
            const auto* support = findSupport(candidates);
            expect(support != nullptr, "autonomous actor has a support option");
            if (support != nullptr) {
                const FootballCommandAdapterContext commandContext{
                    actor.id, actor.position, 0.0, movement, adapter, false
                };
                commands.push_back(translateFootballCandidate(*support, commandContext));
            }
        }

        if (actor.id == 2U) {
            actorCandidates.push_back(candidates);
        }
    }

    if (humanControlsActorOne) {
        MatchPlayerCommand humanCommand{};
        humanCommand.playerId = 1U;
        humanCommand.movement.requestedAcceleration = {10.0, 0.0};
        commands.push_back(humanCommand);
    }

    const auto signals = planTeamCoordinationSignals(profile, teamInputs);
    expect(!signals.empty(), "team coordination emits role signals from live candidates");

    std::size_t pressAssignments = 0U;
    std::uint64_t pressTarget = 0U;
    for (const auto& signal : signals) {
        if (signal.role != TeamCoordinationRole::PressTarget) continue;
        if (pressAssignments == 0U) pressTarget = signal.targetEntityId;
        else expect(signal.targetEntityId != pressTarget,
                    "exclusive press target is not duplicated");
        ++pressAssignments;
    }

    MatchState initial{};
    initial.ball = {99U, {{100.0, 100.0, 5.0}, 0.11}, {}, 1.0};
    for (std::uint64_t id = 1U; id <= 22U; ++id) {
        MatchPlayerState player{};
        player.id = id;
        player.teamId = static_cast<std::uint8_t>(id <= 11U ? 0U : 1U);
        player.movement = movement;
        player.motion.position = {
            static_cast<double>((id - 1U) % 11U) * 4.0,
            static_cast<double>((id - 1U) / 11U) * 20.0
        };
        if (id == 1U) player.motion.position = actors[0].position;
        if (id == 2U) player.motion.position = actors[1].position;
        initial.players.push_back(player);
    }

    const auto advanced = advanceMatch(initial, 1.0 / 60.0, commands);
    const auto actorOne = std::find_if(advanced.state.players.begin(),
        advanced.state.players.end(), [](const auto& player) { return player.id == 1U; });
    const auto actorTwo = std::find_if(advanced.state.players.begin(),
        advanced.state.players.end(), [](const auto& player) { return player.id == 2U; });
    expect(actorOne != advanced.state.players.end() &&
           actorTwo != advanced.state.players.end(),
           "runtime preserves both fixture actors");
    if (actorOne != advanced.state.players.end() &&
        actorTwo != advanced.state.players.end()) {
        if (humanControlsActorOne) {
            expect(actorOne->motion.position.x > actors[0].position.x,
                   "human-owned actor command reaches MatchRuntime");
        } else {
            expect(actorOne->motion.position.x > actors[0].position.x,
                   "autonomous AI actor command reaches MatchRuntime");
        }
        expect(actorTwo->motion.position.x > actors[1].position.x,
               "AI teammate remains active and reaches MatchRuntime in both modes");
        return {actorOne->motion.position, actorTwo->motion.position,
                signals.size(), actorCandidates.empty() ? 0U : actorCandidates.front().size()};
    }
    return {};
}

void sequentialDecisionsRetainObserverLimitedBeliefsAcrossFrames() {
    const auto profile = makeProfile();
    const PerceptionSensor sensor({60.0, 6.2831853071795864769});
    PerceptionMemory memory({2.0, 0.5, 0.2});
    const FootballCandidateConfig candidateConfig{
        0.2, 2.0, 30.0, 12.0, 8.0, 5.0, 3.0, 22.0, 1.5, 20.0
    };
    const FootballDecisionActor actor{1U, 0U, {10.0, 10.0}};
    const FootballDecisionContext context{
        actor, {12.0, 10.0}, {0.0, 10.0}, {1.0, 0.0}, 1.0, true
    };
    const std::vector<PerceptionTarget> visibleAtFirstFrame{
        {2U, 0U, {20.0, 10.0}, {-0.5, 0.0}, 0.3},
        {3U, 1U, {14.0, 10.0}, {-0.5, 0.0}, 0.3}
    };

    memory.update(1.0, sensor.observe(
        {actor.entityId, actor.position, 0.0}, visibleAtFirstFrame, {}, 1.0));
    auto firstContext = context;
    auto firstCandidates = generateFootballActionCandidates(
        profile, firstContext, memory.beliefs(), candidateConfig);
    const auto firstPass = std::find_if(firstCandidates.begin(), firstCandidates.end(),
        [](const auto& candidate) {
            return candidate.intent == FootballIntentType::Pass &&
                candidate.targetEntityId == 2U;
        });
    expect(firstPass != firstCandidates.end(),
           "freshly observed teammate creates a legal pass candidate");
    expect(memory.find(3U) != nullptr && memory.find(3U)->currentlyObserved,
           "first frame stores only legitimately observed opponent belief");

    // The actor receives no fresh observations in this frame. Persistent memory
    // may support a bounded estimate, but it must become explicitly stale.
    memory.update(1.25, {});
    auto secondContext = context;
    secondContext.decisionTimeSeconds = 1.25;
    auto secondCandidates = generateFootballActionCandidates(
        profile, secondContext, memory.beliefs(), candidateConfig);
    const auto secondPass = std::find_if(secondCandidates.begin(), secondCandidates.end(),
        [](const auto& candidate) {
            return candidate.intent == FootballIntentType::Pass &&
                candidate.targetEntityId == 2U;
        });
    expect(secondPass != secondCandidates.end(),
           "remembered teammate can remain a candidate within configured memory horizon");
    expect(secondPass != secondCandidates.end() &&
           secondPass->targetBeliefAgeSeconds > 0.24 &&
           secondPass->targetBeliefAgeSeconds < 0.26,
           "candidate exposes belief age rather than treating stale memory as fresh");
    expect(memory.find(3U) != nullptr && !memory.find(3U)->currentlyObserved,
           "unobserved opponent is explicitly marked as remembered, not current");

    // The teammate is seen again; memory refreshes the belief origin and the
    // next decision reports zero belief age for that entity.
    const std::vector<PerceptionTarget> visibleAtThirdFrame{
        {2U, 0U, {19.5, 10.0}, {-0.5, 0.0}, 0.3}
    };
    memory.update(1.5, sensor.observe(
        {actor.entityId, actor.position, 0.0}, visibleAtThirdFrame, {}, 1.5));
    auto thirdContext = context;
    thirdContext.decisionTimeSeconds = 1.5;
    auto thirdCandidates = generateFootballActionCandidates(
        profile, thirdContext, memory.beliefs(), candidateConfig);
    const auto thirdPass = std::find_if(thirdCandidates.begin(), thirdCandidates.end(),
        [](const auto& candidate) {
            return candidate.intent == FootballIntentType::Pass &&
                candidate.targetEntityId == 2U;
        });
    expect(thirdPass != thirdCandidates.end(),
           "fresh observation restores teammate pass candidate");
    expect(thirdPass != thirdCandidates.end() &&
           std::abs(thirdPass->targetBeliefAgeSeconds) <= 1e-12,
           "fresh observation resets the candidate belief age");
    expect(memory.find(3U) != nullptr && !memory.find(3U)->currentlyObserved,
           "opponent hidden in third frame remains a stale belief, not omniscient truth");
}

void pairedModesExecuteTheSharedPipelineDeterministically() {
    const auto autonomousFirst = runPairedScenario(false);
    const auto autonomousSecond = runPairedScenario(false);
    expect(autonomousFirst.actorOnePosition.x == autonomousSecond.actorOnePosition.x &&
           autonomousFirst.actorOnePosition.y == autonomousSecond.actorOnePosition.y &&
           autonomousFirst.actorTwoPosition.x == autonomousSecond.actorTwoPosition.x &&
           autonomousFirst.actorTwoPosition.y == autonomousSecond.actorTwoPosition.y,
           "autonomous AI-vs-AI scenario is deterministic");

    const auto humanFirst = runPairedScenario(true);
    const auto humanSecond = runPairedScenario(true);
    expect(humanFirst.actorOnePosition.x == humanSecond.actorOnePosition.x &&
           humanFirst.actorTwoPosition.x == humanSecond.actorTwoPosition.x,
           "human-controlled scenario is deterministic");
    expect(humanFirst.actorTwoPosition.x > 8.0,
           "AI teammate remains active in human-controlled mode");
    expect(autonomousFirst.actorTwoCandidates > 0U &&
           humanFirst.actorTwoCandidates > 0U,
           "both paired modes generate live AI teammate decisions");
}

}  // namespace

int main() {
    pairedModesExecuteTheSharedPipelineDeterministically();
    sequentialDecisionsRetainObserverLimitedBeliefsAcrossFrames();
    if (failures != 0) {
        std::cerr << failures << " AI pipeline integration assertion(s) failed\n";
        return 1;
    }
    std::cout << "FootballSimCore AI pipeline integration: all tests passed\n";
    return 0;
}
