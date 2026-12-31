#pragma once

#include "FootballSimCore/FootballDecision.h"
#include "FootballSimCore/TacticalCommand.h"

#include <optional>
#include <vector>

namespace footballsim {

enum class TacticalDecisionStatus : std::uint8_t {
    Applied,
    NoLegalCandidate,
    InvalidCommandResolution
};

struct TacticalDecisionSelection {
    TacticalDecisionStatus status{TacticalDecisionStatus::NoLegalCandidate};
    std::optional<FootballActionCandidate> candidate{};
};

// Applies a resolved team command only at the upstream decision boundary.
// It selects among already-generated, observer-limited candidates and never
// fabricates targets, changes candidate scores or mutates MatchRuntime.
[[nodiscard]] TacticalDecisionSelection selectTacticalDecisionCandidate(
    const TacticalCommandResolution& resolution,
    const FootballDecisionContext& context,
    std::uint64_t currentTick,
    const std::vector<FootballActionCandidate>& candidates
);

}  // namespace footballsim
