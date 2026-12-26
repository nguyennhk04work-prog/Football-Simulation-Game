#pragma once

#include "FootballSimCore/IntervalAuthoritativeCollisionTransition.h"
#include "FootballSimCore/IntervalContactEventScheduler.h"

#include <cstddef>
#include <cstdint>
#include <vector>

namespace footballsim::detail {

struct IntervalIdentifiedBodyState {
    std::uint64_t id{};
    IntervalAuthoritativeBodyState body{};
};

enum class IntervalWorldContactTransitionStatus {
    Applied,
    NoImpulse,
    InvalidInput,
    Uncertain
};

struct IntervalWorldContactTransitionResult {
    IntervalWorldContactTransitionStatus status{
        IntervalWorldContactTransitionStatus::InvalidInput};
    std::vector<IntervalIdentifiedBodyState> bodies{};
    NumericInterval normalImpulse{0.0L, 0.0L};
    NumericInterval frictionImpulse{0.0L, 0.0L};
};

// Applies one already-selected dynamic-body contact to an identified world
// collection. Both IDs must resolve exactly once and be distinct. The normal
// and friction transition is computed on local copies; the world collection
// is published only after the complete response succeeds. Static geometry,
// capsule propagation, event logging, and candidate re-query remain the
// responsibility of the higher-level WorldStep driver.
[[nodiscard]] inline IntervalWorldContactTransitionResult
applyIntervalWorldContactTransaction(
    const std::vector<IntervalIdentifiedBodyState>& bodies,
    const IntervalContactEventCandidate& event,
    const IntervalVector3& contactNormal,
    const NumericInterval& restitution,
    const NumericInterval& frictionCoefficient) {
    IntervalWorldContactTransitionResult result{};
    result.bodies = bodies;

    if (!intervalEnvironmentSupported() || !event.isValid() ||
        event.target != IntervalWorldContactTarget::Player ||
        event.ballId == event.otherBodyId || !contactNormal.isValid() ||
        !restitution.isValid() || restitution.lower < 0.0L ||
        restitution.upper > 1.0L || !frictionCoefficient.isValid() ||
        frictionCoefficient.lower < 0.0L) {
        result.status = IntervalWorldContactTransitionStatus::InvalidInput;
        return result;
    }

    std::size_t firstIndex = bodies.size();
    std::size_t secondIndex = bodies.size();
    for (std::size_t i = 0; i < bodies.size(); ++i) {
        if (!bodies[i].body.isValid()) {
            result.status = IntervalWorldContactTransitionStatus::InvalidInput;
            return result;
        }
        for (std::size_t j = 0; j < i; ++j) {
            if (bodies[i].id == bodies[j].id) {
                result.status = IntervalWorldContactTransitionStatus::InvalidInput;
                return result;
            }
        }
        if (bodies[i].id == event.ballId) firstIndex = i;
        if (bodies[i].id == event.otherBodyId) secondIndex = i;
    }
    if (firstIndex == bodies.size() || secondIndex == bodies.size()) {
        result.status = IntervalWorldContactTransitionStatus::InvalidInput;
        return result;
    }

    const auto transition = applyIntervalAuthoritativeContactTransition(
        bodies[firstIndex].body, bodies[secondIndex].body, contactNormal,
        restitution, frictionCoefficient);
    if (transition.status == CertifiedResponseStatus::NoImpulse) {
        result.status = IntervalWorldContactTransitionStatus::NoImpulse;
        return result;
    }
    if (transition.status == CertifiedResponseStatus::InvalidInput) {
        result.status = IntervalWorldContactTransitionStatus::InvalidInput;
        return result;
    }
    if (transition.status != CertifiedResponseStatus::Applied) {
        result.status = IntervalWorldContactTransitionStatus::Uncertain;
        return result;
    }

    auto committed = bodies;
    committed[firstIndex].body = transition.first;
    committed[secondIndex].body = transition.second;
    result.bodies = std::move(committed);
    result.normalImpulse = transition.impulseMagnitude;
    result.frictionImpulse = {0.0L, 0.0L};
    result.status = IntervalWorldContactTransitionStatus::Applied;
    return result;
}

}  // namespace footballsim::detail
