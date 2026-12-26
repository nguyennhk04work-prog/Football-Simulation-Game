#pragma once

#include "FootballSimCore/IntervalSpherePlaneCandidateAdapter.h"
#include "FootballSimCore/IntervalAuthoritativeCollisionTransition.h"
#include "FootballSimCore/IntervalWorldContactTransaction.h"

#include <cstddef>
#include <cstdint>
#include <vector>

namespace footballsim::detail {

enum class IntervalStaticPlaneContactStatus {
    Applied,
    NoImpulse,
    InvalidInput,
    Uncertain
};

struct IntervalStaticPlaneContactResult {
    IntervalStaticPlaneContactStatus status{IntervalStaticPlaneContactStatus::InvalidInput};
    std::vector<IntervalIdentifiedBodyState> bodies{};
    NumericInterval normalImpulse{0.0L, 0.0L};
};

// Applies a ball/static-plane response without inserting the plane into the
// dynamic-body collection. A local zero-inverse-mass proxy is used solely by
// the shared two-body impulse arithmetic; only the ball is ever committed.
// The supplied normal must point from the plane toward the ball.
[[nodiscard]] inline IntervalStaticPlaneContactResult
applyIntervalStaticPlaneContactTransaction(
    const std::vector<IntervalIdentifiedBodyState>& bodies,
    std::uint64_t ballId,
    std::uint64_t planeId,
    const IntervalSpherePlaneContactGeometry& contact,
    const NumericInterval& restitution,
    const NumericInterval& frictionCoefficient) {
    IntervalStaticPlaneContactResult result{};
    result.bodies = bodies;

    if (!intervalEnvironmentSupported() || ballId == planeId ||
        !contact.normalFromPlaneToSphere.isValid() || !contact.point.isValid() ||
        !restitution.isValid() || restitution.lower < 0.0L ||
        restitution.upper > 1.0L || !frictionCoefficient.isValid() ||
        frictionCoefficient.lower < 0.0L) {
        result.status = IntervalStaticPlaneContactStatus::InvalidInput;
        return result;
    }

    std::size_t ballIndex = bodies.size();
    for (std::size_t i = 0; i < bodies.size(); ++i) {
        if (!bodies[i].body.isValid()) {
            result.status = IntervalStaticPlaneContactStatus::InvalidInput;
            return result;
        }
        for (std::size_t j = 0; j < i; ++j) {
            if (bodies[i].id == bodies[j].id) {
                result.status = IntervalStaticPlaneContactStatus::InvalidInput;
                return result;
            }
        }
        if (bodies[i].id == ballId) ballIndex = i;
    }
    if (ballIndex == bodies.size()) {
        result.status = IntervalStaticPlaneContactStatus::InvalidInput;
        return result;
    }

    const auto& ball = bodies[ballIndex].body;
    // This proxy is local to the calculation and is never inserted into or
    // committed to the world. Its zero inverse mass proves immovability.
    IntervalAuthoritativeBodyState staticPlaneProxy{
        {ball.motion.position,
         {{0.0L, 0.0L}, {0.0L, 0.0L}, {0.0L, 0.0L}}},
        {{0.0L, 0.0L}, {0.0L, 0.0L}, {0.0L, 0.0L}},
        {0.0L, 0.0L},
        ball.radius};

    const auto transition = applyIntervalAuthoritativeContactTransition(
        ball, staticPlaneProxy, contact.normalFromPlaneToSphere,
        restitution, frictionCoefficient);
    if (transition.status == CertifiedResponseStatus::NoImpulse) {
        result.status = IntervalStaticPlaneContactStatus::NoImpulse;
        return result;
    }
    if (transition.status == CertifiedResponseStatus::InvalidInput) {
        result.status = IntervalStaticPlaneContactStatus::InvalidInput;
        return result;
    }
    if (transition.status != CertifiedResponseStatus::Applied) {
        result.status = IntervalStaticPlaneContactStatus::Uncertain;
        return result;
    }

    auto committed = bodies;
    committed[ballIndex].body = transition.first;
    result.bodies = std::move(committed);
    result.normalImpulse = transition.impulseMagnitude;
    result.status = IntervalStaticPlaneContactStatus::Applied;
    return result;
}

}  // namespace footballsim::detail
