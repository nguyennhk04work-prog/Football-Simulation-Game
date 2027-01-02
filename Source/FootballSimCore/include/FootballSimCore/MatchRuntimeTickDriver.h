#pragma once

#include "FootballSimCore/EngineAdapterContract.h"

#include <cstdint>
#include <vector>

namespace footballsim {

struct MatchTickAdvanceResult {
    std::uint64_t tick{};
    MatchAdvanceResult advance{};
};

// Stateful, portable host boundary. The host owns frame-time accumulation and
// command collection; it calls advanceNextTick exactly once per planned fixed
// substep, supplying that tick's command batch. This prevents one render-frame
// command vector from being replayed across multiple catch-up substeps.
class MatchRuntimeTickDriver {
public:
    explicit MatchRuntimeTickDriver(
        MatchState initialState,
        MatchRuntimeConfig config = {},
        std::uint64_t initialTick = 0U
    );

    [[nodiscard]] MatchTickAdvanceResult advanceNextTick(
        const std::vector<TickBoundPlayerCommand>& commands
    );

    [[nodiscard]] const MatchState& state() const noexcept { return state_; }
    [[nodiscard]] std::uint64_t currentTick() const noexcept { return currentTick_; }
    [[nodiscard]] double fixedStepSeconds() const noexcept { return config_.fixedStepSeconds; }

private:
    MatchState state_{};
    MatchRuntimeConfig config_{};
    std::uint64_t currentTick_{};
};

}  // namespace footballsim
