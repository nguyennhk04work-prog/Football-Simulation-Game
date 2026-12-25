#pragma once

#include "FootballSimCore/WorldStep.h"
#include "FootballSimCore/PlayerMotion.h"
#include "FootballSimCore/BallPossession.h"
#include "FootballSimCore/BallDribble.h"
#include "FootballSimCore/BallPassing.h"
#include "FootballSimCore/BallShooting.h"
#include "FootballSimCore/BallTackle.h"
#include "FootballSimCore/BallInterception.h"
#include "FootballSimCore/Goalkeeper.h"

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
    std::uint8_t yellowCards{};
    bool sentOff{};
};

struct MatchBallState {
    std::uint64_t id{};
    SphereCollider sphere{};
    Vec3 velocity{};
    double inverseMass{1.0};
};

enum class MatchPeriod { FirstHalf, HalfTime, SecondHalf, FullTime };
enum class MatchOutcome { Undecided, Team0Win, Draw, Team1Win };
struct MatchScore { std::uint32_t team0{}; std::uint32_t team1{}; };

enum class MatchRestartType { Kickoff, ThrowIn, CornerKick, GoalKick, FreeKick };
struct MatchRestart { MatchRestartType type{MatchRestartType::ThrowIn}; std::uint8_t awardedTeamId{}; Vec3 position{}; double timeSeconds{}; std::uint64_t offenderPlayerId{}; };

struct MatchState {
    double timeSeconds{};
    double accumulatedSeconds{};
    MatchBallState ball{};
    std::vector<MatchPlayerState> players{};
    BallPossessionState possession{};
    BallDribbleState dribbling{};
    std::optional<std::uint64_t> lastTouchPlayerId{};
    MatchScore score{};
    MatchPeriod period{MatchPeriod::FirstHalf};
    MatchOutcome outcome{MatchOutcome::Undecided};
    std::optional<std::uint8_t> firstHalfKickoffTeamId{};
    std::optional<MatchRestart> pendingRestart{};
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
    bool tackleRequested{};
    std::uint64_t tackleTargetPlayerId{};
    TackleType tackleType{TackleType::Standing};
    double tackleSkill{0.65};
    double targetControl{0.5};
};

struct GoalMouthConfig {
    std::uint8_t defendingTeamId{};
    double planeX{};
    int crossingDirection{1};
    double halfWidth{3.66};
    double crossbarHeight{2.44};
    std::uint64_t goalkeeperId{};
    GoalkeeperConfig goalkeeper{};
};

struct GoalEvent {
    double timeSeconds{};
    std::uint8_t scoringTeamId{};
    std::uint8_t defendingTeamId{};
    Vec3 crossingPosition{};
};

struct MatchRuntimeConfig {
    double fixedStepSeconds{1.0 / 60.0};
    std::size_t maxSubstepsPerAdvance{8U};
    double gravityAcceleration{9.81};
    double groundHeight{};
    double restitution{0.55};
    double frictionCoefficient{0.2};
    std::size_t maxContactIterations{32U};
    BallPossessionConfig possession{};
    BallDribbleConfig dribbling{};
    BallTackleConfig tackling{};
    double minimumInterceptionSpeed{3.0};
    double halfDurationSeconds{2700.0};
    double fullTimeSeconds{5400.0};
    std::vector<GoalMouthConfig> goals{};
    double pitchHalfLength{52.5};
    double pitchHalfWidth{34.0};
    double automaticYellowCardRelativeSpeed{7.0};
    std::array<int, 2> attackDirection{{1, -1}};
    bool advantageEnabled{true};
    double advantageMinimumForwardSpeed{1.5};
};

struct GoalkeeperEvent { double timeSeconds{}; std::uint64_t goalkeeperId{}; std::uint8_t defendingTeamId{}; GoalkeeperAction action{GoalkeeperAction::Missed}; Vec3 crossingPosition{}; };

struct InterceptionEvent {
    double timeSeconds{};
    std::uint64_t previousTouchPlayerId{};
    std::uint64_t interceptorId{};
    std::uint8_t interceptingTeamId{};
    double incomingBallSpeed{};
};

struct MatchRestartEvent { MatchRestart restart{}; std::optional<std::uint64_t> lastTouchPlayerId{}; };
struct OffsideEvent { double timeSeconds{}; std::uint64_t passerPlayerId{}; std::uint64_t offendingPlayerId{}; std::uint8_t awardedTeamId{}; Vec3 restartPosition{}; };
struct FoulEvent { double timeSeconds{}; std::uint64_t offenderPlayerId{}; std::uint64_t victimPlayerId{}; std::uint8_t awardedTeamId{}; bool yellowCard{}; bool redCard{}; bool advantagePlayed{}; };

struct MatchAdvanceResult {
    MatchState state{};
    std::size_t substepsExecuted{};
    std::vector<WorldContactEvent> contactEvents{};
    std::vector<BallPossessionResult> possessionEvents{};
    std::vector<BallDribbleResult> dribblingEvents{};
    std::vector<BallPassResult> passingEvents{};
    std::vector<BallShotResult> shootingEvents{};
    std::vector<GoalEvent> goalEvents{};
    std::vector<MatchRestartEvent> restartEvents{};
    std::vector<FoulEvent> foulEvents{};
    std::vector<OffsideEvent> offsideEvents{};
    std::vector<BallTackleResult> tacklingEvents{};
    std::vector<InterceptionEvent> interceptionEvents{};
    std::vector<GoalkeeperEvent> goalkeeperEvents{};
};

// Advances a validated 11-v-11 roster with deterministic fixed-step player
// motion and ball/player/ground collision scheduling. Commands remain constant
// for all substeps executed by this call. Player-player collision, tactical AI,
// rules, goals and finite pitch boundaries are deliberately outside this slice.
[[nodiscard]] MatchState initializeMatch(const MatchState& state, std::uint8_t firstHalfKickoffTeamId,
                                         const MatchRuntimeConfig& config = {});
[[nodiscard]] MatchState resumeSecondHalf(const MatchState& state,
                                          const MatchRuntimeConfig& config = {});
[[nodiscard]] MatchState restartMatch(const MatchState& state, std::uint64_t restartPlayerId,
                                     const MatchRuntimeConfig& config = {});

[[nodiscard]] MatchAdvanceResult advanceMatch(
    const MatchState& state,
    double elapsedSeconds,
    const std::vector<MatchPlayerCommand>& commands,
    const MatchRuntimeConfig& config = {}
);

}  // namespace footballsim
