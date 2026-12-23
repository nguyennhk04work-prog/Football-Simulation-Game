#include "FootballSimCore/PassSelection.h"

#include <cmath>
#include <stdexcept>

namespace footballsim {
namespace {

[[nodiscard]] double checkedDistance(const Vec2& value) {
    if (!value.isFinite()) {
        throw std::invalid_argument("pass selection relative position must be finite");
    }
    const double distance = std::hypot(value.x, value.y);
    if (!std::isfinite(distance)) {
        throw std::overflow_error("pass selection distance is not representable");
    }
    return distance;
}

[[nodiscard]] bool better(
    const PassTargetSelection& candidate,
    const PassTargetSelection& current
) noexcept {
    if (candidate.forwardProgress != current.forwardProgress) {
        return candidate.forwardProgress > current.forwardProgress;
    }
    if (candidate.nearestOpponentDistance != current.nearestOpponentDistance) {
        if (!candidate.nearestOpponentDistance) return true;
        if (!current.nearestOpponentDistance) return false;
        return *candidate.nearestOpponentDistance > *current.nearestOpponentDistance;
    }
    if (candidate.passDistance != current.passDistance) {
        return candidate.passDistance < current.passDistance;
    }
    return candidate.receiverPlayerId < current.receiverPlayerId;
}

}  // namespace

std::optional<PassTargetSelection> selectPassTarget(
    const PassSelectionConfig& config,
    std::uint32_t teamId,
    Vec2 passerPosition,
    const PlayerPerceptionSnapshot& perception
) {
    if (!passerPosition.isFinite() || !config.attackDirection.isFinite() ||
        !std::isfinite(config.minimumPassDistance) ||
        !std::isfinite(config.maximumPassDistance) ||
        !std::isfinite(config.minimumForwardProgress) ||
        !std::isfinite(config.minimumOpponentClearance) ||
        config.minimumPassDistance < 0.0 ||
        config.maximumPassDistance < config.minimumPassDistance ||
        config.minimumForwardProgress < 0.0 ||
        config.minimumOpponentClearance < 0.0) {
        throw std::invalid_argument("pass selection configuration is invalid");
    }
    const double directionLength = checkedDistance(config.attackDirection);
    if (directionLength <= 0.0) {
        throw std::invalid_argument("pass attack direction must be non-zero");
    }
    const Vec2 attackDirection{
        config.attackDirection.x / directionLength,
        config.attackDirection.y / directionLength
    };

    std::optional<PassTargetSelection> best{};
    for (const auto& teammate : perception.visiblePlayers) {
        if (teammate.teamId != teamId) {
            continue;
        }
        if (!teammate.relativePosition.isFinite() ||
            !std::isfinite(teammate.distance) || teammate.distance < 0.0) {
            throw std::invalid_argument("perceived teammate observation is invalid");
        }
        const double passDistance = checkedDistance(teammate.relativePosition);
        if (passDistance <= 0.0 ||
            passDistance < config.minimumPassDistance ||
            passDistance > config.maximumPassDistance) {
            continue;
        }

        const double forwardProgress =
            teammate.relativePosition.x * attackDirection.x +
            teammate.relativePosition.y * attackDirection.y;
        if (!std::isfinite(forwardProgress)) {
            throw std::overflow_error("pass forward progress is not representable");
        }
        if (forwardProgress < config.minimumForwardProgress) {
            continue;
        }

        std::optional<double> nearestOpponentDistance{};
        for (const auto& opponent : perception.visiblePlayers) {
            if (opponent.teamId == teamId) {
                continue;
            }
            if (!opponent.relativePosition.isFinite()) {
                throw std::invalid_argument("perceived opponent observation is invalid");
            }
            const Vec2 separation{
                opponent.relativePosition.x - teammate.relativePosition.x,
                opponent.relativePosition.y - teammate.relativePosition.y
            };
            const double clearance = checkedDistance(separation);
            if (!nearestOpponentDistance || clearance < *nearestOpponentDistance) {
                nearestOpponentDistance = clearance;
            }
        }
        if (nearestOpponentDistance &&
            *nearestOpponentDistance < config.minimumOpponentClearance) {
            continue;
        }

        const Vec2 targetPosition{
            passerPosition.x + teammate.relativePosition.x,
            passerPosition.y + teammate.relativePosition.y
        };
        if (!targetPosition.isFinite()) {
            throw std::overflow_error("pass target world position overflowed");
        }
        const PassTargetSelection candidate{
            teammate.playerId,
            targetPosition,
            passDistance,
            forwardProgress,
            nearestOpponentDistance
        };
        if (!best || better(candidate, *best)) {
            best = candidate;
        }
    }
    return best;
}

}  // namespace footballsim
