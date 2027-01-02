#pragma once

#include "FootballSimCore/PresentationSnapshot.h"

#include <string>

namespace footballsim {

// Serializes one authoritative presentation snapshot using the version-1
// tools/match_viewer JSON contract. The snapshot must satisfy the current
// 22-player full-match profile. No simulation state is mutated.
[[nodiscard]] std::string serializePresentationSnapshotJson(
    const MatchPresentationSnapshot& snapshot
);

}  // namespace footballsim
