#pragma once

#include "FootballSimCore/WorldStep.h"

#include <cstdint>
#include <optional>

namespace footballsim {

// Explicit caller-supplied goal geometry. The scoring plane is at x=planeX;
// outwardDirection is +1 for the +X goal and -1 for the -X goal.
struct GoalDefinition {
    std::uint64_t id{};
    std::uint8_t defendingTeamId{};
    double planeX{};
    int outwardDirection{1};
    double halfWidth{};
    double groundHeight{};
    double crossbarHeight{};
};

struct GoalCrossingEvent {
    std::uint64_t goalId{};
    std::uint8_t defendingTeamId{};
    double timeFraction{};
    // Ball-center position when the entire sphere has cleared the goal plane.
    Vec3 ballCenterAtFullCrossing{};
};

// Detects a complete ball crossing from the pitch side until the entire sphere clears the goal plane.
// The sphere must fit wholly between both posts and below the crossbar at crossing.
// This is a geometric query only; callers own pitch dimensions and match-state policy.
[[nodiscard]] std::optional<GoalCrossingEvent> detectGoalCrossing(
    const Vec3& startCenter,
    const Vec3& endCenter,
    double ballRadius,
    const GoalDefinition& goal
);

// Exact constant-acceleration crossing query for an authoritative WorldStep
// trajectory segment. Unlike the endpoint overload, this detects plane
// crossings even when the segment curves back before its endpoint.
[[nodiscard]] std::optional<GoalCrossingEvent> detectGoalCrossing(
    const BallTrajectorySegment& segment,
    double ballRadius,
    const GoalDefinition& goal
);

}  // namespace footballsim
