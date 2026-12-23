#pragma once

#include <cstdint>
#include <optional>
#include <vector>

namespace footballsim {

struct BallPossessionConfig {
    // All values use caller-consistent world units and seconds.
    double acquisitionMaxDistance{};
    double acquisitionMaxRelativeSpeed{};
    double retentionMaxDistance{};
    double retentionMaxRelativeSpeed{};
    double minimumContactImpulse{};
};

struct BallPossessionCandidate {
    std::uint64_t playerId{};
    std::uint32_t teamId{};
    double distanceToBall{};
    double relativeSpeed{};
    double contactImpulse{};
    // Must originate from a committed physical ball/player contact event.
    bool hadPhysicalContact{false};
};

struct BallPossessionState {
    std::optional<std::uint64_t> ownerPlayerId{};
    std::optional<std::uint32_t> ownerTeamId{};
    double timeInPossessionSeconds{};
};

enum class BallPossessionTransition {
    None,
    Acquired,
    Retained,
    Transferred,
    Lost
};

struct BallPossessionInput {
    BallPossessionState previous{};
    double deltaSeconds{};
    // Include every player with a current ball-distance/relative-speed sample.
    std::vector<BallPossessionCandidate> candidates{};
};

struct BallPossessionResult {
    BallPossessionState state{};
    BallPossessionTransition transition{BallPossessionTransition::None};
    std::optional<std::uint64_t> previousOwnerPlayerId{};
    std::optional<std::uint64_t> newOwnerPlayerId{};
};

// Deterministic possession state update. Acquisition requires an explicit
// committed physical contact plus control thresholds. Retention uses wider
// hysteresis thresholds and does not require a new contact event.
[[nodiscard]] BallPossessionResult updateBallPossession(
    const BallPossessionConfig& config,
    const BallPossessionInput& input
);

}  // namespace footballsim
