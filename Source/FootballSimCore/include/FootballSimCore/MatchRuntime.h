#pragma once

#include "FootballSimCore/WorldStep.h"
#include "FootballSimCore/PlayerMotion.h"
#include "FootballSimCore/BallPossession.h"
#include "FootballSimCore/BallDribble.h"
#include "FootballSimCore/BallPassing.h"
#include "FootballSimCore/BallShooting.h"

#include <cstddef>
#include <cstdint>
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
    BallDribbleState dribbling{};
};

struct MatchPlayerCommand {
    std::uint64_t playerId{};
    MovementInput movement{};
    bool dribbleRequested{};
    bool passRequested{};
    std::uint64_t receiverId{};
    PassType passType{PassType::Ground};
    double passSpeed{12.0};
    double loftAngleRadians{0.35};
    bool shotRequested{};
    Vec3 shotAimPoint{};
    ShotType shotType{ShotType::Ground};
    double shotSpeed{24.0};
    double shotLoftAngleRadians{0.35};
    double shotYawErrorRadians{};
};

struct GoalMouthConfig {\n    std::uint8_t defendingTeamId{};\n    double planeX{};\n    int crossingDirection{1};\n    double halfWidth{3.66};\n    double crossbarHeight{2.44};\n};\n\nstruct GoalEvent {\n    double timeSeconds{};\n    std::uint8_t scoringTeamId{};\n    std::uint8_t defendingTeamId{};\n    Vec3 crossingPosition{};\n};\n\nstruct MatchRuntimeConfig {
    double fixedStepSeconds{1.0 / 60.0};
    std::size_t maxSubstepsPerAdvance{8U};
    double gravityAcceleration{9.81};
    double groundHeight{};
    double restitution{0.55};
    double frictionCoefficient{0.2};
    std::size_t maxContactIterations{32U};
    BallPossessionConfig possession{};
    BallDribbleConfig dribbling{};\n    std::vector<GoalMouthConfig> goals{};
};

struct MatchAdvanceResult {
    MatchState state{};
    std::size_t substepsExecuted{};
    std::vector<WorldContactEvent> contactEvents{};
    std::vector<BallPossessionResult> possessionEvents{};
    std::vector<BallDribbleResult> dribblingEvents{};
    std::vector<BallPassResult> passingEvents{};\n    std::vector<BallShotResult> shootingEvents{};\n    std::vector<GoalEvent> goalEvents{};
};

// Advances a validated 11-v-11 roster with deterministic fixed-step player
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
