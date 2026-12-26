#pragma once

#include "FootballSimCore/IntervalAuthoritativeWorldState.h"

#include <cstddef>
#include <cstdint>
#include <optional>
#include <vector>

namespace footballsim::detail {

struct IntervalContactEventCandidate {
    NumericInterval timeSeconds{};
    std::uint64_t ballId{};
    std::uint64_t otherBodyId{};
    IntervalWorldContactTarget target{IntervalWorldContactTarget::Player};

    [[nodiscard]] bool isValid() const noexcept {
        return timeSeconds.isValid() && timeSeconds.lower >= 0.0L;
    }
};

enum class IntervalContactScheduleStatus {
    Selected,
    NoEvent,
    Uncertain,
    InvalidInput,
    ContactIterationLimitReached
};

struct IntervalContactScheduleResult {
    IntervalContactScheduleStatus status{IntervalContactScheduleStatus::InvalidInput};
    std::optional<IntervalContactEventCandidate> selected{};
};

// Select only when one candidate's complete time enclosure is strictly
// earlier than every competitor. Never use midpoint, IDs, insertion order,
// or epsilon to break overlapping TOI brackets.
//
// candidateSetComplete is a caller assertion that every eligible collider
// was queried for this free-flight segment. An empty incomplete set cannot
// prove NoEvent. Candidates must fit the guaranteed remaining horizon.
[[nodiscard]] inline IntervalContactScheduleResult
selectEarliestIntervalContactEvent(
    const std::vector<IntervalContactEventCandidate>& candidates,
    const NumericInterval& remainingSeconds,
    std::size_t completedContactIterations,
    std::size_t maxContactIterations,
    bool candidateSetComplete) noexcept {
    if (!intervalEnvironmentSupported() || !remainingSeconds.isValid() ||
        remainingSeconds.lower < 0.0L) {
        return {IntervalContactScheduleStatus::InvalidInput, std::nullopt};
    }
    if (completedContactIterations >= maxContactIterations) {
        return {IntervalContactScheduleStatus::ContactIterationLimitReached,
                std::nullopt};
    }
    if (!candidateSetComplete) {
        return {IntervalContactScheduleStatus::Uncertain, std::nullopt};
    }
    if (candidates.empty()) {
        return {IntervalContactScheduleStatus::NoEvent, std::nullopt};
    }

    for (const auto& candidate : candidates) {
        if (!candidate.isValid()) {
            return {IntervalContactScheduleStatus::InvalidInput, std::nullopt};
        }
        if (candidate.timeSeconds.upper > remainingSeconds.lower) {
            return {IntervalContactScheduleStatus::Uncertain, std::nullopt};
        }
    }

    std::optional<std::size_t> earliest{};
    for (std::size_t i = 0; i < candidates.size(); ++i) {
        bool strictlyBeforeAll = true;
        for (std::size_t j = 0; j < candidates.size(); ++j) {
            if (i == j) continue;
            if (!(candidates[i].timeSeconds.upper <
                  candidates[j].timeSeconds.lower)) {
                strictlyBeforeAll = false;
                break;
            }
        }
        if (strictlyBeforeAll) {
            if (earliest.has_value()) {
                return {IntervalContactScheduleStatus::Uncertain, std::nullopt};
            }
            earliest = i;
        }
    }

    if (!earliest.has_value()) {
        return {IntervalContactScheduleStatus::Uncertain, std::nullopt};
    }
    return {IntervalContactScheduleStatus::Selected, candidates[*earliest]};
}

}  // namespace footballsim::detail
