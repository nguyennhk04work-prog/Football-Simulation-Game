#pragma once

#include "FootballSimCore/DifficultyProfile.h"
#include "FootballSimCore/PerceptionMemory.h"

#include <cstddef>
#include <cstdint>
#include <vector>

namespace footballsim {

enum class FootballIntentType : std::uint8_t {
    Support = 0,
    Pass,
    Carry,
    Shoot,
    Press,
    Cover,
    Recover
};

struct FootballDecisionActor {
    std::uint64_t entityId{};
    std::uint8_t teamId{};
    Vec2 position{};
};

struct FootballDecisionContext {
    FootballDecisionActor actor{};
    Vec2 ballPosition{};
    Vec2 ownGoalPosition{};
    Vec2 attackDirection{};
    double decisionTimeSeconds{};
    // True only when this actor is the confirmed ball possessor. Passing is
    // unavailable to non-possessors; off-ball support/defensive intents remain.
    bool hasPossession{};
};

struct FootballCandidateConfig {
    double minimumBeliefConfidence{};
    double minimumPassDistance{};
    double maximumPassDistance{};
    double pressTriggerDistance{};
    double recoveryDistance{};
    double supportDistance{};
    double supportLateralOffset{};
    double coverThreatDistance{};
    double passLaneHalfWidth{};
    double estimatedPassSpeed{};
};

struct FootballActionCandidate {
    FootballIntentType intent{FootballIntentType::Support};
    std::uint64_t targetEntityId{};
    Vec2 targetPosition{};
    double sourceConfidence{};
    double score{};
    double interceptionRisk{};
    double targetBeliefAgeSeconds{};
};

// Generates bounded, deterministic football intents from the actor's own
// context and observer-limited beliefs. It does not read MatchState, hidden
// entities, user input buffers, or referee truth and does not emit commands.
[[nodiscard]] std::vector<FootballActionCandidate> generateFootballActionCandidates(
    const DifficultyProfile& profile,
    const FootballDecisionContext& context,
    const std::vector<EntityBelief>& beliefs,
    const FootballCandidateConfig& config
);

}  // namespace footballsim
