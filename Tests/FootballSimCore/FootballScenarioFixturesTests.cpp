#include "FootballSimCore/FootballScenarioFixtures.h"
#include "FootballSimCore/AnalyticContactOracle.h"

#include <iostream>
#include <set>
#include <string>

using namespace footballsim::validation;

namespace {
int failures = 0;
void expect(bool value, const char* message) {
    if (!value) {
        ++failures;
        std::cerr << "FAIL: " << message << '\n';
    }
}

void testCatalogHasDeterministicValidScenarioCoverage() {
    const auto first = makeCoreFootballScenarioFixtures();
    const auto replay = makeCoreFootballScenarioFixtures();
    expect(first.size() == 5U, "catalog contains five representative football scenarios");
    expect(replay.size() == first.size(), "rebuilding catalog preserves scenario count");

    std::set<std::string> ids;
    for (std::size_t i = 0; i < first.size(); ++i) {
        const auto& fixture = first[i];
        expect(validateScenarioFixture(fixture) == FixtureValidationError::None,
               "every catalog fixture satisfies the SI fixture contract");
        expect(ids.insert(fixture.fixtureId).second,
               "every catalog fixture has a unique stable identity");
        expect(fixture.provenance == FixtureProvenance::Synthetic &&
                   fixture.calibration == CalibrationStatus::NotGameplayCalibrated,
               "scenario catalog never claims empirical gameplay calibration");
        expect(fixture.deterministicSeed == replay[i].deterministicSeed &&
                   fixture.fixtureId == replay[i].fixtureId,
               "catalog identity and deterministic seed are stable across replay");
    }
}

void testScenarioCoverageIncludesSingleAndMultiPlayerCases() {
    const auto fixtures = makeCoreFootballScenarioFixtures();
    std::size_t multiPlayerCount = 0;
    std::size_t singlePlayerCount = 0;
    for (const auto& fixture : fixtures) {
        if (fixture.players.size() > 1U) {
            ++multiPlayerCount;
        } else if (fixture.players.size() == 1U) {
            ++singlePlayerCount;
        }
    }
    expect(singlePlayerCount == 4U,
           "catalog covers four single-player contact and transition scenarios");
    expect(multiPlayerCount == 1U,
           "catalog includes a two-player shared-contact scenario");
}

void testOneDimensionalScenarioReferenceExpectations() {
    // The first fixture's capsule is at x=0.8 with combined radius 0.3.
    // Ball is stationary at x=0; the initial clearance is 0.5.
    // Relative motion: v=-0.5 m/s, a=-0.25 m/s^2.
    const auto approach = solveAnalyticOneDimensionalToi(0.5, -0.5, -0.25, 1.0);
    expect(approach.status == AnalyticToiStatus::Hit,
           "accelerating player approach has an analytic reference impact");
    if (approach.status == AnalyticToiStatus::Hit) {
        expect(approach.timeSeconds > 0.0 && approach.timeSeconds < 1.0,
               "approach reference TOI lies inside the fixture duration");
    }

    // The moving ball and accelerating player close the 1.3 m clearance.
    const auto moving = solveAnalyticOneDimensionalToi(1.3, -0.8, -0.2, 1.0);
    expect(moving.status == AnalyticToiStatus::Hit,
           "moving-ball/accelerated-target scenario has an analytic 1D reference");
}

}  // namespace

int main() {
    testCatalogHasDeterministicValidScenarioCoverage();
    testScenarioCoverageIncludesSingleAndMultiPlayerCases();
    testOneDimensionalScenarioReferenceExpectations();
    if (failures != 0) {
        std::cerr << failures << " football scenario assertion(s) failed\n";
        return 1;
    }
    std::cout << "Football scenario fixtures: all tests passed\n";
    return 0;
}
