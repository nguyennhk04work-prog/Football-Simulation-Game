#pragma once

#include "FootballSimCore/ScenarioFixture.h"

#include <vector>

namespace footballsim::validation {

// Deterministic synthetic football-contact fixtures. These fixtures exercise
// scenario coverage only; none of their dimensions or motion values are
// calibrated to real athletes or match-tracking data.
[[nodiscard]] std::vector<ScenarioFixture> makeCoreFootballScenarioFixtures();

}  // namespace footballsim::validation
