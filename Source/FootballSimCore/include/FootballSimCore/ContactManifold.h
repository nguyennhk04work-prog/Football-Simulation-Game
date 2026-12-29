#pragma once

#include "FootballSimCore/CollisionResponse.h"
#include "FootballSimCore/CertifiedContactGeometry.h"
#include "FootballSimCore/Interval.h"

#include <cstddef>
#include <cstdint>
#include <vector>

namespace footballsim {

enum class ManifoldTargetKind : std::uint8_t {
    StaticPlane = 0,
    PlayerCapsule = 1
};

struct NormalManifoldConstraint {
    ManifoldTargetKind targetKind{ManifoldTargetKind::PlayerCapsule};
    std::uint64_t targetId{};
    std::uint32_t featureId{};
    ContactGeometry contact{};
    CollisionBodyState targetBody{};
};

enum class ManifoldSolveStatus {
    Converged,
    InvalidInput,
    NoEffectiveMass,
    IterationLimit,
    NumericalFailure
};

struct NormalManifoldSolveResult {
    ManifoldSolveStatus status{ManifoldSolveStatus::NumericalFailure};
    Vec3 ballVelocity{};
    std::vector<Vec3> targetVelocities{};
    std::vector<double> accumulatedNormalImpulses{};
    double maxConstraintResidual{};
    std::size_t iterations{};
};

// Deterministic projected Gauss-Seidel normal-impact solve for one ball and N targets.
// Restitution is captured from pre-solve relative normal velocities and is not re-applied
// during later resting-contact solves. Input ordering does not affect constraint ordering.
[[nodiscard]] NormalManifoldSolveResult solveNormalImpactManifold(
    const CollisionBodyState& ball,
    const std::vector<NormalManifoldConstraint>& constraints,
    double restitution,
    std::size_t maxIterations,
    double residualTolerance
);


enum class SharedEventTimeStatus {
    Selected,
    Uncertain,
    InvalidInput
};

struct SharedEventTimeSelection {
    SharedEventTimeStatus status{SharedEventTimeStatus::Uncertain};
    double timeFraction{};
};

// Deterministically selects the midpoint of a certified common TOI intersection.
// This policy does not prove the physical roots are identical; each contact must
// still pass the shared-time geometry and signed-residual enclosure gate.
[[nodiscard]] SharedEventTimeSelection selectSharedContactEventTime(
    const numeric::Interval& commonIntersection
) noexcept;


enum class SharedGeometryManifoldStatus {
    Certified,
    NoContacts,
    Uncertain,
    InvalidInput
};

struct SharedGeometryCandidate {
    ManifoldTargetKind targetKind{ManifoldTargetKind::PlayerCapsule};
    std::uint64_t targetId{};
    std::uint32_t featureId{};
    CapsuleCollider capsuleAtStart{};
    Vec3 capsuleVelocity{};
    numeric::Interval timeFraction{};
    Vec3 capsuleAcceleration{};
};

struct SharedGeometryContact {
    ManifoldTargetKind targetKind{ManifoldTargetKind::PlayerCapsule};
    std::uint64_t targetId{};
    std::uint32_t featureId{};
    CertifiedContactGeometryEnclosure geometry{};
};

struct SharedGeometryManifoldResult {
    SharedGeometryManifoldStatus status{SharedGeometryManifoldStatus::Uncertain};
    double sharedTimeFraction{};
    numeric::Interval commonIntersection{numeric::Interval::invalid()};
    numeric::Interval temporalHull{numeric::Interval::invalid()};
    std::vector<SharedGeometryContact> contacts{};
};

// Certifies every candidate in the earliest TOI cluster at one selected time.
// The result is all-or-nothing: one uncertain contact rejects the entire cluster.
// This function does not apply impulses or mutate World-Step state.
[[nodiscard]] SharedGeometryManifoldResult certifySharedContactGeometryManifold(
    const Vec3& sphereStartCenter,
    const Vec3& sphereInitialVelocity,
    const Vec3& sphereAcceleration,
    double durationSeconds,
    double sphereRadius,
    const std::vector<SharedGeometryCandidate>& candidates,
    double maxTemporalHullWidth,
    const CertifiedContactGeometryTolerances& tolerances
);

enum class TimeClusterStatus {
    Clustered,
    NoContacts,
    Uncertain,
    InvalidInput
};

struct ContactTimeCandidate {
    ManifoldTargetKind targetKind{ManifoldTargetKind::PlayerCapsule};
    std::uint64_t targetId{};
    std::uint32_t featureId{};
    numeric::Interval timeFraction{};
};

struct ContactTimeCluster {
    TimeClusterStatus status{TimeClusterStatus::InvalidInput};
    // Indices into the original candidate vector, ordered by stable target identity.
    std::vector<std::size_t> candidateIndices{};
    numeric::Interval commonIntersection{numeric::Interval::invalid()};
    numeric::Interval temporalHull{numeric::Interval::invalid()};
};

// Forms the earliest certified manifold only when all included brackets share
// a common intersection and their full temporal hull fits within maxHullWidth.
// Overlapping hulls without a common intersection are ambiguous and fail closed.
[[nodiscard]] ContactTimeCluster clusterEarliestContactTimes(
    const std::vector<ContactTimeCandidate>& candidates,
    double maxHullWidth
);

// Projects a ball's constant acceleration onto the feasible half-spaces
// dot(acceleration, normal) >= 0 for a set of static/constant-velocity supports.
// This is a support-acceleration solve, not an impact impulse or friction model.
struct SupportAccelerationResult {
    ManifoldSolveStatus status{ManifoldSolveStatus::NumericalFailure};
    Vec3 acceleration{};
    double maxConstraintResidual{};
    std::size_t iterations{};
};

[[nodiscard]] SupportAccelerationResult solveStaticSupportAcceleration(
    const Vec3& requestedAcceleration,
    const std::vector<ContactGeometry>& activeContacts,
    std::size_t maxIterations,
    double residualTolerance
);


struct CoupledSupportConstraint {
    ManifoldTargetKind targetKind{ManifoldTargetKind::PlayerCapsule};
    std::uint64_t targetId{};
    std::uint32_t featureId{};
    ContactGeometry contact{};
    CollisionBodyState targetBody{};
    Vec3 targetExternalAcceleration{};
};

struct CoupledSupportAccelerationResult {
    ManifoldSolveStatus status{ManifoldSolveStatus::NumericalFailure};
    Vec3 ballAcceleration{};
    // One acceleration per input constraint, aligned with the input order.
    std::vector<Vec3> targetAccelerations{};
    // One non-negative support multiplier per input constraint.
    std::vector<double> accumulatedSupportMultipliers{};
    double maxConstraintResidual{};
    std::size_t iterations{};
};

// Solves unilateral persistent support accelerations for one ball and N targets.
// Internal support forces are applied to both sides using inverse mass. Contacts
// sharing a target identity share one target acceleration state. No impulses,
// friction, positional correction, or state mutation are performed.
[[nodiscard]] CoupledSupportAccelerationResult solveCoupledSupportAcceleration(
    const CollisionBodyState& ball,
    const Vec3& ballExternalAcceleration,
    const std::vector<CoupledSupportConstraint>& constraints,
    std::size_t maxIterations,
    double residualTolerance
);

}  // namespace footballsim
