#pragma once

#include "FootballSimCore/PresentationSnapshot.h"

#include <string>
#include <vector>

namespace footballsim {

enum class PresentationSnapshotSequenceKind {
    RuntimeCapture,
    ControlledDebugFixture,
    ObserverLimitedAiFixture
};

// Serializes one authoritative presentation snapshot using the version-1
// tools/match_viewer JSON contract. No simulation state is mutated.
[[nodiscard]] std::string serializePresentationSnapshotJson(
    const MatchPresentationSnapshot& snapshot
);

// Serializes a strictly time-ordered sequence. The explicit kind prevents a
// controlled synthetic fixture from being mistaken for a gameplay capture.
[[nodiscard]] std::string serializePresentationSnapshotSequenceJson(
    const std::vector<MatchPresentationSnapshot>& snapshots,
    PresentationSnapshotSequenceKind kind
);

}  // namespace footballsim
