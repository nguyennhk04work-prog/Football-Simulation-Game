#pragma once

#include "FootballSimCore/IntervalAuthoritativeBodyState.h"

#include <utility>
#include <vector>

namespace footballsim::detail {

enum class IntervalWorldAdvanceStatus {
    Advanced,
    InvalidInput,
    Uncertain
};

struct IntervalWorldAdvanceResult {
    IntervalWorldAdvanceStatus status{IntervalWorldAdvanceStatus::InvalidInput};
    std::vector<IntervalAuthoritativeBodyState> bodies{};
};

// Advances every dynamic body over the same physical-time enclosure.
// The operation is transactional: if any body cannot be advanced with a
// valid enclosure, no partially advanced body collection is published.
[[nodiscard]] inline IntervalWorldAdvanceResult
advanceIntervalAuthoritativeBodies(
    const std::vector<IntervalAuthoritativeBodyState>& bodies,
    const NumericInterval& physicalTime) noexcept {
    IntervalWorldAdvanceResult result{};
    result.bodies = bodies;

    if (!intervalEnvironmentSupported() || !physicalTime.isValid() ||
        physicalTime.lower < 0.0L) {
        result.status = IntervalWorldAdvanceStatus::InvalidInput;
        return result;
    }
    for (const auto& body : bodies) {
        if (!body.isValid()) {
            result.status = IntervalWorldAdvanceStatus::InvalidInput;
            return result;
        }
    }

    std::vector<IntervalAuthoritativeBodyState> advanced;
    advanced.reserve(bodies.size());
    for (const auto& body : bodies) {
        const auto next = advanceIntervalAuthoritativeBody(body, physicalTime);
        if (!next) {
            result.status = IntervalWorldAdvanceStatus::Uncertain;
            return result;
        }
        advanced.push_back(*next);
    }

    result.bodies = std::move(advanced);
    result.status = IntervalWorldAdvanceStatus::Advanced;
    return result;
}

}  // namespace footballsim::detail
