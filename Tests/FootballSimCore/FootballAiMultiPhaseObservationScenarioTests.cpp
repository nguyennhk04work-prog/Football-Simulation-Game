#include "FootballSimCore/EngineAdapterContract.h"
#include "FootballSimCore/FootballCommandAdapter.h"
#include "FootballSimCore/FootballDecision.h"
#include "FootballSimCore/OnBallDecision.h"
#include "FootballSimCore/PerceptionSensor.h"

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
    definition.profileId = "scenario.multi-phase.observation-frames";
    definition.schemaVersion = 1U;
    definition.revision = 1U;
    definition.level = DifficultyLevel::Level4;
    definition.policy = {
        0.6, 0.6, 0.7, 0.8, 0.6, 0.5, 0.8, 0.7,
        0.25, 0.5, 8U, 64U, 0U
    };
    return DifficultyProfile::create(definition);
}

using Positions = std::array<Vec2, 22U>;

Positions makePositions() {
    Positions positions{};
    for (std::size_t index = 0U; index < positions.size(); ++index) {
        const auto slot = static_cast<double>(index % 11U);
        positions[index] = index < 11U
            ? Vec2{25.0 + slot * 2.0, 12.0 + static_cast<double>(index % 6U) * 4.0}
            : Vec2{80.0 - slot * 2.0, 12.0 + static_cast<double>(index % 6U) * 4.0};
    }
    return positions;
}

std::vector<EntityBelief> observeActor(
    const Positions& positions,
    const std::uint64_t actorId,
    const double now,
    PerceptionMemory& memory) {
    const PerceptionSensor sensor({120.0, 6.2831853071795864769});
    const auto actorIndex = static_cast<std::size_t>(actorId - 1U);
    const auto actorTeam = static_cast<std::uint8_t>(actorIndex < 11U ? 0U : 1U);
    std::vector<PerceptionTarget> targets;
    targets.reserve(21U);
    for (std::size_t index = 0U; index < positions.size(); ++index) {
        if (index == actorIndex) continue;
        targets.push_back({
            static_cast<std::uint64_t>(index + 1U),
            static_cast<std::uint8_t>(index < 11U ? 0U : 1U),
            positions[index],
            {},
            0.3
        });
    }
    const auto observations = sensor.observe(
        {actorId, positions[actorIndex],
         actorTeam == 0U ? 0.0 : 3.14159265358979323846},
        targets, {}, now);
    memory.update(now, observations);
    return memory.beliefs();
}

const FootballActionCandidate* findCandidate(
    const std::vector<FootballActionCandidate>& candidates,
    const FootballIntentType intent) {
    const auto found = std::find_if(candidates.begin(), candidates.end(),
        [intent](const auto& candidate) { return candidate.intent == intent; });
    return found == candidates.end() ? nullptr : &*found;
}

void buildUpFrameFindsAReachablePassOptionAndSupportIntent() {
    const auto profile = makeProfile();
    auto positions = makePositions();
    positions[0] = {40.0, 34.0};
    positions[1] = {54.0, 30.0};
    positions[11] = {68.0, 34.0};
    positions[12] = {72.0, 40.0};

    PerceptionMemory memory;
    const auto beliefs = observeActor(positions, 1U, 0.1, memory);
    const FootballDecisionContext context{
        {1U, 0U, positions[0]}, {42.0, 34.0}, {0.0, 34.0},
        {1.0, 0.0}, 0.1
    };
    const FootballCandidateConfig config{
        0.2, 2.0, 45.0, 18.0, 8.0, 7.0, 4.0, 28.0, 1.5, 20.0
    };
    const auto candidates = generateFootballActionCandidates(
        profile, context, beliefs, config);
    const auto* pass = findCandidate(candidates, FootballIntentType::Pass);
    const auto* support = findCandidate(candidates, FootballIntentType::Support);
    expect(pass != nullptr, "build-up frame exposes a teammate passing option");
    expect(pass != nullptr && pass->targetEntityId == 2U,
           "build-up pass option preserves the reachable teammate identity");
    expect(support != nullptr, "build-up frame exposes an off-ball support intent");
    if (support != nullptr) {
        const FootballCommandAdapterContext adapterContext{
            1U, positions[0], 0.0, {20.0, 8.0, 8.0, 12.0, false, 0.0},
            {0.5, 2.0}, false
        };
        const auto command = translateFootballCandidate(*support, adapterContext);
        TickBoundPlayerCommand envelope{};
        envelope.commandId = 1U;
        envelope.targetTick = 1U;
        envelope.playerId = 1U;
        envelope.owner = CommandOwner::ArtificialIntelligence;
        envelope.command = command;
        expect(validateCommandEnvelope(envelope, 1U) == CommandEnvelopeStatus::Accepted,
               "build-up movement intent translates to a legal tick-bound AI command");
    }
}

void finalThirdFrameGatesOnBallChoicesOnConfirmedPossession() {
    const auto profile = makeProfile();
    auto positions = makePositions();
    positions[0] = {85.0, 34.0};
    positions[1] = {94.0, 30.0};
    positions[11] = {93.0, 34.0};
    positions[12] = {90.0, 38.0};

    PerceptionMemory memory;
    const auto beliefs = observeActor(positions, 1U, 0.2, memory);
    const OnBallCandidateConfig config{
        25.0, 20.0, 2.0, 5.0, 2.0, 10.0, 0.2
    };
    const OnBallDecisionContext withPossession{
        {1U, 0U, positions[0]}, positions[0], {105.0, 34.0},
        {1.0, 0.0}, 0.2, true
    };
    const auto candidates = generateOnBallCandidates(
        profile, withPossession, beliefs, config);
    expect(findCandidate(candidates, FootballIntentType::Carry) != nullptr,
           "confirmed possessor receives a carry option");
    expect(findCandidate(candidates, FootballIntentType::Shoot) != nullptr,
           "final-third confirmed possessor receives a shot option");

    auto withoutPossession = withPossession;
    withoutPossession.hasPossession = false;
    expect(generateOnBallCandidates(profile, withoutPossession, beliefs, config).empty(),
           "non-possessor receives no on-ball carry or shoot option");
}

void turnoverFrameProducesPressureAndCoverCandidatesFromCurrentBeliefs() {
    const auto profile = makeProfile();
    auto positions = makePositions();
    positions[0] = {88.0, 34.0};
    positions[11] = {78.0, 34.0};
    positions[12] = {75.0, 39.0};

    PerceptionMemory memory;
    const auto beliefs = observeActor(positions, 12U, 0.3, memory);
    const FootballDecisionContext context{
        {12U, 1U, positions[11]}, {80.0, 34.0}, {105.0, 34.0},
        {-1.0, 0.0}, 0.3
    };
    // Keep teammate passing options outside this defensive fixture's range so
    // the profile's bounded candidate budget cannot hide the pressing option.
    const FootballCandidateConfig config{
        0.2, 2.0, 10.0, 18.0, 8.0, 7.0, 4.0, 28.0, 1.5, 20.0
    };
    const auto candidates = generateFootballActionCandidates(
        profile, context, beliefs, config);
    expect(findCandidate(candidates, FootballIntentType::Press) != nullptr,
           "turnover frame exposes pressure against the observed ball threat");
    expect(findCandidate(candidates, FootballIntentType::Cover) != nullptr,
           "turnover frame exposes cover when the threat is near own goal");
}

void defensiveRecoveryFrameProducesARecoveryIntent() {
    const auto profile = makeProfile();
    auto positions = makePositions();
    positions[13] = {25.0, 20.0};
    positions[0] = {88.0, 34.0};
    positions[11] = {78.0, 34.0};

    PerceptionMemory memory;
    const auto beliefs = observeActor(positions, 14U, 0.4, memory);
    const FootballDecisionContext context{
        {14U, 1U, positions[13]}, {85.0, 34.0}, {105.0, 34.0},
        {-1.0, 0.0}, 0.4
    };
    const FootballCandidateConfig config{
        0.2, 2.0, 45.0, 18.0, 8.0, 7.0, 4.0, 28.0, 1.5, 20.0
    };
    const auto candidates = generateFootballActionCandidates(
        profile, context, beliefs, config);
    expect(findCandidate(candidates, FootballIntentType::Recover) != nullptr,
           "distant defender receives a recovery-shape intent");
}

}  // namespace

int main() {
    buildUpFrameFindsAReachablePassOptionAndSupportIntent();
    finalThirdFrameGatesOnBallChoicesOnConfirmedPossession();
    turnoverFrameProducesPressureAndCoverCandidatesFromCurrentBeliefs();
    defensiveRecoveryFrameProducesARecoveryIntent();
    if (failures != 0) {
        std::cerr << failures << " AI multi-phase observation scenario assertion(s) failed\n";
        return 1;
    }
    std::cout << "AI multi-phase observation scenario: all tests passed\n";
}
