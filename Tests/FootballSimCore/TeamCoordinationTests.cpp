#include "FootballSimCore/TeamCoordination.h"

#include <exception>
#include <iostream>
#include <string_view>

using namespace footballsim;

namespace {
int failures = 0;
void expect(bool value, std::string_view message) {
    if (!value) { ++failures; std::cerr << "FAIL: " << message << '\n'; }
}
DifficultyProfile profile(std::uint32_t budget = 4U) {
    DifficultyProfileDefinition d{};
    d.profileId = "test.team-coordination";
    d.schemaVersion = 1U;
    d.revision = 1U;
    d.level = DifficultyLevel::Level4;
    d.policy = {0.6, 0.6, 0.7, 0.8, 0.5, 0.5, 0.5, 0.6,
                0.25, 0.5, 8U, budget, 0U};
    return DifficultyProfile::create(d);
}
TeamCandidateInput input(std::uint8_t team, std::uint64_t source,
                         FootballIntentType intent, std::uint64_t target,
                         double score) {
    return {team, source, {intent, target, {static_cast<double>(source), 1.0},
                           0.9, score, 0.0, 0.0}};
}

void duplicatePressAssignmentKeepsHighestPriority() {
    const auto result = planTeamCoordinationSignals(profile(), {
        input(0U, 4U, FootballIntentType::Press, 99U, 0.6),
        input(0U, 3U, FootballIntentType::Press, 99U, 0.9)
    });
    expect(result.size() == 1U, "one teammate is assigned to press a given target");
    if (!result.empty()) {
        expect(result[0].sourceEntityId == 3U,
               "higher-priority press candidate wins duplicate assignment");
        expect(result[0].targetEntityId == 99U,
               "press signal preserves target identity");
    }
}
void pressAndCoverCanCoordinateAgainstSameThreat() {
    const auto result = planTeamCoordinationSignals(profile(), {
        input(0U, 3U, FootballIntentType::Press, 99U, 0.8),
        input(0U, 4U, FootballIntentType::Cover, 99U, 0.7)
    });
    expect(result.size() == 2U, "press and cover are distinct roles for one threat");
    expect(result[0].role == TeamCoordinationRole::PressTarget,
           "higher-priority press is ordered first");
    expect(result[1].role == TeamCoordinationRole::CoverThreat,
           "cover signal remains available");
}
void oneAgentCannotReceiveConflictingRoleAssignments() {
    const auto result = planTeamCoordinationSignals(profile(), {
        input(0U, 7U, FootballIntentType::Press, 99U, 0.75),
        input(0U, 7U, FootballIntentType::Cover, 99U, 0.90),
        input(0U, 7U, FootballIntentType::Support, 0U, 0.80)
    });
    expect(result.size() == 1U,
           "one agent receives at most one team-role assignment per decision frame");
    if (!result.empty()) {
        expect(result[0].sourceEntityId == 7U &&
               result[0].role == TeamCoordinationRole::CoverThreat &&
               result[0].priority == 0.90,
               "the highest-priority role wins with deterministic conflict resolution");
    }
}
void onePresserCannotBeAssignedToMultipleOpponents() {
    const auto result = planTeamCoordinationSignals(profile(), {
        input(0U, 5U, FootballIntentType::Press, 98U, 0.80),
        input(0U, 5U, FootballIntentType::Press, 99U, 0.70)
    });
    expect(result.size() == 1U,
           "one defender cannot press multiple opponents in the same decision frame");
    if (!result.empty()) {
        expect(result[0].targetEntityId == 98U,
               "the higher-priority target assignment is retained");
    }
}
void budgetAndDisabledPolicyAreRespected() {
    const std::vector<TeamCandidateInput> inputs{
        input(0U, 1U, FootballIntentType::Support, 0U, 0.7),
        input(0U, 2U, FootballIntentType::Recover, 0U, 0.8),
        input(1U, 3U, FootballIntentType::Press, 77U, 0.9)
    };
    expect(planTeamCoordinationSignals(profile(2U), inputs).size() == 2U,
           "profile coordination budget caps signal count");
    expect(planTeamCoordinationSignals(profile(0U), inputs).empty(),
           "zero coordination budget disables emitted signals");
}
void actionCandidatesAreNotConvertedToTeamRoleSignals() {
    const auto result = planTeamCoordinationSignals(profile(), {
        input(0U, 1U, FootballIntentType::Pass, 2U, 0.9),
        input(0U, 1U, FootballIntentType::Carry, 0U, 0.8),
        input(0U, 1U, FootballIntentType::Shoot, 0U, 0.7)
    });
    expect(result.empty(), "pass/carry/shoot execution choices are not role signals");
}
void invalidInputsAreRejected() {
    auto bad = input(0U, 1U, FootballIntentType::Press, 99U, 0.8);
    bad.candidate.score = 1.2;
    bool threw = false;
    try { (void)planTeamCoordinationSignals(profile(), {bad}); }
    catch (const std::exception&) { threw = true; }
    expect(threw, "non-normalized candidate score is rejected");
}
void invalidTeamAndEntityTargetIdentitiesAreRejected() {
    auto invalidTeam = input(2U, 7U, FootballIntentType::Support, 0U, 0.8);
    bool threw = false;
    try { (void)planTeamCoordinationSignals(profile(), {invalidTeam}); }
    catch (const std::exception&) { threw = true; }
    expect(threw, "team IDs outside the two-team match contract are rejected");

    auto selfPress = input(0U, 7U, FootballIntentType::Press, 7U, 0.8);
    threw = false;
    try { (void)planTeamCoordinationSignals(profile(), {selfPress}); }
    catch (const std::exception&) { threw = true; }
    expect(threw, "a player cannot be assigned to press itself");

    auto selfCover = input(0U, 7U, FootballIntentType::Cover, 7U, 0.8);
    threw = false;
    try { (void)planTeamCoordinationSignals(profile(), {selfCover}); }
    catch (const std::exception&) { threw = true; }
    expect(threw, "a player cannot be assigned to cover itself");

    auto unknownIntent = input(0U, 7U,
        static_cast<FootballIntentType>(255U), 0U, 0.8);
    threw = false;
    try { (void)planTeamCoordinationSignals(profile(), {unknownIntent}); }
    catch (const std::exception&) { threw = true; }
    expect(threw, "unknown football intent values are rejected instead of silently ignored");
}
void disabledBudgetStillRejectsInvalidCandidates() {
    auto bad = input(0U, 1U, FootballIntentType::Press, 99U, 0.8);
    bad.candidate.score = 1.2;
    bool threw = false;
    try { (void)planTeamCoordinationSignals(profile(0U), {bad}); }
    catch (const std::exception&) { threw = true; }
    expect(threw,
           "disabled signal budget does not bypass candidate input validation");

    auto unknown = input(0U, 1U,
        static_cast<FootballIntentType>(255U), 0U, 0.8);
    threw = false;
    try { (void)planTeamCoordinationSignals(profile(0U), {unknown}); }
    catch (const std::exception&) { threw = true; }
    expect(threw,
           "disabled signal budget does not silently accept unknown intent values");
}
void orderingIsDeterministic() {
    const std::vector<TeamCandidateInput> inputs{
        input(1U, 5U, FootballIntentType::Support, 0U, 0.6),
        input(0U, 3U, FootballIntentType::Cover, 8U, 0.8),
        input(0U, 2U, FootballIntentType::Press, 9U, 0.8)
    };
    const auto a = planTeamCoordinationSignals(profile(), inputs);
    const auto b = planTeamCoordinationSignals(profile(), inputs);
    expect(a.size() == b.size(), "repeated coordination calls preserve size");
    for (std::size_t i = 0; i < a.size() && i < b.size(); ++i) {
        expect(a[i].teamId == b[i].teamId &&
               a[i].sourceEntityId == b[i].sourceEntityId &&
               a[i].role == b[i].role &&
               a[i].targetEntityId == b[i].targetEntityId,
               "coordination output is deterministic");
    }
}
}

int main() {
    duplicatePressAssignmentKeepsHighestPriority();
    pressAndCoverCanCoordinateAgainstSameThreat();
    oneAgentCannotReceiveConflictingRoleAssignments();
    onePresserCannotBeAssignedToMultipleOpponents();
    budgetAndDisabledPolicyAreRespected();
    actionCandidatesAreNotConvertedToTeamRoleSignals();
    invalidInputsAreRejected();
    invalidTeamAndEntityTargetIdentitiesAreRejected();
    disabledBudgetStillRejectsInvalidCandidates();
    orderingIsDeterministic();
    if (failures != 0) return 1;
    std::cout << "FootballSimCore team coordination tests passed\n";
    return 0;
}
