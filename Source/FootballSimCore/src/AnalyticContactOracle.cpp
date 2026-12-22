#include "FootballSimCore/AnalyticContactOracle.h"

#include <algorithm>
#include <cmath>
#include <limits>

namespace footballsim::validation {
namespace {

AnalyticToiResult hitAt(long double time, long double gap, long double velocity,
                        long double halfAcceleration) noexcept {
    const long double derivative = velocity + 2.0L * halfAcceleration * time;
    const long double scale = std::abs(gap) + std::abs(velocity * time) +
                              std::abs(halfAcceleration * time * time);
    const long double denominator = std::max(
        std::abs(derivative), std::sqrt(std::numeric_limits<long double>::epsilon()));
    const long double error = 64.0L * std::numeric_limits<long double>::epsilon() *
                              (1.0L + std::abs(time)) * (1.0L + scale / denominator);
    const double t = static_cast<double>(time);
    const double bound = static_cast<double>(error);
    if (!std::isfinite(t) || !std::isfinite(bound))
        return {AnalyticToiStatus::Uncertain, 0.0, 0.0};
    return {AnalyticToiStatus::Hit, t, bound};
}

}  // namespace

AnalyticToiResult solveAnalyticOneDimensionalToi(
    double initialGap,
    double relativeNormalVelocity,
    double relativeNormalAcceleration,
    double durationSeconds
) noexcept {
    if (!std::isfinite(initialGap) || !std::isfinite(relativeNormalVelocity) ||
        !std::isfinite(relativeNormalAcceleration) ||
        !std::isfinite(durationSeconds) || durationSeconds <= 0.0) {
        return {AnalyticToiStatus::InvalidInput, 0.0, 0.0};
    }

    if (initialGap < 0.0)
        return hitAt(0.0L, initialGap, relativeNormalVelocity,
                     0.5L * relativeNormalAcceleration);

    const long double c = static_cast<long double>(initialGap);
    const long double b = static_cast<long double>(relativeNormalVelocity);
    const long double a = 0.5L * static_cast<long double>(relativeNormalAcceleration);
    const long double duration = static_cast<long double>(durationSeconds);

    if (a == 0.0L) {
        if (b >= 0.0L)
            return {AnalyticToiStatus::NoHit, 0.0, 0.0};
        const long double root = -c / b;
        if (!std::isfinite(root))
            return {AnalyticToiStatus::Uncertain, 0.0, 0.0};
        if (root < 0.0L || root > duration)
            return {AnalyticToiStatus::NoHit, 0.0, 0.0};
        return hitAt(root, c, b, a);
    }

    const long double bb = b * b;
    const long double fourAc = 4.0L * a * c;
    const long double discriminant = bb - fourAc;
    if (!std::isfinite(discriminant))
        return {AnalyticToiStatus::Uncertain, 0.0, 0.0};

    const long double uncertaintyBand =
        64.0L * std::numeric_limits<long double>::epsilon() *
        (std::abs(bb) + std::abs(fourAc) + 1.0L);
    if (discriminant < -uncertaintyBand)
        return {AnalyticToiStatus::NoHit, 0.0, 0.0};
    if (std::abs(discriminant) <= uncertaintyBand && discriminant != 0.0L)
        return {AnalyticToiStatus::Uncertain, 0.0, 0.0};
    if (discriminant < 0.0L)
        return {AnalyticToiStatus::NoHit, 0.0, 0.0};

    const long double rootDiscriminant = std::sqrt(discriminant);
    long double roots[2]{};
    if (rootDiscriminant == 0.0L) {
        roots[0] = -b / (2.0L * a);
        roots[1] = roots[0];
    } else {
        const long double q = -0.5L * (b + std::copysign(rootDiscriminant, b));
        if (q == 0.0L)
            return {AnalyticToiStatus::Uncertain, 0.0, 0.0};
        roots[0] = q / a;
        roots[1] = c / q;
    }
    if (roots[1] < roots[0])
        std::swap(roots[0], roots[1]);

    for (const long double root : roots) {
        if (!std::isfinite(root))
            return {AnalyticToiStatus::Uncertain, 0.0, 0.0};
        if (root < 0.0L || root > duration)
            continue;
        const long double derivative = b + 2.0L * a * root;
        // At t=0, a separating touch is not an impact. It may still have a
        // later positive root, which is examined on the next loop iteration.
        if (root == 0.0L && derivative > 0.0L)
            continue;
        if (root == 0.0L && derivative == 0.0L && a > 0.0L)
            continue;
        return hitAt(root, c, b, a);
    }

    return {AnalyticToiStatus::NoHit, 0.0, 0.0};
}

}  // namespace footballsim::validation
