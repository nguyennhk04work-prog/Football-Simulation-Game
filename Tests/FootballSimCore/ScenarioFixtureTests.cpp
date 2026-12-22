#include "FootballSimCore/ScenarioFixture.h"

#include <iostream>
#include <limits>

using namespace footballsim;
using namespace footballsim::validation;

namespace {
int failures = 0;
void expect(bool value, const char* message) {
    if (!value) {
        ++failures;
        std::cerr << "FAIL: " << message << '\n';
    }
}

ScenarioFixture syntheticFixture() {
    ScenarioFixture fixture;
    fixture.fixtureId = "synthetic.accelerating-player.001";
    fixture.description = "Synthetic fixture: accelerating player approaches a stationary ball";
    fixture.scenario = ScenarioKind::AcceleratingPlayerApproachesStationaryBall;
    fixture.provenance = FixtureProvenance::Synthetic;
    fixture.calibration = CalibrationStatus::NotGameplayCalibrated;
    fixture.deterministicSeed = 17U;
    fixture.durationSeconds = 1.0;
    fixture.ball = {{0.0, 0.0, 0.0}, 0.1};
    fixture.ballInverseMass = 1.0;
    fixture.players.push_back({7U,
        {{1.0, -0.2, 0.0}, {1.0, 0.2, 0.0}, 0.2},
        {-1.0, 0.0, 0.0}, {-0.5, 0.0, 0.0}, 1.0});
    return fixture;
}

void testSyntheticFixtureIsValidAndExplicitlyUncalibrated() {
    const auto fixture = syntheticFixture();
    expect(validateScenarioFixture(fixture) == FixtureValidationError::None,
           "synthetic SI fixture validates");
    expect(fixture.provenance == FixtureProvenance::Synthetic &&
               fixture.calibration == CalibrationStatus::NotGameplayCalibrated,
           "synthetic fixture cannot be mistaken for gameplay calibration");
    expect(fixture.reference.kind == ReferenceKind::NoneExploratory,
           "fixture without an oracle is explicitly exploratory");
}

void testReferenceMetadataRequiresIndependentMethodAndErrorBound() {
    auto fixture = syntheticFixture();
    fixture.reference.kind = ReferenceKind::AnalyticOneDimensional;
    fixture.reference.description = "Independent analytic constant-acceleration root";
    fixture.reference.sourceOrMethod = "Closed-form quadratic equation, separately evaluated";
    fixture.reference.statedAbsoluteErrorBound = 1e-12;
    expect(validateScenarioFixture(fixture) == FixtureValidationError::None,
           "analytic reference metadata validates when method and error bound are supplied");

    fixture.reference.sourceOrMethod.clear();
    expect(validateScenarioFixture(fixture) == FixtureValidationError::InvalidReferenceMetadata,
           "reference oracle cannot omit its method");
}

void testFixtureRejectsInvalidDurationAndGeometry() {
    auto fixture = syntheticFixture();
    fixture.durationSeconds = 0.0;
    expect(validateScenarioFixture(fixture) == FixtureValidationError::InvalidDuration,
           "zero-duration fixture is rejected");

    fixture = syntheticFixture();
    fixture.ball.radius = -0.1;
    expect(validateScenarioFixture(fixture) == FixtureValidationError::InvalidBallState,
           "invalid ball radius is rejected");

    fixture = syntheticFixture();
    fixture.players.front().capsule.radius =
        std::numeric_limits<double>::quiet_NaN();
    expect(validateScenarioFixture(fixture) == FixtureValidationError::InvalidPlayerState,
           "non-finite player geometry is rejected");
}

void testFixtureRejectsDuplicateIdsAndMismatchedCalibration() {
    auto fixture = syntheticFixture();
    fixture.players.push_back(fixture.players.front());
    expect(validateScenarioFixture(fixture) == FixtureValidationError::DuplicatePlayerId,
           "duplicate stable player IDs are rejected");

    fixture = syntheticFixture();
    fixture.calibration = CalibrationStatus::EmpiricallyCalibrated;
    expect(validateScenarioFixture(fixture) ==
               FixtureValidationError::InvalidProvenanceCalibration,
           "synthetic data cannot claim empirical gameplay calibration");

    fixture = syntheticFixture();
    fixture.provenance = FixtureProvenance::Empirical;
    expect(validateScenarioFixture(fixture) ==
               FixtureValidationError::InvalidProvenanceCalibration,
           "empirical provenance requires explicit empirical calibration status and evidence");

    fixture.calibration = CalibrationStatus::EmpiricallyCalibrated;
    expect(validateScenarioFixture(fixture) ==
               FixtureValidationError::InvalidProvenanceCalibration,
           "empirical calibration without traceable evidence is rejected");
    fixture.calibrationEvidence = "Synthetic test metadata: cited dataset and calibration protocol placeholder";
    expect(validateScenarioFixture(fixture) == FixtureValidationError::None,
           "empirical calibration is accepted only with explicit evidence metadata");
}

void testFixtureRejectsNonFiniteMotionAndNegativeInverseMass() {
    auto fixture = syntheticFixture();
    fixture.ballAcceleration.x = std::numeric_limits<double>::infinity();
    expect(validateScenarioFixture(fixture) == FixtureValidationError::InvalidBallState,
           "non-finite ball acceleration is rejected");

    fixture = syntheticFixture();
    fixture.players.front().inverseMass = -1.0;
    expect(validateScenarioFixture(fixture) == FixtureValidationError::InvalidPlayerState,
           "negative player inverse mass is rejected");
}
}  // namespace

int main() {
    testSyntheticFixtureIsValidAndExplicitlyUncalibrated();
    testReferenceMetadataRequiresIndependentMethodAndErrorBound();
    testFixtureRejectsInvalidDurationAndGeometry();
    testFixtureRejectsDuplicateIdsAndMismatchedCalibration();
    testFixtureRejectsNonFiniteMotionAndNegativeInverseMass();
    if (failures != 0) {
        std::cerr << failures << " scenario fixture assertion(s) failed\n";
        return 1;
    }
    std::cout << "Scenario fixture contract: all tests passed\n";
    return 0;
}
