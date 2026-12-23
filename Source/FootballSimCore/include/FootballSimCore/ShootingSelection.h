#pragma once

#include "FootballSimCore/PlayerPerception.h"

#include <cstddef>
#include <cstdint>
#include <optional>

namespace footballsim {

struct ShootingSelectionConfig {
    // Caller-supplied attacking direction and the two authoritative goal-mouth endpoints.
    Vec2 attackDirection{};
    Vec2 goalPostA{};
    Vec2 goalPostB{};
    double minimumShotDistance{};
    double maximumShotDistance{};
    double minimumForwardProgress{};
    double minimumOpponentClearance{};
    // Number of evenly spaced candidate points, including both posts.
    std::size_t targetSampleCount{};
};

struct ShootingTargetSelection {
    Vec2 targetPosition{};
    std::size_t targetSampleIndex{};
    double shotDistance{};
    double forwardProgress{};
    // Minimum distance from any visible opponent to the shot segment.
    // Empty means there were no visible opponents, not infinite clearance.
    std::optional<double> nearestOpponentClearance{};
};

// Deterministic point-target selection over a caller-defined goal mouth.
// Opponents are treated as geometric shot-lane blockers; this is not a
// goalkeeper-role model, trajectory simulation, or probability-of-scoring model.
[[nodiscard]] std::optional<ShootingTargetSelection> selectShootingTarget(
    const ShootingSelectionConfig& config,
    std::uint32_t shooterTeamId,
    Vec2 shooterPosition,
    const PlayerPerceptionSnapshot& perception
);

}  // namespace footballsim
