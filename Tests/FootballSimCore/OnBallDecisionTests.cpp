#include "FootballSimCore/OnBallDecision.h"

#include <cmath>
#include <exception>
#include <iostream>
#include <string_view>

using namespace footballsim;

namespace {
int failures = 0;
void expect(bool value, std::string_view message) {
    if (!value) { ++failures; std::cerr << "FAIL: " << message << '\n'; }
}
DifficultyProfile profile(std::uint32_t budget = 8U) {
    DifficultyProfileDefinition d{};
    d.profileId = "test.onball";
    d.schemaVersion = 1U;
    d.revision = 1U;
    d.level = DifficultyLevel::Level4;
    d.policy = {0.6, 0.6, 0.7, 0.8, 0.5, 0.5, 0.5, 0.6,
                0.25, 0.5, budget, 0U, 0U};
    return DifficultyProfile::create(d);
}
OnBallDecisionContext context(bool possession = true) {
    return {{1U, 0U, {20.0, 10.0}}, {20.0, 10.0}, {40.0, 10.0},
            {1.0, 0.0}, 1.0, possession};
}
OnBallCandidateConfig config() {
    return {24.0, 22.0, 1.5, 4.0, 1.2, 5.0, 0.2};
}
const FootballActionCandidate* find(
    const std::vector<FootballActionCandidate>& candidates, FootballIntentType intent) {
    for (const auto& candidate : candidates)
        if (candidate.intent == intent) return &candidate;
    return nullptr;
}

void possessionProducesCarryAndShotOptions() {
    const auto result = generateOnBallCandidates(profile(), context(), {}, config());
    expect(find(result, FootballIntentType::Carry) != nullptr,
           "confirmed possessor receives a carry option");
    expect(find(result, FootballIntentType::Shoot) != nullptr,
           "in-range possessor receives a shoot option");
}
void noPossessionProducesNoOnBallOptions() {
    const auto result = generateOnBallCandidates(profile(), context(false), {}, config());
    expect(result.empty(), "non-possessor cannot create carry or shoot options");
}
void shotLanePressureReducesShotScore() {
    const auto clear = generateOnBallCandidates(profile(), context(), {}, config());
    const EntityBelief blocker{
        2U, 1U, {30.0, 10.0}, {30.0, 10.0}, {}, 1.0, 0.9, true
    };
    const auto blocked = generateOnBallCandidates(profile(), context(), {blocker}, config());
    const auto* clearShot = find(clear, FootballIntentType::Shoot);
    const auto* blockedShot = find(blocked, FootballIntentType::Shoot);
    expect(clearShot && blockedShot, "shot remains an option under lane pressure");
    if (clearShot && blockedShot) {
        expect(blockedShot->interceptionRisk > clearShot->interceptionRisk,
               "opponent in shot corridor increases exposed-lane signal");
        expect(blockedShot->score < clearShot->score,
               "exposed shot receives a lower decision score");
    }
}
void carryChoosesEscapeSideAwayFromPressure() {
    const EntityBelief pressure{
        2U, 1U, {20.0, 12.0}, {20.0, 12.0}, {}, 1.0, 0.9, true
    };
    const auto result = generateOnBallCandidates(profile(), context(), {pressure}, config());
    const auto* carry = find(result, FootballIntentType::Carry);
    expect(carry != nullptr, "carry option exists under pressure");
    if (carry) {
        expect(carry->targetPosition.y < context().actor.position.y,
               "carry target moves away from nearby pressure");
    }
}
void candidateBudgetAndRangeAreRespected() {
    const auto capped = generateOnBallCandidates(profile(1U), context(), {}, config());
    expect(capped.size() == 1U, "on-ball candidate budget is enforced");
    auto far = context();
    far.opponentGoalPosition = {80.0, 10.0};
    const auto outOfRange = generateOnBallCandidates(profile(), far, {}, config());
    expect(find(outOfRange, FootballIntentType::Shoot) == nullptr,
           "shoot option is not generated outside configured range");
}
void invalidBeliefIsRejected() {
    auto malformed = EntityBelief{
        2U, 1U, {30.0, 10.0}, {30.0, 10.0}, {}, 1.0, 1.2, true
    };
    bool threw = false;
    try { (void)generateOnBallCandidates(profile(), context(), {malformed}, config()); }
    catch (const std::exception&) { threw = true; }
    expect(threw, "invalid confidence is rejected");
}
}

int main() {
    possessionProducesCarryAndShotOptions();
    noPossessionProducesNoOnBallOptions();
    shotLanePressureReducesShotScore();
    carryChoosesEscapeSideAwayFromPressure();
    candidateBudgetAndRangeAreRespected();
    invalidBeliefIsRejected();
    if (failures != 0) return 1;
    std::cout << "FootballSimCore on-ball decision tests passed\n";
    return 0;
}
