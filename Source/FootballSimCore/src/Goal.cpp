#include "FootballSimCore/Goal.h"

#include <cmath>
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
    if (startDistance > 0.0 || endDistance <= 0.0) {
        return std::nullopt;
    }
    const double distanceDelta = endDistance - startDistance;
    if (!std::isfinite(distanceDelta) || distanceDelta <= 0.0) {
        throw std::overflow_error("goal crossing interval is invalid");
    }
    const double fraction = -startDistance / distanceDelta;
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

}  // namespace footballsim
