#pragma once

#include "FootballSimCore/FootballDecision.h"

#include <vector>

namespace footballsim {

struct OnBallDecisionContext {
    FootballDecisionActor actor{};
    Vec2 ballPosition{};
    Vec2 opponentGoalPosition{};
    Vec2 attackDirection{};
    double decisionTimeSeconds{};
    bool hasPossession{};
};

struct OnBallCandidateConfig {
    double maximumShotDistance{};
    double estimatedShotSpeed{};
    double shotLaneHalfWidth{};
    double carryStepDistance{};
    double carryLateralOffset{};
    double pressureRadius{};
    double minimumBeliefConfidence{};
};

// Produces Carry and Shoot options only when the actor is the confirmed
// possessor. Uses only supplied beliefs and profile-bounded prediction.
[[nodiscard]] std::vector<FootballActionCandidate> generateOnBallCandidates(
    const DifficultyProfile& profile,
    const OnBallDecisionContext& context,
    const std::vector<EntityBelief>& beliefs,
    const OnBallCandidateConfig& config
);

}  // namespace footballsim
