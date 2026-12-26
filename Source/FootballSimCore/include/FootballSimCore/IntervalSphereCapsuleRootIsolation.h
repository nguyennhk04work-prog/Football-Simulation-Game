#pragma once

#include "FootballSimCore/IntervalRootIsolation.h"
#include "FootballSimCore/IntervalSphereCapsulePolynomial.h"

#include <array>
#include <optional>

namespace footballsim::detail {

struct IntervalSphereCapsuleFeatureRoot {
    CapsuleFeatureRegion feature{CapsuleFeatureRegion::Uncertain};
    RootIsolationResult root{};
};

struct IntervalSphereCapsuleRootResult {
    RootIsolationStatus status{RootIsolationStatus::Uncertain};
    CapsuleFeatureRegion feature{CapsuleFeatureRegion::Uncertain};
    NumericInterval normalizedTimeBracket{};
    std::array<IntervalSphereCapsuleFeatureRoot, 3> featureRoots{};
};

// Each feature polynomial is isolated independently. A candidate is accepted
// only if its entire root bracket belongs to the matching capsule feature.
// Overlapping candidate brackets cannot establish a unique earliest impact.
//
// Conservative limitation: if a feature polynomial's earliest root is outside
// that feature's domain, this function returns Uncertain. It does not skip that
// root to search for a later feature-valid root without a proof that doing so
// preserves earliest-hit ordering.
[[nodiscard]] inline IntervalSphereCapsuleRootResult
isolateEarliestIntervalSphereCapsuleFeatureRoot(
    const IntervalSphereCapsuleFeaturePolynomials& polynomials,
    const NumericInterval& normalizedDomain = {0.0L, 1.0L},
    const RootIsolationConfig& config = {}) {
    if (!normalizedDomain.isValid() || normalizedDomain.lower < 0.0L ||
        normalizedDomain.upper > 1.0L ||
        !polynomials.segmentLengthSquared.isValid() ||
        polynomials.segmentLengthSquared.lower <= 0.0L) {
        return {RootIsolationStatus::InvalidInput,
                CapsuleFeatureRegion::Uncertain, {}, {}};
    }

    const std::array<const IntervalPolynomial*, 3> equations{
        &polynomials.capA, &polynomials.body, &polynomials.capB};
    const std::array<CapsuleFeatureRegion, 3> expectedFeatures{
        CapsuleFeatureRegion::CapA, CapsuleFeatureRegion::Body,
        CapsuleFeatureRegion::CapB};

    std::array<IntervalSphereCapsuleFeatureRoot, 3> candidates{};

    // If the complete search domain is proven to remain in one capsule
    // feature, roots of the other feature equations are geometrically
    // irrelevant. In particular, the body clearance polynomial can have
    // algebraic roots while the sphere is beyond an endpoint; those roots
    // must not make a valid cap impact uncertain. Restricting the search this
    // way is sound because the feature classifier covers the entire domain.
    const CapsuleFeatureRegion domainFeature =
        classifyCapsuleFeatureOverBracket(polynomials, normalizedDomain);
    const bool domainHasOneFeature =
        domainFeature != CapsuleFeatureRegion::Uncertain;

    for (std::size_t i = 0; i < equations.size(); ++i) {
        if (domainHasOneFeature && expectedFeatures[i] != domainFeature) {
            RootIsolationResult irrelevant{};
            irrelevant.status = RootIsolationStatus::NoRoot;
            irrelevant.lower = normalizedDomain.lower;
            irrelevant.upper = normalizedDomain.upper;
            candidates[i] = {CapsuleFeatureRegion::Uncertain, irrelevant};
            continue;
        }
        const auto root = isolateEarliestPolynomialRoot(
            *equations[i], normalizedDomain, config);
        if (root.status == RootIsolationStatus::InvalidInput ||
            root.status == RootIsolationStatus::Uncertain) {
            candidates[i] = {CapsuleFeatureRegion::Uncertain, root};
            return {root.status, CapsuleFeatureRegion::Uncertain, {}, candidates};
        }
        if (root.status == RootIsolationStatus::NoRoot) {
            candidates[i] = {CapsuleFeatureRegion::Uncertain, root};
            continue;
        }

        const auto feature = classifyCapsuleFeatureOverBracket(
            polynomials, {root.lower, root.upper});
        candidates[i] = {feature, root};
        if (feature != expectedFeatures[i]) {
            return {RootIsolationStatus::Uncertain,
                    CapsuleFeatureRegion::Uncertain, {}, candidates};
        }
    }

    std::optional<std::size_t> selected;
    for (std::size_t i = 0; i < candidates.size(); ++i) {
        if (candidates[i].root.status != RootIsolationStatus::RootBracket) continue;
        if (!selected) {
            selected = i;
            continue;
        }
        const auto& current = candidates[*selected].root;
        const auto& next = candidates[i].root;
        if (next.upper < current.lower) {
            selected = i;
        } else if (!(current.upper < next.lower)) {
            return {RootIsolationStatus::Uncertain,
                    CapsuleFeatureRegion::Uncertain, {}, candidates};
        }
    }

    if (!selected) {
        return {RootIsolationStatus::NoRoot, CapsuleFeatureRegion::Uncertain,
                normalizedDomain, candidates};
    }
    const auto& winner = candidates[*selected];
    return {RootIsolationStatus::RootBracket, expectedFeatures[*selected],
            {winner.root.lower, winner.root.upper}, candidates};
}

}  // namespace footballsim::detail
