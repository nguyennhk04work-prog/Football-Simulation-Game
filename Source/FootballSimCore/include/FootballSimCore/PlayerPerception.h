#pragma once

#include "FootballSimCore/BallMotion.h"
#include "FootballSimCore/PlayerMotion.h"

#include <cstdint>
#include <optional>
#include <vector>

namespace footballsim {

struct PlayerPerceptionAgent {
    std::uint64_t playerId{};
    std::uint32_t teamId{};
    Vec2 position{};
    Vec2 velocity{};
};

struct PlayerPerceptionInput {
    std::uint64_t playerId{};
    std::uint32_t teamId{};
    PlayerMotionState motion{};
    Vec3 ballPosition{};
    Vec3 ballVelocity{};
    // Other players only. The observer must not appear in this collection.
    std::vector<PlayerPerceptionAgent> players{};
};

struct PlayerPerceptionConfig {
    // Explicit world-unit and radian parameters supplied by the caller.
    double viewDistance{};
    double fieldOfViewRadians{};
};

struct PerceivedBall {
    double distance{};
    double bearingRadians{};
    Vec2 relativePosition{};
    Vec2 relativeVelocity{};
};

struct PerceivedPlayer {
    std::uint64_t playerId{};
    std::uint32_t teamId{};
    double distance{};
    double bearingRadians{};
    Vec2 relativePosition{};
    Vec2 relativeVelocity{};
};

struct PlayerPerceptionSnapshot {
    std::optional<PerceivedBall> ball{};
    std::vector<PerceivedPlayer> visiblePlayers{};
    std::optional<PerceivedPlayer> nearestTeammate{};
    std::optional<PerceivedPlayer> nearestOpponent{};
};

// Deterministic planar perception. Visibility is range/FOV based; no occlusion,
// body blocking, visual attributes, or hidden-state inference is modeled.
[[nodiscard]] PlayerPerceptionSnapshot perceivePlayer(
    const PlayerPerceptionConfig& config,
    const PlayerPerceptionInput& input
);

}  // namespace footballsim
