#pragma once

#include "FootballSimCore/IntervalAuthoritativeCCD.h"
#include "FootballSimCore/IntervalCandidateAggregation.h"

namespace footballsim::detail {

struct IntervalSpherePlaneColliderQuery {
    IntervalColliderQueryResult query{};
    std::optional<IntervalAuthoritativeBodyState> impact{};
    std::optional<IntervalSpherePlaneContactGeometry> contact{};
    std::optional<IntervalSpherePlaneRootWitness> rootWitness{};
    std::uint64_t ballId{};
    IntervalPlaneState planeSnapshot{};
};

// Adapts the interval-input sphere/plane query to the common collider contract.
// The caller supplies a stable collider ID for the static plane. A Hit is
// emitted only when both the impact state and contact frame are enclosed.
// Initial overlap/touching and all unresolved cases remain Uncertain.
[[nodiscard]] inline IntervalSpherePlaneColliderQuery
queryIntervalSpherePlaneColliderCandidate(
    std::uint64_t ballId,
    std::uint64_t planeId,
    const IntervalAuthoritativeBodyState& sphere,
    const IntervalPlaneState& plane,
    const NumericInterval& durationSeconds) noexcept {
    IntervalSpherePlaneColliderQuery result{};
    result.query.colliderId = planeId;
    result.ballId = ballId;
    result.planeSnapshot = plane;

    if (!intervalEnvironmentSupported()) {
        result.query.status = IntervalColliderQueryStatus::Uncertain;
        return result;
    }
    if (ballId == planeId || !sphere.isValid() || !plane.isValid() ||
        !durationSeconds.isValid() || durationSeconds.lower < 0.0L) {
        result.query.status = IntervalColliderQueryStatus::InvalidInput;
        return result;
    }

    const auto toi = queryIntervalSphereAgainstPlane(
        sphere, plane, durationSeconds);
    if (toi.status == IntervalCCDStatus::NoHit) {
        result.query.status = IntervalColliderQueryStatus::NoHit;
        return result;
    }
    if (toi.status == IntervalCCDStatus::InvalidInput) {
        result.query.status = IntervalColliderQueryStatus::InvalidInput;
        return result;
    }
    if (toi.status != IntervalCCDStatus::Hit) {
        result.query.status = IntervalColliderQueryStatus::Uncertain;
        return result;
    }

    const auto contact = makeIntervalSpherePlaneContactGeometry(
        toi.impactState, plane);
    if (!contact || !toi.physicalTime.isValid() ||
        toi.physicalTime.lower < 0.0L) {
        result.query.status = IntervalColliderQueryStatus::Uncertain;
        return result;
    }

    result.query.status = IntervalColliderQueryStatus::Hit;
    result.query.candidate = {
        toi.physicalTime, ballId, planeId,
        IntervalWorldContactTarget::StaticPlane};
    if (!toi.witness) {
        result.query.status = IntervalColliderQueryStatus::Uncertain;
        return result;
    }
    result.impact = toi.impactState;
    result.contact = *contact;
    result.rootWitness = *toi.witness;
    return result;
}

}  // namespace footballsim::detail
