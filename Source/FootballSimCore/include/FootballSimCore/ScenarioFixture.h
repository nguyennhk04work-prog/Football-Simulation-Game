#pragma once

#include "FootballSimCore/Collision.h"

#include <cstdint>
#include <string>
#include <vector>

namespace footballsim::validation {

// All scenario fixtures use SI units. Geometry and motion are expressed in
// metres, seconds, kilograms, metres/second and metres/second^2.
enum class ScenarioKind {
    AcceleratingPlayerApproachesStationaryBall,
    MovingBallMeetsAcceleratingPlayer,
    ObliqueImpact,
    MultiPlayerContact,
    SupportSeparationReimpact,
    GrazingOrHighSpeed
};

enum class FixtureProvenance {
    Synthetic,
    Empirical
};

enum class CalibrationStatus {
    NotGameplayCalibrated,
    EmpiricallyCalibrated
};

enum class ReferenceKind {
    NoneExploratory,
    AnalyticOneDimensional,
    IndependentNumerical
};

struct ReferenceMetadata {
    ReferenceKind kind{ReferenceKind::NoneExploratory};
    std::string description{};
    std::string sourceOrMethod{};
    double statedAbsoluteErrorBound{};
};

struct ScenarioPlayerState {
    std::uint64_t stableId{};
    CapsuleCollider capsule{};
    Vec3 velocity{};
    Vec3 acceleration{};
    double inverseMass{};
};

struct ScenarioFixture {
    std::string fixtureId{};
    std::string description{};
    ScenarioKind scenario{ScenarioKind::AcceleratingPlayerApproachesStationaryBall};
    FixtureProvenance provenance{FixtureProvenance::Synthetic};
    CalibrationStatus calibration{CalibrationStatus::NotGameplayCalibrated};
    // Required provenance note for empirical calibration; empty for synthetic fixtures.
    std::string calibrationEvidence{};
    std::uint64_t deterministicSeed{};
    double durationSeconds{};
    SphereCollider ball{};
    Vec3 ballVelocity{};
    Vec3 ballAcceleration{};
    double ballInverseMass{};
    std::vector<ScenarioPlayerState> players{};
    ReferenceMetadata reference{};
};

enum class FixtureValidationError {
    None,
    MissingIdentity,
    InvalidDuration,
    InvalidBallState,
    InvalidPlayerState,
    DuplicatePlayerId,
    InvalidProvenanceCalibration,
    InvalidReferenceMetadata
};

[[nodiscard]] FixtureValidationError validateScenarioFixture(
    const ScenarioFixture& fixture
) noexcept;

}  // namespace footballsim::validation
