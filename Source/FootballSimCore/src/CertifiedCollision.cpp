#include "FootballSimCore/CertifiedCollision.h"

#include "FootballSimCore/IntervalPolynomial.h"
#include "FootballSimCore/IntervalRootIsolation.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <limits>

namespace footballsim {
namespace {
using numeric::Interval;

[[nodiscard]] CertifiedCcdResult noHit() noexcept {
    return {CcdQueryStatus::NoHit, std::nullopt};
}
[[nodiscard]] CertifiedCcdResult uncertain() noexcept {
    return {CcdQueryStatus::Uncertain, std::nullopt};
}
[[nodiscard]] CertifiedCcdResult invalidInput() noexcept {
    return {CcdQueryStatus::InvalidInput, std::nullopt};
}
[[nodiscard]] bool validQueryParameters(double duration, double radius,
                                        double tolerance, unsigned maxDepth) noexcept {
    return std::isfinite(duration) && duration >= 0.0 &&
           std::isfinite(radius) && radius > 0.0 &&
           std::isfinite(tolerance) && tolerance > 0.0 && tolerance <= 1.0 &&
           maxDepth > 0U;
}
[[nodiscard]] Interval point(double value) noexcept {
    return Interval::point(value);
}
[[nodiscard]] Interval dotInterval(const Vec3& a, const Vec3& b) noexcept {
    return point(a.x) * point(b.x) +
           point(a.y) * point(b.y) +
           point(a.z) * point(b.z);
}

[[nodiscard]] std::optional<ContactGeometry> capsuleContactAt(
    const Vec3& ballCenter, double movingRadius,
    const CapsuleCollider& capsule, const Vec3& capsuleVelocity,
    double timeSeconds, double& penetration
) noexcept {
    const long double t = timeSeconds;
    const long double px = static_cast<long double>(capsule.segmentStart.x) +
                           static_cast<long double>(capsuleVelocity.x) * t;
    const long double py = static_cast<long double>(capsule.segmentStart.y) +
                           static_cast<long double>(capsuleVelocity.y) * t;
    const long double pz = static_cast<long double>(capsule.segmentStart.z) +
                           static_cast<long double>(capsuleVelocity.z) * t;
    const long double dx = static_cast<long double>(capsule.segmentEnd.x) -
                           capsule.segmentStart.x;
    const long double dy = static_cast<long double>(capsule.segmentEnd.y) -
                           capsule.segmentStart.y;
    const long double dz = static_cast<long double>(capsule.segmentEnd.z) -
                           capsule.segmentStart.z;
    const long double qx = static_cast<long double>(ballCenter.x) - px;
    const long double qy = static_cast<long double>(ballCenter.y) - py;
    const long double qz = static_cast<long double>(ballCenter.z) - pz;
    const long double segment2 = dx * dx + dy * dy + dz * dz;
    const long double projection = segment2 > 0.0L
        ? std::clamp((qx * dx + qy * dy + qz * dz) / segment2, 0.0L, 1.0L)
        : 0.0L;
    const long double cx = px + dx * projection;
    const long double cy = py + dy * projection;
    const long double cz = pz + dz * projection;
    const long double nx = static_cast<long double>(ballCenter.x) - cx;
    const long double ny = static_cast<long double>(ballCenter.y) - cy;
    const long double nz = static_cast<long double>(ballCenter.z) - cz;
    const long double length = std::sqrt(nx * nx + ny * ny + nz * nz);
    if (!(length > 0.0L) || !std::isfinite(length)) return std::nullopt;
    const long double normalX = nx / length;
    const long double normalY = ny / length;
    const long double normalZ = nz / length;
    const Vec3 normal{static_cast<double>(normalX), static_cast<double>(normalY),
                      static_cast<double>(normalZ)};
    const Vec3 surfacePoint{
        static_cast<double>(cx + normalX * capsule.radius),
        static_cast<double>(cy + normalY * capsule.radius),
        static_cast<double>(cz + normalZ * capsule.radius)
    };
    const long double depth = static_cast<long double>(movingRadius) +
                              capsule.radius - length;
    penetration = static_cast<double>(std::max(0.0L, depth));
    if (!normal.isFinite() || !surfacePoint.isFinite() || !std::isfinite(penetration)) {
        return std::nullopt;
    }
    return ContactGeometry{normal, surfacePoint, penetration};
}
}  // namespace

CertifiedCcdResult sweepAcceleratedSphereAgainstPlaneCertified(
    const Vec3& startCenter, const Vec3& initialVelocity, const Vec3& acceleration,
    double durationSeconds, double movingRadius, const PlaneCollider& plane,
    double timeTolerance, unsigned maxDepth
) noexcept {
    if (!startCenter.isFinite() || !initialVelocity.isFinite() ||
        !acceleration.isFinite() || !plane.normal.isFinite() ||
        !std::isfinite(plane.offset) ||
        !validQueryParameters(durationSeconds, movingRadius, timeTolerance, maxDepth)) {
        return invalidInput();
    }
    const double normalLength = plane.normal.length();
    if (!std::isfinite(normalLength) || std::abs(normalLength - 1.0) > 1e-6) {
        return invalidInput();
    }
    if (!Interval::environmentSupported()) return uncertain();

    const Interval clearance = dotInterval(plane.normal, startCenter) -
                               point(plane.offset) - point(movingRadius);
    if (!clearance.isValid()) return uncertain();
    if (clearance.upper() < 0.0) {
        const double penetration = std::max(0.0, -clearance.midpoint());
        const Vec3 contactPoint{
            startCenter.x - plane.normal.x * movingRadius,
            startCenter.y - plane.normal.y * movingRadius,
            startCenter.z - plane.normal.z * movingRadius
        };
        if (!contactPoint.isFinite() || !std::isfinite(penetration)) return uncertain();
        return {CcdQueryStatus::Hit, CertifiedCcdHit{
            Interval::bounds(0.0, 0.0), 0.0,
            ContactGeometry{plane.normal, contactPoint, penetration}}};
    }
    if (clearance.lower() <= 0.0) return uncertain();
    if (durationSeconds == 0.0) return noHit();

    const Interval time = point(durationSeconds);
    const Interval b = dotInterval(plane.normal, initialVelocity) * time;
    const Interval a = dotInterval(plane.normal, acceleration) *
                       point(0.5) * time * time;
    const std::array<Interval, 3> coefficients{clearance, b, a};
    for (const auto& coefficient : coefficients) if (!coefficient.isValid()) return uncertain();

    const auto root = numeric::isolateFirstPolynomialRoot(
        coefficients, 0.0, 1.0, timeTolerance, maxDepth);
    if (root.status == numeric::RootIsolationStatus::NoRoot) return noHit();
    if (root.status != numeric::RootIsolationStatus::RootBracket ||
        !root.timeBracket.isValid()) return uncertain();

    const double fraction = root.timeBracket.midpoint();
    const long double t = static_cast<long double>(fraction) * durationSeconds;
    const Vec3 center{
        static_cast<double>(static_cast<long double>(startCenter.x) +
            static_cast<long double>(initialVelocity.x) * t +
            0.5L * static_cast<long double>(acceleration.x) * t * t),
        static_cast<double>(static_cast<long double>(startCenter.y) +
            static_cast<long double>(initialVelocity.y) * t +
            0.5L * static_cast<long double>(acceleration.y) * t * t),
        static_cast<double>(static_cast<long double>(startCenter.z) +
            static_cast<long double>(initialVelocity.z) * t +
            0.5L * static_cast<long double>(acceleration.z) * t * t)
    };
    const Vec3 contactPoint{
        center.x - plane.normal.x * movingRadius,
        center.y - plane.normal.y * movingRadius,
        center.z - plane.normal.z * movingRadius
    };
    if (!center.isFinite() || !contactPoint.isFinite()) return uncertain();
    return {CcdQueryStatus::Hit, CertifiedCcdHit{
        root.timeBracket, fraction, ContactGeometry{plane.normal, contactPoint, 0.0}}};
}

CertifiedCcdResult sweepAcceleratedSphereAgainstTranslatingCapsuleCertified(
    const Vec3& startCenter, const Vec3& initialVelocity, const Vec3& acceleration,
    double durationSeconds, double movingRadius, const CapsuleCollider& startCapsule,
    const Vec3& capsuleVelocity, double timeTolerance, unsigned maxDepth
) noexcept {
    if (!startCenter.isFinite() || !initialVelocity.isFinite() ||
        !acceleration.isFinite() || !capsuleVelocity.isFinite() ||
        !startCapsule.segmentStart.isFinite() || !startCapsule.segmentEnd.isFinite() ||
        !std::isfinite(startCapsule.radius) || startCapsule.radius <= 0.0 ||
        !validQueryParameters(durationSeconds, movingRadius, timeTolerance, maxDepth)) {
        return invalidInput();
    }
    if (!Interval::environmentSupported()) return uncertain();

    const Interval duration = point(durationSeconds);
    const std::array<Interval, 3> qx{
        point(startCenter.x) - point(startCapsule.segmentStart.x),
        (point(initialVelocity.x) - point(capsuleVelocity.x)) * duration,
        point(acceleration.x) * point(0.5) * duration * duration};
    const std::array<Interval, 3> qy{
        point(startCenter.y) - point(startCapsule.segmentStart.y),
        (point(initialVelocity.y) - point(capsuleVelocity.y)) * duration,
        point(acceleration.y) * point(0.5) * duration * duration};
    const std::array<Interval, 3> qz{
        point(startCenter.z) - point(startCapsule.segmentStart.z),
        (point(initialVelocity.z) - point(capsuleVelocity.z)) * duration,
        point(acceleration.z) * point(0.5) * duration * duration};
    const Interval dx = point(startCapsule.segmentEnd.x) - point(startCapsule.segmentStart.x);
    const Interval dy = point(startCapsule.segmentEnd.y) - point(startCapsule.segmentStart.y);
    const Interval dz = point(startCapsule.segmentEnd.z) - point(startCapsule.segmentStart.z);
    const Interval segment2 = square(dx) + square(dy) + square(dz);
    const Interval combinedRadius = point(movingRadius) + point(startCapsule.radius);
    const Interval radius2 = square(combinedRadius);
    if (!segment2.isValid() || !combinedRadius.isValid() || !radius2.isValid()) return uncertain();
    const bool degenerate = startCapsule.segmentStart.x == startCapsule.segmentEnd.x &&
                            startCapsule.segmentStart.y == startCapsule.segmentEnd.y &&
                            startCapsule.segmentStart.z == startCapsule.segmentEnd.z;
    if (!degenerate && segment2.lower() <= 0.0) return uncertain();

    const auto enclosure = [&](const Interval& u) noexcept -> Interval {
        const Interval x = numeric::evaluatePolynomial(qx, u);
        const Interval y = numeric::evaluatePolynomial(qy, u);
        const Interval z = numeric::evaluatePolynomial(qz, u);
        if (!x.isValid() || !y.isValid() || !z.isValid()) return Interval::invalid();
        Interval s = point(0.0);
        if (!degenerate) {
            const Interval numerator = x * dx + y * dy + z * dz;
            s = numerator / segment2;
            if (!s.isValid()) return Interval::invalid();
            if (s.upper() < 0.0) s = point(0.0);
            else if (s.lower() > 1.0) s = point(1.0);
            else s = Interval::bounds(std::max(0.0, s.lower()),
                                      std::min(1.0, s.upper()));
            if (!s.isValid()) return Interval::invalid();
        }
        const Interval rx = x - dx * s;
        const Interval ry = y - dy * s;
        const Interval rz = z - dz * s;
        return square(rx) + square(ry) + square(rz) - radius2;
    };

    const Interval initial = enclosure(Interval::point(0.0));
    if (!initial.isValid()) return uncertain();
    if (initial.upper() < 0.0) {
        const auto contact = querySphereCapsuleContact(
            SphereCollider{startCenter, movingRadius}, startCapsule);
        if (!contact) return uncertain();
        return {CcdQueryStatus::Hit, CertifiedCcdHit{
            Interval::bounds(0.0, 0.0), 0.0, *contact}};
    }
    if (initial.lower() <= 0.0) return uncertain();
    if (durationSeconds == 0.0) return noHit();

    const auto root = numeric::isolateFirstZero(
        enclosure, 0.0, 1.0, timeTolerance, maxDepth);
    if (root.status == numeric::RootIsolationStatus::NoRoot) return noHit();
    if (root.status != numeric::RootIsolationStatus::RootBracket ||
        !root.timeBracket.isValid()) return uncertain();

    const double fraction = root.timeBracket.midpoint();
    const double timeSeconds = fraction * durationSeconds;
    const Vec3 center{
        static_cast<double>(static_cast<long double>(startCenter.x) +
            static_cast<long double>(initialVelocity.x) * timeSeconds +
            0.5L * static_cast<long double>(acceleration.x) * timeSeconds * timeSeconds),
        static_cast<double>(static_cast<long double>(startCenter.y) +
            static_cast<long double>(initialVelocity.y) * timeSeconds +
            0.5L * static_cast<long double>(acceleration.y) * timeSeconds * timeSeconds),
        static_cast<double>(static_cast<long double>(startCenter.z) +
            static_cast<long double>(initialVelocity.z) * timeSeconds +
            0.5L * static_cast<long double>(acceleration.z) * timeSeconds * timeSeconds)
    };
    if (!center.isFinite()) return uncertain();
    double penetration = 0.0;
    const auto contact = capsuleContactAt(center, movingRadius, startCapsule,
                                          capsuleVelocity, timeSeconds, penetration);
    if (!contact) return uncertain();
    return {CcdQueryStatus::Hit, CertifiedCcdHit{
        root.timeBracket, fraction,
        ContactGeometry{contact->normal, contact->point, 0.0}}};
}


CertifiedCcdResult sweepAcceleratedSphereAgainstAcceleratedCapsuleCertified(
    const Vec3& startCenter, const Vec3& initialVelocity, const Vec3& acceleration,
    double durationSeconds, double movingRadius, const CapsuleCollider& startCapsule,
    const Vec3& capsuleInitialVelocity, const Vec3& capsuleAcceleration,
    double timeTolerance, unsigned maxDepth
) noexcept {
    if (!startCenter.isFinite() || !initialVelocity.isFinite() ||
        !acceleration.isFinite() || !capsuleInitialVelocity.isFinite() ||
        !capsuleAcceleration.isFinite() ||
        !startCapsule.segmentStart.isFinite() || !startCapsule.segmentEnd.isFinite() ||
        !std::isfinite(startCapsule.radius) || startCapsule.radius <= 0.0 ||
        !validQueryParameters(durationSeconds, movingRadius, timeTolerance, maxDepth)) {
        return invalidInput();
    }
    if (!Interval::environmentSupported()) return uncertain();

    const Interval duration = point(durationSeconds);
    const Vec3 relativeAcceleration{
        acceleration.x - capsuleAcceleration.x,
        acceleration.y - capsuleAcceleration.y,
        acceleration.z - capsuleAcceleration.z
    };
    if (!relativeAcceleration.isFinite()) return uncertain();
    const std::array<Interval, 3> qx{
        point(startCenter.x) - point(startCapsule.segmentStart.x),
        (point(initialVelocity.x) - point(capsuleInitialVelocity.x)) * duration,
        point(relativeAcceleration.x) * point(0.5) * duration * duration};
    const std::array<Interval, 3> qy{
        point(startCenter.y) - point(startCapsule.segmentStart.y),
        (point(initialVelocity.y) - point(capsuleInitialVelocity.y)) * duration,
        point(relativeAcceleration.y) * point(0.5) * duration * duration};
    const std::array<Interval, 3> qz{
        point(startCenter.z) - point(startCapsule.segmentStart.z),
        (point(initialVelocity.z) - point(capsuleInitialVelocity.z)) * duration,
        point(relativeAcceleration.z) * point(0.5) * duration * duration};
    const Interval dx = point(startCapsule.segmentEnd.x) - point(startCapsule.segmentStart.x);
    const Interval dy = point(startCapsule.segmentEnd.y) - point(startCapsule.segmentStart.y);
    const Interval dz = point(startCapsule.segmentEnd.z) - point(startCapsule.segmentStart.z);
    const Interval segment2 = square(dx) + square(dy) + square(dz);
    const Interval combinedRadius = point(movingRadius) + point(startCapsule.radius);
    const Interval radius2 = square(combinedRadius);
    if (!segment2.isValid() || !combinedRadius.isValid() || !radius2.isValid()) return uncertain();
    const bool degenerate = startCapsule.segmentStart.x == startCapsule.segmentEnd.x &&
                            startCapsule.segmentStart.y == startCapsule.segmentEnd.y &&
                            startCapsule.segmentStart.z == startCapsule.segmentEnd.z;
    if (!degenerate && segment2.lower() <= 0.0) return uncertain();

    const auto enclosure = [&](const Interval& u) noexcept -> Interval {
        const Interval x = numeric::evaluatePolynomial(qx, u);
        const Interval y = numeric::evaluatePolynomial(qy, u);
        const Interval z = numeric::evaluatePolynomial(qz, u);
        if (!x.isValid() || !y.isValid() || !z.isValid()) return Interval::invalid();
        Interval s = point(0.0);
        if (!degenerate) {
            const Interval numerator = x * dx + y * dy + z * dz;
            s = numerator / segment2;
            if (!s.isValid()) return Interval::invalid();
            if (s.upper() < 0.0) s = point(0.0);
            else if (s.lower() > 1.0) s = point(1.0);
            else s = Interval::bounds(std::max(0.0, s.lower()),
                                      std::min(1.0, s.upper()));
            if (!s.isValid()) return Interval::invalid();
        }
        const Interval rx = x - dx * s;
        const Interval ry = y - dy * s;
        const Interval rz = z - dz * s;
        return square(rx) + square(ry) + square(rz) - radius2;
    };

    const auto capsuleAt = [&](double timeSeconds) noexcept {
        const long double t = timeSeconds;
        const auto position = [&](double p, double v, double a) {
            return static_cast<double>(static_cast<long double>(p) +
                static_cast<long double>(v) * t +
                0.5L * static_cast<long double>(a) * t * t);
        };
        const Vec3 delta{
            position(0.0, capsuleInitialVelocity.x, capsuleAcceleration.x),
            position(0.0, capsuleInitialVelocity.y, capsuleAcceleration.y),
            position(0.0, capsuleInitialVelocity.z, capsuleAcceleration.z)
        };
        return CapsuleCollider{
            {startCapsule.segmentStart.x + delta.x,
             startCapsule.segmentStart.y + delta.y,
             startCapsule.segmentStart.z + delta.z},
            {startCapsule.segmentEnd.x + delta.x,
             startCapsule.segmentEnd.y + delta.y,
             startCapsule.segmentEnd.z + delta.z},
            startCapsule.radius
        };
    };

    const Interval initial = enclosure(Interval::point(0.0));
    if (!initial.isValid()) return uncertain();
    if (initial.upper() < 0.0) {
        const auto contact = querySphereCapsuleContact(
            SphereCollider{startCenter, movingRadius}, startCapsule);
        if (!contact) return uncertain();
        return {CcdQueryStatus::Hit, CertifiedCcdHit{
            Interval::bounds(0.0, 0.0), 0.0, *contact}};
    }
    if (initial.lower() <= 0.0) {
        const auto contact = querySphereCapsuleContact(
            SphereCollider{startCenter, movingRadius}, startCapsule);
        if (!contact || contact->penetration > 0.0) return uncertain();

        // Explicit initial-contact state classification in the capsule frame:
        // inward normal velocity is an impact at t=0; outward/non-inward
        // normal velocity plus non-inward normal acceleration certifies separation.
        const Vec3 relativeVelocity{
            initialVelocity.x - capsuleInitialVelocity.x,
            initialVelocity.y - capsuleInitialVelocity.y,
            initialVelocity.z - capsuleInitialVelocity.z};
        const Interval normalSpeed = dotInterval(relativeVelocity, contact->normal);
        const Interval normalAcceleration = dotInterval(relativeAcceleration, contact->normal);
        if (!normalSpeed.isValid() || !normalAcceleration.isValid()) return uncertain();
        if (normalSpeed.upper() < 0.0) {
            return {CcdQueryStatus::Hit, CertifiedCcdHit{
                Interval::bounds(0.0, 0.0), 0.0, *contact}};
        }
        if (normalSpeed.lower() >= 0.0 && normalAcceleration.lower() >= 0.0)
            return noHit();
        return uncertain();
    }
    if (durationSeconds == 0.0) return noHit();

    const auto root = numeric::isolateFirstZero(
        enclosure, 0.0, 1.0, timeTolerance, maxDepth);
    if (root.status == numeric::RootIsolationStatus::NoRoot) return noHit();
    if (root.status != numeric::RootIsolationStatus::RootBracket ||
        !root.timeBracket.isValid()) return uncertain();

    const double fraction = root.timeBracket.midpoint();
    const double timeSeconds = fraction * durationSeconds;
    const long double t = timeSeconds;
    const auto integrate = [&](double p, double v, double a) {
        return static_cast<double>(static_cast<long double>(p) +
            static_cast<long double>(v) * t +
            0.5L * static_cast<long double>(a) * t * t);
    };
    const Vec3 center{
        integrate(startCenter.x, initialVelocity.x, acceleration.x),
        integrate(startCenter.y, initialVelocity.y, acceleration.y),
        integrate(startCenter.z, initialVelocity.z, acceleration.z)
    };
    const CapsuleCollider capsule = capsuleAt(timeSeconds);
    if (!center.isFinite() || !capsule.segmentStart.isFinite() ||
        !capsule.segmentEnd.isFinite()) return uncertain();
    double penetration = 0.0;
    const auto contact = capsuleContactAt(center, movingRadius, capsule, {}, 0.0, penetration);
    if (!contact) return uncertain();
    return {CcdQueryStatus::Hit, CertifiedCcdHit{
        root.timeBracket, fraction,
        ContactGeometry{contact->normal, contact->point, 0.0}}};
}

}  // namespace footballsim
