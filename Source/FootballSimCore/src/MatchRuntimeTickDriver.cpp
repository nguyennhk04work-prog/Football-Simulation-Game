#include "FootballSimCore/MatchRuntimeTickDriver.h"

#include <cmath>
#include <limits>
#include <stdexcept>
#include <utility>

namespace footballsim {

MatchRuntimeTickDriver::MatchRuntimeTickDriver(
    MatchState initialState,
    MatchRuntimeConfig config,
    const std::uint64_t initialTick)
    : state_(std::move(initialState)),
      config_(std::move(config)),
      currentTick_(initialTick) {
    if (!std::isfinite(config_.fixedStepSeconds) || config_.fixedStepSeconds <= 0.0) {
        throw std::invalid_argument("tick driver fixed step must be finite and positive");
    }
    if (!std::isfinite(state_.accumulatedSeconds) || state_.accumulatedSeconds != 0.0) {
        throw std::invalid_argument("tick driver must start at a fixed-step boundary with no retained backlog");
    }

    // One call to this driver is one authoritative simulation tick. Catch-up
    // scheduling belongs to the host and is deliberately outside MatchRuntime.
    config_.maxSubstepsPerAdvance = 1U;
}

MatchTickAdvanceResult MatchRuntimeTickDriver::advanceNextTick(
    const std::vector<TickBoundPlayerCommand>& envelopes) {
    if (currentTick_ == std::numeric_limits<std::uint64_t>::max()) {
        throw std::overflow_error("simulation tick identity overflowed");
    }
    const std::uint64_t nextTick = currentTick_ + 1U;

    std::vector<MatchPlayerCommand> commands;
    commands.reserve(envelopes.size());
    for (std::size_t i = 0U; i < envelopes.size(); ++i) {
        const auto& envelope = envelopes[i];
        if (validateCommandEnvelope(envelope, nextTick) != CommandEnvelopeStatus::Accepted) {
            throw std::invalid_argument("tick command envelope is invalid for the next simulation tick");
        }
        for (std::size_t previous = 0U; previous < i; ++previous) {
            if (envelopes[previous].commandId == envelope.commandId) {
                throw std::invalid_argument("duplicate command identity in one simulation tick");
            }
            if (envelopes[previous].playerId == envelope.playerId) {
                throw std::invalid_argument("multiple commands target the same player in one simulation tick");
            }
        }
        commands.push_back(envelope.command);
    }

    // Work on a local result first. The driver's state and tick identity are
    // committed only after MatchRuntime successfully completes exactly one step.
    MatchAdvanceResult advanced = advanceMatch(
        state_, config_.fixedStepSeconds, commands, config_);
    if (advanced.substepsExecuted != 1U || advanced.state.accumulatedSeconds != 0.0) {
        throw std::runtime_error("tick driver did not complete exactly one fixed simulation step");
    }

    state_ = advanced.state;
    currentTick_ = nextTick;
    return {currentTick_, std::move(advanced)};
}

}  // namespace footballsim
