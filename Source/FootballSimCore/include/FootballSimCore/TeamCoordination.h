#pragma once

#include "FootballSimCore/FootballDecision.h"

#include <cstdint>
#include <vector>

namespace footballsim {

enum class TeamCoordinationRole : std::uint8_t {
    PressTarget = 0,
    CoverThreat,
    OfferSupport,
    RecoverShape
};

struct TeamCandidateInput {
    std::uint8_t teamId{};
    std::uint64_t sourceEntityId{};
    FootballActionCandidate candidate{};
};

struct TeamCoordinationSignal {
    std::uint8_t teamId{};
    std::uint64_t sourceEntityId{};
    std::uint64_t targetEntityId{};
    TeamCoordinationRole role{TeamCoordinationRole::OfferSupport};
    Vec2 targetPosition{};
    double priority{};
};

// Produces bounded coordination suggestions from already selected local
// candidates. It does not inspect MatchState or issue MatchPlayerCommands.
[[nodiscard]] std::vector<TeamCoordinationSignal> planTeamCoordinationSignals(
    const DifficultyProfile& profile,
    const std::vector<TeamCandidateInput>& inputs
);

}  // namespace footballsim
