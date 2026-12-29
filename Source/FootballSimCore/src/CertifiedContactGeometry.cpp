#include "FootballSimCore/CertifiedContactGeometry.h"

#include <algorithm>
#include <cmath>
#include <limits>

namespace footballsim {
namespace {
using numeric::Interval;

[[nodiscard]] Interval point(double value) noexcept {
    return Interval::point(value);
}

[[nodiscard]] bool validTolerances(
    const CertifiedContactGeometryTolerances& value
) noexcept {
    return std::isfinite(value.pointDeviation) && value.pointDeviation > 0.0 &&
           std::isfinite(value.normalDeviation) && value.normalDeviation > 0.0 &&
           std::isfinite(value.maximumSignedSeparation) && value.maximumSignedSeparation > 0.0 &&
           std::isfinite(value.minimumSeparation) && value.minimumSeparation > 0.0;
}

[[nodiscard]] double intervalRadius(const Interval& value, double center) noexcept {
    if (!value.isValid() || !std::isfinite(center)) {
        return std::numeric_limits<double>::infinity();
    }
    const Interval delta = value - point(center);
    if (!delta.isValid()) return std::numeric_limits<double>::infinity();
    const double radius = std::max(std::abs(delta.lower()), std::abs(delta.upper()));
    if (!std::isfinite(radius)) return std::numeric_limits<double>::infinity();
    const double upper = std::nextafter(
        radius, std::numeric_limits<double>::infinity());
    return std::isfinite(upper) ? upper : std::numeric_limits<double>::infinity();
}

[[nodiscard]] double vectorDeviationUpperBound(
    const std::array<Interval, 3>& values,
    const Vec3& representative
) noexcept {
    const double rx = intervalRadius(values[0], representative.x);
    const double ry = intervalRadius(values[1], representative.y);
    const double rz = intervalRadius(values[2], representative.z);
    if (!std::isfinite(rx) || !std::isfinite(ry) || !std::isfinite(rz)) {
        return std::numeric_limits<double>::infinity();
    }
    const Interval squared = square(point(rx)) + square(point(ry)) +
                             square(point(rz));
    if (!squared.isValid() || squared.upper() < 0.0) {
        return std::numeric_limits<double>::infinity();
    }
    const Interval nonnegativeSquared = squared.lower() < 0.0
        ? Interval::bounds(0.0, squared.upper()) : squared;
    const Interval bound = sqrt(nonnegativeSquared);
    return bound.isValid() ? bound.upper()
                           : std::numeric_limits<double>::infinity();
}

[[nodiscard]] Vec3 intervalMidpoint(
    const std::array<Interval, 3>& values
) noexcept {
    return {values[0].midpoint(), values[1].midpoint(), values[2].midpoint()};
}

[[nodiscard]] bool validVectorIntervals(
    const std::array<Interval, 3>& values
) noexcept {
    return values[0].isValid() && values[1].isValid() && values[2].isValid();
}

[[nodiscard]] CertifiedContactGeometryEnclosure invalidInput() noexcept {
    CertifiedContactGeometryEnclosure result{};
    result.status = CertifiedGeometryStatus::InvalidInput;
    return result;
}

[[nodiscard]] CertifiedContactGeometryEnclosure uncertain() noexcept {
    return {};
}
}  // namespace

CertifiedContactGeometryEnclosure encloseSphereCapsuleContactGeometry(
    const Vec3& sphereStartCenter,
    const Vec3& sphereInitialVelocity,
    const Vec3& sphereAcceleration,
    double durationSeconds,
    double sphereRadius,
    const CapsuleCollider& capsuleAtStart,
    const Vec3& capsuleVelocity,
    const Interval& eventTimeFraction,
    const CertifiedContactGeometryTolerances& tolerances,
    const Vec3& capsuleAcceleration
) noexcept {
    if (!sphereStartCenter.isFinite() || !sphereInitialVelocity.isFinite() ||
        !sphereAcceleration.isFinite() || !capsuleAtStart.segmentStart.isFinite() ||
        !capsuleAtStart.segmentEnd.isFinite() || !capsuleVelocity.isFinite() ||
        !capsuleAcceleration.isFinite() ||
        !std::isfinite(durationSeconds) || durationSeconds < 0.0 ||
        !std::isfinite(sphereRadius) || sphereRadius <= 0.0 ||
        !std::isfinite(capsuleAtStart.radius) || capsuleAtStart.radius <= 0.0 ||
        !eventTimeFraction.isValid() || eventTimeFraction.lower() < 0.0 ||
        eventTimeFraction.upper() > 1.0 || !validTolerances(tolerances)) {
        return invalidInput();
    }
    if (!Interval::environmentSupported()) return uncertain();

    const Interval time = eventTimeFraction * point(durationSeconds);
    if (!time.isValid()) return uncertain();

    const auto movingCoordinate = [&](double position, double velocity,
                                      double acceleration) noexcept {
        const Interval t2 = time * time;
        return point(position) + point(velocity) * time +
               point(0.5) * point(acceleration) * t2;
    };
    const auto targetCoordinate = [&](double position, double velocity,
                                       double acceleration) noexcept {
        return point(position) + point(velocity) * time +
               point(0.5) * point(acceleration) * time * time;
    };

    const std::array<Interval, 3> ball{
        movingCoordinate(sphereStartCenter.x, sphereInitialVelocity.x, sphereAcceleration.x),
        movingCoordinate(sphereStartCenter.y, sphereInitialVelocity.y, sphereAcceleration.y),
        movingCoordinate(sphereStartCenter.z, sphereInitialVelocity.z, sphereAcceleration.z)};
    const std::array<Interval, 3> target{
        targetCoordinate(capsuleAtStart.segmentStart.x, capsuleVelocity.x,
                         capsuleAcceleration.x),
        targetCoordinate(capsuleAtStart.segmentStart.y, capsuleVelocity.y,
                         capsuleAcceleration.y),
        targetCoordinate(capsuleAtStart.segmentStart.z, capsuleVelocity.z,
                         capsuleAcceleration.z)};
    if (!validVectorIntervals(ball) || !validVectorIntervals(target)) return uncertain();

    const std::array<Interval, 3> relative{
        ball[0] - target[0], ball[1] - target[1], ball[2] - target[2]};
    if (!validVectorIntervals(relative)) return uncertain();

    const Interval dx = point(capsuleAtStart.segmentEnd.x) -
                        point(capsuleAtStart.segmentStart.x);
    const Interval dy = point(capsuleAtStart.segmentEnd.y) -
                        point(capsuleAtStart.segmentStart.y);
    const Interval dz = point(capsuleAtStart.segmentEnd.z) -
                        point(capsuleAtStart.segmentStart.z);
    const Interval segmentSquared = square(dx) +
                                    square(dy) +
                                    square(dz);
    if (!segmentSquared.isValid()) return uncertain();

    const bool degenerate =
        capsuleAtStart.segmentStart.x == capsuleAtStart.segmentEnd.x &&
        capsuleAtStart.segmentStart.y == capsuleAtStart.segmentEnd.y &&
        capsuleAtStart.segmentStart.z == capsuleAtStart.segmentEnd.z;

    Interval projection = point(0.0);
    if (!degenerate) {
        if (segmentSquared.lower() <= 0.0) return uncertain();
        const Interval numerator = relative[0] * dx +
                                   relative[1] * dy +
                                   relative[2] * dz;
        const Interval rawProjection = numerator / segmentSquared;
        if (!rawProjection.isValid()) return uncertain();
        if (rawProjection.upper() < 0.0) {
            projection = point(0.0);
        } else if (rawProjection.lower() > 1.0) {
            projection = point(1.0);
        } else {
            projection = Interval::bounds(
                std::max(0.0, rawProjection.lower()),
                std::min(1.0, rawProjection.upper()));
        }
    }
    if (!projection.isValid()) return uncertain();

    const std::array<Interval, 3> centerline{
        target[0] + dx * projection,
        target[1] + dy * projection,
        target[2] + dz * projection};
    const std::array<Interval, 3> separation{
        relative[0] - dx * projection,
        relative[1] - dy * projection,
        relative[2] - dz * projection};
    if (!validVectorIntervals(centerline) || !validVectorIntervals(separation)) {
        return uncertain();
    }

    Interval distanceSquared = square(separation[0]) +
                               square(separation[1]) +
                               square(separation[2]);
    if (!distanceSquared.isValid() || distanceSquared.upper() < 0.0) return uncertain();
    // The exact sum of squares is non-negative; outward rounding can make
    // the computed lower endpoint a tiny negative subnormal.
    if (distanceSquared.lower() < 0.0) {
        distanceSquared = Interval::bounds(0.0, distanceSquared.upper());
    }
    const Interval distance = sqrt(distanceSquared);
    if (!distance.isValid() || distance.lower() <= tolerances.minimumSeparation) {
        return uncertain();
    }

    const std::array<Interval, 3> normal{
        separation[0] / distance,
        separation[1] / distance,
        separation[2] / distance};
    if (!validVectorIntervals(normal)) return uncertain();

    const std::array<Interval, 3> contactPoint{
        centerline[0] + normal[0] * point(capsuleAtStart.radius),
        centerline[1] + normal[1] * point(capsuleAtStart.radius),
        centerline[2] + normal[2] * point(capsuleAtStart.radius)};
    if (!validVectorIntervals(contactPoint)) return uncertain();

    const Interval combinedRadius = point(sphereRadius) +
                                    point(capsuleAtStart.radius);
    const Interval signedSeparation = distance - combinedRadius;
    if (!signedSeparation.isValid()) return uncertain();
    const double signedSeparationBound = intervalRadius(signedSeparation, 0.0);
    if (!std::isfinite(signedSeparationBound)) return uncertain();

    const Vec3 pointRepresentative = intervalMidpoint(contactPoint);
    Vec3 normalRepresentative = intervalMidpoint(normal);
    if (!pointRepresentative.isFinite() || !normalRepresentative.isFinite()) {
        return uncertain();
    }
    const long double normalLength = std::sqrt(
        static_cast<long double>(normalRepresentative.x) * normalRepresentative.x +
        static_cast<long double>(normalRepresentative.y) * normalRepresentative.y +
        static_cast<long double>(normalRepresentative.z) * normalRepresentative.z);
    if (!(normalLength > 0.0L) || !std::isfinite(normalLength)) return uncertain();
    normalRepresentative = {
        static_cast<double>(normalRepresentative.x / normalLength),
        static_cast<double>(normalRepresentative.y / normalLength),
        static_cast<double>(normalRepresentative.z / normalLength)};
    if (!normalRepresentative.isFinite()) return uncertain();

    const double pointBound = vectorDeviationUpperBound(contactPoint, pointRepresentative);
    const double normalBound = vectorDeviationUpperBound(normal, normalRepresentative);
    if (!std::isfinite(pointBound) || !std::isfinite(normalBound)) return uncertain();

    CertifiedContactGeometryEnclosure result{};
    result.eventTimeFraction = eventTimeFraction;
    result.point = contactPoint;
    result.normal = normal;
    result.signedSeparation = signedSeparation;
    result.signedSeparationAbsUpperBound = signedSeparationBound;
    result.representativePoint = pointRepresentative;
    result.representativeNormal = normalRepresentative;
    result.pointDeviationUpperBound = pointBound;
    result.normalDeviationUpperBound = normalBound;
    result.status = pointBound <= tolerances.pointDeviation &&
                    normalBound <= tolerances.normalDeviation &&
                    signedSeparationBound <= tolerances.maximumSignedSeparation
        ? CertifiedGeometryStatus::Certified
        : CertifiedGeometryStatus::Uncertain;
    return result;
}

}  // namespace footballsim
