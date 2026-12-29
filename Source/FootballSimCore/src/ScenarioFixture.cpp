#include "FootballSimCore/ScenarioFixture.h"

#include <cmath>
#include <cstddef>

namespace footballsim::validation {
namespace {

bool finiteNonNegative(double value) noexcept {
    return std::isfinite(value) && value >= 0.0;
}

bool validCapsule(const CapsuleCollider& capsule) noexcept {
    return capsule.segmentStart.isFinite() && capsule.segmentEnd.isFinite() &&
           std::isfinite(capsule.radius) && capsule.radius > 0.0;
}

}  // namespace

FixtureValidationError validateScenarioFixture(const ScenarioFixture& fixture) noexcept {
    if (fixture.fixtureId.empty() || fixture.description.empty())
        return FixtureValidationError::MissingIdentity;

    if (!std::isfinite(fixture.durationSeconds) || fixture.durationSeconds <= 0.0)
        return FixtureValidationError::InvalidDuration;

    if (!fixture.ball.center.isFinite() || !std::isfinite(fixture.ball.radius) ||
        fixture.ball.radius <= 0.0 || !fixture.ballVelocity.isFinite() ||
        !fixture.ballAcceleration.isFinite() ||
        !finiteNonNegative(fixture.ballInverseMass)) {
        return FixtureValidationError::InvalidBallState;
    }

    for (std::size_t i = 0; i < fixture.players.size(); ++i) {
        const auto& player = fixture.players[i];
        if (player.stableId == 0U || !validCapsule(player.capsule) ||
            !player.velocity.isFinite() || !player.acceleration.isFinite() ||
            !finiteNonNegative(player.inverseMass)) {
            return FixtureValidationError::InvalidPlayerState;
        }
        for (std::size_t j = 0; j < i; ++j) {
            if (fixture.players[j].stableId == player.stableId)
                return FixtureValidationError::DuplicatePlayerId;
        }
    }

    if ((fixture.provenance == FixtureProvenance::Synthetic &&
         (fixture.calibration != CalibrationStatus::NotGameplayCalibrated ||
          !fixture.calibrationEvidence.empty())) ||
        (fixture.provenance == FixtureProvenance::Empirical &&
         (fixture.calibration != CalibrationStatus::EmpiricallyCalibrated ||
          fixture.calibrationEvidence.empty()))) {
        return FixtureValidationError::InvalidProvenanceCalibration;
    }

    if (fixture.reference.kind == ReferenceKind::NoneExploratory) {
        if (!fixture.reference.sourceOrMethod.empty() ||
            !fixture.reference.description.empty() ||
            fixture.reference.statedAbsoluteErrorBound != 0.0) {
            return FixtureValidationError::InvalidReferenceMetadata;
        }
    } else if (fixture.reference.description.empty() ||
               fixture.reference.sourceOrMethod.empty() ||
               !finiteNonNegative(fixture.reference.statedAbsoluteErrorBound)) {
        return FixtureValidationError::InvalidReferenceMetadata;
    }

    return FixtureValidationError::None;
}

}  // namespace footballsim::validation
