#pragma once

#include "FootballSimCore/IntervalArithmetic.h"

namespace footballsim::detail {

// Elapsed and remaining time are both enclosures. Each event bracket is
// relative to the current free-flight segment, not absolute match time.
struct IntervalWorldTimeState {
    NumericInterval elapsedSeconds{};
    NumericInterval remainingSeconds{};

    [[nodiscard]] bool isValid() const noexcept {
        return elapsedSeconds.isValid() && elapsedSeconds.lower >= 0.0L &&
               remainingSeconds.isValid() && remainingSeconds.lower >= 0.0L;
    }
};

enum class IntervalWorldTimeStatus {
    Advanced,
    InvalidInput,
    Uncertain
};

struct IntervalWorldTimeAdvanceResult {
    IntervalWorldTimeStatus status{IntervalWorldTimeStatus::InvalidInput};
    IntervalWorldTimeState state{};
};

// Initializes the accounting ledger without projecting interval duration.
[[nodiscard]] inline std::optional<IntervalWorldTimeState>
makeIntervalWorldTimeState(const NumericInterval& durationSeconds) noexcept {
    if (!intervalEnvironmentSupported() || !durationSeconds.isValid() ||
        durationSeconds.lower < 0.0L) {
        return std::nullopt;
    }
    return IntervalWorldTimeState{{0.0L, 0.0L}, durationSeconds};
}

// Advances the ledger by a certified event-time bracket. The event must fit
// within the guaranteed remaining horizon (event.upper <= remaining.lower).
// Both outputs are computed before publishing either one, so failure is
// transactional. Outward-rounding artifacts below zero are clamped only after
// the precondition proves the exact remaining duration is nonnegative.
[[nodiscard]] inline IntervalWorldTimeAdvanceResult
advanceIntervalWorldTime(
    const IntervalWorldTimeState& current,
    const NumericInterval& eventTimeBracket) noexcept {
    IntervalWorldTimeAdvanceResult result{};
    result.state = current;
    if (!intervalEnvironmentSupported() || !current.isValid() ||
        !eventTimeBracket.isValid() || eventTimeBracket.lower < 0.0L) {
        result.status = IntervalWorldTimeStatus::InvalidInput;
        return result;
    }
    if (eventTimeBracket.upper > current.remainingSeconds.lower) {
        result.status = IntervalWorldTimeStatus::Uncertain;
        return result;
    }

    const auto elapsed = intervalAdd(current.elapsedSeconds, eventTimeBracket);
    const auto remaining = intervalSubtract(current.remainingSeconds, eventTimeBracket);
    if (!elapsed || !remaining || remaining->upper < 0.0L) {
        result.status = IntervalWorldTimeStatus::Uncertain;
        return result;
    }
    // Both exact operands are nonnegative, so a negative lower endpoint
    // can only be an outward-rounding artifact. Clamp that endpoint while
    // retaining the computed upper enclosure.
    const auto nonnegativeElapsed = makeInterval(
        std::max(0.0L, elapsed->lower), elapsed->upper);
    const auto nonnegativeRemaining = makeInterval(
        std::max(0.0L, remaining->lower), remaining->upper);
    if (!nonnegativeElapsed || !nonnegativeRemaining) {
        result.status = IntervalWorldTimeStatus::Uncertain;
        return result;
    }

    const IntervalWorldTimeState next{*nonnegativeElapsed, *nonnegativeRemaining};
    if (!next.isValid()) {
        result.status = IntervalWorldTimeStatus::Uncertain;
        return result;
    }
    result.state = next;
    result.status = IntervalWorldTimeStatus::Advanced;
    return result;
}

}  // namespace footballsim::detail
