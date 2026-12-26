#pragma once

#include "FootballSimCore/CertifiedCollisionResponse.h"
#include "FootballSimCore/IntervalAuthoritativeBodyState.h"

namespace footballsim::detail {

struct IntervalAuthoritativeCollisionResult {
    CertifiedResponseStatus status{CertifiedResponseStatus::Uncertain};
    IntervalAuthoritativeBodyState first{};
    IntervalAuthoritativeBodyState second{};
    NumericInterval impulseMagnitude{};
};

// Isolated two-body normal-impact transition. Both inverse masses and all
// velocities remain interval enclosures. No midpoint or scalar conversion is
// performed. Ambiguous approach/separation or zero-normal cases fail closed.
[[nodiscard]] inline IntervalAuthoritativeCollisionResult
applyIntervalAuthoritativeNormalImpulse(
    const IntervalAuthoritativeBodyState& first,
    const IntervalAuthoritativeBodyState& second,
    const IntervalVector3& contactNormal,
    const NumericInterval& restitution) noexcept {
    IntervalAuthoritativeCollisionResult result{};
    result.first = first;
    result.second = second;
    result.impulseMagnitude = {0.0L, 0.0L};

    if (!intervalEnvironmentSupported() || !first.isValid() ||
        !second.isValid() || !contactNormal.isValid() ||
        !restitution.isValid() || restitution.lower < 0.0L ||
        restitution.upper > 1.0L) {
        result.status = CertifiedResponseStatus::InvalidInput;
        return result;
    }

    if (first.inverseMass.upper == 0.0L &&
        second.inverseMass.upper == 0.0L) {
        result.status = CertifiedResponseStatus::NoImpulse;
        return result;
    }

    const auto relativeVelocity = intervalVectorSubtract(
        first.motion.velocity, second.motion.velocity);
    const auto normalSpeed = relativeVelocity
        ? intervalDot(*relativeVelocity, contactNormal) : std::nullopt;
    if (!normalSpeed) {
        result.status = CertifiedResponseStatus::Uncertain;
        return result;
    }
    if (normalSpeed->lower >= 0.0L) {
        result.status = CertifiedResponseStatus::NoImpulse;
        return result;
    }
    if (normalSpeed->upper >= 0.0L) {
        result.status = CertifiedResponseStatus::Uncertain;
        return result;
    }

    const auto inverseMassSum = intervalAdd(first.inverseMass, second.inverseMass);
    const auto normalSquared = intervalSquaredNorm(contactNormal);
    if (!inverseMassSum || inverseMassSum->lower <= 0.0L ||
        !normalSquared || normalSquared->lower <= 0.0L) {
        result.status = CertifiedResponseStatus::Uncertain;
        return result;
    }
    const auto denominator = intervalMultiply(*inverseMassSum, *normalSquared);
    const auto one = makeInterval(1.0L, 1.0L);
    const auto onePlusRestitution = one
        ? intervalAdd(*one, restitution) : std::nullopt;
    const auto scaledSpeed = onePlusRestitution
        ? intervalMultiply(*onePlusRestitution, *normalSpeed) : std::nullopt;
    const auto minusOne = makeInterval(-1.0L, -1.0L);
    const auto numerator = scaledSpeed && minusOne
        ? intervalMultiply(*scaledSpeed, *minusOne) : std::nullopt;
    const auto impulse = numerator && denominator
        ? intervalDivide(*numerator, *denominator) : std::nullopt;
    if (!impulse || impulse->lower < 0.0L) {
        result.status = CertifiedResponseStatus::Uncertain;
        return result;
    }

    const auto firstScale = intervalMultiply(*impulse, first.inverseMass);
    const auto secondScale = intervalMultiply(*impulse, second.inverseMass);
    const auto firstDelta = firstScale
        ? intervalVectorScale(contactNormal, *firstScale) : std::nullopt;
    const auto secondDelta = secondScale
        ? intervalVectorScale(contactNormal, *secondScale) : std::nullopt;
    const auto firstVelocity = first.inverseMass.upper == 0.0L
        ? std::optional<IntervalVector3>{first.motion.velocity}
        : (firstDelta
            ? intervalVectorAdd(first.motion.velocity, *firstDelta) : std::nullopt);
    const auto secondVelocity = second.inverseMass.upper == 0.0L
        ? std::optional<IntervalVector3>{second.motion.velocity}
        : (secondDelta
            ? intervalVectorSubtract(second.motion.velocity, *secondDelta) : std::nullopt);
    if (!firstVelocity || !secondVelocity) {
        result.status = CertifiedResponseStatus::Uncertain;
        return result;
    }

    result.first.motion.velocity = *firstVelocity;
    result.second.motion.velocity = *secondVelocity;
    result.impulseMagnitude = *impulse;
    result.status = CertifiedResponseStatus::Applied;
    return result;
}


struct IntervalAuthoritativeFrictionResult {
    CertifiedResponseStatus status{CertifiedResponseStatus::Uncertain};
    IntervalAuthoritativeBodyState first{};
    IntervalAuthoritativeBodyState second{};
    NumericInterval impulseMagnitude{};
};

// Coulomb friction transition for interval-authoritative bodies. The normal
// impulse is supplied by the preceding certified normal transition. The
// static/dynamic clamp branch is selected only when the complete tangent-speed
// and clamp-threshold enclosures prove one side of the comparison.
[[nodiscard]] inline IntervalAuthoritativeFrictionResult
applyIntervalAuthoritativeFrictionImpulse(
    const IntervalAuthoritativeBodyState& first,
    const IntervalAuthoritativeBodyState& second,
    const IntervalVector3& contactNormal,
    const NumericInterval& frictionCoefficient,
    const NumericInterval& normalImpulseMagnitude) noexcept {
    IntervalAuthoritativeFrictionResult result{};
    result.first = first;
    result.second = second;
    result.impulseMagnitude = {0.0L, 0.0L};

    if (!intervalEnvironmentSupported() || !first.isValid() ||
        !second.isValid() || !contactNormal.isValid() ||
        !frictionCoefficient.isValid() || frictionCoefficient.lower < 0.0L ||
        !normalImpulseMagnitude.isValid() || normalImpulseMagnitude.lower < 0.0L) {
        result.status = CertifiedResponseStatus::InvalidInput;
        return result;
    }
    if (frictionCoefficient.upper == 0.0L ||
        normalImpulseMagnitude.upper == 0.0L) {
        result.status = CertifiedResponseStatus::NoImpulse;
        return result;
    }

    const auto inverseMassSum = intervalAdd(first.inverseMass, second.inverseMass);
    const auto relativeVelocity = intervalVectorSubtract(
        first.motion.velocity, second.motion.velocity);
    const auto normalSquared = intervalSquaredNorm(contactNormal);
    const auto normalSpeed = relativeVelocity
        ? intervalDot(*relativeVelocity, contactNormal) : std::nullopt;
    if (!inverseMassSum || inverseMassSum->lower <= 0.0L ||
        !relativeVelocity || !normalSquared || normalSquared->lower <= 0.0L ||
        !normalSpeed) {
        result.status = CertifiedResponseStatus::Uncertain;
        return result;
    }

    const auto normalProjection = intervalDivide(*normalSpeed, *normalSquared);
    const auto normalComponent = normalProjection
        ? intervalVectorScale(contactNormal, *normalProjection) : std::nullopt;
    const auto tangent = normalComponent
        ? intervalVectorSubtract(*relativeVelocity, *normalComponent) : std::nullopt;
    const auto tangentSquared = tangent ? intervalSquaredNorm(*tangent) : std::nullopt;
    if (!tangent || !tangentSquared) {
        result.status = CertifiedResponseStatus::Uncertain;
        return result;
    }
    if (tangentSquared->upper == 0.0L) {
        result.status = CertifiedResponseStatus::NoImpulse;
        return result;
    }

    const auto frictionLimit = intervalMultiply(
        frictionCoefficient, normalImpulseMagnitude);
    const auto clampThreshold = frictionLimit
        ? intervalMultiply(*frictionLimit, *inverseMassSum) : std::nullopt;
    const auto thresholdSquared = clampThreshold
        ? intervalSquare(*clampThreshold) : std::nullopt;
    if (!thresholdSquared) {
        result.status = CertifiedResponseStatus::Uncertain;
        return result;
    }

    const bool staticBranch = tangentSquared->upper <= thresholdSquared->lower;
    const bool dynamicBranch = tangentSquared->lower > thresholdSquared->upper;
    if (!staticBranch && !dynamicBranch) {
        result.status = CertifiedResponseStatus::Uncertain;
        return result;
    }

    const auto tangentSpeed = intervalSqrt(*tangentSquared);
    const auto one = makeInterval(1.0L, 1.0L);
    const auto impulse = staticBranch
        ? (tangentSpeed ? intervalDivide(*tangentSpeed, *inverseMassSum) : std::nullopt)
        : frictionLimit;
    const auto scale = staticBranch
        ? (one ? intervalDivide(*one, *inverseMassSum) : std::nullopt)
        : (tangentSpeed && tangentSpeed->lower > 0.0L
            ? intervalDivide(*frictionLimit, *tangentSpeed) : std::nullopt);
    const auto negativeScale = scale
        ? intervalMultiply(*scale, NumericInterval{-1.0L, -1.0L}) : std::nullopt;
    const auto firstScale = negativeScale
        ? intervalMultiply(first.inverseMass, *negativeScale) : std::nullopt;
    const auto secondScale = negativeScale
        ? intervalMultiply(second.inverseMass, *negativeScale) : std::nullopt;
    const auto firstDelta = firstScale
        ? intervalVectorScale(*tangent, *firstScale) : std::nullopt;
    const auto secondDelta = secondScale
        ? intervalVectorScale(*tangent, *secondScale) : std::nullopt;
    const auto firstVelocity = first.inverseMass.upper == 0.0L
        ? std::optional<IntervalVector3>{first.motion.velocity}
        : (firstDelta
            ? intervalVectorAdd(first.motion.velocity, *firstDelta) : std::nullopt);
    const auto secondVelocity = second.inverseMass.upper == 0.0L
        ? std::optional<IntervalVector3>{second.motion.velocity}
        : (secondDelta
            ? intervalVectorSubtract(second.motion.velocity, *secondDelta) : std::nullopt);
    if (!impulse || !scale || !firstVelocity || !secondVelocity ||
        impulse->lower < 0.0L) {
        result.status = CertifiedResponseStatus::Uncertain;
        return result;
    }

    result.first.motion.velocity = *firstVelocity;
    result.second.motion.velocity = *secondVelocity;
    result.impulseMagnitude = *impulse;
    result.status = CertifiedResponseStatus::Applied;
    return result;
}

// Full one-contact velocity transition: certified normal response followed by
// certified Coulomb friction. Failure in either stage returns the original
// states; callers must not partially commit a contact transition.
[[nodiscard]] inline IntervalAuthoritativeCollisionResult
applyIntervalAuthoritativeContactTransition(
    const IntervalAuthoritativeBodyState& first,
    const IntervalAuthoritativeBodyState& second,
    const IntervalVector3& contactNormal,
    const NumericInterval& restitution,
    const NumericInterval& frictionCoefficient) noexcept {
    auto normal = applyIntervalAuthoritativeNormalImpulse(
        first, second, contactNormal, restitution);
    if (normal.status != CertifiedResponseStatus::Applied) return normal;

    const auto friction = applyIntervalAuthoritativeFrictionImpulse(
        normal.first, normal.second, contactNormal,
        frictionCoefficient, normal.impulseMagnitude);
    if (friction.status == CertifiedResponseStatus::Uncertain ||
        friction.status == CertifiedResponseStatus::InvalidInput) {
        normal.status = friction.status;
        normal.first = first;
        normal.second = second;
        normal.impulseMagnitude = {0.0L, 0.0L};
        return normal;
    }
    if (friction.status == CertifiedResponseStatus::Applied) {
        normal.first = friction.first;
        normal.second = friction.second;
    }
    return normal;
}

}  // namespace footballsim::detail
