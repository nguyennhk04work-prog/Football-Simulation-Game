#include "FootballSimCore/Collision.h"

#include "FootballSimCore/IntervalArithmetic.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <vector>

namespace footballsim {
namespace {
using detail::NumericInterval;
using OptionalInterval = std::optional<NumericInterval>;
using IntervalVector = std::array<NumericInterval, 3>;

[[nodiscard]] OptionalInterval point(long double value) noexcept {
    return detail::makeInterval(value, value);
}

[[nodiscard]] OptionalInterval square(const NumericInterval& value) noexcept {
    if (!value.isValid()) return std::nullopt;
    const long double lo = value.containsZero()
        ? 0.0L : std::min(value.lower * value.lower, value.upper * value.upper);
    const long double hi = std::max(value.lower * value.lower, value.upper * value.upper);
    if (!std::isfinite(lo) || !std::isfinite(hi)) return std::nullopt;
    return detail::makeInterval(detail::roundDown(lo), detail::roundUp(hi));
}

[[nodiscard]] OptionalInterval sum3(
    const NumericInterval& a, const NumericInterval& b,
    const NumericInterval& c) noexcept {
    const auto ab = detail::intervalAdd(a, b);
    return ab ? detail::intervalAdd(*ab, c) : std::nullopt;
}

[[nodiscard]] OptionalInterval rawSegmentProjection(
    const IntervalVector& relativePosition, const IntervalVector& segment,
    const NumericInterval& segmentSquared) noexcept {
    if (segmentSquared.upper <= 0.0L) return NumericInterval{0.0L, 0.0L};
    if (segmentSquared.lower <= 0.0L) return std::nullopt;
    const auto x = detail::intervalMultiply(relativePosition[0], segment[0]);
    const auto y = detail::intervalMultiply(relativePosition[1], segment[1]);
    const auto z = detail::intervalMultiply(relativePosition[2], segment[2]);
    if (!x || !y || !z) return std::nullopt;
    const auto numerator = sum3(*x, *y, *z);
    if (!numerator) return std::nullopt;
    return detail::intervalDivide(*numerator, segmentSquared);
}

[[nodiscard]] OptionalInterval clampSegmentProjection(
    const NumericInterval& raw) noexcept {
    if (!raw.isValid()) return std::nullopt;
    if (raw.upper <= 0.0L) return NumericInterval{0.0L, 0.0L};
    if (raw.lower >= 1.0L) return NumericInterval{1.0L, 1.0L};
    return NumericInterval{std::max(0.0L, raw.lower),
                           std::min(1.0L, raw.upper)};
}

[[nodiscard]] OptionalInterval clampedSegmentProjection(
    const IntervalVector& relativePosition, const IntervalVector& segment,
    const NumericInterval& segmentSquared) noexcept {
    const auto raw = rawSegmentProjection(relativePosition, segment, segmentSquared);
    return raw ? clampSegmentProjection(*raw) : std::nullopt;
}

[[nodiscard]] std::optional<IntervalVector> residualFromSegment(
    const IntervalVector& relativePosition, const IntervalVector& segment,
    const NumericInterval& segmentSquared) noexcept {
    const auto projection = clampedSegmentProjection(
        relativePosition, segment, segmentSquared);
    if (!projection) return std::nullopt;
    IntervalVector residual{};
    for (std::size_t i = 0; i < 3; ++i) {
        const auto along = detail::intervalMultiply(segment[i], *projection);
        if (!along) return std::nullopt;
        const auto value = detail::intervalSubtract(relativePosition[i], *along);
        if (!value) return std::nullopt;
        residual[i] = *value;
    }
    return residual;
}

[[nodiscard]] OptionalInterval evaluateClearance(
    const IntervalVector& relativeStart, const IntervalVector& relativeVelocity,
    const IntervalVector& acceleration, const IntervalVector& segment,
    const NumericInterval& segmentSquared, const NumericInterval& combinedRadius,
    long double duration, const NumericInterval& time,
    NumericInterval* rawProjectionBounds = nullptr) noexcept {
    if (!time.isValid() || !std::isfinite(duration) || duration < 0.0L) {
        return std::nullopt;
    }

    // Centered mean-value enclosure for the relative trajectory. Evaluating
    // r0 + v*t + 1/2*a*t^2 directly over a wide interval loses the cancellation
    // near a turning point. The identity q(t)=q(m)+q'(I)*(t-m) is an outward-
    // rounded enclosure for every t in I and remains valid for this quadratic.
    const long double midpoint = time.lower + (time.upper - time.lower) * 0.5L;
    const long double halfWidth = (time.upper - time.lower) * 0.5L;
    if (!std::isfinite(midpoint) || !std::isfinite(halfWidth)) return std::nullopt;
    const auto midpointI = point(midpoint);
    const auto delta = midpointI ? detail::intervalSubtract(time, *midpointI) : std::nullopt;
    const auto durationI = point(duration);
    const auto half = point(0.5L);
    if (!midpointI || !delta || !durationI || !half) return std::nullopt;

    const auto durationSquared = detail::intervalMultiply(*durationI, *durationI);
    const auto linearScale = detail::intervalMultiply(*durationI, *midpointI);
    const auto quadraticScale0 = durationSquared
        ? detail::intervalMultiply(*half, *durationSquared) : std::nullopt;
    const auto midpointSquared = square(*midpointI);
    const auto derivativeQuadraticScale = durationSquared
        ? detail::intervalMultiply(*durationSquared, time) : std::nullopt;
    if (!durationSquared || !linearScale || !quadraticScale0 ||
        !midpointSquared || !derivativeQuadraticScale) return std::nullopt;
    const auto quadraticScale = detail::intervalMultiply(*quadraticScale0, *midpointSquared);
    if (!quadraticScale) return std::nullopt;

    IntervalVector q{};
    for (std::size_t i = 0; i < 3; ++i) {
        const auto centerLinear = detail::intervalMultiply(relativeVelocity[i], *linearScale);
        const auto centerQuadratic = detail::intervalMultiply(acceleration[i], *quadraticScale);
        const auto velocityScale = detail::intervalMultiply(relativeVelocity[i], *durationI);
        const auto accelerationScale = detail::intervalMultiply(
            acceleration[i], *derivativeQuadraticScale);
        if (!centerLinear || !centerQuadratic || !velocityScale || !accelerationScale) {
            return std::nullopt;
        }
        const auto center = sum3(relativeStart[i], *centerLinear, *centerQuadratic);
        const auto derivative = detail::intervalAdd(*velocityScale, *accelerationScale);
        if (!center || !derivative) return std::nullopt;
        const auto variation = detail::intervalMultiply(*derivative, *delta);
        if (!variation) return std::nullopt;
        const auto enclosure = detail::intervalAdd(*center, *variation);
        if (!enclosure) return std::nullopt;
        q[i] = *enclosure;
    }

    const auto rawProjection = rawSegmentProjection(q, segment, segmentSquared);
    if (!rawProjection) return std::nullopt;
    if (rawProjectionBounds) *rawProjectionBounds = *rawProjection;

    const auto residual = residualFromSegment(q, segment, segmentSquared);
    if (!residual) return std::nullopt;
    const auto xx = square((*residual)[0]);
    const auto yy = square((*residual)[1]);
    const auto zz = square((*residual)[2]);
    const auto rr = detail::intervalMultiply(combinedRadius, combinedRadius);
    if (!xx || !yy || !zz || !rr) return std::nullopt;
    const auto distance2 = sum3(*xx, *yy, *zz);
    return distance2 ? detail::intervalSubtract(*distance2, *rr) : std::nullopt;
}

[[nodiscard]] int strictSign(const NumericInterval& value) noexcept {
    if (value.upper < 0.0L) return -1;
    if (value.lower > 0.0L) return 1;
    return 0;
}

[[nodiscard]] CertifiedCCDResult uncertainResult() noexcept {
    return {CCDQueryStatus::Uncertain, std::nullopt};
}

} // namespace

CertifiedCCDResult queryCertifiedAcceleratedSphereAgainstTranslatingCapsule(
    const Vec3& startCenter, const Vec3& initialVelocity,
    const Vec3& acceleration, double durationSeconds, double movingRadius,
    const CapsuleCollider& startCapsule, const Vec3& capsuleVelocity) {
    if (!startCenter.isFinite() || !initialVelocity.isFinite() ||
        !acceleration.isFinite() || !capsuleVelocity.isFinite() ||
        !startCapsule.segmentStart.isFinite() || !startCapsule.segmentEnd.isFinite() ||
        !std::isfinite(durationSeconds) || durationSeconds < 0.0 ||
        !std::isfinite(movingRadius) || movingRadius <= 0.0 ||
        !std::isfinite(startCapsule.radius) || startCapsule.radius <= 0.0) {
        return {CCDQueryStatus::InvalidInput, std::nullopt};
    }
    if (!detail::intervalEnvironmentSupported()) return uncertainResult();

    const double first[3] = {startCenter.x, startCenter.y, startCenter.z};
    const double capFirst[3] = {startCapsule.segmentStart.x,
        startCapsule.segmentStart.y, startCapsule.segmentStart.z};
    const double capLast[3] = {startCapsule.segmentEnd.x,
        startCapsule.segmentEnd.y, startCapsule.segmentEnd.z};
    const double velocity[3] = {initialVelocity.x, initialVelocity.y, initialVelocity.z};
    const double capVelocity[3] = {capsuleVelocity.x, capsuleVelocity.y, capsuleVelocity.z};
    const double accel[3] = {acceleration.x, acceleration.y, acceleration.z};

    IntervalVector relativeStart{}, relativeVelocity{}, segment{}, accelerationI{};
    NumericInterval segmentSquared{0.0L, 0.0L};
    for (std::size_t i = 0; i < 3; ++i) {
        const auto p = point(first[i]);
        const auto cp = point(capFirst[i]);
        const auto ce = point(capLast[i]);
        const auto v = point(velocity[i]);
        const auto cv = point(capVelocity[i]);
        const auto a = point(accel[i]);
        if (!p || !cp || !ce || !v || !cv || !a) return uncertainResult();
        const auto r0 = detail::intervalSubtract(*p, *cp);
        const auto rv = detail::intervalSubtract(*v, *cv);
        const auto d = detail::intervalSubtract(*ce, *cp);
        if (!r0 || !rv || !d) return uncertainResult();
        relativeStart[i] = *r0;
        relativeVelocity[i] = *rv;
        segment[i] = *d;
        accelerationI[i] = *a;
        const auto componentSquared = square(*d);
        if (!componentSquared) return uncertainResult();
        const auto accumulated = detail::intervalAdd(segmentSquared, *componentSquared);
        if (!accumulated) return uncertainResult();
        segmentSquared = *accumulated;
    }

    const auto movingR = point(movingRadius);
    const auto capsuleR = point(startCapsule.radius);
    if (!movingR || !capsuleR) return uncertainResult();
    const auto combinedRadius = detail::intervalAdd(*movingR, *capsuleR);
    if (!combinedRadius) return uncertainResult();

    // Exactly coincident represented endpoints define a point capsule. If the
    // computed segment interval straddles zero for a nonzero segment, fail closed.
    const bool exactPointCapsule =
        startCapsule.segmentStart.x == startCapsule.segmentEnd.x &&
        startCapsule.segmentStart.y == startCapsule.segmentEnd.y &&
        startCapsule.segmentStart.z == startCapsule.segmentEnd.z;
    if (exactPointCapsule) segmentSquared = {0.0L, 0.0L};
    else if (segmentSquared.lower <= 0.0L) return uncertainResult();

    const auto initial = evaluateClearance(relativeStart, relativeVelocity,
        accelerationI, segment, segmentSquared, *combinedRadius,
        static_cast<long double>(durationSeconds), {0.0L, 0.0L});
    if (!initial) return uncertainResult();
    if (initial->upper < 0.0L) {
        const auto contact = querySphereCapsuleContact(
            {startCenter, movingRadius}, startCapsule);
        if (!contact) return uncertainResult();
        return {CCDQueryStatus::Hit,
            CertifiedSweptSphereHit{0.0, 0.0, *contact}};
    }
    if (initial->containsZero()) {
        // A clearance interval that straddles zero does not prove the initial
        // configuration is non-penetrating. Do not use a separating-acceleration
        // argument to turn a possible initial overlap into NoHit.
        //
        // Only continue with the supporting-plane proof when the interval lower
        // bound proves clearance >= 0. Otherwise the initial state is unresolved.
        if (initial->lower >= 0.0L &&
            initialVelocity.x == capsuleVelocity.x &&
            initialVelocity.y == capsuleVelocity.y &&
            initialVelocity.z == capsuleVelocity.z) {
            const auto initialResidual = residualFromSegment(
                relativeStart, segment, segmentSquared);
            if (!initialResidual) return uncertainResult();
            const auto xa = detail::intervalMultiply((*initialResidual)[0], accelerationI[0]);
            const auto ya = detail::intervalMultiply((*initialResidual)[1], accelerationI[1]);
            const auto za = detail::intervalMultiply((*initialResidual)[2], accelerationI[2]);
            if (!xa || !ya || !za) return uncertainResult();
            const auto radialAcceleration = sum3(*xa, *ya, *za);
            if (!radialAcceleration) return uncertainResult();
            if (radialAcceleration->lower > 0.0L) {
                return {CCDQueryStatus::NoHit, std::nullopt};
            }
        }
        return uncertainResult();
    }
    if (durationSeconds == 0.0) return {CCDQueryStatus::NoHit, std::nullopt};

    struct WorkItem { NumericInterval interval; std::size_t depth; };
    std::vector<WorkItem> work{{{0.0L, 1.0L}, 0U}};
    constexpr std::size_t maxSubdivisions = 16384U;
    constexpr std::size_t maxDepth = 80U;
    constexpr long double maxWidth = 1.0e-12L;
    std::size_t processed = 0U;
    while (!work.empty()) {
        if (processed++ >= maxSubdivisions) return uncertainResult();
        const WorkItem item = work.back();
        work.pop_back();
        const auto enclosure = evaluateClearance(relativeStart, relativeVelocity,
            accelerationI, segment, segmentSquared, *combinedRadius,
            static_cast<long double>(durationSeconds), item.interval);
        if (!enclosure) return uncertainResult();
        if (enclosure->lower > 0.0L) continue;

        const auto left = evaluateClearance(relativeStart, relativeVelocity,
            accelerationI, segment, segmentSquared, *combinedRadius,
            static_cast<long double>(durationSeconds),
            {item.interval.lower, item.interval.lower});
        const auto right = evaluateClearance(relativeStart, relativeVelocity,
            accelerationI, segment, segmentSquared, *combinedRadius,
            static_cast<long double>(durationSeconds),
            {item.interval.upper, item.interval.upper});
        if (!left || !right) return uncertainResult();
        const int leftSign = strictSign(*left);
        const int rightSign = strictSign(*right);
        const long double width = item.interval.upper - item.interval.lower;
        if (leftSign > 0 && rightSign < 0 && width <= maxWidth) {
            // The root bracket must remain inside one capsule feature region.
            // A bracket spanning cap-A/body or body/cap-B cannot use a midpoint
            // projection as if it described the whole contact interval.
            NumericInterval projectionBounds{};
            if (!evaluateClearance(relativeStart, relativeVelocity,
                    accelerationI, segment, segmentSquared, *combinedRadius,
                    static_cast<long double>(durationSeconds), item.interval,
                    &projectionBounds)) {
                return uncertainResult();
            }
            const bool capAStable = projectionBounds.upper <= 0.0L;
            const bool cylinderStable =
                projectionBounds.lower >= 0.0L && projectionBounds.upper <= 1.0L;
            const bool capBStable = projectionBounds.lower >= 1.0L;
            if (!capAStable && !cylinderStable && !capBStable) {
                return uncertainResult();
            }

            const long double middle = item.interval.lower + width * 0.5L;
            const long double physicalTime = middle * durationSeconds;
            const long double bx = static_cast<long double>(startCenter.x) +
                static_cast<long double>(initialVelocity.x) * physicalTime +
                0.5L * acceleration.x * physicalTime * physicalTime;
            const long double by = static_cast<long double>(startCenter.y) +
                static_cast<long double>(initialVelocity.y) * physicalTime +
                0.5L * acceleration.y * physicalTime * physicalTime;
            const long double bz = static_cast<long double>(startCenter.z) +
                static_cast<long double>(initialVelocity.z) * physicalTime +
                0.5L * acceleration.z * physicalTime * physicalTime;
            const long double cx = static_cast<long double>(startCapsule.segmentStart.x) +
                static_cast<long double>(capsuleVelocity.x) * physicalTime;
            const long double cy = static_cast<long double>(startCapsule.segmentStart.y) +
                static_cast<long double>(capsuleVelocity.y) * physicalTime;
            const long double cz = static_cast<long double>(startCapsule.segmentStart.z) +
                static_cast<long double>(capsuleVelocity.z) * physicalTime;
            const long double sx = static_cast<long double>(startCapsule.segmentEnd.x) -
                static_cast<long double>(startCapsule.segmentStart.x);
            const long double sy = static_cast<long double>(startCapsule.segmentEnd.y) -
                static_cast<long double>(startCapsule.segmentStart.y);
            const long double sz = static_cast<long double>(startCapsule.segmentEnd.z) -
                static_cast<long double>(startCapsule.segmentStart.z);
            const long double lengthSquared = sx*sx + sy*sy + sz*sz;
            const long double projection = lengthSquared > 0.0L
                ? std::clamp(((bx-cx)*sx + (by-cy)*sy + (bz-cz)*sz) /
                    lengthSquared, 0.0L, 1.0L) : 0.0L;
            const long double px = cx + projection * sx;
            const long double py = cy + projection * sy;
            const long double pz = cz + projection * sz;
            const long double nx = bx - px, ny = by - py, nz = bz - pz;
            const long double length = std::sqrt(nx*nx + ny*ny + nz*nz);
            if (!(length > 0.0L) || !std::isfinite(length)) return uncertainResult();
            const Vec3 normal{static_cast<double>(nx/length),
                static_cast<double>(ny/length), static_cast<double>(nz/length)};
            const Vec3 pointOnCapsule{
                static_cast<double>(px + nx/length * startCapsule.radius),
                static_cast<double>(py + ny/length * startCapsule.radius),
                static_cast<double>(pz + nz/length * startCapsule.radius)};
            if (!normal.isFinite() || !pointOnCapsule.isFinite()) return uncertainResult();
            const auto timeLower = detail::roundDownToDouble(item.interval.lower);
            const auto timeUpper = detail::roundUpToDouble(item.interval.upper);
            if (!timeLower || !timeUpper || *timeLower < 0.0 ||
                *timeUpper > 1.0 || *timeLower > *timeUpper) {
                return uncertainResult();
            }
            const auto physicalLower = detail::intervalMultiply(
                NumericInterval{static_cast<long double>(*timeLower),
                                static_cast<long double>(*timeLower)},
                NumericInterval{static_cast<long double>(durationSeconds),
                                static_cast<long double>(durationSeconds)});
            const auto physicalUpper = detail::intervalMultiply(
                NumericInterval{static_cast<long double>(*timeUpper),
                                static_cast<long double>(*timeUpper)},
                NumericInterval{static_cast<long double>(durationSeconds),
                                static_cast<long double>(durationSeconds)});
            if (!physicalLower || !physicalUpper) return uncertainResult();
            const NumericInterval physicalTimeEnclosure{
                physicalLower->lower, physicalUpper->upper};

            const auto centerStart = detail::pointIntervalVector(startCenter);
            const auto velocityInterval = detail::pointIntervalVector(initialVelocity);
            const auto accelerationInterval = detail::pointIntervalVector(acceleration);
            const auto capsuleStart = detail::pointIntervalVector(startCapsule.segmentStart);
            const auto capsuleEnd = detail::pointIntervalVector(startCapsule.segmentEnd);
            const auto capsuleVelocityInterval = detail::pointIntervalVector(capsuleVelocity);
            const auto capsuleRadiusInterval = detail::makeInterval(
                static_cast<long double>(startCapsule.radius),
                static_cast<long double>(startCapsule.radius));
            if (!centerStart || !velocityInterval || !accelerationInterval ||
                !capsuleStart || !capsuleEnd || !capsuleVelocityInterval ||
                !capsuleRadiusInterval) return uncertainResult();

            const detail::IntervalKinematicState initialMotion{
                *centerStart, *velocityInterval};
            const auto centerMotion = detail::propagateConstantAcceleration(
                initialMotion.position, initialMotion.velocity,
                *accelerationInterval, physicalTimeEnclosure);
            const auto capsuleStartAtContact = detail::propagateLinearPosition(
                *capsuleStart, *capsuleVelocityInterval, physicalTimeEnclosure);
            const auto capsuleEndAtContact = detail::propagateLinearPosition(
                *capsuleEnd, *capsuleVelocityInterval, physicalTimeEnclosure);
            if (!centerMotion || !capsuleStartAtContact || !capsuleEndAtContact)
                return uncertainResult();

            const bool exactPointCapsule =
                startCapsule.segmentStart.x == startCapsule.segmentEnd.x &&
                startCapsule.segmentStart.y == startCapsule.segmentEnd.y &&
                startCapsule.segmentStart.z == startCapsule.segmentEnd.z;
            const auto intervalGeometry = detail::encloseSphereCapsuleContactGeometry(
                centerMotion->position, *capsuleStartAtContact, *capsuleEndAtContact,
                *capsuleRadiusInterval, exactPointCapsule);
            if (!intervalGeometry) return uncertainResult();

            return {CCDQueryStatus::Hit, CertifiedSweptSphereHit{
                *timeLower, *timeUpper,
                ContactGeometry{normal, pointOnCapsule, 0.0},
                *intervalGeometry}};
        }
        if (leftSign == 0 || (leftSign < 0 && rightSign >= 0)) {
            return uncertainResult();
        }
        if (item.depth >= maxDepth || width <= maxWidth) return uncertainResult();
        const long double middle = item.interval.lower + width * 0.5L;
        if (!(middle > item.interval.lower && middle < item.interval.upper)) {
            return uncertainResult();
        }
        work.push_back({{middle, item.interval.upper}, item.depth + 1U});
        work.push_back({{item.interval.lower, middle}, item.depth + 1U});
    }
    return {CCDQueryStatus::NoHit, std::nullopt};
}

} // namespace footballsim
