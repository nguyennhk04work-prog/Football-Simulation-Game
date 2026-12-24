#pragma once

#include "FootballSimCore/GameplayLoop.h"

#include <cstdint>
#include <optional>
#include <vector>

namespace footballsim {

enum class MatchEventType {
    BallContact,
    PossessionAcquired,
    PossessionReleased,
    DribbleStarted,
    DribbleTouch,
    DribbleReleased,
    DribbleLostControl,
    GroundPass,
    LoftedPass,
    GroundShot,
    LoftedShot,
    TackleMissed,
    TackleWon,
    TackleFoul,
    Goal,
    Restart,
    Foul,
    Offside,
    Interception,
    GoalkeeperCaught,
    GoalkeeperParried,
    GoalkeeperMissed
};

// Presentation-neutral event record. code carries the source enum value where
// relevant; flag carries source booleans such as card/advantage/success.
struct MatchEvent {
    MatchEventType type{MatchEventType::BallContact};
    double timeSeconds{};
    std::optional<std::uint64_t> actorId{};
    std::optional<std::uint64_t> targetId{};
    std::optional<std::uint8_t> teamId{};
    Vec3 position{};
    int code{};
    bool flag{};
    bool redCard{};
    bool yellowCard{};
    bool advantagePlayed{};
};

[[nodiscard]] std::vector<MatchEvent> collectMatchEvents(
    const GameplayFrameResult& frame
);

}  // namespace footballsim
