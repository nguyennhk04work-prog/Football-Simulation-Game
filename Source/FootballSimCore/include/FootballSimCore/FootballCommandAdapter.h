#pragma once

#include "FootballSimCore/FootballDecision.h"
#include "FootballSimCore/MatchRuntime.h"

#include <optional>

namespace footballsim {

struct FootballCommandAdapterConfig {
    double arrivalRadius{};
    double brakingRadius{};
};

struct FootballCommandAdapterContext {
    std::uint64_t playerId{};
    Vec2 actorPosition{};
    double actorHeadingRadians{};
    MovementConfig movement{};
    FootballCommandAdapterConfig adapter{};
    bool hasPossession{};
};

// Converts a tactical candidate into the existing upstream MatchPlayerCommand
// contract. Pass candidates require a caller-supplied, foot-contact-aware Pass
// payload; this adapter never invents strike impulse or foot geometry.
[[nodiscard]] MatchPlayerCommand translateFootballCandidate(
    const FootballActionCandidate& candidate,
    const FootballCommandAdapterContext& context,
    std::optional<BallFootActionInput> passAction = std::nullopt
);

}  // namespace footballsim
