#pragma once

#include "FootballSimCore/BallMotion.h"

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
