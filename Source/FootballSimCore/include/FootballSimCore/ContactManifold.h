#pragma once

#include "FootballSimCore/CollisionResponse.h"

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

}  // namespace footballsim
