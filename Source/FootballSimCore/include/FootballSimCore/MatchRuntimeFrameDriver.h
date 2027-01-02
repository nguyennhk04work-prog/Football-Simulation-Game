#pragma once

#include "FootballSimCore/MatchRuntimeTickDriver.h"

#include <cstddef>
#include <vector>

namespace footballsim {

struct MatchFrameAdvanceResult {
    std::size_t plannedSubsteps{};
    std::vector<MatchTickAdvanceResult> ticks{};
    double retainedBacklogSeconds{};
};

// Host-side orchestration boundary. The host still owns input collection and
// supplies exactly one independently prepared command batch for every planned
// simulation tick. This class owns only accumulated frame time and coordinates
// the fixed-step planner with the one-tick runtime driver.
class MatchRuntimeFrameDriver {
public:
    explicit MatchRuntimeFrameDriver(
        MatchState initialState,
        MatchRuntimeConfig config = {},
        std::uint64_t initialTick = 0U,
        double initialBacklogSeconds = 0.0
    );

    [[nodiscard]] MatchFrameAdvanceResult advanceFrame(
        double renderDeltaSeconds,
        const std::vector<std::vector<TickBoundPlayerCommand>>& commandBatches
    );

    [[nodiscard]] const MatchState& state() const noexcept { return tickDriver_.state(); }
    [[nodiscard]] std::uint64_t currentTick() const noexcept { return tickDriver_.currentTick(); }
    [[nodiscard]] double fixedStepSeconds() const noexcept { return tickDriver_.fixedStepSeconds(); }
    [[nodiscard]] double accumulatedSeconds() const noexcept { return accumulatedSeconds_; }

private:
    MatchRuntimeTickDriver tickDriver_;
    double accumulatedSeconds_{};
    std::size_t maxSubsteps_{};
};

}  // namespace footballsim
