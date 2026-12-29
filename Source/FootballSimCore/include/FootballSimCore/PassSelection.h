#pragma once

#include "FootballSimCore/PlayerPerception.h"

#include <cstdint>
#include <optional>

namespace footballsim {

struct PassSelectionConfig {
    // Caller-supplied tactical direction and world-unit constraints.
    Vec2 attackDirection{};
    double minimumPassDistance{};
    double maximumPassDistance{};
    double minimumForwardProgress{};
    double minimumOpponentClearance{};
};

struct PassTargetSelection {
    std::uint64_t receiverPlayerId{};
    Vec2 targetPosition{};
    double passDistance{};
    double forwardProgress{};
    // No visible opponent is represented by no value, not an invented distance.
    std::optional<double> nearestOpponentDistance{};
};

// Deterministic lexicographic selection: most forward progress, then greatest
// visible-opponent clearance, then shortest pass, then lowest stable player ID.
// Only visible teammates satisfying caller calibration are eligible.
[[nodiscard]] std::optional<PassTargetSelection> selectPassTarget(
    const PassSelectionConfig& config,
    std::uint32_t teamId,
    Vec2 passerPosition,
    const PlayerPerceptionSnapshot& perception
);

}  // namespace footballsim
