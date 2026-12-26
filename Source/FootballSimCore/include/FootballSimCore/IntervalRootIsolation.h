#pragma once

#include "FootballSimCore/IntervalPolynomial.h"

#include <cmath>
#include <cstddef>
#include <vector>

namespace footballsim::detail {

enum class RootIsolationStatus {
    NoRoot,
    RootBracket,
    Uncertain,
    InvalidInput
};

struct RootIsolationConfig {
    std::size_t maxSubdivisions{4096};
    std::size_t maxDepth{80};
    long double maximumBracketWidth{1.0e-12L};
    bool allowIntervalCoefficientProbe{false};
};

struct RootIsolationResult {
    RootIsolationStatus status{RootIsolationStatus::Uncertain};
    long double lower{};
    long double upper{};
    std::size_t processedIntervals{};
};

namespace root_isolation_detail {

[[nodiscard]] inline int certifiedSign(const NumericInterval& value) noexcept {
    if (value.upper < 0.0L) return -1;
    if (value.lower > 0.0L) return 1;
    return 0;
}

struct WorkItem {
    NumericInterval domain;
    std::size_t depth{};
};

}  // namespace root_isolation_detail

// Finds the earliest certifiable sign-changing root bracket on a closed domain.
// Intervals whose polynomial enclosure excludes zero are safely discarded.
// Tangencies, endpoint roots, arithmetic uncertainty and exhausted budgets are
// deliberately reported as Uncertain rather than guessed as Hit or NoRoot.
[[nodiscard]] inline RootIsolationResult isolateEarliestPolynomialRoot(
    const IntervalPolynomial& polynomial,
    const NumericInterval& domain,
    const RootIsolationConfig& config = {}) {
    using root_isolation_detail::WorkItem;
    if (!domain.isValid() || config.maxSubdivisions == 0U ||
        config.maxDepth == 0U || !std::isfinite(config.maximumBracketWidth) ||
        config.maximumBracketWidth <= 0.0L) {
        return {RootIsolationStatus::InvalidInput, 0.0L, 0.0L, 0U};
    }
    for (const auto& coefficient : polynomial) {
        if (!coefficient.isValid()) {
            return {RootIsolationStatus::InvalidInput, 0.0L, 0.0L, 0U};
        }
    }
    if (!intervalEnvironmentSupported()) {
        return {RootIsolationStatus::Uncertain, domain.lower, domain.upper, 0U};
    }

    // An exact zero constant coefficient proves a root at normalized time zero.
    if (domain.lower == 0.0L && polynomial[0].lower == 0.0L &&
        polynomial[0].upper == 0.0L) {
        return {RootIsolationStatus::RootBracket, 0.0L, 0.0L, 0U};
    }

    std::vector<WorkItem> work;
    work.push_back({domain, 0U});
    std::size_t processed = 0U;

    while (!work.empty()) {
        if (processed >= config.maxSubdivisions) {
            return {RootIsolationStatus::Uncertain, work.back().domain.lower,
                    work.back().domain.upper, processed};
        }

        const WorkItem item = work.back();
        work.pop_back();
        ++processed;

        const auto enclosure = evaluatePolynomialInterval(polynomial, item.domain);
        if (!enclosure) {
            return {RootIsolationStatus::Uncertain, item.domain.lower,
                    item.domain.upper, processed};
        }
        if (!enclosure->containsZero()) continue;

        const auto leftValue = evaluatePolynomialInterval(
            polynomial, {item.domain.lower, item.domain.lower});
        const auto rightValue = evaluatePolynomialInterval(
            polynomial, {item.domain.upper, item.domain.upper});
        if (!leftValue || !rightValue) {
            return {RootIsolationStatus::Uncertain, item.domain.lower,
                    item.domain.upper, processed};
        }

        const auto exactLeftSign = evaluatePolynomialPointExactSign(
            polynomial, item.domain.lower);
        const auto exactRightSign = evaluatePolynomialPointExactSign(
            polynomial, item.domain.upper);
        const int leftSign = exactLeftSign.value_or(
            root_isolation_detail::certifiedSign(*leftValue));
        const int rightSign = exactRightSign.value_or(
            root_isolation_detail::certifiedSign(*rightValue));
        const long double width = item.domain.upper - item.domain.lower;

        bool hasIntervalCoefficients = false;
        for (const auto& coefficient : polynomial) {
            hasIntervalCoefficients = hasIntervalCoefficients ||
                coefficient.lower != coefficient.upper;
        }

        const auto derivative = derivativePolynomialInterval(polynomial);
        if (!derivative) {
            return {RootIsolationStatus::Uncertain, item.domain.lower,
                    item.domain.upper, processed};
        }
        const auto derivativeEnclosure = evaluatePolynomialInterval(*derivative, item.domain);
        if (!derivativeEnclosure) {
            return {RootIsolationStatus::Uncertain, item.domain.lower,
                    item.domain.upper, processed};
        }

        // Interval Newton contracts the complete root set for interval-valued
        // coefficients without selecting representative coefficients. When
        // the derivative enclosure excludes zero, every root in this parent
        // interval must lie in m - f(m)/f'(X). A strict endpoint sign change
        // on the contracted interval then certifies the unique root while
        // retaining the full coefficient uncertainty.
        if (config.allowIntervalCoefficientProbe &&
            !derivativeEnclosure->containsZero() &&
            hasIntervalCoefficients) {
            const long double midpoint =
                item.domain.lower + (item.domain.upper - item.domain.lower) * 0.5L;
            const auto midpointValue = evaluatePolynomialInterval(
                polynomial, {midpoint, midpoint});
            const auto newtonQuotient = midpointValue
                ? intervalDivide(*midpointValue, *derivativeEnclosure)
                : std::nullopt;
            const auto newtonImage = newtonQuotient
                ? intervalSubtract({midpoint, midpoint}, *newtonQuotient)
                : std::nullopt;
            if (newtonImage) {
                const NumericInterval contracted{
                    std::max(item.domain.lower, newtonImage->lower),
                    std::min(item.domain.upper, newtonImage->upper)};
                if (contracted.isValid() &&
                    contracted.upper - contracted.lower <= config.maximumBracketWidth) {
                    const auto contractedDerivative = evaluatePolynomialInterval(
                        *derivative, contracted);
                    const auto contractedLeft = evaluatePolynomialInterval(
                        polynomial, {contracted.lower, contracted.lower});
                    const auto contractedRight = evaluatePolynomialInterval(
                        polynomial, {contracted.upper, contracted.upper});
                    if (contractedDerivative && !contractedDerivative->containsZero() &&
                        contractedLeft && contractedRight) {
                        const int contractedLeftSign =
                            root_isolation_detail::certifiedSign(*contractedLeft);
                        const int contractedRightSign =
                            root_isolation_detail::certifiedSign(*contractedRight);
                        if (contractedLeftSign != 0 && contractedRightSign != 0 &&
                            contractedLeftSign != contractedRightSign) {
                            return {RootIsolationStatus::RootBracket,
                                contracted.lower, contracted.upper, processed};
                        }
                    }
                }
            }
        }

        // A subdivision boundary can coincide exactly with a root. A zero
        // endpoint alone is not enough: an earlier root could exist elsewhere
        // in this interval. If the derivative enclosure excludes zero, the
        // polynomial is strictly monotone throughout the interval, proving
        // that this endpoint root is the unique (and therefore earliest) root
        // in the interval. Only exact point-zero endpoint evaluations qualify;
        // interval evaluations that merely contain zero remain unresolved.
        const bool exactLeftRoot = exactLeftSign && *exactLeftSign == 0;
        const bool exactRightRoot = exactRightSign && *exactRightSign == 0;
        // A sign change proves existence, but not uniqueness: a narrow
        // interval can still contain multiple roots. Require a derivative
        // enclosure that excludes zero before returning a certified bracket,
        // so the bracket contains exactly one root and cannot hide an earlier
        // crossing.
        if (!derivativeEnclosure->containsZero() &&
            leftSign != 0 && rightSign != 0 && leftSign != rightSign &&
            width <= config.maximumBracketWidth) {
            return {RootIsolationStatus::RootBracket, item.domain.lower,
                    item.domain.upper, processed};
        }

        if (!derivativeEnclosure->containsZero() &&
            (exactLeftRoot || exactRightRoot)) {
            const long double root = exactLeftRoot
                ? item.domain.lower : item.domain.upper;
            return {RootIsolationStatus::RootBracket, root, root, processed};
        }

        if (!derivativeEnclosure->containsZero() && leftSign != 0 &&
            leftSign == rightSign) {
            continue;
        }

        // Outward-rounded coefficient construction can make an exact
        // subdivision-boundary root appear as an interval containing zero,
        // rather than an exact point root. If strict monotonicity is proven,
        // probe symmetrically across either subdivision boundary. The probe
        // may span the adjacent work item, but remains inside the caller's
        // domain and is itself a certified sign-changing root bracket.
        if (config.allowIntervalCoefficientProbe && hasIntervalCoefficients &&
            !derivativeEnclosure->containsZero()) {
            const long double probeRadius = config.maximumBracketWidth * 0.25L;
            const auto tryBoundaryProbe = [&](long double boundary)
                -> std::optional<RootIsolationResult> {
                const long double probeLower = std::max(domain.lower, boundary - probeRadius);
                const long double probeUpper = std::min(domain.upper, boundary + probeRadius);
                if (!(probeUpper > probeLower) ||
                    probeUpper - probeLower > config.maximumBracketWidth) {
                    return std::nullopt;
                }
                const auto probeDerivative = evaluatePolynomialInterval(
                    *derivative, {probeLower, probeUpper});
                if (!probeDerivative || probeDerivative->containsZero()) {
                    return std::nullopt;
                }
                const auto probeLeft = evaluatePolynomialInterval(
                    polynomial, {probeLower, probeLower});
                const auto probeRight = evaluatePolynomialInterval(
                    polynomial, {probeUpper, probeUpper});
                if (!probeLeft || !probeRight) return std::nullopt;
                const int probeLeftSign = root_isolation_detail::certifiedSign(*probeLeft);
                const int probeRightSign = root_isolation_detail::certifiedSign(*probeRight);
                if (probeLeftSign == 0 || probeRightSign == 0 ||
                    probeLeftSign == probeRightSign) {
                    return std::nullopt;
                }
                return RootIsolationResult{RootIsolationStatus::RootBracket,
                    probeLower, probeUpper, processed};
            };
            if (const auto root = tryBoundaryProbe(item.domain.lower)) return *root;
            if (const auto root = tryBoundaryProbe(item.domain.upper)) return *root;
        }

        // For interval-valued coefficients, exact point-sign evaluation is
        // unavailable. When the derivative enclosure proves strict monotonicity
        // over this parent interval, a narrow sign-changing probe around its
        // midpoint can certify a root without selecting scalar coefficients.
        // Keep this path out of point-coefficient polynomials, whose exact
        // endpoint handling is already covered above.
        if (config.allowIntervalCoefficientProbe && hasIntervalCoefficients &&
            !derivativeEnclosure->containsZero() &&
            width > config.maximumBracketWidth) {
            const long double split = item.domain.lower + width * 0.5L;
            // Leave representational headroom so the rounded endpoints remain strictly
            // inside the configured maximum bracket width at nonzero normalized times.
            const long double probeRadius = config.maximumBracketWidth * 0.25L;
            const long double probeLower = std::max(item.domain.lower, split - probeRadius);
            const long double probeUpper = std::min(item.domain.upper, split + probeRadius);
            if (probeUpper > probeLower) {
                const auto probeLeft = evaluatePolynomialInterval(
                    polynomial, {probeLower, probeLower});
                const auto probeRight = evaluatePolynomialInterval(
                    polynomial, {probeUpper, probeUpper});
                if (!probeLeft || !probeRight) {
                    return {RootIsolationStatus::Uncertain, probeLower, probeUpper, processed};
                }
                const int probeLeftSign = root_isolation_detail::certifiedSign(*probeLeft);
                const int probeRightSign = root_isolation_detail::certifiedSign(*probeRight);
                if (probeLeftSign != 0 && probeRightSign != 0 &&
                    probeLeftSign != probeRightSign) {
                    return {RootIsolationStatus::RootBracket, probeLower, probeUpper, processed};
                }
            }
        }

        if (item.depth >= config.maxDepth || width <= config.maximumBracketWidth) {
            return {RootIsolationStatus::Uncertain, item.domain.lower,
                    item.domain.upper, processed};
        }

        const long double midpoint =
            item.domain.lower + (item.domain.upper - item.domain.lower) * 0.5L;
        if (!(midpoint > item.domain.lower && midpoint < item.domain.upper)) {
            return {RootIsolationStatus::Uncertain, item.domain.lower,
                    item.domain.upper, processed};
        }

        // LIFO: push right first so the left/earlier time interval is processed first.
        work.push_back({{midpoint, item.domain.upper}, item.depth + 1U});
        work.push_back({{item.domain.lower, midpoint}, item.depth + 1U});
    }

    return {RootIsolationStatus::NoRoot, domain.lower, domain.upper, processed};
}

}  // namespace footballsim::detail
