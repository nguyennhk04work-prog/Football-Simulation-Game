#include "FootballSimCore/ShootingSelection.h"

#include <algorithm>
#include <cmath>
#include <limits>
#include <stdexcept>

namespace footballsim {
namespace {

[[nodiscard]] double distance(Vec2 a, Vec2 b) {
    if (!a.isFinite() || !b.isFinite()) {
        throw std::invalid_argument("shooting geometry must be finite");
    }
    const double value = std::hypot(a.x - b.x, a.y - b.y);
    if (!std::isfinite(value)) {
        throw std::overflow_error("shooting geometry distance overflowed");
    }
    return value;
}

[[nodiscard]] double pointToSegmentDistance(
    Vec2 point, Vec2 start, Vec2 end
) {
    const double dx = end.x - start.x;
    const double dy = end.y - start.y;
    const double lengthSquared = dx * dx + dy * dy;
    if (!std::isfinite(lengthSquared) || lengthSquared <= 0.0) {
        throw std::invalid_argument("shot segment must have finite non-zero length");
    }
    const double px = point.x - start.x;
    const double py = point.y - start.y;
    const double projection = (px * dx + py * dy) / lengthSquared;
    if (!std::isfinite(projection)) {
        throw std::overflow_error("shot-lane projection overflowed");
    }
    const double t = std::clamp(projection, 0.0, 1.0);
    const Vec2 closest{start.x + t * dx, start.y + t * dy};
    return distance(point, closest);
}

[[nodiscard]] bool better(
    const ShootingTargetSelection& candidate,
    const ShootingTargetSelection& current,
    double candidateCenterOffset,
    double currentCenterOffset
) noexcept {
    if (candidate.nearestOpponentClearance != current.nearestOpponentClearance) {
        if (!candidate.nearestOpponentClearance) return true;
        if (!current.nearestOpponentClearance) return false;
        return *candidate.nearestOpponentClearance > *current.nearestOpponentClearance;
    }
    if (candidateCenterOffset != currentCenterOffset) {
        return candidateCenterOffset < currentCenterOffset;
    }
    if (candidate.shotDistance != current.shotDistance) {
        return candidate.shotDistance < current.shotDistance;
    }
    return candidate.targetSampleIndex < current.targetSampleIndex;
}

}  // namespace

std::optional<ShootingTargetSelection> selectShootingTarget(
    const ShootingSelectionConfig& config,
    std::uint32_t shooterTeamId,
    Vec2 shooterPosition,
    const PlayerPerceptionSnapshot& perception
) {
    if (!shooterPosition.isFinite() || !config.attackDirection.isFinite() ||
        !config.goalPostA.isFinite() || !config.goalPostB.isFinite() ||
        !std::isfinite(config.minimumShotDistance) ||
        !std::isfinite(config.maximumShotDistance) ||
        !std::isfinite(config.minimumForwardProgress) ||
        !std::isfinite(config.minimumOpponentClearance) ||
        config.minimumShotDistance < 0.0 ||
        config.maximumShotDistance < config.minimumShotDistance ||
        config.minimumForwardProgress < 0.0 ||
        config.minimumOpponentClearance < 0.0 ||
        config.targetSampleCount < 2U) {
        throw std::invalid_argument("shooting selection configuration is invalid");
    }

    const double attackLength = distance({}, config.attackDirection);
    if (attackLength <= 0.0) {
        throw std::invalid_argument("shooting attack direction must be non-zero");
    }
    const Vec2 attackDirection{
        config.attackDirection.x / attackLength,
        config.attackDirection.y / attackLength
    };
    if (distance(config.goalPostA, config.goalPostB) <= 0.0) {
        throw std::invalid_argument("goal-mouth endpoints must be distinct");
    }

    std::optional<ShootingTargetSelection> best{};
    double bestCenterOffset = std::numeric_limits<double>::infinity();
    const double denominator = static_cast<double>(config.targetSampleCount - 1U);
    for (std::size_t index = 0U; index < config.targetSampleCount; ++index) {
        const double fraction = static_cast<double>(index) / denominator;
        const Vec2 target{
            config.goalPostA.x + (config.goalPostB.x - config.goalPostA.x) * fraction,
            config.goalPostA.y + (config.goalPostB.y - config.goalPostA.y) * fraction
        };
        if (!target.isFinite()) {
            throw std::overflow_error("shooting target interpolation overflowed");
        }
        const Vec2 displacement{
            target.x - shooterPosition.x,
            target.y - shooterPosition.y
        };
        const double shotDistance = distance(shooterPosition, target);
        if (shotDistance <= 0.0 ||
            shotDistance < config.minimumShotDistance ||
            shotDistance > config.maximumShotDistance) {
            continue;
        }
        const double forwardProgress =
            displacement.x * attackDirection.x + displacement.y * attackDirection.y;
        if (!std::isfinite(forwardProgress)) {
            throw std::overflow_error("shooting forward progress overflowed");
        }
        if (forwardProgress < config.minimumForwardProgress) {
            continue;
        }

        std::optional<double> nearestClearance{};
        for (const auto& opponent : perception.visiblePlayers) {
            if (opponent.teamId == shooterTeamId) continue;
            if (!opponent.relativePosition.isFinite()) {
                throw std::invalid_argument("perceived opponent position is invalid");
            }
            const Vec2 opponentPosition{
                shooterPosition.x + opponent.relativePosition.x,
                shooterPosition.y + opponent.relativePosition.y
            };
            if (!opponentPosition.isFinite()) {
                throw std::overflow_error("perceived opponent world position overflowed");
            }
            const double clearance =
                pointToSegmentDistance(opponentPosition, shooterPosition, target);
            if (!nearestClearance || clearance < *nearestClearance) {
                nearestClearance = clearance;
            }
        }
        if (nearestClearance &&
            *nearestClearance < config.minimumOpponentClearance) {
            continue;
        }

        const double centerOffset = std::abs(fraction - 0.5);
        const ShootingTargetSelection candidate{
            target, index, shotDistance, forwardProgress, nearestClearance
        };
        if (!best || better(candidate, *best, centerOffset, bestCenterOffset)) {
            best = candidate;
            bestCenterOffset = centerOffset;
        }
    }
    return best;
}

}  // namespace footballsim
