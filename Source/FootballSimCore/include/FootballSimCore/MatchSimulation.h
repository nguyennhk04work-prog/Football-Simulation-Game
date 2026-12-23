#pragma once

#include "FootballSimCore/MatchCore.h"
#include "FootballSimCore/BallPossession.h"
#include "FootballSimCore/BallInteraction.h"
#include "FootballSimCore/PlayerMotion.h"
#include "FootballSimCore/PlayerDecision.h"
#include "FootballSimCore/PlayerPerception.h"
#include "FootballSimCore/PassSelection.h"
#include "FootballSimCore/ShootingSelection.h"
#include "FootballSimCore/WorldStep.h"

#include <cstddef>
#include <cstdint>
#include <optional>
#include <vector>

namespace footballsim {

struct PlayerMotionControllerConfig {
    std::uint64_t playerId{};
    MovementConfig movement{};
    double initialHeadingRadians{};
    MovementInput input{};
};

// Explicit calibration for a first touch after committed ball/player contact.
// This is distinct from executeTrap, which is an action by the current owner.
struct BallReceptionConfig {
    // Positive mass in the caller's consistent world-unit system. The shared
    // BallAction API validates it; the current Trap damping formula does not
    // use mass to calculate the resulting velocity.
    double ballMass{};
    // Dimensionless relative-velocity retention in [0, 1].
    double velocityRetention{};
};

struct MatchSimulationConfig {
    MatchCoreConfig match{};
    double restitution{};
    double frictionCoefficient{};
    std::size_t maxContactIterations{8U};
    std::uint64_t ballId{};
    CollisionFilter ballFilter{};
    std::optional<PlaneCollider> staticPlane{};
    Vec3 ballAcceleration{};
    // Adaptive transactional substeps are enabled when at least one controller
    // is configured. Uncontrolled players retain their supplied world velocity.
    std::vector<PlayerMotionControllerConfig> playerMotionControllers{};
    double maximumPlayerMotionSubstepSeconds{1.0 / 60.0};
    double minimumPlayerMotionSubstepSeconds{1.0 / 960.0};
    std::size_t maximumPlayerMotionRetries{8U};
    // Hard cap on WorldStep attempts (including failed retries) per controlled tick.
    std::size_t maximumPlayerMotionWorkUnitsPerTick{4096U};
    // Optional possession tracking; thresholds are explicit caller calibration.
    std::optional<BallPossessionConfig> ballPossession{};
    // Optional controlled first touch; requires possession tracking.
    std::optional<BallReceptionConfig> ballReception{};
};

struct MatchSimulationInitialState {
    SphereCollider ball{};
    CollisionBodyState ballBody{};
    std::vector<WorldPlayerBody> players{};
};

enum class MatchSimulationTickStatus {
    Completed,
    ContactIterationLimitReached,
    WorkBudgetExhausted,
    ProgressInvariantViolation
};

struct PlayerDecisionExecutionConfig {
    // Caller-calibrated world-unit distances; no default player scale is assumed.
    double arrivalRadius{};
    double brakingDistance{};
};

struct PlayerDecisionExecutionResult {
    PlayerDecision decision{};
    MovementInput movementInput{};
};

struct BallActionExecutionResult {
    BallActionResult action{};
    BallPossessionTransition possessionTransition{BallPossessionTransition::None};
    std::optional<std::uint64_t> previousOwnerPlayerId{};
};

struct PassExecutionConfig {
    PlayerPerceptionConfig perception{};
    PassSelectionConfig selection{};
    double impulseMagnitude{};
    double loftImpulse{};
    double ballMass{};
};

struct MatchPassExecutionResult {
    std::optional<PassTargetSelection> target{};
    BallActionExecutionResult execution{};
};

struct ShotExecutionConfig {
    PlayerPerceptionConfig perception{};
    ShootingSelectionConfig selection{};
    double impulseMagnitude{};
    double loftImpulse{};
    double ballMass{};
};

struct MatchShotExecutionResult {
    std::optional<ShootingTargetSelection> target{};
    BallActionExecutionResult execution{};
};

struct TrapExecutionConfig {
    double ballMass{};
    double trapVelocityRetention{};
};

struct BallPossessionEvent {
    // Commit-boundary time from the beginning of the current tick; not exact impact time.
    double timeSeconds{};
    BallPossessionTransition transition{BallPossessionTransition::None};
    std::optional<std::uint64_t> previousOwnerPlayerId{};
    std::optional<std::uint64_t> newOwnerPlayerId{};
};

struct MatchSimulationTickResult {
    MatchSimulationTickStatus status{MatchSimulationTickStatus::Completed};
    MatchPhase phaseBefore{MatchPhase::Scheduled};
    MatchPhase phaseAfter{MatchPhase::Scheduled};
    WorldStepStatus worldStatus{WorldStepStatus::Completed};
    double requestedSeconds{};
    double simulatedSeconds{};
    double unprocessedSeconds{};
    std::vector<WorldContactEvent> events{};
    std::vector<BallPossessionEvent> possessionEvents{};
};

class MatchSimulation {
public:
    MatchSimulation(MatchSimulationConfig config, MatchSimulationInitialState initialState);

    void kickOff();
    void startSecondHalf();
    [[nodiscard]] MatchSimulationTickResult tick(double deltaSeconds);
    void abandon();
    void setPlayerMovementInput(std::uint64_t playerId, MovementInput input);

    [[nodiscard]] const MatchState& matchState() const noexcept;
    [[nodiscard]] const SphereCollider& ball() const noexcept;
    [[nodiscard]] const CollisionBodyState& ballBody() const noexcept;
    [[nodiscard]] const std::vector<WorldPlayerBody>& players() const noexcept;
    [[nodiscard]] const PlayerMotionState* playerMotionState(std::uint64_t playerId) const noexcept;
    [[nodiscard]] const BallPossessionState& ballPossessionState() const noexcept;
    [[nodiscard]] PlayerPerceptionSnapshot perceptionForPlayer(
        std::uint64_t playerId,
        const PlayerPerceptionConfig& perceptionConfig
    ) const;
    [[nodiscard]] PlayerDecision decisionForPlayer(
        std::uint64_t playerId,
        const PlayerPerceptionConfig& perceptionConfig,
        Vec2 supportPosition
    ) const;
    [[nodiscard]] PlayerDecisionExecutionResult executePlayerDecision(
        std::uint64_t playerId,
        const PlayerPerceptionConfig& perceptionConfig,
        Vec2 supportPosition,
        const PlayerDecisionExecutionConfig& executionConfig
    );
    [[nodiscard]] MatchPassExecutionResult executePass(
        std::uint64_t playerId,
        const PassExecutionConfig& executionConfig
    );
    [[nodiscard]] MatchShotExecutionResult executeShot(
        std::uint64_t playerId,
        const ShotExecutionConfig& executionConfig
    );
    [[nodiscard]] BallActionExecutionResult executeTrap(
        std::uint64_t playerId,
        const TrapExecutionConfig& executionConfig
    );
    [[nodiscard]] BallActionExecutionResult executeBallAction(
        std::uint64_t playerId,
        BallActionType actionType,
        Vec3 strikeImpulse,
        double ballMass,
        double trapVelocityRetention
    );

private:
    struct PlayerMotionRuntime {
        std::uint64_t playerId{};
        MovementConfig movement{};
        PlayerMotionState state{};
        MovementInput input{};
    };

    MatchSimulationConfig config_;
    MatchCore match_;
    SphereCollider ball_{};
    CollisionBodyState ballBody_{};
    std::vector<WorldPlayerBody> players_{};
    std::vector<PlayerMotionRuntime> playerMotion_{};
    BallPossessionState ballPossession_{};
};

}  // namespace footballsim
