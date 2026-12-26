#pragma once

#include "FootballSimCore/IntervalSphereCapsuleRootIsolation.h"

namespace footballsim::detail {

struct IntervalSphereCapsuleToiResult {
    RootIsolationStatus status{RootIsolationStatus::Uncertain};
    CapsuleFeatureRegion feature{CapsuleFeatureRegion::Uncertain};
    NumericInterval normalizedTimeBracket{};
    bool initialOverlap{false};
    IntervalSphereCapsuleRootResult featureRoots{};
};

// Interval-input sphere-versus-translating-capsule TOI query. The capsule
// endpoints share one translation velocity; rotation, deformation and
// independent endpoint motion are outside this query's supported model.
//
// Initial state is classified independently before searching future roots:
// strict separation proceeds to root isolation, strict overlap reports t=0,
// while tangency or a feature-boundary ambiguity fails closed as Uncertain.
// Every future candidate retains its certified normalized-time bracket.
[[nodiscard]] inline IntervalSphereCapsuleToiResult
queryIntervalSphereCapsuleToi(
    const IntervalAuthoritativeBodyState& sphere,
    const IntervalVector3& capsuleStart,
    const IntervalVector3& capsuleEnd,
    const IntervalVector3& capsuleTranslationVelocity,
    const NumericInterval& capsuleRadius,
    const NumericInterval& durationSeconds,
    const RootIsolationConfig& config = {}) {
    if (!intervalEnvironmentSupported()) {
        return {RootIsolationStatus::Uncertain};
    }
    if (!sphere.isValid() || !capsuleStart.isValid() ||
        !capsuleEnd.isValid() || !capsuleTranslationVelocity.isValid() ||
        !capsuleRadius.isValid() || capsuleRadius.lower <= 0.0L ||
        !durationSeconds.isValid() || durationSeconds.lower < 0.0L) {
        return {RootIsolationStatus::InvalidInput};
    }

    const auto polynomials = buildIntervalSphereCapsuleFeaturePolynomials(
        sphere, capsuleStart, capsuleEnd, capsuleTranslationVelocity,
        capsuleRadius, durationSeconds);
    if (!polynomials) return {RootIsolationStatus::Uncertain};
    if (polynomials->segmentLengthSquared.lower <= 0.0L) {
        return {RootIsolationStatus::Uncertain};
    }

    const NumericInterval initialTime{0.0L, 0.0L};
    const CapsuleFeatureRegion initialFeature =
        classifyCapsuleFeatureOverBracket(*polynomials, initialTime);
    if (initialFeature == CapsuleFeatureRegion::Uncertain) {
        return {RootIsolationStatus::Uncertain};
    }

    const IntervalPolynomial* initialEquation = nullptr;
    switch (initialFeature) {
        case CapsuleFeatureRegion::CapA: initialEquation = &polynomials->capA; break;
        case CapsuleFeatureRegion::Body: initialEquation = &polynomials->body; break;
        case CapsuleFeatureRegion::CapB: initialEquation = &polynomials->capB; break;
        case CapsuleFeatureRegion::Uncertain: break;
    }
    if (initialEquation == nullptr) return {RootIsolationStatus::Uncertain};

    const auto initialClearance =
        evaluatePolynomialInterval(*initialEquation, initialTime);
    if (!initialClearance) return {RootIsolationStatus::Uncertain};
    if (initialClearance->upper < 0.0L) {
        IntervalSphereCapsuleRootResult roots{};
        roots.status = RootIsolationStatus::RootBracket;
        roots.feature = initialFeature;
        roots.normalizedTimeBracket = initialTime;
        return {RootIsolationStatus::RootBracket, initialFeature,
                initialTime, true, roots};
    }
    if (initialClearance->lower <= 0.0L) {
        return {RootIsolationStatus::Uncertain};
    }

    const auto roots = isolateEarliestIntervalSphereCapsuleFeatureRoot(
        *polynomials, {0.0L, 1.0L}, config);
    if (roots.status != RootIsolationStatus::RootBracket) {
        return {roots.status, CapsuleFeatureRegion::Uncertain,
                roots.normalizedTimeBracket, false, roots};
    }
    return {RootIsolationStatus::RootBracket, roots.feature,
            roots.normalizedTimeBracket, false, roots};
}


struct IntervalSphereCapsuleImpactEnclosure {
    RootIsolationStatus status{RootIsolationStatus::Uncertain};
    NumericInterval physicalTimeBracket{};
    IntervalAuthoritativeBodyState sphereAtImpact{};
    IntervalVector3 capsuleStartAtImpact{};
    IntervalVector3 capsuleEndAtImpact{};
    IntervalContactGeometry contact{};
};

// Propagates all participants over the complete certified TOI bracket.
// No representative time is selected; unresolved contact geometry fails closed.
[[nodiscard]] inline IntervalSphereCapsuleImpactEnclosure
encloseIntervalSphereCapsuleImpact(
    const IntervalAuthoritativeBodyState& sphere,
    const IntervalVector3& capsuleStart,
    const IntervalVector3& capsuleEnd,
    const IntervalVector3& capsuleTranslationVelocity,
    const NumericInterval& capsuleRadius,
    const NumericInterval& durationSeconds,
    const IntervalSphereCapsuleToiResult& toi) noexcept {
    if (toi.status != RootIsolationStatus::RootBracket ||
        toi.feature == CapsuleFeatureRegion::Uncertain ||
        !sphere.isValid() || !capsuleStart.isValid() ||
        !capsuleEnd.isValid() || !capsuleTranslationVelocity.isValid() ||
        !capsuleRadius.isValid() || capsuleRadius.lower <= 0.0L ||
        !durationSeconds.isValid() || durationSeconds.lower < 0.0L ||
        !toi.normalizedTimeBracket.isValid() ||
        toi.normalizedTimeBracket.lower < 0.0L ||
        toi.normalizedTimeBracket.upper > 1.0L) {
        return {RootIsolationStatus::Uncertain};
    }
    const auto physicalTime = intervalMultiply(
        toi.normalizedTimeBracket, durationSeconds);
    if (!physicalTime || physicalTime->lower < 0.0L)
        return {RootIsolationStatus::Uncertain};
    auto sphereAtImpact =
        advanceIntervalAuthoritativeBody(sphere, *physicalTime);
    const bool capsuleIsStatic =
        capsuleTranslationVelocity.x.lower == 0.0L &&
        capsuleTranslationVelocity.x.upper == 0.0L &&
        capsuleTranslationVelocity.y.lower == 0.0L &&
        capsuleTranslationVelocity.y.upper == 0.0L &&
        capsuleTranslationVelocity.z.lower == 0.0L &&
        capsuleTranslationVelocity.z.upper == 0.0L;
    // Preserve exact shared coordinates when both the sphere and a static
    // capsule are provably stationary on an axis. Interval multiplication of
    // exact zero by a time bracket can otherwise introduce subnormal outward
    // rounding, hiding an exact axial contact normal from the geometry solver.
    if (sphereAtImpact && capsuleIsStatic) {
        NumericInterval* impactPosition[] = {
            &sphereAtImpact->motion.position.x,
            &sphereAtImpact->motion.position.y,
            &sphereAtImpact->motion.position.z};
        const NumericInterval* initialPosition[] = {
            &sphere.motion.position.x, &sphere.motion.position.y,
            &sphere.motion.position.z};
        const NumericInterval* initialVelocity[] = {
            &sphere.motion.velocity.x, &sphere.motion.velocity.y,
            &sphere.motion.velocity.z};
        const NumericInterval* initialAcceleration[] = {
            &sphere.acceleration.x, &sphere.acceleration.y,
            &sphere.acceleration.z};
        const NumericInterval* start[] = {
            &capsuleStart.x, &capsuleStart.y, &capsuleStart.z};
        const NumericInterval* end[] = {
            &capsuleEnd.x, &capsuleEnd.y, &capsuleEnd.z};
        for (std::size_t i = 0; i < 3; ++i) {
            const bool stationaryCoordinate =
                initialVelocity[i]->lower == 0.0L &&
                initialVelocity[i]->upper == 0.0L &&
                initialAcceleration[i]->lower == 0.0L &&
                initialAcceleration[i]->upper == 0.0L;
            const bool sharedExactCoordinate =
                initialPosition[i]->lower == initialPosition[i]->upper &&
                start[i]->lower == start[i]->upper &&
                end[i]->lower == end[i]->upper &&
                initialPosition[i]->lower == start[i]->lower &&
                initialPosition[i]->lower == end[i]->lower;
            if (stationaryCoordinate && sharedExactCoordinate)
                *impactPosition[i] = *initialPosition[i];
        }
    }
    const auto startAtImpact = capsuleIsStatic
        ? std::optional<IntervalVector3>{capsuleStart}
        : propagateLinearPosition(
            capsuleStart, capsuleTranslationVelocity, *physicalTime);
    const auto endAtImpact = capsuleIsStatic
        ? std::optional<IntervalVector3>{capsuleEnd}
        : propagateLinearPosition(
            capsuleEnd, capsuleTranslationVelocity, *physicalTime);
    if (!sphereAtImpact || !startAtImpact || !endAtImpact)
        return {RootIsolationStatus::Uncertain};
    const auto contact = encloseSphereCapsuleContactGeometry(
        sphereAtImpact->motion.position, *startAtImpact, *endAtImpact,
        capsuleRadius);
    if (!contact) return {RootIsolationStatus::Uncertain};

    // At a certified future TOI root, the sphere center lies on the capsule
    // surface along the enclosed contact normal. Intersect that geometric
    // witness with the free-flight enclosure to retain the contact constraint
    // instead of carrying the wider independent time-propagated position.
    // Initial overlap is excluded: an overlapping initial state is not a
    // surface-equality witness.
    if (!toi.initialOverlap) {
        const auto combinedRadius = intervalAdd(sphere.radius, capsuleRadius);
        if (!combinedRadius) return {RootIsolationStatus::Uncertain};
        NumericInterval* centerBounds[] = {
            &sphereAtImpact->motion.position.x,
            &sphereAtImpact->motion.position.y,
            &sphereAtImpact->motion.position.z};
        const NumericInterval* axisPoint[] = {
            &contact->capsuleAxisPoint.x,
            &contact->capsuleAxisPoint.y,
            &contact->capsuleAxisPoint.z};
        const NumericInterval* normal[] = {
            &contact->normal.x, &contact->normal.y, &contact->normal.z};
        for (std::size_t i = 0; i < 3; ++i) {
            const auto offset = intervalMultiply(*combinedRadius, *normal[i]);
            const auto geometricCenter = offset
                ? intervalAdd(*axisPoint[i], *offset) : std::nullopt;
            if (!geometricCenter) return {RootIsolationStatus::Uncertain};
            const long double lower = std::max(
                centerBounds[i]->lower, geometricCenter->lower);
            const long double upper = std::min(
                centerBounds[i]->upper, geometricCenter->upper);
            if (lower > upper) return {RootIsolationStatus::Uncertain};
            *centerBounds[i] = {lower, upper};
        }
    }
    return {RootIsolationStatus::RootBracket, *physicalTime,
            *sphereAtImpact, *startAtImpact, *endAtImpact, *contact};
}

}  // namespace footballsim::detail
