#include "FootballSimCore/Collision.h"

#include "FootballSimCore/IntervalArithmetic.h"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <limits>
#include <vector>

namespace footballsim {
namespace {
using detail::NumericInterval;
using OptionalInterval = std::optional<NumericInterval>;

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

[[nodiscard]] OptionalInterval add3(
    const NumericInterval& a, const NumericInterval& b,
    const NumericInterval& c) noexcept {
    const auto ab = detail::intervalAdd(a, b);
    return ab ? detail::intervalAdd(*ab, c) : std::nullopt;
}

[[nodiscard]] OptionalInterval evaluateClearance(
    const Vec3& relativeStart, const Vec3& relativeVelocity,
    const Vec3& acceleration, long double duration,
    const Vec3& segment, long double segmentSquared,
    long double combinedRadius, const NumericInterval& time) noexcept {
    const auto t2 = square(time);
    const auto half = point(0.5L);
    const auto durationI = point(duration);
    const auto duration2 = point(duration * duration);
    const auto radius = point(combinedRadius);
    if (!t2 || !half || !durationI || !duration2 || !radius) return std::nullopt;
    const auto linearScale = detail::intervalMultiply(*durationI, time);
    const auto quadraticScale0 = detail::intervalMultiply(*half, *duration2);
    if (!linearScale || !quadraticScale0) return std::nullopt;
    const auto quadraticScale = detail::intervalMultiply(*quadraticScale0, *t2);
    if (!quadraticScale) return std::nullopt;

    const long double q0[3] = {relativeStart.x, relativeStart.y, relativeStart.z};
    const long double qv[3] = {relativeVelocity.x, relativeVelocity.y, relativeVelocity.z};
    const long double qa[3] = {acceleration.x, acceleration.y, acceleration.z};
    const long double d[3] = {segment.x, segment.y, segment.z};
    NumericInterval q[3]{};
    for (std::size_t i = 0; i < 3; ++i) {
        const auto base = point(q0[i]);
        const auto velocity = point(qv[i]);
        const auto accel = point(qa[i]);
        if (!base || !velocity || !accel) return std::nullopt;
        const auto linear = detail::intervalMultiply(*velocity, *linearScale);
        const auto quadratic = detail::intervalMultiply(*accel, *quadraticScale);
        if (!linear || !quadratic) return std::nullopt;
        const auto sum = add3(*base, *linear, *quadratic);
        if (!sum) return std::nullopt;
        q[i] = *sum;
    }

    NumericInterval projection{0.0L, 0.0L};
    if (segmentSquared > 0.0L) {
        const auto dx = point(d[0]);
        const auto dy = point(d[1]);
        const auto dz = point(d[2]);
        if (!dx || !dy || !dz) return std::nullopt;
        const auto x = detail::intervalMultiply(q[0], *dx);
        const auto y = detail::intervalMultiply(q[1], *dy);
        const auto z = detail::intervalMultiply(q[2], *dz);
        if (!x || !y || !z) return std::nullopt;
        const auto numerator = add3(*x, *y, *z);
        const auto denominator = point(segmentSquared);
        if (!numerator || !denominator) return std::nullopt;
        const auto raw = detail::intervalDivide(*numerator, *denominator);
        if (!raw) return std::nullopt;
        if (raw->upper <= 0.0L) projection = {0.0L, 0.0L};
        else if (raw->lower >= 1.0L) projection = {1.0L, 1.0L};
        else projection = {std::max(0.0L, raw->lower), std::min(1.0L, raw->upper)};
    }

    NumericInterval residual[3]{};
    for (std::size_t i = 0; i < 3; ++i) {
        const auto component = point(d[i]);
        if (!component) return std::nullopt;
        const auto along = detail::intervalMultiply(*component, projection);
        if (!along) return std::nullopt;
        const auto value = detail::intervalSubtract(q[i], *along);
        if (!value) return std::nullopt;
        residual[i] = *value;
    }
    const auto xx = square(residual[0]);
    const auto yy = square(residual[1]);
    const auto zz = square(residual[2]);
    const auto rr = detail::intervalMultiply(*radius, *radius);
    if (!xx || !yy || !zz || !rr) return std::nullopt;
    const auto distance2 = add3(*xx, *yy, *zz);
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

    const Vec3 segment{
        startCapsule.segmentEnd.x - startCapsule.segmentStart.x,
        startCapsule.segmentEnd.y - startCapsule.segmentStart.y,
        startCapsule.segmentEnd.z - startCapsule.segmentStart.z};
    const long double dx = segment.x, dy = segment.y, dz = segment.z;
    const long double segmentSquared = dx * dx + dy * dy + dz * dz;
    const long double combinedRadius =
        static_cast<long double>(movingRadius) + startCapsule.radius;
    if (!std::isfinite(segmentSquared) || !std::isfinite(combinedRadius)) {
        return uncertainResult();
    }

    const Vec3 relativeStart{
        startCenter.x - startCapsule.segmentStart.x,
        startCenter.y - startCapsule.segmentStart.y,
        startCenter.z - startCapsule.segmentStart.z};
    const Vec3 relativeVelocity{
        initialVelocity.x - capsuleVelocity.x,
        initialVelocity.y - capsuleVelocity.y,
        initialVelocity.z - capsuleVelocity.z};
    if (!relativeStart.isFinite() || !relativeVelocity.isFinite()) {
        return uncertainResult();
    }

    const auto initial = evaluateClearance(relativeStart, relativeVelocity,
        acceleration, static_cast<long double>(durationSeconds), segment,
        segmentSquared, combinedRadius, {0.0L, 0.0L});
    if (!initial) return uncertainResult();
    if (initial->upper < 0.0L) {
        const auto contact = querySphereCapsuleContact(
            {startCenter, movingRadius}, startCapsule);
        if (!contact) return uncertainResult();
        return {CCDQueryStatus::Hit,
            CertifiedSweptSphereHit{0.0, 0.0, *contact}};
    }
    if (initial->containsZero()) return uncertainResult();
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
            acceleration, static_cast<long double>(durationSeconds), segment,
            segmentSquared, combinedRadius, item.interval);
        if (!enclosure) return uncertainResult();
        if (enclosure->lower > 0.0L) continue;

        const auto left = evaluateClearance(relativeStart, relativeVelocity,
            acceleration, static_cast<long double>(durationSeconds), segment,
            segmentSquared, combinedRadius,
            {item.interval.lower, item.interval.lower});
        const auto right = evaluateClearance(relativeStart, relativeVelocity,
            acceleration, static_cast<long double>(durationSeconds), segment,
            segmentSquared, combinedRadius,
            {item.interval.upper, item.interval.upper});
        if (!left || !right) return uncertainResult();
        const int leftSign = strictSign(*left);
        const int rightSign = strictSign(*right);
        const long double width = item.interval.upper - item.interval.lower;
        if (leftSign > 0 && rightSign < 0 && width <= maxWidth) {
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
            const long double projection = segmentSquared > 0.0L
                ? std::clamp(((bx-cx)*dx + (by-cy)*dy + (bz-cz)*dz) /
                    segmentSquared, 0.0L, 1.0L) : 0.0L;
            const long double px = cx + projection * dx;
            const long double py = cy + projection * dy;
            const long double pz = cz + projection * dz;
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
            return {CCDQueryStatus::Hit, CertifiedSweptSphereHit{
                static_cast<double>(item.interval.lower),
                static_cast<double>(item.interval.upper),
                ContactGeometry{normal, pointOnCapsule, 0.0}}};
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
