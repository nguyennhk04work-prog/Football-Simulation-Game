#include "FootballSimCore/CollisionResponse.h"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace footballsim {
namespace {

[[nodiscard]] Vec3 subtract(const Vec3& a, const Vec3& b) noexcept {
    return {a.x - b.x, a.y - b.y, a.z - b.z};
}

[[nodiscard]] Vec3 multiply(const Vec3& value, double scalar) noexcept {
    return {value.x * scalar, value.y * scalar, value.z * scalar};
}

[[nodiscard]] Vec3 addScaled(
    const Vec3& base,
    const Vec3& direction,
    double scalar
) noexcept {
    return {
        std::fma(direction.x, scalar, base.x),
        std::fma(direction.y, scalar, base.y),
        std::fma(direction.z, scalar, base.z)
    };
}

[[nodiscard]] double addScaledMassImpulseComponent(
    double base,
    double direction,
    double inverseMass,
    double impulseMagnitude
) noexcept {
    const double weightedDirection = direction * inverseMass;
    if (weightedDirection != 0.0 || direction == 0.0 || inverseMass == 0.0) {
        return std::fma(weightedDirection, impulseMagnitude, base);
    }

    // If direction * inverseMass underflowed to zero, combine the other
    // factors first so a representable final component is not lost.
    return std::fma(direction, inverseMass * impulseMagnitude, base);
}

[[nodiscard]] Vec3 addScaledMassImpulse(
    const Vec3& base,
    const Vec3& direction,
    double inverseMass,
    double impulseMagnitude
) noexcept {
    return {
        addScaledMassImpulseComponent(base.x, direction.x, inverseMass, impulseMagnitude),
        addScaledMassImpulseComponent(base.y, direction.y, inverseMass, impulseMagnitude),
        addScaledMassImpulseComponent(base.z, direction.z, inverseMass, impulseMagnitude)
    };
}

[[nodiscard]] bool velocityChanged(const Vec3& before, const Vec3& after) noexcept {
    return before.x != after.x || before.y != after.y || before.z != after.z;
}

[[nodiscard]] double dot(const Vec3& a, const Vec3& b) noexcept {
    // Normalize both vectors before summation so same-sign products cannot
    // overflow before opposite-sign terms cancel. Restore the combined scale
    // with exponent arithmetic to avoid overflowing the scale product itself.
    const double aScale = std::max({std::abs(a.x), std::abs(a.y), std::abs(a.z)});
    const double bScale = std::max({std::abs(b.x), std::abs(b.y), std::abs(b.z)});
    if (aScale == 0.0 || bScale == 0.0) {
        return 0.0;
    }

    const double normalizedDot =
        (a.x / aScale) * (b.x / bScale) +
        (a.y / aScale) * (b.y / bScale) +
        (a.z / aScale) * (b.z / bScale);
    if (normalizedDot == 0.0) {
        return normalizedDot;
    }

    int aExponent = 0;
    int bExponent = 0;
    int dotExponent = 0;
    int productExponent = 0;
    const double aMantissa = std::frexp(aScale, &aExponent);
    const double bMantissa = std::frexp(bScale, &bExponent);
    const double dotMantissa = std::frexp(normalizedDot, &dotExponent);
    const double productMantissa = std::frexp(
        aMantissa * bMantissa * dotMantissa, &productExponent
    );
    return std::scalbn(
        productMantissa,
        aExponent + bExponent + dotExponent + productExponent
    );
}

[[nodiscard]] double positiveProductQuotient(double a, double b, double c) noexcept {
    // Compute a*b/c without overflowing or prematurely underflowing an
    // intermediate. All inputs are finite and strictly positive.
    int aExponent = 0;
    int bExponent = 0;
    int cExponent = 0;
    int resultExponent = 0;
    const double aMantissa = std::frexp(a, &aExponent);
    const double bMantissa = std::frexp(b, &bExponent);
    const double cMantissa = std::frexp(c, &cExponent);
    const double mantissa = std::frexp(
        (aMantissa * bMantissa) / cMantissa, &resultExponent
    );
    return std::scalbn(
        mantissa, aExponent + bExponent - cExponent + resultExponent
    );
}

void validateInverseMass(double inverseMass) {
    if (!std::isfinite(inverseMass) || inverseMass < 0.0) {
        throw std::invalid_argument("inverse mass must be finite and non-negative");
    }
}

[[nodiscard]] ContactGeometry validateAndNormalizeContact(const ContactGeometry& contact) {
    if (!contact.normal.isFinite() || !contact.point.isFinite() ||
        !std::isfinite(contact.penetration) || contact.penetration < 0.0) {
        throw std::invalid_argument("contact geometry must be finite with non-negative penetration");
    }
    const double normalLength = contact.normal.length();
    if (!std::isfinite(normalLength) || std::abs(normalLength - 1.0) > 1e-6) {
        throw std::invalid_argument("contact normal must be unit length");
    }
    ContactGeometry normalized = contact;
    normalized.normal = {
        contact.normal.x / normalLength,
        contact.normal.y / normalLength,
        contact.normal.z / normalLength
    };
    if (!normalized.normal.isFinite()) {
        throw std::invalid_argument("contact normal cannot be normalized");
    }
    return normalized;
}

}  // namespace

CollisionImpulseResult resolveNormalImpulse(
    const CollisionBodyState& first,
    const CollisionBodyState& second,
    const ContactGeometry& contact,
    double restitution
) {
    validateInverseMass(first.inverseMass);
    validateInverseMass(second.inverseMass);
    const ContactGeometry unitContact = validateAndNormalizeContact(contact);
    if (!first.velocity.isFinite() || !second.velocity.isFinite() ||
        !std::isfinite(restitution) || restitution < 0.0 || restitution > 1.0) {
        throw std::invalid_argument("velocities must be finite and restitution must be in [0, 1]");
    }

    CollisionImpulseResult result{first.velocity, second.velocity, 0.0, false};
    const double inverseMassSum = first.inverseMass + second.inverseMass;
    if (!std::isfinite(inverseMassSum)) {
        throw std::overflow_error("inverse mass sum overflowed");
    }
    if (inverseMassSum <= 0.0) {
        return result;
    }

    const Vec3 relativeVelocity = subtract(first.velocity, second.velocity);
    const double normalSpeed = dot(relativeVelocity, unitContact.normal);
    // A non-negative value means the pair is stationary along or separating on the normal.
    if (normalSpeed >= 0.0) {
        return result;
    }

    // Scale mantissas and exponents separately so neither the numerator nor
    // an early division loses a representable final impulse.
    const double impulseMagnitude = positiveProductQuotient(
        -normalSpeed, 1.0 + restitution, inverseMassSum
    );
    if (!std::isfinite(impulseMagnitude)) {
        throw std::overflow_error("normal impulse magnitude overflowed");
    }
    // A mathematically positive impulse can underflow to zero in binary64.
    // Do not report a response as applied when no representable impulse exists.
    if (impulseMagnitude == 0.0) {
        return result;
    }

    // Prefer the fused direction*inverseMass update, but reorder the factors
    // for individual components when that first product underflows to zero.
    result.firstVelocity = addScaledMassImpulse(
        first.velocity, unitContact.normal, first.inverseMass, impulseMagnitude
    );
    result.secondVelocity = addScaledMassImpulse(
        second.velocity, unitContact.normal, second.inverseMass, -impulseMagnitude
    );
    if (!result.firstVelocity.isFinite() || !result.secondVelocity.isFinite()) {
        throw std::overflow_error("collision response velocity overflowed");
    }
    result.impulseMagnitude = impulseMagnitude;
    result.applied = velocityChanged(first.velocity, result.firstVelocity) ||
                     velocityChanged(second.velocity, result.secondVelocity);
    return result;
}


CollisionImpulseResult resolveFrictionImpulse(
    const CollisionBodyState& first,
    const CollisionBodyState& second,
    const ContactGeometry& contact,
    double normalImpulseMagnitude,
    double frictionCoefficient
) {
    validateInverseMass(first.inverseMass);
    validateInverseMass(second.inverseMass);
    const ContactGeometry unitContact = validateAndNormalizeContact(contact);
    if (!first.velocity.isFinite() || !second.velocity.isFinite() ||
        !std::isfinite(normalImpulseMagnitude) || normalImpulseMagnitude < 0.0 ||
        !std::isfinite(frictionCoefficient) || frictionCoefficient < 0.0) {
        throw std::invalid_argument("velocities, normal impulse and friction coefficient must be finite and non-negative where applicable");
    }

    CollisionImpulseResult result{first.velocity, second.velocity, 0.0, false};
    const double inverseMassSum = first.inverseMass + second.inverseMass;
    if (!std::isfinite(inverseMassSum)) {
        throw std::overflow_error("inverse mass sum overflowed");
    }
    if (inverseMassSum <= 0.0 || normalImpulseMagnitude <= 0.0 || frictionCoefficient <= 0.0) {
        return result;
    }

    const Vec3 relativeVelocity = subtract(first.velocity, second.velocity);
    const double normalSpeed = dot(relativeVelocity, unitContact.normal);
    const Vec3 tangentVelocity = subtract(relativeVelocity, multiply(unitContact.normal, normalSpeed));
    if (!tangentVelocity.isFinite()) {
        throw std::overflow_error("friction tangent velocity overflowed");
    }
    // hypot avoids the avoidable underflow/overflow of sqrt(x*x + y*y + z*z).
    // Do not impose an absolute speed cutoff: Coulomb friction must remain scale-invariant.
    const double tangentSpeed = std::hypot(
        tangentVelocity.x, tangentVelocity.y, tangentVelocity.z
    );
    if (!std::isfinite(tangentSpeed)) {
        throw std::overflow_error("friction tangent speed overflowed");
    }
    if (tangentSpeed == 0.0) {
        return result;
    }

    // Divide components directly: forming 1/tangentSpeed can overflow for
    // non-zero subnormal speeds even though each normalized component is finite.
    const Vec3 tangent{
        tangentVelocity.x / tangentSpeed,
        tangentVelocity.y / tangentSpeed,
        tangentVelocity.z / tangentSpeed
    };
    const double unconstrainedMagnitude = tangentSpeed / inverseMassSum;
    const double maximumMagnitude = frictionCoefficient * normalImpulseMagnitude;
    const double impulseMagnitude = std::min(unconstrainedMagnitude, maximumMagnitude);
    // Apply the same underflow-aware factor ordering to friction response.
    result.firstVelocity = addScaledMassImpulse(
        first.velocity, tangent, first.inverseMass, -impulseMagnitude
    );
    result.secondVelocity = addScaledMassImpulse(
        second.velocity, tangent, second.inverseMass, impulseMagnitude
    );
    if (!result.firstVelocity.isFinite() || !result.secondVelocity.isFinite() ||
        !std::isfinite(impulseMagnitude)) {
        throw std::overflow_error("friction response overflowed");
    }
    result.impulseMagnitude = impulseMagnitude;
    result.applied = velocityChanged(first.velocity, result.firstVelocity) ||
                     velocityChanged(second.velocity, result.secondVelocity);
    return result;
}

PositionalCorrectionResult computePositionalCorrection(
    double firstInverseMass,
    double secondInverseMass,
    const ContactGeometry& contact,
    double penetrationSlop,
    double correctionPercentage
) {
    validateInverseMass(firstInverseMass);
    validateInverseMass(secondInverseMass);
    const ContactGeometry unitContact = validateAndNormalizeContact(contact);
    if (!std::isfinite(penetrationSlop) || penetrationSlop < 0.0 ||
        !std::isfinite(correctionPercentage) ||
        correctionPercentage < 0.0 || correctionPercentage > 1.0) {
        throw std::invalid_argument("slop must be non-negative and correction percentage must be in [0, 1]");
    }

    PositionalCorrectionResult result{};
    const double inverseMassSum = firstInverseMass + secondInverseMass;
    if (!std::isfinite(inverseMassSum)) {
        throw std::overflow_error("inverse mass sum overflowed");
    }
    if (inverseMassSum <= 0.0) {
        return result;
    }

    const double excessPenetration = std::max(0.0, contact.penetration - penetrationSlop);
    if (excessPenetration <= 0.0 || correctionPercentage <= 0.0) {
        return result;
    }

    // Apply the bounded inverse-mass weights before multiplying by the
    // correction distance. Computing distance / inverseMassSum first can
    // overflow for a very small (but valid) inverse mass even when the final
    // per-body offsets are finite.
    const double correctionDistance = correctionPercentage * excessPenetration;
    if (correctionDistance <= 0.0) {
        return result;
    }
    const double firstWeight = firstInverseMass / inverseMassSum;
    const double secondWeight = secondInverseMass / inverseMassSum;
    result.firstOffset = multiply(unitContact.normal, correctionDistance * firstWeight);
    result.secondOffset = multiply(unitContact.normal, -correctionDistance * secondWeight);
    if (!result.firstOffset.isFinite() || !result.secondOffset.isFinite() ||
        !std::isfinite(correctionDistance)) {
        throw std::overflow_error("positional correction overflowed");
    }
    result.correctedPenetration = correctionDistance;
    result.applied = true;
    return result;
}

}  // namespace footballsim
