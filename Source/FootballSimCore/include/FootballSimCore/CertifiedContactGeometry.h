#pragma once

#include "FootballSimCore/Collision.h"
#include "FootballSimCore/Interval.h"

#include <array>

namespace footballsim {

enum class CertifiedGeometryStatus {
    Certified,
    Uncertain,
    InvalidInput
};

struct CertifiedContactGeometryTolerances {
    // All distances use the caller's world-space unit.
    double pointDeviation{};
    // Euclidean chord distance between unit normals (dimensionless).
    double normalDeviation{};
    // Maximum absolute signed surface-separation residual in world-space units.
    double maximumSignedSeparation{};
    // Minimum permitted lower bound for centerline-to-sphere-center distance.
    double minimumSeparation{};
};

struct CertifiedContactGeometryEnclosure {
    CertifiedGeometryStatus status{CertifiedGeometryStatus::Uncertain};
    numeric::Interval eventTimeFraction{};
    std::array<numeric::Interval, 3> point{};
    std::array<numeric::Interval, 3> normal{};
    numeric::Interval signedSeparation{};
    double signedSeparationAbsUpperBound{};
    Vec3 representativePoint{};
    Vec3 representativeNormal{};
    double pointDeviationUpperBound{};
    double normalDeviationUpperBound{};
};

/// Encloses sphere-versus-translating-capsule contact geometry over a normalized
/// event-time interval. The sphere follows constant acceleration; the capsule
/// translates at constant velocity without rotation. A result is Certified only
/// when every interval is valid and both geometric deviation bounds meet the
/// caller-supplied tolerances. This query does not prove a CCD root exists.
[[nodiscard]] CertifiedContactGeometryEnclosure encloseSphereCapsuleContactGeometry(
    const Vec3& sphereStartCenter,
    const Vec3& sphereInitialVelocity,
    const Vec3& sphereAcceleration,
    double durationSeconds,
    double sphereRadius,
    const CapsuleCollider& capsuleAtStart,
    const Vec3& capsuleVelocity,
    const numeric::Interval& eventTimeFraction,
    const CertifiedContactGeometryTolerances& tolerances,
    const Vec3& capsuleAcceleration = {}
) noexcept;

}  // namespace footballsim
