#pragma once

#include "FootballSimCore/IntervalAuthoritativeBodyState.h"
#include "FootballSimCore/IntervalRootIsolation.h"

#include <optional>

namespace footballsim::detail {

struct IntervalPlaneState {
    IntervalVector3 normal{};
    NumericInterval offset{};

    [[nodiscard]] bool isValid() const noexcept {
        return normal.isValid() && offset.isValid();
    }
};

enum class IntervalCCDStatus { Hit, NoHit, Uncertain, InvalidInput };

enum class IntervalPlaneRootWitnessMode { StrictSignChange, ExactEndpointRoot, PhysicalTimeStrictSignChange, PhysicalTimeExactEndpointRoot };

[[nodiscard]] inline bool certifiesPlanePrefixMonotonicity(
    const IntervalPolynomial& polynomial,
    const NumericInterval& rootBracket) noexcept {
    if (!rootBracket.isValid() || rootBracket.lower <= 0.0L ||
        rootBracket.upper > 1.0L) return false;
    IntervalPolynomial derivative{};
    derivative[0] = {0.0L, 0.0L};
    for (std::size_t i = 1; i < polynomial.size(); ++i) {
        // Multiplication by an integer preserves an exact zero coefficient.
        // Keep that fact exact locally rather than broadening the generic
        // polynomial arithmetic contract.
        if (polynomial[i].lower == 0.0L &&
            polynomial[i].upper == 0.0L) {
            derivative[i - 1] = {0.0L, 0.0L};
            continue;
        }
        const NumericInterval multiplier{
            static_cast<long double>(i), static_cast<long double>(i)};
        const auto scaled = intervalMultiply(polynomial[i], multiplier);
        if (!scaled) return false;
        derivative[i - 1] = *scaled;
    }
    const auto prefix = evaluatePolynomialInterval(derivative,
        {0.0L, rootBracket.upper});
    if (!prefix) return false;
    if (prefix->upper < 0.0L) return true;

    // A non-positive derivative polynomial on x >= 0 is also a valid
    // monotonicity proof. Require strict negativity over the isolated root
    // bracket so the crossing itself remains unique.
    for (const auto& coefficient : derivative)
        if (coefficient.upper > 0.0L) return false;
    const auto local = evaluatePolynomialInterval(derivative, rootBracket);
    return local && local->upper < 0.0L;
}

struct IntervalSpherePlaneRootWitness {
    IntervalPolynomial polynomial{};
    NumericInterval normalizedTime{};
    NumericInterval physicalTime{};
    NumericInterval durationSeconds{};
    NumericInterval initialClearance{};
    IntervalPlaneState plane{};
    IntervalPlaneRootWitnessMode mode{IntervalPlaneRootWitnessMode::StrictSignChange};
};

struct IntervalPlaneCCDResult {
    IntervalCCDStatus status{IntervalCCDStatus::Uncertain};
    NumericInterval normalizedTime{};
    NumericInterval physicalTime{};
    IntervalAuthoritativeBodyState impactState{};
    std::optional<IntervalSpherePlaneRootWitness> witness{};
};

// Certified accelerated sphere-vs-plane query. All initial state, plane,
// radius, and duration quantities remain intervals. A hit is returned only
// with an isolated TOI bracket and a propagated impact-state enclosure.
// No midpoint or scalar projection is produced; unresolved cases fail closed.
[[nodiscard]] inline IntervalPlaneCCDResult queryIntervalSphereAgainstPlane(
    const IntervalAuthoritativeBodyState& sphere,
    const IntervalPlaneState& plane,
    const NumericInterval& durationSeconds) noexcept {
    IntervalPlaneCCDResult result{};
    if (!intervalEnvironmentSupported() || !sphere.isValid() ||
        !plane.isValid() || !durationSeconds.isValid() ||
        durationSeconds.lower < 0.0L) {
        result.status = IntervalCCDStatus::InvalidInput;
        return result;
    }

    const auto squareNormalComponent = [](const NumericInterval& value)
        -> std::optional<NumericInterval> {
        if (value.lower == 0.0L && value.upper == 0.0L)
            return NumericInterval{0.0L, 0.0L};
        return intervalMultiply(value, value);
    };
    const auto addNormTerms = [](
        const NumericInterval& lhs,
        const NumericInterval& rhs) -> std::optional<NumericInterval> {
        if (lhs.lower == 0.0L && lhs.upper == 0.0L) return rhs;
        if (rhs.lower == 0.0L && rhs.upper == 0.0L) return lhs;
        return intervalAdd(lhs, rhs);
    };
    const auto nx2 = squareNormalComponent(plane.normal.x);
    const auto ny2 = squareNormalComponent(plane.normal.y);
    const auto nz2 = squareNormalComponent(plane.normal.z);
    const auto xy = nx2 && ny2 ? addNormTerms(*nx2, *ny2) : std::nullopt;
    const auto normSquared = xy && nz2 ? addNormTerms(*xy, *nz2) : std::nullopt;
    const auto norm = normSquared ? intervalSqrt(*normSquared) : std::nullopt;
    if (!norm || norm->lower <= 0.0L) {
        result.status = IntervalCCDStatus::Uncertain;
        return result;
    }

    const auto dot = [](const IntervalVector3& a,
                        const IntervalVector3& b) -> std::optional<NumericInterval> {
        // Exact zero in either factor makes the component product exactly zero.
        // Preserve this algebraic fact locally for plane projections instead
        // of widening zero through the generic outward-rounded multiply.
        const auto multiplyProjectionComponent = [](
            const NumericInterval& lhs,
            const NumericInterval& rhs) -> std::optional<NumericInterval> {
            if ((lhs.lower == 0.0L && lhs.upper == 0.0L) ||
                (rhs.lower == 0.0L && rhs.upper == 0.0L)) {
                return NumericInterval{0.0L, 0.0L};
            }
            return intervalMultiply(lhs, rhs);
        };
        const auto addProjectionTerms = [](
            const NumericInterval& lhs,
            const NumericInterval& rhs) -> std::optional<NumericInterval> {
            const auto isExactZero = [](const NumericInterval& value) {
                return value.lower == 0.0L && value.upper == 0.0L;
            };
            // Adding an exact zero is an identity operation. Avoid expanding
            // an otherwise exact projection through outward rounding at 0 + x.
            if (isExactZero(lhs)) return rhs;
            if (isExactZero(rhs)) return lhs;
            return intervalAdd(lhs, rhs);
        };
        const auto x = multiplyProjectionComponent(a.x, b.x);
        const auto y = multiplyProjectionComponent(a.y, b.y);
        const auto z = multiplyProjectionComponent(a.z, b.z);
        const auto xySum = x && y ? addProjectionTerms(*x, *y) : std::nullopt;
        return xySum && z ? addProjectionTerms(*xySum, *z) : std::nullopt;
    };
    const auto radiusSupport = intervalMultiply(sphere.radius, *norm);
    const auto positionProjection = dot(plane.normal, sphere.motion.position);
    const auto velocityProjection = dot(plane.normal, sphere.motion.velocity);
    const auto accelerationProjection = dot(plane.normal, sphere.acceleration);
    const auto positionMinusOffset = positionProjection
        ? intervalSubtract(*positionProjection, plane.offset) : std::nullopt;
    const auto clearance = positionMinusOffset && radiusSupport
        ? intervalSubtract(*positionMinusOffset, *radiusSupport) : std::nullopt;
    if (!clearance || !velocityProjection || !accelerationProjection) {
        result.status = IntervalCCDStatus::Uncertain;
        return result;
    }

    if (clearance->upper < 0.0L || clearance->containsZero()) {
        result.status = IntervalCCDStatus::Uncertain;
        return result;
    }
    if (durationSeconds.upper == 0.0L) {
        result.status = IntervalCCDStatus::NoHit;
        return result;
    }

    const auto half = makeInterval(0.5L, 0.5L);
    const bool exactZeroAccelerationProjection =
        accelerationProjection->lower == 0.0L &&
        accelerationProjection->upper == 0.0L;
    const auto halfAcceleration = exactZeroAccelerationProjection
        ? std::optional<NumericInterval>{NumericInterval{0.0L, 0.0L}}
        : (half ? intervalMultiply(*accelerationProjection, *half) : std::nullopt);
    if (!halfAcceleration) {
        result.status = IntervalCCDStatus::Uncertain;
        return result;
    }

    // When the requested horizon is an interval, solve directly in physical
    // time. Normalizing by an interval duration makes one physical root appear
    // as a wide family of normalized roots and destroys the u*duration
    // correlation needed to reconstruct a tight physical event enclosure.
    if (durationSeconds.lower != durationSeconds.upper) {
        if (durationSeconds.lower <= 0.0L) {
            const IntervalPolynomial physicalPolynomial{{
                *clearance, *velocityProjection,
                *halfAcceleration, NumericInterval{0.0L, 0.0L},
                NumericInterval{0.0L, 0.0L}
            }};
            const auto possible = isolateEarliestPolynomialRoot(
                physicalPolynomial, {0.0L, durationSeconds.upper},
                {4096U, 80U, 1.0e-12L, true});
            result.status = possible.status == RootIsolationStatus::NoRoot
                ? IntervalCCDStatus::NoHit : IntervalCCDStatus::Uncertain;
            return result;
        }

        const auto physicalHalfAcceleration = exactZeroAccelerationProjection
            ? std::optional<NumericInterval>{NumericInterval{0.0L, 0.0L}}
            : (halfAcceleration ? intervalMultiply(*accelerationProjection, *half)
                                : std::nullopt);
        if (!physicalHalfAcceleration) {
            result.status = IntervalCCDStatus::Uncertain;
            return result;
        }
        const IntervalPolynomial physicalPolynomial{{
            *clearance, *velocityProjection, *physicalHalfAcceleration,
            NumericInterval{0.0L, 0.0L}, NumericInterval{0.0L, 0.0L}
        }};
        const RootIsolationConfig physicalConfig{
            4096U, 80U, 1.0e-12L, true};
        const auto root = isolateEarliestPolynomialRoot(
            physicalPolynomial, {0.0L, durationSeconds.lower}, physicalConfig);
        if (root.status == RootIsolationStatus::NoRoot) {
            const auto possibleLaterRoot = isolateEarliestPolynomialRoot(
                physicalPolynomial, {0.0L, durationSeconds.upper}, physicalConfig);
            result.status = possibleLaterRoot.status == RootIsolationStatus::NoRoot
                ? IntervalCCDStatus::NoHit : IntervalCCDStatus::Uncertain;
            return result;
        }
        if (root.status != RootIsolationStatus::RootBracket ||
            clearance->lower <= 0.0L || root.lower <= 0.0L ||
            root.upper < root.lower || root.upper > durationSeconds.lower) {
            result.status = IntervalCCDStatus::Uncertain;
            return result;
        }
        const NumericInterval physicalTime{root.lower, root.upper};
        if (!certifiesPlanePrefixMonotonicity(physicalPolynomial, physicalTime)) {
            result.status = IntervalCCDStatus::Uncertain;
            return result;
        }
        const auto leftValue = evaluatePolynomialInterval(
            physicalPolynomial, {root.lower, root.lower});
        const auto rightValue = evaluatePolynomialInterval(
            physicalPolynomial, {root.upper, root.upper});
        if (!leftValue || !rightValue) {
            result.status = IntervalCCDStatus::Uncertain;
            return result;
        }
        const auto exactLeft = evaluatePolynomialPointExactSign(
            physicalPolynomial, root.lower);
        const auto exactRight = evaluatePolynomialPointExactSign(
            physicalPolynomial, root.upper);
        const bool exactEndpoint = root.lower == root.upper &&
            ((exactLeft && *exactLeft == 0) || (exactRight && *exactRight == 0));
        IntervalPlaneRootWitnessMode physicalWitnessMode =
            IntervalPlaneRootWitnessMode::PhysicalTimeStrictSignChange;
        if (exactEndpoint) {
            bool pointCoefficients = true;
            for (const auto& coefficient : physicalPolynomial)
                pointCoefficients = pointCoefficients &&
                    coefficient.lower == coefficient.upper;
            if (!pointCoefficients) {
                result.status = IntervalCCDStatus::Uncertain;
                return result;
            }
            physicalWitnessMode =
                IntervalPlaneRootWitnessMode::PhysicalTimeExactEndpointRoot;
        } else {
            const auto strictSign = [](const NumericInterval& value) {
                if (value.upper < 0.0L) return -1;
                if (value.lower > 0.0L) return 1;
                return 0;
            };
            const int leftSign = strictSign(*leftValue);
            const int rightSign = strictSign(*rightValue);
            if (leftSign == 0 || rightSign == 0 || leftSign == rightSign) {
                result.status = IntervalCCDStatus::Uncertain;
                return result;
            }
        }
        const auto impact = advanceIntervalAuthoritativeBody(sphere, physicalTime);
        const auto normalized = intervalDivide(physicalTime, durationSeconds);
        if (!impact || !normalized) {
            result.status = IntervalCCDStatus::Uncertain;
            return result;
        }
        result.status = IntervalCCDStatus::Hit;
        result.normalizedTime = *normalized;
        result.physicalTime = physicalTime;
        result.impactState = *impact;
        result.witness = IntervalSpherePlaneRootWitness{
            physicalPolynomial, *normalized, physicalTime, durationSeconds,
            *clearance, plane, physicalWitnessMode};
        return result;
    }

    const bool exactZeroInitialVelocity =
        sphere.motion.velocity.x.lower == 0.0L &&
        sphere.motion.velocity.x.upper == 0.0L &&
        sphere.motion.velocity.y.lower == 0.0L &&
        sphere.motion.velocity.y.upper == 0.0L &&
        sphere.motion.velocity.z.lower == 0.0L &&
        sphere.motion.velocity.z.upper == 0.0L;
    const auto linear = exactZeroInitialVelocity
        ? std::optional<NumericInterval>{NumericInterval{0.0L, 0.0L}}
        : intervalMultiply(*velocityProjection, durationSeconds);
    const auto durationSquared = intervalMultiply(durationSeconds, durationSeconds);
    const auto quadratic = exactZeroAccelerationProjection
        ? std::optional<NumericInterval>{NumericInterval{0.0L, 0.0L}}
        : (durationSquared && halfAcceleration
            ? intervalMultiply(*durationSquared, *halfAcceleration) : std::nullopt);
    if (!linear || !quadratic) {
        result.status = IntervalCCDStatus::Uncertain;
        return result;
    }

    const IntervalPolynomial polynomial{{
        *clearance, *linear, *quadratic,
        NumericInterval{0.0L, 0.0L}, NumericInterval{0.0L, 0.0L}
    }};
    const auto root = isolateEarliestPolynomialRoot(
        polynomial, {0.0L, 1.0L}, {4096U, 80U, 1.0e-12L, true});
    if (root.status == RootIsolationStatus::NoRoot) {
        result.status = IntervalCCDStatus::NoHit;
        return result;
    }
    if (root.status != RootIsolationStatus::RootBracket) {
        result.status = IntervalCCDStatus::Uncertain;
        return result;
    }

    const auto normalized = makeInterval(root.lower, root.upper);
    const auto physical = normalized
        ? intervalMultiply(*normalized, durationSeconds) : std::nullopt;
    const auto impact = physical
        ? advanceIntervalAuthoritativeBody(sphere, *physical) : std::nullopt;
    if (!normalized || !physical || !impact) {
        result.status = IntervalCCDStatus::Uncertain;
        return result;
    }

    // Build a self-contained root witness. The isolator's traversal history is
    // not retained in RootIsolationResult, so independently prove strict
    // monotonicity over the entire prefix from t=0 through the root bracket.
    if (clearance->lower <= 0.0L || root.lower <= 0.0L ||
        root.upper < root.lower || root.upper > 1.0L) {
        result.status = IntervalCCDStatus::Uncertain;
        return result;
    }
    if (!certifiesPlanePrefixMonotonicity(
            polynomial, {root.lower, root.upper})) {
        result.status = IntervalCCDStatus::Uncertain;
        return result;
    }

    IntervalPlaneRootWitnessMode witnessMode =
        IntervalPlaneRootWitnessMode::StrictSignChange;
    const auto leftValue = evaluatePolynomialInterval(
        polynomial, {root.lower, root.lower});
    const auto rightValue = evaluatePolynomialInterval(
        polynomial, {root.upper, root.upper});
    if (!leftValue || !rightValue) {
        result.status = IntervalCCDStatus::Uncertain;
        return result;
    }
    const auto exactLeft = evaluatePolynomialPointExactSign(polynomial, root.lower);
    const auto exactRight = evaluatePolynomialPointExactSign(polynomial, root.upper);
    const bool exactEndpoint = root.lower == root.upper
        ? ((exactLeft && *exactLeft == 0) || (exactRight && *exactRight == 0))
        : false;
    if (exactEndpoint) {
        bool pointCoefficients = true;
        for (const auto& coefficient : polynomial)
            pointCoefficients = pointCoefficients &&
                coefficient.lower == coefficient.upper;
        if (!pointCoefficients) {
            result.status = IntervalCCDStatus::Uncertain;
            return result;
        }
        witnessMode = IntervalPlaneRootWitnessMode::ExactEndpointRoot;
    } else {
        const auto strictSign = [](const NumericInterval& value) {
            if (value.upper < 0.0L) return -1;
            if (value.lower > 0.0L) return 1;
            return 0;
        };
        const int leftSign = strictSign(*leftValue);
        const int rightSign = strictSign(*rightValue);
        if (leftSign == 0 || rightSign == 0 || leftSign == rightSign) {
            result.status = IntervalCCDStatus::Uncertain;
            return result;
        }
    }

    result.status = IntervalCCDStatus::Hit;
    result.normalizedTime = *normalized;
    result.physicalTime = *physical;
    result.impactState = *impact;
    result.witness = IntervalSpherePlaneRootWitness{
        polynomial, *normalized, *physical, durationSeconds, *clearance,
        plane, witnessMode};
    return result;
}


struct IntervalSpherePlaneContactGeometry {
    IntervalVector3 normalFromPlaneToSphere{};
    IntervalVector3 point{};
};

// Derive the contact frame at a certified sphere-plane impact. The normal is
// oriented from the plane (second body) toward the sphere (first body), so an
// approaching sphere has negative relative normal speed in the impulse API.
// The contact point and normal remain interval enclosures.
[[nodiscard]] inline std::optional<IntervalSpherePlaneContactGeometry>
makeIntervalSpherePlaneContactGeometry(
    const IntervalAuthoritativeBodyState& impactSphere,
    const IntervalPlaneState& plane) noexcept {
    if (!intervalEnvironmentSupported() || !impactSphere.isValid() ||
        !plane.isValid()) {
        return std::nullopt;
    }

    const auto nx2 = intervalMultiply(plane.normal.x, plane.normal.x);
    const auto ny2 = intervalMultiply(plane.normal.y, plane.normal.y);
    const auto nz2 = intervalMultiply(plane.normal.z, plane.normal.z);
    const auto xy = nx2 && ny2 ? intervalAdd(*nx2, *ny2) : std::nullopt;
    const auto normSquared = xy && nz2 ? intervalAdd(*xy, *nz2) : std::nullopt;
    const auto norm = normSquared ? intervalSqrt(*normSquared) : std::nullopt;
    if (!norm || norm->lower <= 0.0L) return std::nullopt;

    const auto ux = intervalDivide(plane.normal.x, *norm);
    const auto uy = intervalDivide(plane.normal.y, *norm);
    const auto uz = intervalDivide(plane.normal.z, *norm);
    if (!ux || !uy || !uz) return std::nullopt;

    const IntervalVector3 unitNormal{*ux, *uy, *uz};

    // Keep the vector operations local to this header: IntervalKinematics
    // exposes interval components but intentionally has no vector arithmetic
    // convenience layer.
    const auto offsetX = intervalMultiply(unitNormal.x, impactSphere.radius);
    const auto offsetY = intervalMultiply(unitNormal.y, impactSphere.radius);
    const auto offsetZ = intervalMultiply(unitNormal.z, impactSphere.radius);
    const auto pointX = offsetX
        ? intervalSubtract(impactSphere.motion.position.x, *offsetX) : std::nullopt;
    const auto pointY = offsetY
        ? intervalSubtract(impactSphere.motion.position.y, *offsetY) : std::nullopt;
    const auto pointZ = offsetZ
        ? intervalSubtract(impactSphere.motion.position.z, *offsetZ) : std::nullopt;
    if (!pointX || !pointY || !pointZ) return std::nullopt;

    const IntervalVector3 contactPoint{*pointX, *pointY, *pointZ};
    return IntervalSpherePlaneContactGeometry{unitNormal, contactPoint};
}

}  // namespace footballsim::detail
