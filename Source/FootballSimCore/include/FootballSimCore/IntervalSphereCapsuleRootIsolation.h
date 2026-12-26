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

// Isolates the earliest root of each feature clearance polynomial, then accepts
// a candidate only when its complete bracket is certified to belong to that
// same geometric feature. Candidate ordering must be strict: overlapping
// brackets cannot establish a unique earliest impact and therefore fail closed.
//
// This deliberately conservative first slice does not skip a root that lies
// outside its feature domain: doing so would require proving that no later root
// in that same polynomial is the first valid feature event. Such a case returns
// Uncertain rather than incorrectly reporting NoHit or selecting a later root.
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

    std::optional<std::size_t> earliestIndex;
    for (std::size_t i = 0; i < equations.size(); ++i) {
        auto root = isolateEarliestPolynomialRoot(*equations[i],
                                                   normalizedDomain, config);
        const auto feature = root.status == RootIsolationStatus::RootBracket
            ? classifyCapsuleFeatureOverBracket(
                  polynomials, {root.lower, root.upper})
            : CapsuleFeatureRegion::Uncertain;
        // Store the actual classification as well as the isolated bracket so
        // callers/tests can inspect why a feature candidate was rejected.
        IntervalSphereCapsuleFeatureRoot candidate{feature, root};
        if (root.status == RootIsolationStatus::InvalidInput) {
            IntervalSphereCapsuleRootResult result{};
            result.status = RootIsolationStatus::InvalidInput;
            result.featureRoots[i] = candidate;
            return result;
        }
        if (root.status == RootIsolationStatus::Uncertain) {
            IntervalSphereCapsuleRootResult result{};
            result.status = RootIsolationStatus::Uncertain;
            result.featureRoots[i] = candidate;
            return result;
        }
        if (root.status == RootIsolationStatus::NoRoot) continue;
        if (feature != expectedFeatures[i]) {
            IntervalSphereCapsuleRootResult result{};
            result.status = RootIsolationStatus::Uncertain;
            result.featureRoots[i] = candidate;
            return result;
        }

        IntervalSphereCapsuleRootResult result{};
        result.featureRoots[i] = candidate;
        if (!earliestIndex) {
            earliestIndex = i;
            result.status = RootIsolationStatus::RootBracket;
            result.feature = expectedFeatures[i];
            result.normalizedTimeBracket = {root.lower, root.upper};
        } else {
            // The full implementation below is completed after collecting all
            // feature candidates; this branch is intentionally not used to
            // infer order from bracket midpoints.
            (void)earliestIndex;
        }
    }

    // Re-run only the compact ordering pass over the recorded roots. No scalar
    // representative or midpoint participates in the ordering decision.
    std::array<IntervalSphereCapsuleFeatureRoot, 3> candidates{};
    for (std::size_t i = 0; i < equations.size(); ++i) {
        const auto root = isolateEarliestPolynomialRoot(*equations[i],
                                                        normalizedDomain, config);
        if (root.status == RootIsolationStatus::Uncertain ||
            root.status == RootIsolationStatus::InvalidInput) {
            return {root.status, CapsuleFeatureRegion::Uncertain, {}, candidates};
        }
        const auto feature = root.status == RootIsolationStatus::RootBracket
            ? classifyCapsuleFeatureOverBracket(polynomials, {root.lower, root.upper})
            : CapsuleFeatureRegion::Uncertain;
        candidates[i] = {feature, root};
        if (root.status == RootIsolationStatus::RootBracket &&
            feature != expectedFeatures[i]) {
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
