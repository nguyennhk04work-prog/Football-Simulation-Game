#include "FootballSimCore/Collision.h"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace footballsim {
namespace {

[[nodiscard]] Vec3 subtract(const Vec3& a, const Vec3& b) noexcept {
    return {a.x - b.x, a.y - b.y, a.z - b.z};
}

[[nodiscard]] Vec3 addScaled(const Vec3& value, const Vec3& direction, double scale) noexcept {
    return {
        value.x + direction.x * scale,
        value.y + direction.y * scale,
        value.z + direction.z * scale
    };
}

[[nodiscard]] double dot(const Vec3& a, const Vec3& b) noexcept {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

[[nodiscard]] Vec3 scale(const Vec3& value, double factor) noexcept {
    return {value.x * factor, value.y * factor, value.z * factor};
}

void validateSphere(const SphereCollider& sphere) {
    if (!sphere.center.isFinite() || !std::isfinite(sphere.radius) || sphere.radius <= 0.0) {
        throw std::invalid_argument("sphere center must be finite and radius must be finite and positive");
    }
}

void validateCapsule(const CapsuleCollider& capsule) {
    if (!capsule.segmentStart.isFinite() || !capsule.segmentEnd.isFinite() ||
        !std::isfinite(capsule.radius) || capsule.radius <= 0.0) {
        throw std::invalid_argument("capsule endpoints must be finite and radius must be finite and positive");
    }
}

[[nodiscard]] Vec3 normalizedOrFallback(const Vec3& value, double length) noexcept {
    if (length > 0.0) {
        return scale(value, 1.0 / length);
    }
    // Deterministic fallback for coincident centers / center-on-segment cases.
    return {1.0, 0.0, 0.0};
}

}  // namespace

bool shouldCollide(
    const CollisionFilter& first,
    const CollisionFilter& second
) noexcept {
    return (first.maskBits & second.categoryBits) != 0U &&
           (second.maskBits & first.categoryBits) != 0U;
}

std::optional<ContactGeometry> querySphereSphereContact(
    const SphereCollider& first,
    const SphereCollider& second
) {
    validateSphere(first);
    validateSphere(second);

    const Vec3 delta = subtract(first.center, second.center);
    const double distance = delta.length();
    const double combinedRadius = first.radius + second.radius;
    if (distance > combinedRadius) {
        return std::nullopt;
    }

    const Vec3 normal = normalizedOrFallback(delta, distance);
    return ContactGeometry{
        normal,
        addScaled(second.center, normal, second.radius),
        std::max(0.0, combinedRadius - distance)
    };
}

std::optional<ContactGeometry> querySphereCapsuleContact(
    const SphereCollider& sphere,
    const CapsuleCollider& capsule
) {
    validateSphere(sphere);
    validateCapsule(capsule);

    const Vec3 segment = subtract(capsule.segmentEnd, capsule.segmentStart);
    const Vec3 fromStart = subtract(sphere.center, capsule.segmentStart);
    const double segmentLengthSquared = dot(segment, segment);
    double fraction = 0.0;
    if (segmentLengthSquared > 0.0) {
        fraction = std::clamp(dot(fromStart, segment) / segmentLengthSquared, 0.0, 1.0);
    }

    const Vec3 closestPoint = addScaled(capsule.segmentStart, segment, fraction);
    const Vec3 delta = subtract(sphere.center, closestPoint);
    const double distance = delta.length();
    const double combinedRadius = sphere.radius + capsule.radius;
    if (distance > combinedRadius) {
        return std::nullopt;
    }

    const Vec3 normal = normalizedOrFallback(delta, distance);
    return ContactGeometry{
        normal,
        addScaled(closestPoint, normal, capsule.radius),
        std::max(0.0, combinedRadius - distance)
    };
}

}  // namespace footballsim
