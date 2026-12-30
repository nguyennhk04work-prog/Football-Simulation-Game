#pragma once

#include "FootballSimCore/BallInteraction.h"

#include <cstdint>
#include <optional>
#include <vector>

namespace footballsim {

struct BallControlPlayer {
    std::uint64_t id{};
    Vec3 position{};
    Vec3 velocity{};
};

enum class PossessionEventType {
    None,
    Acquired,
    Released
};

struct BallPossessionState {
    std::optional<std::uint64_t> playerId{};
    std::optional<std::uint64_t> recentlyReleasedPlayerId{};
    std::optional<double> lastReleaseTimeSeconds{};
};

struct BallPossessionConfig {
    double acquisitionRadius{0.85};
    double retentionRadius{1.35};
    double maxRelativeSpeed{12.0};
    double firstTouchVelocityRetention{0.15};
    double ballMass{0.43};
    // Zero preserves immediate reacquisition; positive values gate only the last released player.
    double reacquisitionCooldownSeconds{0.0};
};

struct BallPossessionInput {
    BallPossessionState state{};
    Vec3 ballPosition{};
    Vec3 ballVelocity{};
    std::vector<BallControlPlayer> players{};
    BallPossessionConfig config{};
    double simulationTimeSeconds{0.0};
    // Set by the authoritative action layer for Kick/Pass/other explicit release actions.
    bool releaseRequested{false};
};

struct BallPossessionResult {
    BallPossessionState state{};
    Vec3 ballVelocity{};
    PossessionEventType event{PossessionEventType::None};
    std::optional<std::uint64_t> previousPlayerId{};
    std::optional<std::uint64_t> currentPlayerId{};
};

// Deterministic nearest-player acquisition with stable-ID tie breaking.
// An owner retains possession inside retentionRadius. Acquisition applies a
// one-time velocity-relative first touch; this does not attach/animate the ball.
// Explicit release requests support Kick/Pass; cooldown timing uses simulationTimeSeconds.
[[nodiscard]] BallPossessionResult updateBallPossession(
    const BallPossessionInput& input
);

// Non-owning player-list overload for fixed-step callers that already maintain
// reusable storage. The player vector is read synchronously and is not retained.
[[nodiscard]] BallPossessionResult updateBallPossession(
    const BallPossessionState& state,
    const Vec3& ballPosition,
    const Vec3& ballVelocity,
    const std::vector<BallControlPlayer>& players,
    const BallPossessionConfig& config,
    double simulationTimeSeconds,
    bool releaseRequested = false
);

}  // namespace footballsim
