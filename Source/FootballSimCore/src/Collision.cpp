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

std::optional<SweptSphereHit> sweepSphereAgainstSphere(
    const Vec3& startCenter,
    const Vec3& endCenter,
    double movingRadius,
    const SphereCollider& target
) {
    if (!startCenter.isFinite() || !endCenter.isFinite() ||
        !std::isfinite(movingRadius) || movingRadius <= 0.0) {
        throw std::invalid_argument("swept sphere centers must be finite and radius must be finite and positive");
    }
    validateSphere(target);

    // Use extended precision for the quadratic to reduce overflow and cancellation
    // in common world-coordinate ranges. Inputs and returned geometry remain doubles.
    const long double mx = static_cast<long double>(startCenter.x) - target.center.x;
    const long double my = static_cast<long double>(startCenter.y) - target.center.y;
    const long double mz = static_cast<long double>(startCenter.z) - target.center.z;
    const long double dx = static_cast<long double>(endCenter.x) - startCenter.x;
    const long double dy = static_cast<long double>(endCenter.y) - startCenter.y;
    const long double dz = static_cast<long double>(endCenter.z) - startCenter.z;
    const long double radius = static_cast<long double>(movingRadius) + target.radius;

    const long double c = mx * mx + my * my + mz * mz - radius * radius;
    long double time = 0.0L;

    if (c > 0.0L) {
        const long double a = dx * dx + dy * dy + dz * dz;
        if (a == 0.0L) {
            return std::nullopt;
        }

        const long double b = 2.0L * (mx * dx + my * dy + mz * dz);
        const long double discriminant = b * b - 4.0L * a * c;
        if (discriminant < 0.0L) {
            return std::nullopt;
        }

        const long double root = std::sqrt(std::max(0.0L, discriminant));
        const long double firstTime = (-b - root) / (2.0L * a);
        if (firstTime < 0.0L || firstTime > 1.0L) {
            return std::nullopt;
        }
        time = firstTime;
    }

    const long double hitX = static_cast<long double>(startCenter.x) + dx * time;
    const long double hitY = static_cast<long double>(startCenter.y) + dy * time;
    const long double hitZ = static_cast<long double>(startCenter.z) + dz * time;
    const long double nx = hitX - target.center.x;
    const long double ny = hitY - target.center.y;
    const long double nz = hitZ - target.center.z;
    const long double distance = std::sqrt(nx * nx + ny * ny + nz * nz);

    Vec3 normal{};
    if (distance > 0.0L) {
        normal = {
            static_cast<double>(nx / distance),
            static_cast<double>(ny / distance),
            static_cast<double>(nz / distance)
        };
    } else {
        normal = {1.0, 0.0, 0.0};
    }

    const Vec3 point = addScaled(target.center, normal, target.radius);
    if (!normal.isFinite() || !point.isFinite() ||
        !std::isfinite(static_cast<double>(time))) {
        throw std::overflow_error("swept sphere contact geometry overflowed");
    }

    const double penetration = c <= 0.0L
        ? static_cast<double>(std::max(0.0L, radius - distance))
        : 0.0;
    return SweptSphereHit{
        static_cast<double>(time),
        ContactGeometry{normal, point, penetration}
    };
}

}  // namespace footballsim
