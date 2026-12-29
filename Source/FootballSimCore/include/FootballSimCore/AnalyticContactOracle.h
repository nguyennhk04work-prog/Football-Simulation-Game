#pragma once

namespace footballsim::validation {

enum class AnalyticToiStatus {
    Hit,
    NoHit,
    Uncertain,
    InvalidInput
};

struct AnalyticToiResult {
    AnalyticToiStatus status{AnalyticToiStatus::Uncertain};
    double timeSeconds{};
    // Floating-point error estimate for a simple, well-conditioned root.
    // This is not an interval certificate and must not be treated as one.
    double estimatedAbsoluteErrorBound{};
};

// Independent one-dimensional reference oracle for signed clearance:
// gap(t) = initialGap + relativeNormalVelocity*t
//                    + 0.5*relativeNormalAcceleration*t*t.
// A Hit is the earliest inward crossing (or a grazing root) in [0,duration].
// Initial penetration is reported at t=0. A separating initial touch is skipped
// unless the trajectory later returns to contact. Near-degenerate discriminants
// fail closed as Uncertain rather than inventing a root.
[[nodiscard]] AnalyticToiResult solveAnalyticOneDimensionalToi(
    double initialGap,
    double relativeNormalVelocity,
    double relativeNormalAcceleration,
    double durationSeconds
) noexcept;

}  // namespace footballsim::validation
