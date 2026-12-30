#include "FootballSimCore/Goal.h"

#include <cmath>
#include <limits>
#include <stdexcept>

namespace footballsim {

std::optional<GoalCrossingEvent> detectGoalCrossing(
    const Vec3& startCenter,
    const Vec3& endCenter,
    const double ballRadius,
    const GoalDefinition& goal) {
    if (!startCenter.isFinite() || !endCenter.isFinite() ||
        !std::isfinite(ballRadius) || ballRadius <= 0.0 ||
        goal.id == 0U || goal.defendingTeamId > 1U ||
        !std::isfinite(goal.planeX) ||
        (goal.outwardDirection != -1 && goal.outwardDirection != 1) ||
        !std::isfinite(goal.halfWidth) || goal.halfWidth <= 0.0 ||
        !std::isfinite(goal.groundHeight) ||
        !std::isfinite(goal.crossbarHeight) ||
        goal.crossbarHeight <= goal.groundHeight) {
        throw std::invalid_argument("goal crossing geometry is invalid");
    }

    // Work in a coordinate system where positive signed distance points out
    // of the pitch, independent of whether this is the +X or -X goal.
    const double startDistance =
        (startCenter.x - goal.planeX) * static_cast<double>(goal.outwardDirection);
    const double endDistance =
        (endCenter.x - goal.planeX) * static_cast<double>(goal.outwardDirection);
    if (!std::isfinite(startDistance) || !std::isfinite(endDistance)) {
        throw std::overflow_error("goal plane distance overflowed");
    }

    // Only an inside-to-outside crossing scores. A ball already beyond the
    // plane, moving inward, or remaining on the pitch cannot score here.
    if (startDistance >= ballRadius || endDistance < ballRadius) {
        return std::nullopt;
    }
    const double distanceDelta = endDistance - startDistance;
    if (!std::isfinite(distanceDelta) || distanceDelta <= 0.0) {
        throw std::overflow_error("goal crossing interval is invalid");
    }
    const double fraction = (ballRadius - startDistance) / distanceDelta;
    if (!std::isfinite(fraction) || fraction < 0.0 || fraction > 1.0) {
        throw std::overflow_error("goal crossing fraction is invalid");
    }

    const Vec3 crossing{
        std::lerp(startCenter.x, endCenter.x, fraction),
        std::lerp(startCenter.y, endCenter.y, fraction),
        std::lerp(startCenter.z, endCenter.z, fraction)
    };
    if (!crossing.isFinite()) {
        throw std::overflow_error("goal crossing position overflowed");
    }

    // Require the whole sphere to clear the posts and crossbar; touching the
    // geometric limits is valid, while any overlap with a post/bar is not.
    if (std::abs(crossing.y) + ballRadius > goal.halfWidth ||
        crossing.z - ballRadius < goal.groundHeight ||
        crossing.z + ballRadius > goal.crossbarHeight) {
        return std::nullopt;
    }

    return GoalCrossingEvent{
        goal.id,
        goal.defendingTeamId,
        fraction,
        crossing
    };
}

std::optional<GoalCrossingEvent> detectGoalCrossing(
    const BallTrajectorySegment& segment,
    const double ballRadius,
    const GoalDefinition& goal) {
    const auto& start = segment.start;
    if (!start.position.isFinite() || !start.velocity.isFinite() ||
        !segment.end.position.isFinite() || !segment.end.velocity.isFinite() ||
        !segment.acceleration.isFinite() ||
        !std::isfinite(segment.startTimeSeconds) || segment.startTimeSeconds < 0.0 ||
        !std::isfinite(segment.durationSeconds) || segment.durationSeconds <= 0.0 ||
        !std::isfinite(ballRadius) || ballRadius <= 0.0 ||
        goal.id == 0U || goal.defendingTeamId > 1U ||
        !std::isfinite(goal.planeX) ||
        (goal.outwardDirection != -1 && goal.outwardDirection != 1) ||
        !std::isfinite(goal.halfWidth) || goal.halfWidth <= 0.0 ||
        !std::isfinite(goal.groundHeight) ||
        !std::isfinite(goal.crossbarHeight) ||
        goal.crossbarHeight <= goal.groundHeight) {
        throw std::invalid_argument("goal trajectory or geometry is invalid");
    }

    const long double direction = static_cast<long double>(goal.outwardDirection);
    const long double d0 =
        (static_cast<long double>(start.position.x) - goal.planeX) * direction;
    const long double velocity = static_cast<long double>(start.velocity.x) * direction;
    const long double acceleration =
        static_cast<long double>(segment.acceleration.x) * direction;
    if (!std::isfinite(d0) || !std::isfinite(velocity) || !std::isfinite(acceleration)) {
        throw std::overflow_error("goal trajectory plane coefficients overflowed");
    }
    const long double fullClearanceDistance = d0 - static_cast<long double>(ballRadius);
    if (fullClearanceDistance >= 0.0L) return std::nullopt;

    const long double duration = segment.durationSeconds;
    const long double quadratic = 0.5L * acceleration;
    const long double planeConstant = fullClearanceDistance;
    long double roots[2]{};
    std::size_t rootCount = 0U;
    if (quadratic == 0.0L) {
        if (velocity > 0.0L) roots[rootCount++] = -planeConstant / velocity;
    } else {
        const long double discriminant = velocity * velocity - 4.0L * quadratic * planeConstant;
        if (!std::isfinite(discriminant)) {
            throw std::overflow_error("goal trajectory discriminant overflowed");
        }
        if (discriminant >= 0.0L) {
            const long double squareRoot = std::sqrt(discriminant);
            const long double q = -0.5L *
                (velocity + std::copysign(squareRoot, velocity));
            if (q == 0.0L) {
                roots[rootCount++] = -velocity / (2.0L * quadratic);
            } else {
                roots[rootCount++] = q / quadratic;
                roots[rootCount++] = planeConstant / q;
            }
        }
    }

    long double crossingTime = std::numeric_limits<long double>::infinity();
    for (std::size_t i = 0; i < rootCount; ++i) {
        const long double t = roots[i];
        const long double outwardSpeed = velocity + 2.0L * quadratic * t;
        if (t >= 0.0L && t <= duration &&
            (outwardSpeed > 0.0L || (t == 0.0L && outwardSpeed == 0.0L && quadratic > 0.0L)) &&
            t < crossingTime) {
            crossingTime = t;
        }
    }
    if (!std::isfinite(crossingTime)) return std::nullopt;

    const long double fractionWide = crossingTime / duration;
    const long double x = static_cast<long double>(start.position.x) +
        static_cast<long double>(start.velocity.x) * crossingTime +
        0.5L * static_cast<long double>(segment.acceleration.x) *
            crossingTime * crossingTime;
    const long double y = static_cast<long double>(start.position.y) +
        static_cast<long double>(start.velocity.y) * crossingTime +
        0.5L * static_cast<long double>(segment.acceleration.y) *
            crossingTime * crossingTime;
    const long double z = static_cast<long double>(start.position.z) +
        static_cast<long double>(start.velocity.z) * crossingTime +
        0.5L * static_cast<long double>(segment.acceleration.z) *
            crossingTime * crossingTime;
    const Vec3 crossing{static_cast<double>(x), static_cast<double>(y), static_cast<double>(z)};
    const double fraction = static_cast<double>(fractionWide);
    if (!std::isfinite(fraction) || fraction < 0.0 || fraction > 1.0 ||
        !crossing.isFinite()) {
        throw std::overflow_error("goal trajectory crossing position overflowed");
    }
    if (std::abs(crossing.y) + ballRadius > goal.halfWidth ||
        crossing.z - ballRadius < goal.groundHeight ||
        crossing.z + ballRadius > goal.crossbarHeight) {
        return std::nullopt;
    }
    return GoalCrossingEvent{goal.id, goal.defendingTeamId, fraction, crossing};
}

}  // namespace footballsim
