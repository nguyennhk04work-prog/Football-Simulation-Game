#pragma once

#include "FootballSimCore/Collision.h"
#include "FootballSimCore/Interval.h"

#include <optional>

namespace footballsim {

enum class CcdQueryStatus {
    Hit,
    NoHit,
    Uncertain,
    InvalidInput
};

struct CertifiedCcdHit {
    // Closed normalized-time interval guaranteed to contain a contact root.
    numeric::Interval timeFraction{};
    // Midpoint used only to construct representative contact geometry.
    double representativeTimeFraction{};
    ContactGeometry contact{};
};

struct CertifiedCcdResult {
    CcdQueryStatus status{CcdQueryStatus::Uncertain};
    std::optional<CertifiedCcdHit> hit{};
};

// Certified query variants are additive APIs; legacy optional-returning queries
// remain unchanged until World-Step integration and compatibility tests pass.
[[nodiscard]] CertifiedCcdResult sweepAcceleratedSphereAgainstPlaneCertified(
    const Vec3& startCenter,
    const Vec3& initialVelocity,
    const Vec3& acceleration,
    double durationSeconds,
    double movingRadius,
    const PlaneCollider& plane,
    double timeTolerance = 1e-9,
    unsigned maxDepth = 80U
) noexcept;

[[nodiscard]] CertifiedCcdResult sweepAcceleratedSphereAgainstTranslatingCapsuleCertified(
    const Vec3& startCenter,
    const Vec3& initialVelocity,
    const Vec3& acceleration,
    double durationSeconds,
    double movingRadius,
    const CapsuleCollider& startCapsule,
    const Vec3& capsuleVelocity,
    double timeTolerance = 1e-9,
    unsigned maxDepth = 80U
) noexcept;

// Certified CCD for a sphere and a capsule that both have constant translational
// acceleration over the queried interval. Geometry is evaluated in the capsule's
// translating reference frame using relative velocity and relative acceleration.
[[nodiscard]] CertifiedCcdResult sweepAcceleratedSphereAgainstAcceleratedCapsuleCertified(
    const Vec3& startCenter,
    const Vec3& initialVelocity,
    const Vec3& acceleration,
    double durationSeconds,
    double movingRadius,
    const CapsuleCollider& startCapsule,
    const Vec3& capsuleInitialVelocity,
    const Vec3& capsuleAcceleration,
    double timeTolerance = 1e-9,
    unsigned maxDepth = 80U
) noexcept;

}  // namespace footballsim
