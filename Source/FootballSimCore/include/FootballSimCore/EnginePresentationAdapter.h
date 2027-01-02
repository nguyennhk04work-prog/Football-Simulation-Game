#pragma once

#include "FootballSimCore/EngineAdapterContract.h"
#include "FootballSimCore/PresentationSnapshot.h"

#include <cstdint>
#include <optional>
#include <vector>

namespace footballsim {

struct EnginePresentationPlayerPose {
    std::uint64_t playerId{};
    std::uint8_t teamId{};
    Vec3 position{};
    Vec3 velocity{};
    double headingRadians{};
};

struct EnginePresentationBallPose {
    std::uint64_t ballId{};
    Vec3 position{};
    Vec3 velocity{};
    double radius{};
};

// Value-only engine-facing snapshot. It owns no UObject/Actor references and
// contains only mapped presentation data, stable IDs and discrete possession.
// tick identifies the exact fixed-step state that produced these poses.
struct EngineMatchPresentationSnapshot {
    std::uint64_t tick{};
    double timeSeconds{};
    std::vector<EnginePresentationPlayerPose> players{};
    EnginePresentationBallPose ball{};
    std::optional<std::uint64_t> possessionPlayerId{};
};

// Converts a validated Core state through the canonical presentation snapshot.
// The caller supplies the tick returned by MatchRuntimeTickDriver for this state.
// Player states are planar, so coreGroundHeight is explicit rather than guessed.
// Position/velocity/radius use the caller's unit scale and world origin; heading
// remains radians and uses the adapter's identity-axis convention.
[[nodiscard]] EngineMatchPresentationSnapshot makeEnginePresentationSnapshot(
    std::uint64_t tick,
    const MatchState& state,
    const PresentationCoordinateConfig& coordinates,
    double coreGroundHeight
);

}  // namespace footballsim
