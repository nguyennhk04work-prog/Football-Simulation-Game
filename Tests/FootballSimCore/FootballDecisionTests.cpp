#include "FootballSimCore/FootballDecision.h"

#include <cmath>
#include <exception>
#include <iostream>
#include <string_view>

using namespace footballsim;

namespace {
int failures = 0;
void expect(bool value, std::string_view message) {
    if (!value) { ++failures; std::cerr << "FAIL: " << message << '\\n'; }
}
DifficultyProfile profile(std::uint32_t budget = 8U) {
    DifficultyProfileDefinition d{};
    d.profileId = "test.decision";
    d.schemaVersion = 1U;
    d.revision = 1U;
    d.level = DifficultyLevel::Level4;
    d.policy = {0.6, 0.6, 0.7, 0.8, 0.5, 0.5, 0.5, 0.5,
                0.25, 0.5, budget, 0U, 0U};
    return DifficultyProfile::create(d);
}
FootballCandidateConfig config() {
    return {0.2, 2.0, 30.0, 12.0, 8.0, 5.0, 3.0, 22.0};
}
FootballDecisionContext context() {
    return {{1U, 0U, {10.0, 10.0}}, {12.0, 10.0}, {0.0, 10.0}, {1.0, 0.0}};
}
void generatesObservedFootballOptions() {
    const std::vector<EntityBelief> beliefs{
        {2U, 0U, {20.0, 10.0}, {20.0, 10.0}, {}, 1.0, 0.9, true},
        {3U, 1U, {14.0, 10.0}, {14.0, 10.0}, {}, 1.0, 0.8, true},
        {4U, 1U, {18.0, 10.0}, {18.0, 10.0}, {}, 1.0, 0.1, false}
    };
    const auto result = generateFootballActionCandidates(
        profile(), context(), beliefs, config());
    bool pass = false, press = false, cover = false;
    for (const auto& candidate : result) {
        pass = pass || (candidate.intent == FootballIntentType::Pass &&
                        candidate.targetEntityId == 2U);
        press = press || (candidate.intent == FootballIntentType::Press &&
                          candidate.targetEntityId == 3U);
        cover = cover || candidate.intent == FootballIntentType::Cover;
        expect(candidate.score >= 0.0 && candidate.score <= 1.0,
               "candidate score remains normalized");
    }
    expect(pass, "visible teammate creates a pass option");
    expect(press, "nearest visible opponent near ball creates a press option");
    expect(cover, "near-goal threat creates a cover option");
}
void candidateBudgetIsEnforced() {
    const std::vector<EntityBelief> beliefs{
        {2U, 0U, {20.0, 10.0}, {20.0, 10.0}, {}, 1.0, 0.9, true},
        {3U, 0U, {22.0, 10.0}, {22.0, 10.0}, {}, 1.0, 0.9, true},
        {4U, 1U, {14.0, 10.0}, {14.0, 10.0}, {}, 1.0, 0.9, true}
    };
    const auto result = generateFootballActionCandidates(
        profile(2U), context(), beliefs, config());
    expect(result.size() == 2U, "difficulty candidate budget caps output");
    if (result.size() == 2U)
        expect(result[0].score >= result[1].score, "candidate order is score descending");
}
void hiddenAndLowConfidenceBeliefsDoNotCreateOptions() {
    auto hidden = std::vector<EntityBelief>{
        {2U, 0U, {20.0, 10.0}, {20.0, 10.0}, {}, 1.0, 0.9, false},
        {3U, 1U, {14.0, 10.0}, {14.0, 10.0}, {}, 1.0, 0.1, true}
    };
    const auto result = generateFootballActionCandidates(
        profile(), context(), hidden, config());
    for (const auto& candidate : result)
        expect(candidate.intent != FootballIntentType::Pass &&
               candidate.intent != FootballIntentType::Press,
               "unobserved or below-threshold beliefs do not create opponent options");
}
void invalidContextIsRejected() {
    auto c = context();
    c.attackDirection = {2.0, 0.0};
    bool threw = false;
    try { (void)generateFootballActionCandidates(profile(), c, {}, config()); }
    catch (const std::exception&) { threw = true; }
    expect(threw, "non-unit attack direction is rejected");
}
}
int main() {
    generatesObservedFootballOptions();
    candidateBudgetIsEnforced();
    hiddenAndLowConfidenceBeliefsDoNotCreateOptions();
    invalidContextIsRejected();
    if (failures != 0) return 1;
    std::cout << "FootballSimCore football decision tests passed\\n";
    return 0;
}
