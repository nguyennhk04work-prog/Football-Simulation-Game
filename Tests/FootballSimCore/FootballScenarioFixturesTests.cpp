#include "FootballSimCore/FootballScenarioFixtures.h"
#include "FootballSimCore/AnalyticContactOracle.h"

#include <algorithm>
#include <cmath>
#include <iostream>
#include <set>
#include <string>
#include <vector>

using namespace footballsim::validation;

namespace {
int failures = 0;
void expect(bool value, const char* message) {
    if (!value) {
        ++failures;
        std::cerr << "FAIL: " << message << '\n';
    }
}

void scaleVector(footballsim::Vec3& value, double scale) {
    value.x *= scale;
    value.y *= scale;
    value.z *= scale;
}

ScenarioFixture uniformlyScaled(ScenarioFixture fixture, double scale) {
    scaleVector(fixture.ball.center, scale);
    fixture.ball.radius *= scale;
    scaleVector(fixture.ballVelocity, scale);
    scaleVector(fixture.ballAcceleration, scale);
    for (auto& player : fixture.players) {
        scaleVector(player.capsule.segmentStart, scale);
        scaleVector(player.capsule.segmentEnd, scale);
        player.capsule.radius *= scale;
        scaleVector(player.velocity, scale);
        scaleVector(player.acceleration, scale);
    }
    return fixture;
}

ScenarioFixture translated(ScenarioFixture fixture, const footballsim::Vec3& offset) {
    fixture.ball.center.x += offset.x;
    fixture.ball.center.y += offset.y;
    fixture.ball.center.z += offset.z;
    for (auto& player : fixture.players) {
        player.capsule.segmentStart.x += offset.x;
        player.capsule.segmentStart.y += offset.y;
        player.capsule.segmentStart.z += offset.z;
        player.capsule.segmentEnd.x += offset.x;
        player.capsule.segmentEnd.y += offset.y;
        player.capsule.segmentEnd.z += offset.z;
    }
    return fixture;
}

std::vector<std::uint64_t> sortedPlayerIds(const ScenarioFixture& fixture) {
    std::vector<std::uint64_t> ids;
    ids.reserve(fixture.players.size());
    for (const auto& player : fixture.players) ids.push_back(player.stableId);
    std::sort(ids.begin(), ids.end());
    return ids;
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
    const auto approach = solveAnalyticOneDimensionalToi(0.5, -0.5, -0.25, 1.0);
    expect(approach.status == AnalyticToiStatus::Hit,
           "accelerating player approach has an analytic reference impact");
    if (approach.status == AnalyticToiStatus::Hit) {
        expect(approach.timeSeconds > 0.0 && approach.timeSeconds < 1.0,
               "approach reference TOI lies inside the fixture duration");
    }

    const auto moving = solveAnalyticOneDimensionalToi(1.3, -0.8, -0.2, 1.5);
    expect(moving.status == AnalyticToiStatus::Hit,
           "moving-ball/accelerated-target scenario has an analytic 1D reference");
}

void testFixtureMetamorphicTranslationAndScaleRobustness() {
    const auto fixtures = makeCoreFootballScenarioFixtures();
    for (const auto& fixture : fixtures) {
        const auto shifted = translated(fixture, {1.0e6, -2.0e6, 3.0e6});
        expect(validateScenarioFixture(shifted) == FixtureValidationError::None,
               "uniform scene translation preserves fixture validity");

        for (const double scale : {1.0e-150, 1.0, 1.0e150}) {
            const auto scaled = uniformlyScaled(fixture, scale);
            expect(validateScenarioFixture(scaled) == FixtureValidationError::None,
                   "uniform SI geometry/motion scaling preserves fixture validity");
            expect(scaled.fixtureId == fixture.fixtureId &&
                       scaled.deterministicSeed == fixture.deterministicSeed &&
                       scaled.players.size() == fixture.players.size(),
                   "metamorphic transforms preserve fixture identity and coverage");
        }
    }
}

void testFixturePlayerPermutationPreservesStableIdentitySet() {
    for (const auto& fixture : makeCoreFootballScenarioFixtures()) {
        auto permuted = fixture;
        std::reverse(permuted.players.begin(), permuted.players.end());
        expect(validateScenarioFixture(permuted) == FixtureValidationError::None,
               "permuting player storage order preserves fixture validity");
        expect(sortedPlayerIds(permuted) == sortedPlayerIds(fixture),
               "player permutation preserves the stable identity set");
        expect(permuted.fixtureId == fixture.fixtureId &&
                   permuted.deterministicSeed == fixture.deterministicSeed,
               "player permutation preserves deterministic replay metadata");
    }
}

}  // namespace

int main() {
    testCatalogHasDeterministicValidScenarioCoverage();
    testScenarioCoverageIncludesSingleAndMultiPlayerCases();
    testOneDimensionalScenarioReferenceExpectations();
    testFixtureMetamorphicTranslationAndScaleRobustness();
    testFixturePlayerPermutationPreservesStableIdentitySet();
    if (failures != 0) {
        std::cerr << failures << " football scenario assertion(s) failed\n";
        return 1;
    }
    std::cout << "Football scenario fixtures: all tests passed\n";
    return 0;
}
