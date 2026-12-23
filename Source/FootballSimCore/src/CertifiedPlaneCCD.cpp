#include "FootballSimCore/Collision.h"

#include "FootballSimCore/IntervalRootIsolation.h"

#include <algorithm>
#include <cmath>
#include <limits>

namespace footballsim {
namespace {

using detail::IntervalPolynomial;
using detail::NumericInterval;

[[nodiscard]] std::optional<NumericInterval> pointInterval(double value) noexcept {
    return detail::makeInterval(static_cast<long double>(value),
                                static_cast<long double>(value));
}

[[nodiscard]] std::optional<NumericInterval> dotInterval(
    const Vec3& a, const Vec3& b) noexcept {
    const auto ax = pointInterval(a.x);
    const auto ay = pointInterval(a.y);
    const auto az = pointInterval(a.z);
    const auto bx = pointInterval(b.x);
    const auto by = pointInterval(b.y);
    const auto bz = pointInterval(b.z);
    if (!ax || !ay || !az || !bx || !by || !bz) return std::nullopt;

    const auto x = detail::intervalMultiply(*ax, *bx);
    const auto y = detail::intervalMultiply(*ay, *by);
    const auto z = detail::intervalMultiply(*az, *bz);
    if (!x || !y || !z) return std::nullopt;
    const auto xy = detail::intervalAdd(*x, *y);
    if (!xy) return std::nullopt;
    return detail::intervalAdd(*xy, *z);
}

[[nodiscard]] CertifiedCCDResult uncertain() noexcept {
    return {CCDQueryStatus::Uncertain, std::nullopt};
}

[[nodiscard]] CertifiedCCDResult invalid() noexcept {
    return {CCDQueryStatus::InvalidInput, std::nullopt};
}

[[nodiscard]] CertifiedCCDResult initialOverlap(
    const Vec3& startCenter, double movingRadius, const PlaneCollider& plane,
    const NumericInterval& clearance) noexcept {
    const double penetration = static_cast<double>(-clearance.lower);
    const long double normalX = plane.normal.x;
    const long double normalY = plane.normal.y;
    const long double normalZ = plane.normal.z;
    const long double normalSquared =
        normalX * normalX + normalY * normalY + normalZ * normalZ;
    const long double signedDistance =
        normalX * startCenter.x + normalY * startCenter.y +
        normalZ * startCenter.z - plane.offset;
    if (!(normalSquared > 0.0L) || !std::isfinite(normalSquared) ||
        !std::isfinite(signedDistance)) return uncertain();
    const long double projectionScale = signedDistance / normalSquared;
    const Vec3 point{
        static_cast<double>(static_cast<long double>(startCenter.x) -
                            normalX * projectionScale),
        static_cast<double>(static_cast<long double>(startCenter.y) -
                            normalY * projectionScale),
        static_cast<double>(static_cast<long double>(startCenter.z) -
                            normalZ * projectionScale)
    };
    if (!std::isfinite(penetration) || !point.isFinite()) return uncertain();
    return {CCDQueryStatus::Hit,
            CertifiedSweptSphereHit{0.0, 0.0,
                ContactGeometry{plane.normal, point, penetration}}};
}

}  // namespace

CertifiedCCDResult queryCertifiedAcceleratedSphereAgainstPlane(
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
        return invalid();
    }
    const double normalLength = plane.normal.length();
    if (!std::isfinite(normalLength) || std::abs(normalLength - 1.0) > 1e-6) {
        return invalid();
    }
    if (!detail::intervalEnvironmentSupported()) return uncertain();

    const auto signedDistance = dotInterval(plane.normal, startCenter);
    const auto offset = pointInterval(plane.offset);
    const auto radius = pointInterval(movingRadius);
    const auto normalVelocity = dotInterval(plane.normal, initialVelocity);
    const auto normalAcceleration = dotInterval(plane.normal, acceleration);
    const auto duration = pointInterval(durationSeconds);
    const auto half = pointInterval(0.5);
    if (!signedDistance || !offset || !radius || !normalVelocity ||
        !normalAcceleration || !duration || !half) {
        return uncertain();
    }

    const auto distanceMinusOffset = detail::intervalSubtract(*signedDistance, *offset);
    if (!distanceMinusOffset) return uncertain();
    const auto clearance = detail::intervalSubtract(*distanceMinusOffset, *radius);
    if (!clearance) return uncertain();

    if (clearance->upper < 0.0L) {
        return initialOverlap(startCenter, movingRadius, plane, *clearance);
    }
    // Initial touching/near-touching is deliberately not guessed. The legacy
    // API retains its existing policy until the typed contact-state contract
    // is extended to prove approach/separation at t=0.
    if (clearance->containsZero()) return uncertain();
    if (durationSeconds == 0.0) {
        return {CCDQueryStatus::NoHit, std::nullopt};
    }

    const auto linear = detail::intervalMultiply(*normalVelocity, *duration);
    const auto durationSquared = detail::intervalMultiply(*duration, *duration);
    if (!linear || !durationSquared) return uncertain();
    const auto accelerationHalf = detail::intervalMultiply(*normalAcceleration, *half);
    if (!accelerationHalf) return uncertain();
    const auto quadratic = detail::intervalMultiply(*accelerationHalf, *durationSquared);
    if (!quadratic) return uncertain();

    const IntervalPolynomial polynomial{{
        *clearance, *linear, *quadratic,
        NumericInterval{0.0L, 0.0L}, NumericInterval{0.0L, 0.0L}
    }};
    const auto root = detail::isolateEarliestPolynomialRoot(
        polynomial, {0.0L, 1.0L});
    if (root.status == detail::RootIsolationStatus::NoRoot) {
        return {CCDQueryStatus::NoHit, std::nullopt};
    }
    if (root.status == detail::RootIsolationStatus::Uncertain) return uncertain();
    if (root.status == detail::RootIsolationStatus::InvalidInput) return invalid();

    const long double fraction =
        root.lower + (root.upper - root.lower) * 0.5L;
    const long double physicalTime = fraction * static_cast<long double>(durationSeconds);
    const long double halfTimeSquared = 0.5L * physicalTime * physicalTime;
    const Vec3 center{
        static_cast<double>(static_cast<long double>(startCenter.x) +
            static_cast<long double>(initialVelocity.x) * physicalTime +
            static_cast<long double>(acceleration.x) * halfTimeSquared),
        static_cast<double>(static_cast<long double>(startCenter.y) +
            static_cast<long double>(initialVelocity.y) * physicalTime +
            static_cast<long double>(acceleration.y) * halfTimeSquared),
        static_cast<double>(static_cast<long double>(startCenter.z) +
            static_cast<long double>(initialVelocity.z) * physicalTime +
            static_cast<long double>(acceleration.z) * halfTimeSquared)
    };
    const Vec3 point{
        center.x - plane.normal.x * movingRadius,
        center.y - plane.normal.y * movingRadius,
        center.z - plane.normal.z * movingRadius
    };
    const double lower = static_cast<double>(root.lower);
    const double upper = static_cast<double>(root.upper);
    if (!center.isFinite() || !point.isFinite() ||
        !std::isfinite(lower) || !std::isfinite(upper) ||
        lower < 0.0 || upper > 1.0 || lower > upper) {
        return uncertain();
    }
    return {CCDQueryStatus::Hit,
            CertifiedSweptSphereHit{lower, upper,
                ContactGeometry{plane.normal, point, 0.0}}};
}

}  // namespace footballsim
