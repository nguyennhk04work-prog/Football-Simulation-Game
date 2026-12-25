#pragma once

#include "FootballSimCore/BallMotion.h"
#include "FootballSimCore/IntervalKinematics.h"

#include <cstdint>
#include <optional>

namespace footballsim {

struct CollisionFilter {
    std::uint32_t categoryBits{1U};
    std::uint32_t maskBits{0xFFFFFFFFU};
};

// Geometry is expressed in the same caller-defined world units as Vec3.
struct SphereCollider {
    Vec3 center{};
    double radius{};
};

struct CapsuleCollider {
    Vec3 segmentStart{};
    Vec3 segmentEnd{};
    double radius{};
};

// Plane equation dot(normal, point) = offset; normal must be unit length.
struct PlaneCollider {
    Vec3 normal{0.0, 0.0, 1.0};
    double offset{};
};

struct ContactGeometry {
    // Unit normal points from the second shape toward the first shape.
    Vec3 normal{};
    // Contact point on the second shape's surface.
    Vec3 point{};
    // Non-negative overlap depth. A touching pair has zero penetration.
    double penetration{};
};

[[nodiscard]] bool shouldCollide(
    const CollisionFilter& first,
    const CollisionFilter& second
) noexcept;

// A swept sphere moves linearly from startCenter to endCenter over normalized time [0, 1].
// The target sphere is stationary during the sweep. Initial overlap returns timeFraction 0.
struct SweptSphereHit {
    double timeFraction{};
    ContactGeometry contact{};
};

// Explicit certified-query outcome. Uncertain must never be interpreted as NoHit.
enum class CCDQueryStatus {
    Hit,
    NoHit,
    Uncertain,
    InvalidInput
};

struct CertifiedSweptSphereHit {
    double timeLowerFraction{};
    double timeUpperFraction{};
    // Nominal geometry is retained for legacy consumers only. Certified consumers
    // must use intervalContact; absence means the geometry enclosure is unresolved.
    ContactGeometry contact{};
    std::optional<detail::IntervalContactGeometry> intervalContact{};
    // Plane contact enclosure is separate from capsule feature geometry.
    std::optional<detail::IntervalPlaneContactGeometry> intervalPlaneContact{};
};

struct CertifiedCCDResult {
    CCDQueryStatus status{CCDQueryStatus::Uncertain};
    std::optional<CertifiedSweptSphereHit> hit{};
};

// Sweeps a sphere against a static plane over normalized time [0, 1].
// The returned normal points from the plane toward the sphere.
[[nodiscard]] std::optional<SweptSphereHit> sweepSphereAgainstPlane(
    const Vec3& startCenter,
    const Vec3& endCenter,
    double movingRadius,
    const PlaneCollider& plane
);

// Exact time-of-impact for a sphere following constant-acceleration motion
// against a static plane during [0, durationSeconds].
[[nodiscard]] std::optional<SweptSphereHit> sweepAcceleratedSphereAgainstPlane(
    const Vec3& startCenter,
    const Vec3& initialVelocity,
    const Vec3& acceleration,
    double durationSeconds,
    double movingRadius,
    const PlaneCollider& plane
);

// Conservative interval-backed accelerated sphere-plane query. Time bounds are
// normalized to [0,1]. Uncertain and InvalidInput are explicit non-hit outcomes.
[[nodiscard]] CertifiedCCDResult queryCertifiedAcceleratedSphereAgainstPlane(
    const Vec3& startCenter,
    const Vec3& initialVelocity,
    const Vec3& acceleration,
    double durationSeconds,
    double movingRadius,
    const PlaneCollider& plane
);

// Conservative interval-backed accelerated sphere query against a capsule that
// translates linearly without rotating. Time bounds are normalized to [0,1].
// Tangencies, unresolved projection-region boundaries and exhausted budgets
// return Uncertain; callers must not treat that status as NoHit.
[[nodiscard]] CertifiedCCDResult queryCertifiedAcceleratedSphereAgainstTranslatingCapsule(
    const Vec3& startCenter,
    const Vec3& initialVelocity,
    const Vec3& acceleration,
    double durationSeconds,
    double movingRadius,
    const CapsuleCollider& startCapsule,
    const Vec3& capsuleVelocity
);

[[nodiscard]] std::optional<SweptSphereHit> sweepSphereAgainstSphere(
    const Vec3& startCenter,
    const Vec3& endCenter,
    double movingRadius,
    const SphereCollider& target
);

// Sweeps a sphere along a linear segment against a stationary capsule.
[[nodiscard]] std::optional<SweptSphereHit> sweepSphereAgainstCapsule(
    const Vec3& startCenter,
    const Vec3& endCenter,
    double movingRadius,
    const CapsuleCollider& target
);

// Sweeps a sphere against a capsule that translates linearly without rotating.
// footDisplacement is the capsule's world-space translation over normalized time [0, 1].
[[nodiscard]] std::optional<SweptSphereHit> sweepSphereAgainstTranslatingCapsule(
    const Vec3& startCenter,
    const Vec3& endCenter,
    double movingRadius,
    const CapsuleCollider& startCapsule,
    const Vec3& footDisplacement
);

// Exact constant-acceleration sphere CCD against a capsule translating at constant velocity.
// durationSeconds is physical time; returned timeFraction is normalized to [0,1].
[[nodiscard]] std::optional<SweptSphereHit> sweepAcceleratedSphereAgainstTranslatingCapsule(
    const Vec3& startCenter,
    const Vec3& initialVelocity,
    const Vec3& acceleration,
    double durationSeconds,
    double movingRadius,
    const CapsuleCollider& startCapsule,
    const Vec3& capsuleVelocity
);

// Returns contact geometry for overlapping/touching spheres; otherwise nullopt.
[[nodiscard]] std::optional<ContactGeometry> querySphereSphereContact(
    const SphereCollider& first,
    const SphereCollider& second
);

// Returns contact geometry for a sphere against a capsule; otherwise nullopt.
[[nodiscard]] std::optional<ContactGeometry> querySphereCapsuleContact(
    const SphereCollider& sphere,
    const CapsuleCollider& capsule
);

}  // namespace footballsim
