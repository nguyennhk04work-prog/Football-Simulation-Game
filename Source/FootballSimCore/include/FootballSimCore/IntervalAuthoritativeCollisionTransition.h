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
    const auto firstVelocity = firstDelta
        ? intervalVectorAdd(first.motion.velocity, *firstDelta) : std::nullopt;
    const auto secondVelocity = secondDelta
        ? intervalVectorSubtract(second.motion.velocity, *secondDelta) : std::nullopt;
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

}  // namespace footballsim::detail
