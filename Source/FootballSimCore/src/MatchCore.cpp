#include "FootballSimCore/MatchCore.h"

#include <cmath>
#include <stdexcept>

namespace footballsim {

MatchCore::MatchCore(MatchCoreConfig config) : config_(config) {
    if (!std::isfinite(config_.halfDurationSeconds) || config_.halfDurationSeconds <= 0.0)
        throw std::invalid_argument("match half duration must be finite and positive");
}

void MatchCore::kickOff() {
    if (state_.phase != MatchPhase::Scheduled)
        throw std::logic_error("kick-off is only valid for a scheduled match");
    state_.phase = MatchPhase::FirstHalf;
}

void MatchCore::startSecondHalf() {
    if (state_.phase != MatchPhase::HalfTime)
        throw std::logic_error("second half can only start at half-time");
    state_.phase = MatchPhase::SecondHalf;
    state_.periodClockSeconds = 0.0;
}

MatchLifecycleAdvanceResult MatchCore::advance(double deltaSeconds) {
    if (!std::isfinite(deltaSeconds) || deltaSeconds <= 0.0)
        throw std::invalid_argument("match clock delta must be finite and positive");
    if (state_.phase != MatchPhase::FirstHalf && state_.phase != MatchPhase::SecondHalf)
        throw std::logic_error("match clock can only advance during a playing period");

    const MatchPhase before = state_.phase;
    const double remaining = config_.halfDurationSeconds - state_.periodClockSeconds;
    const double advanced = deltaSeconds < remaining ? deltaSeconds : remaining;
    state_.periodClockSeconds += advanced;
    state_.matchClockSeconds += advanced;
    if (state_.periodClockSeconds >= config_.halfDurationSeconds) {
        state_.periodClockSeconds = config_.halfDurationSeconds;
        state_.phase = before == MatchPhase::FirstHalf ? MatchPhase::HalfTime : MatchPhase::FullTime;
    }
    return {before, state_.phase, advanced, deltaSeconds - advanced};
}

void MatchCore::abandon() {
    if (state_.phase == MatchPhase::FullTime || state_.phase == MatchPhase::Abandoned)
        throw std::logic_error("a completed or abandoned match cannot be abandoned again");
    state_.phase = MatchPhase::Abandoned;
}

const MatchLifecycleState& MatchCore::state() const noexcept { return state_; }
const MatchCoreConfig& MatchCore::config() const noexcept { return config_; }

}  // namespace footballsim
