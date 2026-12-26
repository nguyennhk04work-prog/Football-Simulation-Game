#pragma once

#include "FootballSimCore/IntervalContactEventScheduler.h"

#include <cstddef>
#include <cstdint>
#include <vector>

namespace footballsim::detail {

enum class IntervalColliderQueryStatus {
    Hit,
    NoHit,
    Uncertain,
    InvalidInput
};

// One record must be supplied for every eligible collider in the current
// free-flight segment. A Hit carries that collider's certified earliest
// candidate; NoHit is a proof for the whole requested horizon.
struct IntervalColliderQueryResult {
    std::uint64_t colliderId{};
    IntervalColliderQueryStatus status{IntervalColliderQueryStatus::InvalidInput};
    IntervalContactEventCandidate candidate{};
};

enum class IntervalCandidateAggregationStatus {
    Complete,
    NoEvent,
    Uncertain,
    InvalidInput,
    ContactIterationLimitReached
};

struct IntervalCandidateAggregationResult {
    IntervalCandidateAggregationStatus status{
        IntervalCandidateAggregationStatus::InvalidInput};
    std::vector<IntervalContactEventCandidate> candidates{};
    IntervalContactScheduleResult schedule{};
};

// Converts per-collider certified query outcomes into the only candidate set
// that may be passed to the scheduler. The caller supplies the eligible
// collider count independently; duplicate, missing, unknown, or malformed
// query results cannot be mistaken for a complete set.
[[nodiscard]] inline IntervalCandidateAggregationResult
aggregateIntervalColliderCandidates(
    const std::vector<IntervalColliderQueryResult>& queryResults,
    const std::vector<std::uint64_t>& eligibleColliderIds,
    std::uint64_t ballId,
    const NumericInterval& remainingSeconds,
    std::size_t completedContactIterations,
    std::size_t maxContactIterations) noexcept {
    IntervalCandidateAggregationResult result{};
    if (!intervalEnvironmentSupported() || !remainingSeconds.isValid() ||
        remainingSeconds.lower < 0.0L || eligibleColliderIds.size() != queryResults.size() ||
        completedContactIterations > maxContactIterations) {
        result.status = IntervalCandidateAggregationStatus::InvalidInput;
        return result;
    }

    for (std::size_t i = 0; i < eligibleColliderIds.size(); ++i) {
        if (eligibleColliderIds[i] == ballId) {
            result.status = IntervalCandidateAggregationStatus::InvalidInput;
            return result;
        }
        for (std::size_t j = 0; j < i; ++j) {
            if (eligibleColliderIds[j] == eligibleColliderIds[i]) {
                result.status = IntervalCandidateAggregationStatus::InvalidInput;
                return result;
            }
        }
    }

    for (std::size_t i = 0; i < queryResults.size(); ++i) {
        const auto& query = queryResults[i];
        bool isEligible = false;
        for (const auto eligibleId : eligibleColliderIds) {
            if (eligibleId == query.colliderId) isEligible = true;
        }
        if (!isEligible || query.colliderId == ballId) {
            result.status = IntervalCandidateAggregationStatus::InvalidInput;
            return result;
        }
        for (std::size_t j = 0; j < i; ++j) {
            if (queryResults[j].colliderId == query.colliderId) {
                result.status = IntervalCandidateAggregationStatus::InvalidInput;
                return result;
            }
        }

        if (query.status == IntervalColliderQueryStatus::Uncertain) {
            result.status = IntervalCandidateAggregationStatus::Uncertain;
            return result;
        }
        if (query.status == IntervalColliderQueryStatus::InvalidInput) {
            result.status = IntervalCandidateAggregationStatus::InvalidInput;
            return result;
        }
        if (query.status == IntervalColliderQueryStatus::NoHit) continue;

        if (query.status != IntervalColliderQueryStatus::Hit ||
            !query.candidate.isValid() ||
            query.candidate.ballId != ballId ||
            query.candidate.otherBodyId != query.colliderId) {
            result.status = IntervalCandidateAggregationStatus::InvalidInput;
            return result;
        }
        result.candidates.push_back(query.candidate);
    }

    result.schedule = selectEarliestIntervalContactEvent(
        result.candidates, remainingSeconds, completedContactIterations,
        maxContactIterations, true);

    switch (result.schedule.status) {
        case IntervalContactScheduleStatus::Selected:
            result.status = IntervalCandidateAggregationStatus::Complete;
            break;
        case IntervalContactScheduleStatus::NoEvent:
            result.status = IntervalCandidateAggregationStatus::NoEvent;
            break;
        case IntervalContactScheduleStatus::Uncertain:
            result.status = IntervalCandidateAggregationStatus::Uncertain;
            break;
        case IntervalContactScheduleStatus::InvalidInput:
            result.status = IntervalCandidateAggregationStatus::InvalidInput;
            break;
        case IntervalContactScheduleStatus::ContactIterationLimitReached:
            result.status = IntervalCandidateAggregationStatus::ContactIterationLimitReached;
            break;
    }
    return result;
}

}  // namespace footballsim::detail
