#pragma once

#include "FootballSimCore/IntervalKinematics.h"

namespace footballsim::detail {

// Experimental authoritative rigid-body state. Every dynamic quantity remains
// an enclosure; no midpoint or binary64 representative is stored here.
struct IntervalAuthoritativeBodyState {
    IntervalKinematicState motion{};
    IntervalVector3 acceleration{};
    NumericInterval inverseMass{};
    NumericInterval radius{};

    [[nodiscard]] bool isValid() const noexcept {
        return motion.position.isValid() && motion.velocity.isValid() &&
               acceleration.isValid() && inverseMass.isValid() &&
               inverseMass.lower >= 0.0L && radius.isValid() &&
               radius.lower > 0.0L;
    }
};

// Free-flight transition only. Collision response, impulses, and conversion to
// the legacy Vec3 runtime are intentionally outside this prototype boundary.
[[nodiscard]] inline std::optional<IntervalAuthoritativeBodyState>
advanceIntervalAuthoritativeBody(
    const IntervalAuthoritativeBodyState& state,
    const NumericInterval& physicalTime) noexcept {
    if (!intervalEnvironmentSupported() || !state.isValid() ||
        !physicalTime.isValid() || physicalTime.lower < 0.0L) {
        return std::nullopt;
    }
    const auto nextMotion = propagateConstantAcceleration(
        state.motion.position, state.motion.velocity,
        state.acceleration, physicalTime);
    if (!nextMotion) return std::nullopt;

    IntervalAuthoritativeBodyState next = state;
    next.motion = *nextMotion;
    return next;
}

}  // namespace footballsim::detail
