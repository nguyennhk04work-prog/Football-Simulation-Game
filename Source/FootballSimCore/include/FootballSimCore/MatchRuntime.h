#pragma once

#include "FootballSimCore/WorldStep.h"
#include "FootballSimCore/Goal.h"
#include "FootballSimCore/BallFootAction.h"
#include "FootballSimCore/PlayerMotion.h"
#include "FootballSimCore/BallPossession.h"
#include "FootballSimCore/BallSurfaceConfig.h"

#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <vector>

namespace footballsim {

struct MatchPlayerState {
    std::uint64_t id{};
    std::uint8_t teamId{};
    PlayerMotionState motion{};
    MovementConfig movement{};
    double capsuleRadius{0.3};
    double capsuleHeight{1.8};
    double inverseMass{1.0};
};

struct MatchBallState {
    std::uint64_t id{};
    SphereCollider sphere{};
    Vec3 velocity{};
    double inverseMass{1.0};
};

struct MatchState {
    double timeSeconds{};
    double accumulatedSeconds{};
    MatchBallState ball{};
    std::vector<MatchPlayerState> players{};
    BallPossessionState possession{};
};

struct MatchPlayerCommand {
    std::uint64_t playerId{};
    MovementInput movement{};
    std::optional<BallFootActionInput> ballAction{};
};

// Optional kinematic ball-follow model while a player owns possession.
// The local XY offset is supplied by the caller in player-heading space; it is
// not a calibrated dribbling/foot-contact model. Disabled unless explicitly set.
struct BallCarryAnchorConfig {
    Vec2 localOffset{};
};

// Optional caller-authored moving lower-foot/ankle proxy. The capsule axis is
// vertical so yaw rotates only its local XY offset; its dimensions are never inferred.
struct BallFootProxyConfig {
    Vec2 localOffset{};
    double centerHeight{};
    double halfSegmentLength{};
    double radius{};
};

struct MatchRuntimeConfig {
    // Expected player counts for team 0 and team 1. Defaults preserve 11v11.
    std::array<std::size_t, 2U> expectedTeamPlayerCounts{11U, 11U};
    double fixedStepSeconds{1.0 / 60.0};
    std::size_t maxSubstepsPerAdvance{8U};
    double gravityAcceleration{9.81};
    double groundHeight{};
    double restitution{0.55};
    double frictionCoefficient{0.2};
    std::size_t maxContactIterations{32U};
    BallPossessionConfig possession{};
    std::optional<BallCarryAnchorConfig> ballCarryAnchor{};
    std::optional<BallFootProxyConfig> ballFootProxy{};
    // Optional caller-defined goal geometry. Empty preserves geometry-only runtime behavior.
    std::vector<GoalDefinition> goals{};
    // Optional shared surface authoring; when set, its restitution and dynamic
    // friction override the legacy WorldStep fields above. No new defaults.
    std::optional<BallSurfaceConfig> ballSurface{};
};

struct MatchGoalCrossingEvent {
    double timeSeconds{};
    GoalCrossingEvent crossing{};
};

struct MatchAdvanceResult {
    MatchState state{};
    std::size_t substepsExecuted{};
    std::vector<WorldContactEvent> contactEvents{};
    // Authoritative free-flight segments, with times relative to match start.
    std::vector<BallTrajectorySegment> ballTrajectory{};
    std::vector<BallPossessionResult> possessionEvents{};
    std::vector<BallFootActionResult> ballActionEvents{};
    std::vector<MatchGoalCrossingEvent> goalCrossings{};
};

// Advances a roster matching MatchRuntimeConfig::expectedTeamPlayerCounts with deterministic fixed-step player
// motion and ball/player/ground collision scheduling. Commands remain constant
// for all substeps executed by this call. Player-player collision, tactical AI,
// rules, goals and finite pitch boundaries are deliberately outside this slice.
[[nodiscard]] MatchAdvanceResult advanceMatch(
    const MatchState& state,
    double elapsedSeconds,
    const std::vector<MatchPlayerCommand>& commands,
    const MatchRuntimeConfig& config = {}
);

}  // namespace footballsim
