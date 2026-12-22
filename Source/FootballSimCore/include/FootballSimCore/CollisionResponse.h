#pragma once

#include "FootballSimCore/Collision.h"

namespace footballsim {

struct CollisionBodyState {
    Vec3 velocity{};
    double inverseMass{};
};

struct CollisionImpulseResult {
    Vec3 firstVelocity{};
    Vec3 secondVelocity{};
    double impulseMagnitude{};
    bool applied{false};
};

struct PositionalCorrectionResult {
    Vec3 firstOffset{};
    Vec3 secondOffset{};
    double correctedPenetration{};
    bool applied{false};
};

// Resolves only the normal component of a single contact.
// Contact normal must be unit length and point from the second body to the first.
// Restitution is caller supplied in [0, 1]; inverse mass 0 denotes a static body.
[[nodiscard]] CollisionImpulseResult resolveNormalImpulse(
    const CollisionBodyState& first,
    const CollisionBodyState& second,
    const ContactGeometry& contact,
    double restitution
);

// Applies a Coulomb-limited tangential impulse after the normal impulse is known.
// Friction coefficient and normal impulse magnitude are caller-supplied and non-negative.
[[nodiscard]] CollisionImpulseResult resolveFrictionImpulse(
    const CollisionBodyState& first,
    const CollisionBodyState& second,
    const ContactGeometry& contact,
    double normalImpulseMagnitude,
    double frictionCoefficient
);

// Computes mass-weighted separation offsets. The caller applies these to positions.
// Slop and correction percentage are caller-supplied; no game tuning is embedded.
[[nodiscard]] PositionalCorrectionResult computePositionalCorrection(
    double firstInverseMass,
    double secondInverseMass,
    const ContactGeometry& contact,
    double penetrationSlop,
    double correctionPercentage
);

}  // namespace footballsim
