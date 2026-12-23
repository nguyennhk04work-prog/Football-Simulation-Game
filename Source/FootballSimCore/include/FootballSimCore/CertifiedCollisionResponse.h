#pragma once

#include "FootballSimCore/IntervalKinematics.h"

namespace footballsim::detail {

enum class CertifiedResponseStatus {
    Applied,
    NoImpulse,
    Uncertain,
    InvalidInput
};

struct CertifiedImpulseResult {
    CertifiedResponseStatus status{CertifiedResponseStatus::Uncertain};
    IntervalVector3 firstVelocity{};
    IntervalVector3 secondVelocity{};
    NumericInterval impulseMagnitude{};
};

// Squares one interval without introducing the dependency error of x * x.
[[nodiscard]] inline std::optional<NumericInterval> intervalSquare(
    const NumericInterval& value) noexcept {
    if (!intervalEnvironmentSupported() || !value.isValid()) return std::nullopt;
    const long double lower = value.containsZero()
        ? 0.0L
        : std::min(value.lower * value.lower, value.upper * value.upper);
    const long double upper = std::max(value.lower * value.lower,
                                       value.upper * value.upper);
    if (!std::isfinite(lower) || !std::isfinite(upper)) return std::nullopt;
    return makeInterval(std::max(0.0L, roundDown(lower)), roundUp(upper));
}

[[nodiscard]] inline std::optional<NumericInterval> intervalDot(
    const IntervalVector3& first,
    const IntervalVector3& second) noexcept {
    if (!first.isValid() || !second.isValid()) return std::nullopt;
    const auto x = intervalMultiply(first.x, second.x);
    const auto y = intervalMultiply(first.y, second.y);
    const auto z = intervalMultiply(first.z, second.z);
    const auto xy = x && y ? intervalAdd(*x, *y) : std::nullopt;
    return xy && z ? intervalAdd(*xy, *z) : std::nullopt;
}

[[nodiscard]] inline std::optional<NumericInterval> intervalSquaredNorm(
    const IntervalVector3& value) noexcept {
    if (!value.isValid()) return std::nullopt;
    const auto x = intervalSquare(value.x);
    const auto y = intervalSquare(value.y);
    const auto z = intervalSquare(value.z);
    const auto xy = x && y ? intervalAdd(*x, *y) : std::nullopt;
    return xy && z ? intervalAdd(*xy, *z) : std::nullopt;
}

[[nodiscard]] inline std::optional<IntervalVector3> intervalVectorAdd(
    const IntervalVector3& first,
    const IntervalVector3& second) noexcept {
    const auto x = intervalAdd(first.x, second.x);
    const auto y = intervalAdd(first.y, second.y);
    const auto z = intervalAdd(first.z, second.z);
    if (!x || !y || !z) return std::nullopt;
    return IntervalVector3{*x, *y, *z};
}

[[nodiscard]] inline std::optional<IntervalVector3> intervalVectorSubtract(
    const IntervalVector3& first,
    const IntervalVector3& second) noexcept {
    const auto x = intervalSubtract(first.x, second.x);
    const auto y = intervalSubtract(first.y, second.y);
    const auto z = intervalSubtract(first.z, second.z);
    if (!x || !y || !z) return std::nullopt;
    return IntervalVector3{*x, *y, *z};
}

[[nodiscard]] inline std::optional<IntervalVector3> intervalVectorScale(
    const IntervalVector3& value,
    const NumericInterval& scalar) noexcept {
    const auto x = intervalMultiply(value.x, scalar);
    const auto y = intervalMultiply(value.y, scalar);
    const auto z = intervalMultiply(value.z, scalar);
    if (!x || !y || !z) return std::nullopt;
    return IntervalVector3{*x, *y, *z};
}

// Resolves a single normal impulse for an interval-enclosed contact normal.
// The general denominator n·n is used: the normal enclosure is not assumed to
// be an exact unit vector. A branch is taken only when the complete normal-speed
// interval proves approach or separation. Ambiguous signs fail closed.
[[nodiscard]] inline CertifiedImpulseResult resolveCertifiedNormalImpulse(
    const IntervalVector3& firstVelocity,
    const IntervalVector3& secondVelocity,
    const IntervalVector3& contactNormal,
    double firstInverseMass,
    double secondInverseMass,
    double restitution) noexcept {
    CertifiedImpulseResult result{};
    result.firstVelocity = firstVelocity;
    result.secondVelocity = secondVelocity;
    result.impulseMagnitude = NumericInterval{0.0L, 0.0L};

    if (!intervalEnvironmentSupported() || !firstVelocity.isValid() ||
        !secondVelocity.isValid() || !contactNormal.isValid() ||
        !std::isfinite(firstInverseMass) || firstInverseMass < 0.0 ||
        !std::isfinite(secondInverseMass) || secondInverseMass < 0.0 ||
        !std::isfinite(restitution) || restitution < 0.0 || restitution > 1.0) {
        result.status = CertifiedResponseStatus::InvalidInput;
        return result;
    }

    const auto firstMassInput = makeInterval(
        static_cast<long double>(firstInverseMass),
        static_cast<long double>(firstInverseMass));
    const auto secondMassInput = makeInterval(
        static_cast<long double>(secondInverseMass),
        static_cast<long double>(secondInverseMass));
    const auto inverseMassSum = firstMassInput && secondMassInput
        ? intervalAdd(*firstMassInput, *secondMassInput) : std::nullopt;
    if (!inverseMassSum || !std::isfinite(inverseMassSum->lower)) {
        result.status = CertifiedResponseStatus::InvalidInput;
        return result;
    }
    // Exact zero inputs prove both bodies are immovable. Do this before
    // outward interval addition: nextafter(0) deliberately widens [0, 0]
    // and therefore cannot preserve an exact-zero sum enclosure.
    if (firstInverseMass == 0.0 && secondInverseMass == 0.0) {
        result.status = CertifiedResponseStatus::NoImpulse;
        return result;
    }
    // A lower bound containing zero is not enough to prove immovability:
    // a positive subnormal inverse mass may be hidden by outward expansion.
    if (inverseMassSum->lower <= 0.0L) {
        result.status = CertifiedResponseStatus::Uncertain;
        return result;
    }

    const auto relativeVelocity = intervalVectorSubtract(firstVelocity, secondVelocity);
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

    const auto normalSquared = intervalSquaredNorm(contactNormal);
    if (!normalSquared || normalSquared->lower <= 0.0L) {
        result.status = CertifiedResponseStatus::Uncertain;
        return result;
    }
    const auto denominator = intervalMultiply(*inverseMassSum, *normalSquared);
    const auto one = makeInterval(1.0L, 1.0L);
    const auto restitutionInput = makeInterval(
        static_cast<long double>(restitution),
        static_cast<long double>(restitution));
    const auto onePlusRestitution = one && restitutionInput
        ? intervalAdd(*one, *restitutionInput) : std::nullopt;
    const auto scaledSpeed = onePlusRestitution
        ? intervalMultiply(*onePlusRestitution, *normalSpeed) : std::nullopt;
    const auto negativeOne = makeInterval(-1.0L, -1.0L);
    const auto numerator = scaledSpeed && negativeOne
        ? intervalMultiply(*scaledSpeed, *negativeOne) : std::nullopt;
    const auto impulse = numerator && denominator
        ? intervalDivide(*numerator, *denominator) : std::nullopt;
    if (!impulse || impulse->lower < 0.0L) {
        result.status = CertifiedResponseStatus::Uncertain;
        return result;
    }

    const auto firstMass = makeInterval(static_cast<long double>(firstInverseMass),
                                        static_cast<long double>(firstInverseMass));
    const auto secondMass = makeInterval(static_cast<long double>(secondInverseMass),
                                         static_cast<long double>(secondInverseMass));
    const auto firstScale = firstMass ? intervalMultiply(*impulse, *firstMass) : std::nullopt;
    const auto secondScale = secondMass ? intervalMultiply(*impulse, *secondMass) : std::nullopt;
    const auto firstDelta = firstScale
        ? intervalVectorScale(contactNormal, *firstScale) : std::nullopt;
    const auto secondDelta = secondScale
        ? intervalVectorScale(contactNormal, *secondScale) : std::nullopt;
    const auto updatedFirst = firstDelta
        ? intervalVectorAdd(firstVelocity, *firstDelta) : std::nullopt;
    const auto updatedSecond = secondDelta
        ? intervalVectorSubtract(secondVelocity, *secondDelta) : std::nullopt;
    if (!updatedFirst || !updatedSecond) {
        result.status = CertifiedResponseStatus::Uncertain;
        return result;
    }

    result.status = CertifiedResponseStatus::Applied;
    result.firstVelocity = *updatedFirst;
    result.secondVelocity = *updatedSecond;
    result.impulseMagnitude = *impulse;
    return result;
}


struct CertifiedFrictionResult {
    CertifiedResponseStatus status{CertifiedResponseStatus::Uncertain};
    IntervalVector3 firstVelocity{};
    IntervalVector3 secondVelocity{};
    NumericInterval impulseMagnitude{};
};

// Applies Coulomb friction to velocities that already include the certified
// normal response. Ambiguous tangent/clamp branches are deliberately rejected.
[[nodiscard]] inline CertifiedFrictionResult resolveCertifiedFrictionImpulse(
    const IntervalVector3& firstVelocity,
    const IntervalVector3& secondVelocity,
    const IntervalVector3& contactNormal,
    double firstInverseMass,
    double secondInverseMass,
    double frictionCoefficient,
    const NumericInterval& normalImpulseMagnitude) noexcept {
    CertifiedFrictionResult result{};
    result.firstVelocity = firstVelocity;
    result.secondVelocity = secondVelocity;
    result.impulseMagnitude = NumericInterval{0.0L, 0.0L};

    if (!intervalEnvironmentSupported() || !firstVelocity.isValid() ||
        !secondVelocity.isValid() || !contactNormal.isValid() ||
        !std::isfinite(firstInverseMass) || firstInverseMass < 0.0 ||
        !std::isfinite(secondInverseMass) || secondInverseMass < 0.0 ||
        !std::isfinite(frictionCoefficient) || frictionCoefficient < 0.0 ||
        !normalImpulseMagnitude.isValid() ||
        normalImpulseMagnitude.lower < 0.0L) {
        result.status = CertifiedResponseStatus::InvalidInput;
        return result;
    }

    if (frictionCoefficient == 0.0 || normalImpulseMagnitude.upper == 0.0L ||
        (firstInverseMass == 0.0 && secondInverseMass == 0.0)) {
        result.status = CertifiedResponseStatus::NoImpulse;
        return result;
    }

    const auto firstMass = makeInterval(static_cast<long double>(firstInverseMass),
                                        static_cast<long double>(firstInverseMass));
    const auto secondMass = makeInterval(static_cast<long double>(secondInverseMass),
                                         static_cast<long double>(secondInverseMass));
    const auto inverseMassSum = firstMass && secondMass
        ? intervalAdd(*firstMass, *secondMass) : std::nullopt;
    if (!inverseMassSum || inverseMassSum->lower <= 0.0L) {
        result.status = CertifiedResponseStatus::Uncertain;
        return result;
    }

    const auto relativeVelocity = intervalVectorSubtract(firstVelocity, secondVelocity);
    const auto normalSquared = intervalSquaredNorm(contactNormal);
    const auto normalSpeed = relativeVelocity
        ? intervalDot(*relativeVelocity, contactNormal) : std::nullopt;
    if (!relativeVelocity || !normalSquared || normalSquared->lower <= 0.0L ||
        !normalSpeed) {
        result.status = CertifiedResponseStatus::Uncertain;
        return result;
    }
    const auto projection = intervalDivide(*normalSpeed, *normalSquared);
    const auto normalComponent = projection
        ? intervalVectorScale(contactNormal, *projection) : std::nullopt;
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

    const auto mu = makeInterval(static_cast<long double>(frictionCoefficient),
                                 static_cast<long double>(frictionCoefficient));
    const auto muNormalImpulse = mu
        ? intervalMultiply(*mu, normalImpulseMagnitude) : std::nullopt;
    const auto clampThreshold = muNormalImpulse
        ? intervalMultiply(*muNormalImpulse, *inverseMassSum) : std::nullopt;
    const auto thresholdSquared = clampThreshold
        ? intervalSquare(*clampThreshold) : std::nullopt;
    if (!thresholdSquared) {
        result.status = CertifiedResponseStatus::Uncertain;
        return result;
    }

    bool clamped = false;
    if (tangentSquared->upper <= thresholdSquared->lower) {
        clamped = false;
    } else if (tangentSquared->lower > thresholdSquared->upper) {
        clamped = true;
    } else {
        result.status = CertifiedResponseStatus::Uncertain;
        return result;
    }

    std::optional<NumericInterval> tangentSpeed;
    std::optional<NumericInterval> impulseMagnitude;
    std::optional<NumericInterval> scale;
    if (clamped) {
        tangentSpeed = intervalSqrt(*tangentSquared);
        impulseMagnitude = muNormalImpulse;
        if (tangentSpeed && tangentSpeed->lower > 0.0L) {
            scale = intervalDivide(*muNormalImpulse, *tangentSpeed);
        }
    } else {
        tangentSpeed = intervalSqrt(*tangentSquared);
        impulseMagnitude = intervalDivide(*tangentSpeed, *inverseMassSum);
        const auto one = makeInterval(1.0L, 1.0L);
        scale = one ? intervalDivide(*one, *inverseMassSum) : std::nullopt;
    }
    const auto negativeScale = scale
        ? intervalMultiply(*scale, NumericInterval{-1.0L, -1.0L}) : std::nullopt;
    const auto firstScale = firstMass && negativeScale
        ? intervalMultiply(*firstMass, *negativeScale) : std::nullopt;
    const auto secondScale = secondMass && negativeScale
        ? intervalMultiply(*secondMass, *negativeScale) : std::nullopt;
    const auto firstDelta = firstScale
        ? intervalVectorScale(*tangent, *firstScale) : std::nullopt;
    const auto secondDelta = secondScale
        ? intervalVectorScale(*tangent, *secondScale) : std::nullopt;
    const auto updatedFirst = firstDelta
        ? intervalVectorAdd(firstVelocity, *firstDelta) : std::nullopt;
    const auto updatedSecond = secondDelta
        ? intervalVectorSubtract(secondVelocity, *secondDelta) : std::nullopt;

    if (!tangentSpeed || !impulseMagnitude || !scale ||
        !updatedFirst || !updatedSecond || impulseMagnitude->lower < 0.0L) {
        result.status = CertifiedResponseStatus::Uncertain;
        return result;
    }
    result.status = CertifiedResponseStatus::Applied;
    result.firstVelocity = *updatedFirst;
    result.secondVelocity = *updatedSecond;
    result.impulseMagnitude = *impulseMagnitude;
    return result;
}

}  // namespace footballsim::detail
