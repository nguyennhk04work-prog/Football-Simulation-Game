#pragma once

#include "FootballSimCore/PresentationSnapshot.h"

#include <string>

namespace footballsim {

// Serializes one authoritative presentation snapshot using the version-1
// tools/match_viewer JSON contract. The snapshot must contain 1-11 players
// per team (up to 22 total), matching supported small-sided and full-match
// profiles. No simulation state is mutated.
[[nodiscard]] std::string serializePresentationSnapshotJson(
    const MatchPresentationSnapshot& snapshot
);

}  // namespace footballsim
