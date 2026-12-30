#pragma once

#include "FootballSimCore/MatchRuntime.h"

#include <cstdint>
#include <optional>
#include <vector>

namespace footballsim {

// Read-only-by-convention value data for presentation adapters. It contains no
// mutable simulation handles and has no dependency on Unreal or another engine.
struct PresentationPlayerPose {
    std::uint64_t playerId{};
    std::uint8_t teamId{};
    Vec2 position{};
    Vec2 velocity{};
    double headingRadians{};
};

struct PresentationBallPose {
    std::uint64_t ballId{};
    Vec3 position{};
    Vec3 velocity{};
    double radius{};
};

struct MatchPresentationSnapshot {
    double timeSeconds{};
    std::vector<PresentationPlayerPose> players{};
    PresentationBallPose ball{};
    // Discrete ownership is sampled from the newer snapshot, never interpolated.
    std::optional<std::uint64_t> possessionPlayerId{};
};

// Copies authoritative state into a stable, player-ID-sorted presentation value.
// The source MatchState is never modified.
[[nodiscard]] MatchPresentationSnapshot makePresentationSnapshot(
    const MatchState& state
);

// Interpolates continuous pose fields only. alpha must be in [0,1], snapshot
// times must increase, and both snapshots must describe the same roster.
// Heading uses shortest-arc interpolation; possession comes from currentSnapshot.
[[nodiscard]] MatchPresentationSnapshot interpolatePresentationSnapshots(
    const MatchPresentationSnapshot& previousSnapshot,
    const MatchPresentationSnapshot& currentSnapshot,
    double alpha
);

}  // namespace footballsim
