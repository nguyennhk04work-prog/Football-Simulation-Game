#pragma once

#include "FootballSimCore/IntervalCandidateAggregation.h"
#include "FootballSimCore/IntervalSphereCapsuleCCD.h"

#include <optional>

namespace footballsim::detail {

struct IntervalSphereCapsuleColliderQuery {
    IntervalColliderQueryResult query{};
    std::optional<IntervalSphereCapsuleImpactEnclosure> impact{};
};

// Adapts the certified interval-input sphere/capsule TOI query into one
// per-collider candidate record. A Hit is emitted only after the complete
// physical impact-time and contact-geometry enclosure is constructible.
// NoRoot is the only path mapped to NoHit; all unresolved cases stay Uncertain.
[[nodiscard]] inline IntervalSphereCapsuleColliderQuery
queryIntervalSphereCapsuleColliderCandidate(
    std::uint64_t ballId,
    std::uint64_t colliderId,
    const IntervalAuthoritativeBodyState& sphere,
    const IntervalCapsuleState& capsule,
    const IntervalVector3& capsuleTranslationVelocity,
    const NumericInterval& durationSeconds,
    const RootIsolationConfig& config = {}) noexcept {
    IntervalSphereCapsuleColliderQuery result{};
    result.query.colliderId = colliderId;

    if (ballId == colliderId || !sphere.isValid() || !capsule.isValid() ||
        !capsuleTranslationVelocity.isValid() || !durationSeconds.isValid() ||
        durationSeconds.lower < 0.0L) {
        result.query.status = IntervalColliderQueryStatus::InvalidInput;
        return result;
    }

    const auto toi = queryIntervalSphereCapsuleToi(
        sphere, capsule.segmentStart, capsule.segmentEnd,
        capsuleTranslationVelocity, capsule.radius, durationSeconds, config);

    if (toi.status == RootIsolationStatus::NoRoot) {
        result.query.status = IntervalColliderQueryStatus::NoHit;
        return result;
    }
    if (toi.status == RootIsolationStatus::InvalidInput) {
        result.query.status = IntervalColliderQueryStatus::InvalidInput;
        return result;
    }
    if (toi.status != RootIsolationStatus::RootBracket) {
        result.query.status = IntervalColliderQueryStatus::Uncertain;
        return result;
    }

    const auto impact = encloseIntervalSphereCapsuleImpact(
        sphere, capsule.segmentStart, capsule.segmentEnd,
        capsuleTranslationVelocity, capsule.radius, durationSeconds, toi);
    if (impact.status != RootIsolationStatus::RootBracket ||
        !impact.physicalTimeBracket.isValid()) {
        result.query.status = IntervalColliderQueryStatus::Uncertain;
        return result;
    }

    result.query.status = IntervalColliderQueryStatus::Hit;
    result.query.candidate = {
        impact.physicalTimeBracket, ballId, colliderId,
        IntervalWorldContactTarget::Player};
    result.impact = impact;
    return result;
}

}  // namespace footballsim::detail
