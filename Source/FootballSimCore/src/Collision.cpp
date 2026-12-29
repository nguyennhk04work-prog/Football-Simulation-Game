#include "FootballSimCore/Collision.h"

#include <algorithm>
#include <cmath>
#include <limits>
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
    if (!delta.isFinite()) {
        throw std::overflow_error("sphere-sphere relative geometry overflowed");
    }

    const double distance = std::hypot(delta.x, delta.y, delta.z);
    const double combinedRadius = first.radius + second.radius;
    if (!std::isfinite(distance) || !std::isfinite(combinedRadius)) {
        throw std::overflow_error("sphere-sphere distance or radius sum overflowed");
    }
    if (distance > combinedRadius) {
        return std::nullopt;
    }

    // Divide components directly: forming 1 / distance can overflow for
    // subnormal separations even when each normalized component is representable.
    const Vec3 normal = distance > 0.0
        ? Vec3{delta.x / distance, delta.y / distance, delta.z / distance}
        : Vec3{1.0, 0.0, 0.0};
    const Vec3 point = addScaled(second.center, normal, second.radius);
    if (!normal.isFinite() || !point.isFinite()) {
        throw std::overflow_error("sphere-sphere contact geometry overflowed");
    }
    return ContactGeometry{
        normal,
        point,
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
    if (!segment.isFinite() || !fromStart.isFinite()) {
        throw std::overflow_error("sphere-capsule relative geometry overflowed");
    }

    // Normalize before the projection so neither the segment length squared nor
    // the projection dot product can overflow for otherwise finite geometry.
    const double segmentScale = std::max({
        std::abs(segment.x), std::abs(segment.y), std::abs(segment.z)
    });
    double fraction = 0.0;
    if (segmentScale > 0.0) {
        const Vec3 scaledSegment{
            segment.x / segmentScale,
            segment.y / segmentScale,
            segment.z / segmentScale
        };
        const double denominator = dot(scaledSegment, scaledSegment);
        const double fromStartScale = std::max({
            std::abs(fromStart.x), std::abs(fromStart.y), std::abs(fromStart.z)
        });
        if (fromStartScale > 0.0) {
            const Vec3 scaledFromStart{
                fromStart.x / fromStartScale,
                fromStart.y / fromStartScale,
                fromStart.z / fromStartScale
            };
            const double numerator = dot(scaledFromStart, scaledSegment);
            if (fromStartScale < segmentScale) {
                fraction = std::clamp(
                    (fromStartScale / segmentScale) * (numerator / denominator),
                    0.0, 1.0
                );
            } else {
                const double clampThreshold =
                    (segmentScale / fromStartScale) * denominator;
                if (numerator >= clampThreshold) {
                    fraction = 1.0;
                } else if (numerator <= -clampThreshold) {
                    fraction = 0.0;
                } else {
                    fraction = std::clamp(
                        (fromStartScale / segmentScale) * (numerator / denominator),
                        0.0, 1.0
                    );
                }
            }
        }
    }

    // std::lerp computes a stable convex interpolation without forming an
    // unnecessarily large segment * fraction intermediate.
    const Vec3 closestPoint{
        std::lerp(capsule.segmentStart.x, capsule.segmentEnd.x, fraction),
        std::lerp(capsule.segmentStart.y, capsule.segmentEnd.y, fraction),
        std::lerp(capsule.segmentStart.z, capsule.segmentEnd.z, fraction)
    };
    const Vec3 delta = subtract(sphere.center, closestPoint);
    if (!delta.isFinite()) {
        throw std::overflow_error("sphere-capsule separation overflowed");
    }
    const double distance = std::hypot(delta.x, delta.y, delta.z);
    const double combinedRadius = sphere.radius + capsule.radius;
    if (!std::isfinite(distance) || !std::isfinite(combinedRadius)) {
        throw std::overflow_error("sphere-capsule distance or radius sum overflowed");
    }
    if (distance > combinedRadius) {
        return std::nullopt;
    }

    const Vec3 normal = distance > 0.0
        ? Vec3{delta.x / distance, delta.y / distance, delta.z / distance}
        : Vec3{1.0, 0.0, 0.0};
    const Vec3 point = addScaled(closestPoint, normal, capsule.radius);
    if (!normal.isFinite() || !point.isFinite()) {
        throw std::overflow_error("sphere-capsule contact geometry overflowed");
    }
    return ContactGeometry{
        normal,
        point,
        std::max(0.0, combinedRadius - distance)
    };
}

std::optional<SweptSphereHit> sweepSphereAgainstPlane(
    const Vec3& startCenter,
    const Vec3& endCenter,
    double movingRadius,
    const PlaneCollider& plane
) {
    if (!startCenter.isFinite() || !endCenter.isFinite() ||
        !std::isfinite(movingRadius) || movingRadius <= 0.0 ||
        !plane.normal.isFinite() || !std::isfinite(plane.offset)) {
        throw std::invalid_argument("swept sphere and plane inputs must be finite with positive sphere radius");
    }
    const double normalLength = plane.normal.length();
    if (!std::isfinite(normalLength) || std::abs(normalLength - 1.0) > 1e-6) {
        throw std::invalid_argument("plane normal must be unit length");
    }

    const double startDistance = dot(startCenter, plane.normal) - plane.offset;
    const double endDistance = dot(endCenter, plane.normal) - plane.offset;
    if (!std::isfinite(startDistance) || !std::isfinite(endDistance)) {
        throw std::overflow_error("sphere-plane signed distance overflowed");
    }
    const double startClearance = startDistance - movingRadius;
    const double endClearance = endDistance - movingRadius;

    double time = 0.0;
    if (startClearance > 0.0) {
        if (endClearance > 0.0 || endClearance >= startClearance) {
            return std::nullopt;
        }
        const double clearanceDelta = startClearance - endClearance;
        if (!std::isfinite(clearanceDelta) || clearanceDelta <= 0.0) {
            throw std::overflow_error("sphere-plane sweep interval overflowed");
        }
        time = startClearance / clearanceDelta;
    }

    const Vec3 center = addScaled(startCenter, subtract(endCenter, startCenter), time);
    const Vec3 point = addScaled(center, plane.normal, -movingRadius);
    const double penetration = std::max(0.0, movingRadius -
        (startClearance <= 0.0 ? startDistance : movingRadius));
    if (!center.isFinite() || !point.isFinite() || !std::isfinite(time) ||
        !std::isfinite(penetration)) {
        throw std::overflow_error("swept sphere-plane contact geometry overflowed");
    }
    return SweptSphereHit{time, ContactGeometry{plane.normal, point, penetration}};
}

std::optional<SweptSphereHit> sweepAcceleratedSphereAgainstPlane(
    const Vec3& startCenter,
    const Vec3& initialVelocity,
    const Vec3& acceleration,
    double durationSeconds,
    double movingRadius,
    const PlaneCollider& plane
) {
    if (!startCenter.isFinite() || !initialVelocity.isFinite() ||
        !acceleration.isFinite() || !std::isfinite(durationSeconds) ||
        durationSeconds < 0.0 || !std::isfinite(movingRadius) ||
        movingRadius <= 0.0 || !plane.normal.isFinite() ||
        !std::isfinite(plane.offset)) {
        throw std::invalid_argument("accelerated sphere-plane inputs must be finite with non-negative duration and positive radius");
    }
    const double normalLength = plane.normal.length();
    if (!std::isfinite(normalLength) || std::abs(normalLength - 1.0) > 1e-6) {
        throw std::invalid_argument("plane normal must be unit length");
    }

    const long double nx = plane.normal.x;
    const long double ny = plane.normal.y;
    const long double nz = plane.normal.z;
    const long double signedDistance =
        nx * startCenter.x + ny * startCenter.y + nz * startCenter.z - plane.offset;
    const long double clearance = signedDistance - movingRadius;
    if (!std::isfinite(clearance)) {
        throw std::overflow_error("accelerated sphere-plane initial clearance overflowed");
    }
    const long double initialNormalVelocity =
        nx * initialVelocity.x + ny * initialVelocity.y + nz * initialVelocity.z;
    if (!std::isfinite(initialNormalVelocity)) {
        throw std::overflow_error("accelerated sphere-plane normal velocity overflowed");
    }
    if (clearance < 0.0L ||
        (clearance == 0.0L && initialNormalVelocity <= 0.0L)) {
        const double penetration = static_cast<double>(-clearance);
        return SweptSphereHit{0.0, ContactGeometry{
            plane.normal,
            addScaled(startCenter, plane.normal, -movingRadius),
            penetration
        }};
    }
    if (durationSeconds == 0.0) {
        return std::nullopt;
    }

    const long double b = nx * initialVelocity.x +
                          ny * initialVelocity.y +
                          nz * initialVelocity.z;
    const long double a = 0.5L * (nx * acceleration.x +
                                  ny * acceleration.y +
                                  nz * acceleration.z);
    const long double c = clearance;
    long double hitTime = std::numeric_limits<long double>::infinity();

    if (!std::isfinite(a) || !std::isfinite(b) || !std::isfinite(c)) {
        throw std::overflow_error("accelerated sphere-plane trajectory coefficients overflowed");
    }
    if (a == 0.0L) {
        if (b < 0.0L) {
            hitTime = -c / b;
        }
    } else {
        // Scale the discriminant by sqrt(|a*c|) and |b/2| rather than
        // max(|a|,|b|,|c|). The latter can underflow a small normalized c
        // to zero when a and c have very different exponents, corrupting TOI.
        const long double halfB = 0.5L * b;
        int aExponent = 0;
        int cExponent = 0;
        const long double aMantissa = std::frexp(std::abs(a), &aExponent);
        const long double cMantissa = std::frexp(c, &cExponent);
        long double productMantissa = aMantissa * cMantissa;
        int productExponent = aExponent + cExponent;
        if ((productExponent % 2) != 0) {
            productMantissa *= 2.0L;
            --productExponent;
        }
        // Build sqrt(|a*c|) with an even power-of-two exponent. This avoids
        // overflow/underflow and preserves exact power-of-two tangencies;
        // multiplying two separately rounded square roots can invent a
        // tiny negative discriminant for an exact double root.
        const long double productScale =
            std::ldexp(std::sqrt(productMantissa), productExponent / 2);
        const long double coefficientScale =
            std::max(std::abs(halfB), productScale);
        const long double normalizedHalfB = halfB / coefficientScale;
        const long double normalizedProduct = productScale / coefficientScale;
        const long double discriminant =
            normalizedHalfB * normalizedHalfB -
            std::copysign(normalizedProduct * normalizedProduct, a);
        if (discriminant >= 0.0L) {
            const long double root = std::sqrt(discriminant);
            const long double q = -coefficientScale *
                (normalizedHalfB + std::copysign(root, normalizedHalfB));
            long double first = std::numeric_limits<long double>::infinity();
            long double second = std::numeric_limits<long double>::infinity();
            if (q != 0.0L) {
                first = q / a;
                second = c / q;
            } else {
                first = -halfB / a;
            }
            const bool separatingFromInitialTouch = clearance == 0.0L &&
                                                     initialNormalVelocity > 0.0L;
            if ((separatingFromInitialTouch ? first > 0.0L : first >= 0.0L)) {
                hitTime = first;
            }
            if ((separatingFromInitialTouch ? second > 0.0L : second >= 0.0L) &&
                second < hitTime) {
                hitTime = second;
            }
        }
    }

    if (!std::isfinite(hitTime) ||
        hitTime > static_cast<long double>(durationSeconds)) {
        return std::nullopt;
    }

    const long double t = hitTime;
    const long double halfT2 = 0.5L * t * t;
    const Vec3 center{
        static_cast<double>(static_cast<long double>(startCenter.x) +
            static_cast<long double>(initialVelocity.x) * t +
            static_cast<long double>(acceleration.x) * halfT2),
        static_cast<double>(static_cast<long double>(startCenter.y) +
            static_cast<long double>(initialVelocity.y) * t +
            static_cast<long double>(acceleration.y) * halfT2),
        static_cast<double>(static_cast<long double>(startCenter.z) +
            static_cast<long double>(initialVelocity.z) * t +
            static_cast<long double>(acceleration.z) * halfT2)
    };
    // Reconstruct the contact point on the plane itself. At extreme
    // coefficient ratios, t*t can underflow on MSVC (where long double is
    // double), leaving the rounded center slightly off the contact shell.
    // Projecting the computed center onto the plane preserves its tangential
    // coordinates while enforcing the plane constraint.
    const long double contactSignedDistance =
        nx * center.x + ny * center.y + nz * center.z - plane.offset;
    const Vec3 point{
        static_cast<double>(static_cast<long double>(center.x) -
                            nx * contactSignedDistance),
        static_cast<double>(static_cast<long double>(center.y) -
                            ny * contactSignedDistance),
        static_cast<double>(static_cast<long double>(center.z) -
                            nz * contactSignedDistance)
    };
    const double fraction = static_cast<double>(t / durationSeconds);
    if (!center.isFinite() || !point.isFinite() || !std::isfinite(fraction)) {
        throw std::overflow_error("accelerated sphere-plane contact geometry overflowed");
    }
    return SweptSphereHit{fraction, ContactGeometry{plane.normal, point, 0.0}};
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

    const long double rawMx = static_cast<long double>(startCenter.x) - target.center.x;
    const long double rawMy = static_cast<long double>(startCenter.y) - target.center.y;
    const long double rawMz = static_cast<long double>(startCenter.z) - target.center.z;
    const long double rawDx = static_cast<long double>(endCenter.x) - startCenter.x;
    const long double rawDy = static_cast<long double>(endCenter.y) - startCenter.y;
    const long double rawDz = static_cast<long double>(endCenter.z) - startCenter.z;
    const long double rawRadius =
        static_cast<long double>(movingRadius) + target.radius;

    long double geometryScale = 1.0L;
    long double mx = 0.0L, my = 0.0L, mz = 0.0L;
    long double dx = 0.0L, dy = 0.0L, dz = 0.0L;
    long double radius = 0.0L;

    const bool rawGeometryFinite =
        std::isfinite(rawMx) && std::isfinite(rawMy) && std::isfinite(rawMz) &&
        std::isfinite(rawDx) && std::isfinite(rawDy) && std::isfinite(rawDz) &&
        std::isfinite(rawRadius);

    if (rawGeometryFinite) {
        // Preserve subtraction precision where possible, then normalize all
        // relative geometry before forming quadratic products.
        geometryScale = std::max({
            std::abs(rawMx), std::abs(rawMy), std::abs(rawMz),
            std::abs(rawDx), std::abs(rawDy), std::abs(rawDz), rawRadius
        });
        mx = rawMx / geometryScale;
        my = rawMy / geometryScale;
        mz = rawMz / geometryScale;
        dx = rawDx / geometryScale;
        dy = rawDy / geometryScale;
        dz = rawDz / geometryScale;
        radius = rawRadius / geometryScale;
    } else {
        // On implementations where long double has double's exponent range,
        // opposite-sign finite coordinates can overflow during subtraction.
        // Normalize the original coordinates first in that exceptional path.
        geometryScale = std::max({
            std::abs(static_cast<long double>(startCenter.x)),
            std::abs(static_cast<long double>(startCenter.y)),
            std::abs(static_cast<long double>(startCenter.z)),
            std::abs(static_cast<long double>(endCenter.x)),
            std::abs(static_cast<long double>(endCenter.y)),
            std::abs(static_cast<long double>(endCenter.z)),
            std::abs(static_cast<long double>(target.center.x)),
            std::abs(static_cast<long double>(target.center.y)),
            std::abs(static_cast<long double>(target.center.z)),
            static_cast<long double>(movingRadius),
            static_cast<long double>(target.radius)
        });
        const long double sx = static_cast<long double>(startCenter.x) / geometryScale;
        const long double sy = static_cast<long double>(startCenter.y) / geometryScale;
        const long double sz = static_cast<long double>(startCenter.z) / geometryScale;
        const long double ex = static_cast<long double>(endCenter.x) / geometryScale;
        const long double ey = static_cast<long double>(endCenter.y) / geometryScale;
        const long double ez = static_cast<long double>(endCenter.z) / geometryScale;
        const long double tx = static_cast<long double>(target.center.x) / geometryScale;
        const long double ty = static_cast<long double>(target.center.y) / geometryScale;
        const long double tz = static_cast<long double>(target.center.z) / geometryScale;

        mx = std::isfinite(rawMx) ? rawMx / geometryScale : sx - tx;
        my = std::isfinite(rawMy) ? rawMy / geometryScale : sy - ty;
        mz = std::isfinite(rawMz) ? rawMz / geometryScale : sz - tz;
        dx = std::isfinite(rawDx) ? rawDx / geometryScale : ex - sx;
        dy = std::isfinite(rawDy) ? rawDy / geometryScale : ey - sy;
        dz = std::isfinite(rawDz) ? rawDz / geometryScale : ez - sz;
        radius = static_cast<long double>(movingRadius) / geometryScale +
                 static_cast<long double>(target.radius) / geometryScale;
    }

    // All coefficients are now formed from dimensionless values bounded near
    // unity, avoiding squared-distance and discriminant overflow on MSVC too.
    const long double c = mx * mx + my * my + mz * mz - radius * radius;
    long double time = 0.0L;

    if (c > 0.0L) {
        const long double a = dx * dx + dy * dy + dz * dz;
        if (a == 0.0L) {
            return std::nullopt;
        }

        const long double b = 2.0L * (mx * dx + my * dy + mz * dz);
        const long double discriminant = b * b - 4.0L * a * c;
        if (!std::isfinite(discriminant) || discriminant < 0.0L) {
            return std::nullopt;
        }

        const long double root = std::sqrt(discriminant);
        const long double q = -0.5L * (b + std::copysign(root, b));
        long double firstTime = std::numeric_limits<long double>::infinity();
        long double secondTime = std::numeric_limits<long double>::infinity();
        if (q != 0.0L) {
            firstTime = q / a;
            secondTime = c / q;
        } else {
            firstTime = -b / (2.0L * a);
        }

        const bool firstValid = firstTime >= 0.0L && firstTime <= 1.0L;
        const bool secondValid = secondTime >= 0.0L && secondTime <= 1.0L;
        if (!firstValid && !secondValid) {
            return std::nullopt;
        }
        time = firstValid && secondValid
            ? std::min(firstTime, secondTime)
            : (firstValid ? firstTime : secondTime);
    }

    const long double nx = mx + dx * time;
    const long double ny = my + dy * time;
    const long double nz = mz + dz * time;
    const long double distance = std::hypot(nx, ny, nz);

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
    const long double penetrationWide = c <= 0.0L
        ? std::max(0.0L, radius - distance) * geometryScale
        : 0.0L;
    const double penetration = static_cast<double>(penetrationWide);
    const double timeFraction = static_cast<double>(time);
    if (!normal.isFinite() || !point.isFinite() ||
        !std::isfinite(penetration) || !std::isfinite(timeFraction)) {
        throw std::overflow_error("swept sphere contact geometry overflowed");
    }

    return SweptSphereHit{
        timeFraction,
        ContactGeometry{normal, point, penetration}
    };
}


std::optional<SweptSphereHit> sweepSphereAgainstCapsule(
    const Vec3& startCenter,
    const Vec3& endCenter,
    double movingRadius,
    const CapsuleCollider& target
) {
    if (!startCenter.isFinite() || !endCenter.isFinite() ||
        !std::isfinite(movingRadius) || movingRadius <= 0.0) {
        throw std::invalid_argument("swept sphere centers must be finite and radius must be finite and positive");
    }
    validateCapsule(target);

    const SphereCollider initialSphere{startCenter, movingRadius};
    try {
        if (const auto initial = querySphereCapsuleContact(initialSphere, target)) {
            return SweptSphereHit{0.0, *initial};
        }
    } catch (const std::overflow_error&) {
        // Continue with the scale-normalized sweep below. Its fallback frame
        // can represent finite endpoint differences that overflow in Vec3.
    }

    std::optional<SweptSphereHit> earliest;
    const auto consider = [&earliest](const std::optional<SweptSphereHit>& candidate) {
        if (candidate && (!earliest || candidate->timeFraction < earliest->timeFraction)) {
            earliest = candidate;
        }
    };

    // The two endpoint spheres provide the capsule's hemispherical end caps.
    consider(sweepSphereAgainstSphere(
        startCenter, endCenter, movingRadius,
        SphereCollider{target.segmentStart, target.radius}
    ));
    consider(sweepSphereAgainstSphere(
        startCenter, endCenter, movingRadius,
        SphereCollider{target.segmentEnd, target.radius}
    ));

    // Work in a dimensionless relative frame. This keeps the cylinder
    // quadratic bounded even on platforms where long double == double.
    const long double rawSx = static_cast<long double>(target.segmentEnd.x) - target.segmentStart.x;
    const long double rawSy = static_cast<long double>(target.segmentEnd.y) - target.segmentStart.y;
    const long double rawSz = static_cast<long double>(target.segmentEnd.z) - target.segmentStart.z;
    // Use the segment midpoint as the axial origin. Subtracting an extreme
    // endpoint from a nearby moving center can erase small radial offsets.
    const Vec3 segmentMidpoint{
        std::lerp(target.segmentStart.x, target.segmentEnd.x, 0.5),
        std::lerp(target.segmentStart.y, target.segmentEnd.y, 0.5),
        std::lerp(target.segmentStart.z, target.segmentEnd.z, 0.5)
    };
    const long double rawWx = static_cast<long double>(startCenter.x) - segmentMidpoint.x;
    const long double rawWy = static_cast<long double>(startCenter.y) - segmentMidpoint.y;
    const long double rawWz = static_cast<long double>(startCenter.z) - segmentMidpoint.z;
    const long double rawDx = static_cast<long double>(endCenter.x) - startCenter.x;
    const long double rawDy = static_cast<long double>(endCenter.y) - startCenter.y;
    const long double rawDz = static_cast<long double>(endCenter.z) - startCenter.z;
    const long double rawRadius = static_cast<long double>(movingRadius) + target.radius;

    long double geometryScale = 1.0L;
    long double sx = 0.0L, sy = 0.0L, sz = 0.0L;
    long double wx = 0.0L, wy = 0.0L, wz = 0.0L;
    long double dx = 0.0L, dy = 0.0L, dz = 0.0L;
    long double radius = 0.0L;

    const bool relativeFinite =
        std::isfinite(rawSx) && std::isfinite(rawSy) && std::isfinite(rawSz) &&
        std::isfinite(rawWx) && std::isfinite(rawWy) && std::isfinite(rawWz) &&
        std::isfinite(rawDx) && std::isfinite(rawDy) && std::isfinite(rawDz) &&
        std::isfinite(rawRadius);

    if (relativeFinite) {
        geometryScale = std::max({
            std::abs(rawSx), std::abs(rawSy), std::abs(rawSz),
            std::abs(rawWx), std::abs(rawWy), std::abs(rawWz),
            std::abs(rawDx), std::abs(rawDy), std::abs(rawDz), rawRadius
        });
        sx = rawSx / geometryScale;
        sy = rawSy / geometryScale;
        sz = rawSz / geometryScale;
        wx = rawWx / geometryScale;
        wy = rawWy / geometryScale;
        wz = rawWz / geometryScale;
        dx = rawDx / geometryScale;
        dy = rawDy / geometryScale;
        dz = rawDz / geometryScale;
        radius = rawRadius / geometryScale;
    } else {
        // Avoid overflowing relative subtraction when long double has no
        // wider exponent range than double.
        geometryScale = std::max({
            std::abs(static_cast<long double>(target.segmentStart.x)),
            std::abs(static_cast<long double>(target.segmentStart.y)),
            std::abs(static_cast<long double>(target.segmentStart.z)),
            std::abs(static_cast<long double>(target.segmentEnd.x)),
            std::abs(static_cast<long double>(target.segmentEnd.y)),
            std::abs(static_cast<long double>(target.segmentEnd.z)),
            std::abs(static_cast<long double>(startCenter.x)),
            std::abs(static_cast<long double>(startCenter.y)),
            std::abs(static_cast<long double>(startCenter.z)),
            std::abs(static_cast<long double>(endCenter.x)),
            std::abs(static_cast<long double>(endCenter.y)),
            std::abs(static_cast<long double>(endCenter.z)),
            static_cast<long double>(movingRadius),
            static_cast<long double>(target.radius)
        });
        const long double asx = static_cast<long double>(target.segmentStart.x) / geometryScale;
        const long double asy = static_cast<long double>(target.segmentStart.y) / geometryScale;
        const long double asz = static_cast<long double>(target.segmentStart.z) / geometryScale;
        const long double msx = static_cast<long double>(segmentMidpoint.x) / geometryScale;
        const long double msy = static_cast<long double>(segmentMidpoint.y) / geometryScale;
        const long double msz = static_cast<long double>(segmentMidpoint.z) / geometryScale;
        const long double bsx = static_cast<long double>(target.segmentEnd.x) / geometryScale;
        const long double bsy = static_cast<long double>(target.segmentEnd.y) / geometryScale;
        const long double bsz = static_cast<long double>(target.segmentEnd.z) / geometryScale;
        const long double psx = static_cast<long double>(startCenter.x) / geometryScale;
        const long double psy = static_cast<long double>(startCenter.y) / geometryScale;
        const long double psz = static_cast<long double>(startCenter.z) / geometryScale;
        const long double pex = static_cast<long double>(endCenter.x) / geometryScale;
        const long double pey = static_cast<long double>(endCenter.y) / geometryScale;
        const long double pez = static_cast<long double>(endCenter.z) / geometryScale;
        sx = std::isfinite(rawSx) ? rawSx / geometryScale : bsx - asx;
        sy = std::isfinite(rawSy) ? rawSy / geometryScale : bsy - asy;
        sz = std::isfinite(rawSz) ? rawSz / geometryScale : bsz - asz;
        wx = std::isfinite(rawWx) ? rawWx / geometryScale : psx - msx;
        wy = std::isfinite(rawWy) ? rawWy / geometryScale : psy - msy;
        wz = std::isfinite(rawWz) ? rawWz / geometryScale : psz - msz;
        dx = std::isfinite(rawDx) ? rawDx / geometryScale : pex - psx;
        dy = std::isfinite(rawDy) ? rawDy / geometryScale : pey - psy;
        dz = std::isfinite(rawDz) ? rawDz / geometryScale : pez - psz;
        radius = static_cast<long double>(movingRadius) / geometryScale +
                 static_cast<long double>(target.radius) / geometryScale;
    }

    const long double segmentLength = std::hypot(sx, sy, sz);
    if (segmentLength > 0.0L) {
        const long double ux = sx / segmentLength;
        const long double uy = sy / segmentLength;
        const long double uz = sz / segmentLength;

        const long double wAxis = wx * ux + wy * uy + wz * uz;
        const long double dAxis = dx * ux + dy * uy + dz * uz;
        long double wpx = wx - wAxis * ux;
        long double wpy = wy - wAxis * uy;
        long double wpz = wz - wAxis * uz;
        long double dpx = dx - dAxis * ux;
        long double dpy = dy - dAxis * uy;
        long double dpz = dz - dAxis * uz;
        long double radialRadius = radius;
        long double radialGeometryScale = geometryScale;

        // Keep the axial frame for segment bounds, but normalize the cylinder
        // quadratic independently when raw relative radial geometry is finite.
        // This prevents an extreme segment length from underflowing otherwise
        // representable radial motion and collision radii on MSVC.
        const bool rawRadialInputsFinite =
            std::isfinite(rawWx) && std::isfinite(rawWy) && std::isfinite(rawWz) &&
            std::isfinite(rawDx) && std::isfinite(rawDy) && std::isfinite(rawDz) &&
            std::isfinite(rawRadius);
        if (rawRadialInputsFinite) {
            const long double rawWAxis =
                std::fma(rawWx, ux, std::fma(rawWy, uy, rawWz * uz));
            const long double rawDAxis =
                std::fma(rawDx, ux, std::fma(rawDy, uy, rawDz * uz));
            const long double rawWpx = std::fma(-rawWAxis, ux, rawWx);
            const long double rawWpy = std::fma(-rawWAxis, uy, rawWy);
            const long double rawWpz = std::fma(-rawWAxis, uz, rawWz);
            const long double rawDpx = std::fma(-rawDAxis, ux, rawDx);
            const long double rawDpy = std::fma(-rawDAxis, uy, rawDy);
            const long double rawDpz = std::fma(-rawDAxis, uz, rawDz);
            const long double radialScale = std::max({
                std::abs(rawWpx), std::abs(rawWpy), std::abs(rawWpz),
                std::abs(rawDpx), std::abs(rawDpy), std::abs(rawDpz),
                rawRadius
            });
            if (std::isfinite(radialScale) && radialScale > 0.0L) {
                radialGeometryScale = radialScale;
                wpx = rawWpx / radialScale;
                wpy = rawWpy / radialScale;
                wpz = rawWpz / radialScale;
                dpx = rawDpx / radialScale;
                dpy = rawDpy / radialScale;
                dpz = rawDpz / radialScale;
                radialRadius = rawRadius / radialScale;
            }
        }

        const long double qa = dpx * dpx + dpy * dpy + dpz * dpz;
        const long double qb = 2.0L * (wpx * dpx + wpy * dpy + wpz * dpz);
        const long double qc = wpx * wpx + wpy * wpy + wpz * wpz -
                              radialRadius * radialRadius;

        // The closest-point query above can overflow while subtracting
        // opposite-extreme segment endpoints. Preserve its t=0 overlap
        // contract in the normalized cylinder frame before solving roots.
        if (qc <= 0.0L &&
            wAxis >= -segmentLength * 0.5L &&
            wAxis <= segmentLength * 0.5L) {
            const long double radialLength = std::hypot(wpx, wpy, wpz);
            long double nx = 0.0L, ny = 0.0L, nz = 0.0L;
            if (radialLength > 0.0L) {
                nx = wpx / radialLength;
                ny = wpy / radialLength;
                nz = wpz / radialLength;
            } else {
                // The center lies on the capsule axis, so choose a stable
                // deterministic perpendicular rather than an axial normal.
                if (std::abs(ux) <= std::abs(uy) &&
                    std::abs(ux) <= std::abs(uz)) {
                    ny = uz;
                    nz = -uy;
                } else if (std::abs(uy) <= std::abs(uz)) {
                    nx = -uz;
                    nz = ux;
                } else {
                    nx = uy;
                    ny = -ux;
                }
                const long double normalLength = std::hypot(nx, ny, nz);
                nx /= normalLength;
                ny /= normalLength;
                nz /= normalLength;
            }

            const Vec3 normal{
                static_cast<double>(nx),
                static_cast<double>(ny),
                static_cast<double>(nz)
            };
            const long double axisFraction = wAxis / segmentLength + 0.5L;
            const Vec3 axisPoint{
                std::lerp(target.segmentStart.x, target.segmentEnd.x,
                          static_cast<double>(axisFraction)),
                std::lerp(target.segmentStart.y, target.segmentEnd.y,
                          static_cast<double>(axisFraction)),
                std::lerp(target.segmentStart.z, target.segmentEnd.z,
                          static_cast<double>(axisFraction))
            };
            const Vec3 point = addScaled(axisPoint, normal, target.radius);
            const double penetration = static_cast<double>(
                std::max(0.0L, radialRadius - radialLength) * radialGeometryScale
            );
            if (!normal.isFinite() || !axisPoint.isFinite() ||
                !point.isFinite() || !std::isfinite(penetration)) {
                throw std::overflow_error("initial swept sphere-capsule contact geometry overflowed");
            }
            return SweptSphereHit{
                0.0,
                ContactGeometry{normal, point, penetration}
            };
        }

        if (qa > 0.0L) {
            const long double discriminant = qb * qb - 4.0L * qa * qc;
            if (std::isfinite(discriminant) && discriminant >= 0.0L) {
                const long double root = std::sqrt(discriminant);
                const long double q = -0.5L * (qb + std::copysign(root, qb));
                const long double roots[2] = {
                    q != 0.0L ? q / qa : -qb / (2.0L * qa),
                    q != 0.0L ? qc / q : -qb / (2.0L * qa)
                };
                for (const long double time : roots) {
                    if (time < 0.0L || time > 1.0L ||
                        (earliest && time >= earliest->timeFraction)) {
                        continue;
                    }
                    const long double axisPosition = wAxis + dAxis * time;
                    if (axisPosition < -segmentLength * 0.5L ||
                        axisPosition > segmentLength * 0.5L) {
                        continue;
                    }

                    const long double rx = wpx + dpx * time;
                    const long double ry = wpy + dpy * time;
                    const long double rz = wpz + dpz * time;
                    const long double radialLength = std::hypot(rx, ry, rz);
                    if (radialLength == 0.0L) {
                        continue;
                    }
                    const Vec3 normal{
                        static_cast<double>(rx / radialLength),
                        static_cast<double>(ry / radialLength),
                        static_cast<double>(rz / radialLength)
                    };
                    const long double axisFraction = axisPosition / segmentLength + 0.5L;
                    const Vec3 axisPoint{
                        std::lerp(target.segmentStart.x, target.segmentEnd.x,
                                  static_cast<double>(axisFraction)),
                        std::lerp(target.segmentStart.y, target.segmentEnd.y,
                                  static_cast<double>(axisFraction)),
                        std::lerp(target.segmentStart.z, target.segmentEnd.z,
                                  static_cast<double>(axisFraction))
                    };
                    const Vec3 point = addScaled(axisPoint, normal, target.radius);
                    if (!normal.isFinite() || !axisPoint.isFinite() || !point.isFinite()) {
                        throw std::overflow_error("swept sphere-capsule contact geometry overflowed");
                    }
                    earliest = SweptSphereHit{
                        static_cast<double>(time),
                        ContactGeometry{normal, point, 0.0}
                    };
                }
            }
        }
    }

    return earliest;
}

std::optional<SweptSphereHit> sweepSphereAgainstTranslatingCapsule(
    const Vec3& startCenter,
    const Vec3& endCenter,
    double movingRadius,
    const CapsuleCollider& startCapsule,
    const Vec3& footDisplacement
) {
    if (!footDisplacement.isFinite()) {
        throw std::invalid_argument("capsule displacement must be finite");
    }

    // Relative motion converts a linearly translating capsule into a stationary
    // capsule and a sphere moving by ball displacement minus foot displacement.
    const Vec3 relativeEnd = subtract(endCenter, footDisplacement);
    if (!relativeEnd.isFinite()) {
        throw std::overflow_error("relative swept sphere endpoint overflowed");
    }

    auto hit = sweepSphereAgainstCapsule(
        startCenter,
        relativeEnd,
        movingRadius,
        startCapsule
    );
    if (!hit) {
        return std::nullopt;
    }

    hit->contact.point = addScaled(
        hit->contact.point,
        footDisplacement,
        hit->timeFraction
    );
    if (!hit->contact.point.isFinite()) {
        throw std::overflow_error("translating capsule contact point overflowed");
    }
    return hit;
}

}  // namespace footballsim