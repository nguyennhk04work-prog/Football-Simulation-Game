#pragma once

#include "FootballSimCore/IntervalAuthoritativeBodyState.h"
#include "FootballSimCore/IntervalPolynomial.h"

#include <array>
#include <optional>

namespace footballsim::detail {

using IntervalVectorQuadratic = std::array<IntervalVector3, 3>;

struct IntervalSphereCapsuleFeaturePolynomials {
    IntervalPolynomial capA{};
    IntervalPolynomial body{};
    IntervalPolynomial capB{};
    IntervalPolynomial projection{};
    IntervalPolynomial projectionMinusSegmentLengthSquared{};
    NumericInterval segmentLengthSquared{};
};

enum class CapsuleFeatureRegion {
    CapA,
    Body,
    CapB,
    Uncertain
};

// Certifies one feature region over the entire normalized-time bracket.
// Strict inequalities intentionally leave cap/body boundaries unresolved:
// a bracket touching a feature boundary is not assigned by a representative
// point. A non-degenerate segment must also be proven by a positive lower bound.
[[nodiscard]] inline CapsuleFeatureRegion classifyCapsuleFeatureOverBracket(
    const IntervalSphereCapsuleFeaturePolynomials& polynomials,
    const NumericInterval& normalizedTimeBracket) noexcept {
    if (!normalizedTimeBracket.isValid() ||
        !polynomials.segmentLengthSquared.isValid() ||
        polynomials.segmentLengthSquared.lower <= 0.0L) {
        return CapsuleFeatureRegion::Uncertain;
    }
    const auto projection = evaluatePolynomialInterval(
        polynomials.projection, normalizedTimeBracket);
    const auto projectionMinusLength = evaluatePolynomialInterval(
        polynomials.projectionMinusSegmentLengthSquared,
        normalizedTimeBracket);
    if (!projection || !projectionMinusLength) {
        return CapsuleFeatureRegion::Uncertain;
    }
    if (projection->upper < 0.0L) return CapsuleFeatureRegion::CapA;
    if (projection->lower > 0.0L &&
        projectionMinusLength->upper < 0.0L) {
        return CapsuleFeatureRegion::Body;
    }
    if (projectionMinusLength->lower > 0.0L) {
        return CapsuleFeatureRegion::CapB;
    }
    return CapsuleFeatureRegion::Uncertain;
}

namespace interval_capsule_polynomial_detail {

[[nodiscard]] inline bool exactZero(const NumericInterval& value) noexcept {
    return value.lower == 0.0L && value.upper == 0.0L;
}

[[nodiscard]] inline std::optional<NumericInterval> add(
    const NumericInterval& a, const NumericInterval& b) noexcept {
    if (exactZero(a)) return b;
    if (exactZero(b)) return a;
    return intervalAdd(a, b);
}

[[nodiscard]] inline std::optional<NumericInterval> subtract(
    const NumericInterval& a, const NumericInterval& b) noexcept {
    if (exactZero(b)) return a;
    if (exactZero(a) && b.isValid())
        return NumericInterval{-b.upper, -b.lower};
    return intervalSubtract(a, b);
}

[[nodiscard]] inline std::optional<NumericInterval> multiply(
    const NumericInterval& a, const NumericInterval& b) noexcept {
    if (exactZero(a) || exactZero(b)) return NumericInterval{0.0L, 0.0L};
    return intervalMultiply(a, b);
}

[[nodiscard]] inline std::optional<IntervalPolynomial> addPolynomial(
    const IntervalPolynomial& a, const IntervalPolynomial& b) noexcept {
    IntervalPolynomial result{};
    for (std::size_t i = 0; i < result.size(); ++i) {
        const auto value = add(a[i], b[i]);
        if (!value) return std::nullopt;
        result[i] = *value;
    }
    return result;
}

[[nodiscard]] inline std::optional<IntervalPolynomial> subtractPolynomial(
    const IntervalPolynomial& a, const IntervalPolynomial& b) noexcept {
    IntervalPolynomial result{};
    for (std::size_t i = 0; i < result.size(); ++i) {
        const auto value = subtract(a[i], b[i]);
        if (!value) return std::nullopt;
        result[i] = *value;
    }
    return result;
}

[[nodiscard]] inline std::optional<IntervalPolynomial> multiplyPolynomial(
    const IntervalPolynomial& a, const IntervalPolynomial& b) noexcept {
    IntervalPolynomial result{};
    for (auto& coefficient : result) coefficient = {0.0L, 0.0L};
    for (std::size_t i = 0; i < a.size(); ++i) {
        for (std::size_t j = 0; j < b.size(); ++j) {
            if (exactZero(a[i]) || exactZero(b[j])) continue;
            if (i + j >= result.size()) return std::nullopt;
            const auto product = multiply(a[i], b[j]);
            const auto sum = product ? add(result[i + j], *product) : std::nullopt;
            if (!sum) return std::nullopt;
            result[i + j] = *sum;
        }
    }
    return result;
}

[[nodiscard]] inline std::optional<IntervalPolynomial> dotQuadratic(
    const IntervalVectorQuadratic& a,
    const IntervalVectorQuadratic& b) noexcept {
    IntervalPolynomial result{};
    for (auto& coefficient : result) coefficient = {0.0L, 0.0L};
    const NumericInterval* av[] = {&a[0].x, &a[0].y, &a[0].z};
    const NumericInterval* bv[] = {&b[0].x, &b[0].y, &b[0].z};
    const NumericInterval* a1[] = {&a[1].x, &a[1].y, &a[1].z};
    const NumericInterval* b1[] = {&b[1].x, &b[1].y, &b[1].z};
    const NumericInterval* a2[] = {&a[2].x, &a[2].y, &a[2].z};
    const NumericInterval* b2[] = {&b[2].x, &b[2].y, &b[2].z};
    const NumericInterval* ac[3][3] = {{av[0], av[1], av[2]},
                                       {a1[0], a1[1], a1[2]},
                                       {a2[0], a2[1], a2[2]}};
    const NumericInterval* bc[3][3] = {{bv[0], bv[1], bv[2]},
                                       {b1[0], b1[1], b1[2]},
                                       {b2[0], b2[1], b2[2]}};
    for (std::size_t axis = 0; axis < 3; ++axis) {
        for (std::size_t i = 0; i < 3; ++i) {
            for (std::size_t j = 0; j < 3; ++j) {
                if (exactZero(*ac[i][axis]) || exactZero(*bc[j][axis])) continue;
                const auto product = multiply(*ac[i][axis], *bc[j][axis]);
                const auto sum = product
                    ? add(result[i + j], *product) : std::nullopt;
                if (!sum) return std::nullopt;
                result[i + j] = *sum;
            }
        }
    }
    return result;
}

[[nodiscard]] inline std::optional<IntervalVectorQuadratic> subtractConstantVector(
    const IntervalVectorQuadratic& value, const IntervalVector3& constant) noexcept {
    IntervalVectorQuadratic result = value;
    const auto x = subtract(value[0].x, constant.x);
    const auto y = subtract(value[0].y, constant.y);
    const auto z = subtract(value[0].z, constant.z);
    if (!x || !y || !z) return std::nullopt;
    result[0] = {*x, *y, *z};
    return result;
}

}  // namespace interval_capsule_polynomial_detail

// Builds the three degree-at-most-four clearance polynomials over normalized
// time s in [0,1]. Every coefficient is formed with outward-rounded interval
// arithmetic; no midpoint or scalar representative is selected.
[[nodiscard]] inline std::optional<IntervalSphereCapsuleFeaturePolynomials>
buildIntervalSphereCapsuleFeaturePolynomials(
    const IntervalAuthoritativeBodyState& sphere,
    const IntervalVector3& capsuleStart,
    const IntervalVector3& capsuleEnd,
    const IntervalVector3& capsuleTranslationVelocity,
    const NumericInterval& capsuleRadius,
    const NumericInterval& durationSeconds) noexcept {
    using namespace interval_capsule_polynomial_detail;
    if (!intervalEnvironmentSupported() || !sphere.isValid() ||
        !capsuleStart.isValid() || !capsuleEnd.isValid() ||
        !capsuleTranslationVelocity.isValid() || !capsuleRadius.isValid() ||
        capsuleRadius.lower <= 0.0L || !durationSeconds.isValid() ||
        durationSeconds.lower < 0.0L) return std::nullopt;

    const IntervalVector3* p = &sphere.motion.position;
    const IntervalVector3* v = &sphere.motion.velocity;
    const IntervalVector3* a = &sphere.acceleration;
    const NumericInterval* pv[] = {&p->x, &p->y, &p->z};
    const NumericInterval* vv[] = {&v->x, &v->y, &v->z};
    const NumericInterval* av[] = {&a->x, &a->y, &a->z};
    const NumericInterval* sv[] = {&capsuleStart.x, &capsuleStart.y, &capsuleStart.z};
    const NumericInterval* ev[] = {&capsuleEnd.x, &capsuleEnd.y, &capsuleEnd.z};
    const NumericInterval* cv[] = {&capsuleTranslationVelocity.x,
                                   &capsuleTranslationVelocity.y,
                                   &capsuleTranslationVelocity.z};
    IntervalVector3 q0{}, q1{}, q2{}, segment{};
    NumericInterval* q0v[] = {&q0.x, &q0.y, &q0.z};
    NumericInterval* q1v[] = {&q1.x, &q1.y, &q1.z};
    NumericInterval* q2v[] = {&q2.x, &q2.y, &q2.z};
    NumericInterval* dv[] = {&segment.x, &segment.y, &segment.z};
    const auto half = makeInterval(0.5L, 0.5L);
    const auto durationSquared = intervalMultiply(durationSeconds, durationSeconds);
    const auto halfDurationSquared = half && durationSquared
        ? intervalMultiply(*half, *durationSquared) : std::nullopt;
    if (!halfDurationSquared) return std::nullopt;
    for (std::size_t i = 0; i < 3; ++i) {
        const auto relativePosition = intervalSubtract(*pv[i], *sv[i]);
        const auto relativeVelocity = intervalSubtract(*vv[i], *cv[i]);
        const auto scaledVelocity = relativeVelocity
            ? intervalMultiply(*relativeVelocity, durationSeconds) : std::nullopt;
        const auto scaledAcceleration = intervalMultiply(*av[i], *halfDurationSquared);
        const auto segmentComponent = intervalSubtract(*ev[i], *sv[i]);
        if (!relativePosition || !scaledVelocity || !scaledAcceleration ||
            !segmentComponent) return std::nullopt;
        *q0v[i] = *relativePosition;
        *q1v[i] = *scaledVelocity;
        *q2v[i] = *scaledAcceleration;
        *dv[i] = *segmentComponent;
    }

    const IntervalVectorQuadratic q{{q0, q1, q2}};
    IntervalVectorQuadratic d{};
    d[0] = segment;
    d[1] = {{0.0L, 0.0L}, {0.0L, 0.0L}, {0.0L, 0.0L}};
    d[2] = d[1];
    const auto qSquared = dotQuadratic(q, q);
    const auto segmentSquaredPoly = dotQuadratic(d, d);
    const auto qDotSegment = dotQuadratic(q, d);
    const auto radiusSum = intervalAdd(sphere.radius, capsuleRadius);
    const auto radiusSquared = radiusSum ? intervalMultiply(*radiusSum, *radiusSum)
                                         : std::nullopt;
    if (!qSquared || !segmentSquaredPoly || !qDotSegment || !radiusSquared)
        return std::nullopt;

    IntervalPolynomial radiusPolynomial{};
    for (auto& coefficient : radiusPolynomial) coefficient = {0.0L, 0.0L};
    radiusPolynomial[0] = *radiusSquared;
    const auto capA = subtractPolynomial(*qSquared, radiusPolynomial);
    const auto qMinusD = subtractConstantVector(q, segment);
    const auto qMinusDSquared = qMinusD ? dotQuadratic(*qMinusD, *qMinusD)
                                        : std::nullopt;
    const auto capB = qMinusDSquared
        ? subtractPolynomial(*qMinusDSquared, radiusPolynomial) : std::nullopt;
    // The usual line-distance identity
    //   |d|^2 (|q|^2 - r^2) - (q.d)^2
    // is algebraically equal to
    //   |q x d|^2 - r^2 |d|^2.
    // Build the latter form directly: it avoids subtracting two large,
    // strongly dependent interval expressions when q is nearly parallel to d.
    // Every operation remains outward-rounded; no representative value is used.
    IntervalVectorQuadratic qCrossD{};
    const NumericInterval* qx[] = {&q[0].x, &q[1].x, &q[2].x};
    const NumericInterval* qy[] = {&q[0].y, &q[1].y, &q[2].y};
    const NumericInterval* qz[] = {&q[0].z, &q[1].z, &q[2].z};
    const NumericInterval* dx[] = {&segment.x};
    const NumericInterval* dy[] = {&segment.y};
    const NumericInterval* dz[] = {&segment.z};
    NumericInterval* crossX[] = {&qCrossD[0].x, &qCrossD[1].x, &qCrossD[2].x};
    NumericInterval* crossY[] = {&qCrossD[0].y, &qCrossD[1].y, &qCrossD[2].y};
    NumericInterval* crossZ[] = {&qCrossD[0].z, &qCrossD[1].z, &qCrossD[2].z};
    for (std::size_t i = 0; i < 3; ++i) {
        const auto yz = intervalMultiply(*qy[i], segment.z);
        const auto zy = intervalMultiply(*qz[i], segment.y);
        const auto zx = intervalMultiply(*qz[i], segment.x);
        const auto xz = intervalMultiply(*qx[i], segment.z);
        const auto xy = intervalMultiply(*qx[i], segment.y);
        const auto yx = intervalMultiply(*qy[i], segment.x);
        const auto cx = yz && zy ? intervalSubtract(*yz, *zy) : std::nullopt;
        const auto cy = zx && xz ? intervalSubtract(*zx, *xz) : std::nullopt;
        const auto cz = xy && yx ? intervalSubtract(*xy, *yx) : std::nullopt;
        if (!cx || !cy || !cz) return std::nullopt;
        *crossX[i] = *cx;
        *crossY[i] = *cy;
        *crossZ[i] = *cz;
    }
    const auto crossSquared = dotQuadratic(qCrossD, qCrossD);
    const auto radiusTimesSegmentSquared = intervalMultiply(
        *radiusSquared, (*segmentSquaredPoly)[0]);
    IntervalPolynomial bodyRadiusPolynomial{};
    for (auto& coefficient : bodyRadiusPolynomial) coefficient = {0.0L, 0.0L};
    if (!radiusTimesSegmentSquared) return std::nullopt;
    bodyRadiusPolynomial[0] = *radiusTimesSegmentSquared;
    const auto body = crossSquared
        ? subtractPolynomial(*crossSquared, bodyRadiusPolynomial) : std::nullopt;
    IntervalPolynomial segmentLengthPolynomial{};
    for (auto& coefficient : segmentLengthPolynomial) coefficient = {0.0L, 0.0L};
    segmentLengthPolynomial[0] = (*segmentSquaredPoly)[0];
    const auto projectionMinusLength = subtractPolynomial(
        *qDotSegment, segmentLengthPolynomial);
    if (!capA || !capB || !body || !projectionMinusLength) return std::nullopt;

    return IntervalSphereCapsuleFeaturePolynomials{
        *capA, *body, *capB, *qDotSegment, *projectionMinusLength,
        (*segmentSquaredPoly)[0]};
}

}  // namespace footballsim::detail
