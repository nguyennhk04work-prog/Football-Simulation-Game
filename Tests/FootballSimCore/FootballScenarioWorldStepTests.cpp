#include "FootballSimCore/AnalyticContactOracle.h"
#include "FootballSimCore/CollisionResponse.h"
#include "FootballSimCore/FootballScenarioFixtures.h"
#include "FootballSimCore/WorldStep.h"

#include <cmath>
#include <iostream>
#include <string_view>

using namespace footballsim;
using namespace footballsim::validation;

namespace {
int failures = 0;

void expect(bool value, std::string_view message) {
    if (!value) {
        ++failures;
        std::cerr << "FAIL: " << message << '\\n';
    }
}

void near(double actual, double expected, double tolerance, std::string_view message) {
    expect(std::isfinite(actual) && std::abs(actual - expected) <= tolerance, message);
}

WorldStepInput makeWorldInput(const ScenarioFixture& fixture) {
    WorldStepInput input;
    input.durationSeconds = fixture.durationSeconds;
    input.ball = fixture.ball;
    input.ballBody = {fixture.ballVelocity, fixture.ballInverseMass};
    input.ballAcceleration = fixture.ballAcceleration;
    input.restitution = 0.2;
    input.frictionCoefficient = 0.0;
    input.maxContactIterations = 16U;
    input.ballId = 1000U;

    for (const auto& source : fixture.players) {
        WorldPlayerBody target;
        target.id = source.stableId;
        target.capsule = source.capsule;
        target.body = {source.velocity, source.inverseMass};
        target.externalAcceleration = source.acceleration;
        input.players.push_back(target);
    }

    if (fixture.scenario == ScenarioKind::MultiPlayerContact) {
        input.multiContactManifold = WorldStepManifoldConfig{
            1e-5, {1e-5, 1e-5, 1e-5, 1e-8}, 128U, 1e-9};
    }
    return input;
}

const ScenarioFixture* findScenario(
    const std::vector<ScenarioFixture>& fixtures, ScenarioKind kind) {
    for (const auto& fixture : fixtures) {
        if (fixture.scenario == kind) return &fixture;
    }
    return nullptr;
}

void testAcceleratingPlayerApproachRunsThroughWorldStep() {
    const auto fixtures = makeCoreFootballScenarioFixtures();
    const auto* fixture = findScenario(
        fixtures, ScenarioKind::AcceleratingPlayerApproachesStationaryBall);
    expect(fixture != nullptr, "approach fixture exists");
    if (fixture == nullptr) return;

    const auto result = stepWorld(makeWorldInput(*fixture));
    const auto reference = solveAnalyticOneDimensionalToi(0.5, -0.5, -0.25, 1.0);
    expect(reference.status == AnalyticToiStatus::Hit,
           "approach scenario has an independent analytic 1D reference");
    expect(!result.events.empty(),
           "accelerating player approach produces a World-Step contact event");
    if (!result.events.empty() && reference.status == AnalyticToiStatus::Hit) {
        near(result.events.front().timeSeconds, reference.timeSeconds, 1e-6,
             "World-Step approach TOI agrees with independent analytic reference");
        expect(result.events.front().playerId == fixture->players.front().stableId,
               "approach event preserves stable player identity");
        expect(result.events.front().timeSecondsBracket.has_value() &&
                   result.events.front().timeSecondsBracket->contains(
                       result.events.front().timeSeconds),
               "approach event retains a certified absolute time bracket");
    }
    near(result.elapsedSeconds + result.remainingSeconds,
         fixture->durationSeconds, 1e-8,
         "approach World-Step conserves requested simulation time");
}

void testMovingBallAcceleratedTargetRunsThroughWorldStep() {
    const auto fixtures = makeCoreFootballScenarioFixtures();
    const auto* fixture = findScenario(
        fixtures, ScenarioKind::MovingBallMeetsAcceleratingPlayer);
    expect(fixture != nullptr, "moving-ball fixture exists");
    if (fixture == nullptr) return;

    const auto result = stepWorld(makeWorldInput(*fixture));
    const auto reference = solveAnalyticOneDimensionalToi(1.3, -0.8, -0.2, 1.5);
    expect(reference.status == AnalyticToiStatus::Hit,
           "moving-ball scenario has an independent analytic 1D reference");
    expect(!result.events.empty(),
           "moving ball and accelerating target produce a World-Step contact");
    if (!result.events.empty() && reference.status == AnalyticToiStatus::Hit) {
        near(result.events.front().timeSeconds, reference.timeSeconds, 1e-6,
             "moving-ball World-Step TOI agrees with independent analytic reference");
        expect(result.events.front().playerId == fixture->players.front().stableId,
               "moving-ball event preserves stable player identity");
        expect(result.events.front().timeSecondsBracket.has_value() &&
                   result.events.front().timeSecondsBracket->contains(
                       result.events.front().timeSeconds),
               "moving-ball event retains a certified absolute time bracket");
    }
    near(result.elapsedSeconds + result.remainingSeconds,
         fixture->durationSeconds, 1e-8,
         "moving-ball World-Step conserves requested simulation time");
}

void testObliqueApproachCompletesWithoutInventingContact() {
    const auto fixtures = makeCoreFootballScenarioFixtures();
    const auto* fixture = findScenario(fixtures, ScenarioKind::ObliqueImpact);
    expect(fixture != nullptr, "oblique fixture exists");
    if (fixture == nullptr) return;

    const auto result = stepWorld(makeWorldInput(*fixture));
    expect(result.status == WorldStepStatus::Completed,
           "non-contact oblique approach completes as free flight");
    expect(result.events.empty(),
           "oblique approach outside the contact envelope emits no false impact");
    near(result.elapsedSeconds, fixture->durationSeconds, 1e-8,
         "oblique free flight consumes the complete fixture duration");
    near(result.remainingSeconds, 0.0, 1e-8,
         "oblique free flight leaves no unprocessed duration");
}

void testTwoPlayerContactUsesCertifiedWorldStepManifold() {
    const auto fixtures = makeCoreFootballScenarioFixtures();
    const auto* fixture = findScenario(fixtures, ScenarioKind::MultiPlayerContact);
    expect(fixture != nullptr, "multi-player fixture exists");
    if (fixture == nullptr) return;

    const auto result = stepWorld(makeWorldInput(*fixture));
    expect(result.status == WorldStepStatus::Completed,
           "two-player scenario is accepted by the configured certified manifold path");
    expect(result.events.size() == 2U,
           "two-player scenario emits one event for each shared-time contact");
    if (result.events.size() == 2U) {
        expect(result.events[0].playerId != result.events[1].playerId,
               "multi-player manifold events preserve distinct player identities");
        near(result.events[0].timeSeconds, result.events[1].timeSeconds, 1e-8,
             "multi-player manifold events share one certified event time");
        expect(result.events[0].timeSecondsBracket.has_value() &&
                   result.events[1].timeSecondsBracket.has_value(),
               "both multi-player events expose certified time brackets");
    }
    near(result.elapsedSeconds + result.remainingSeconds,
         fixture->durationSeconds, 1e-8,
         "multi-player World-Step conserves requested simulation time");
}

void testSupportSeparationReimpactIsDetectedOrFailsClosed() {
    const auto fixtures = makeCoreFootballScenarioFixtures();
    const auto* fixture = findScenario(
        fixtures, ScenarioKind::SupportSeparationReimpact);
    expect(fixture != nullptr, "support/reimpact fixture exists");
    if (fixture == nullptr) return;

    const auto result = stepWorld(makeWorldInput(*fixture));
    // A certified impact is expected near t=1 s. If downstream response/reimpact
    // cannot be certified, World-Step may stop with NumericalUncertainty, but it
    // must preserve the event and the unconsumed time rather than fabricate a result.
    expect(!result.events.empty(),
           "separating initial touch followed by inward acceleration is not silently ignored");
    if (!result.events.empty()) {
        near(result.events.front().timeSeconds, 1.0, 1e-6,
             "separation/reimpact event is scheduled at the analytic return time");
        expect(result.events.front().timeSecondsBracket.has_value() &&
                   result.events.front().timeSecondsBracket->contains(
                       result.events.front().timeSeconds),
               "reimpact event retains a certified absolute time bracket");
    }
    near(result.elapsedSeconds + result.remainingSeconds,
         fixture->durationSeconds, 1e-8,
         "reimpact World-Step conserves requested simulation time");
}

}  // namespace

int main() {
    testAcceleratingPlayerApproachRunsThroughWorldStep();
    testMovingBallAcceleratedTargetRunsThroughWorldStep();
    testObliqueApproachCompletesWithoutInventingContact();
    testTwoPlayerContactUsesCertifiedWorldStepManifold();
    testSupportSeparationReimpactIsDetectedOrFailsClosed();
    if (failures != 0) {
        std::cerr << failures << " football World-Step scenario assertion(s) failed\\n";
        return 1;
    }
    std::cout << "Football World-Step scenarios: all tests passed\\n";
    return 0;
}
