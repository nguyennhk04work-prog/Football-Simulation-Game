#include "FootballSimCore/MatchRuntimeFrameDriver.h"

#include "FootballSimCore/EngineAdapterContract.h"

#include <cmath>
#include <stdexcept>
#include <utility>

namespace footballsim {
namespace {

double backlogAfterCompletedSubsteps(
    const FixedStepFramePlan& plan,
    const std::size_t completedSubsteps,
    const double fixedStepSeconds) {
    const std::size_t remainingSubsteps = plan.substepsToExecute - completedSubsteps;
    const long double remaining =
        static_cast<long double>(plan.retainedBacklogSeconds) +
        static_cast<long double>(remainingSubsteps) *
            static_cast<long double>(fixedStepSeconds);
    const double result = static_cast<double>(remaining);
    if (!std::isfinite(result) || result < 0.0) {
        throw std::overflow_error("retained frame backlog is not representable");
    }
    return result;
}

}  // namespace

MatchRuntimeFrameDriver::MatchRuntimeFrameDriver(
    MatchState initialState,
    MatchRuntimeConfig config,
    const std::uint64_t initialTick,
    const double initialBacklogSeconds)
    : tickDriver_(std::move(initialState), config, initialTick),
      accumulatedSeconds_(initialBacklogSeconds),
      maxSubsteps_(config.maxSubstepsPerAdvance) {
    if (!std::isfinite(accumulatedSeconds_) || accumulatedSeconds_ < 0.0) {
        throw std::invalid_argument("initial frame backlog must be finite and non-negative");
    }
    if (maxSubsteps_ == 0U) {
        throw std::invalid_argument("frame driver requires a positive maximum substep count");
    }
}

MatchFrameAdvanceResult MatchRuntimeFrameDriver::advanceFrame(
    const double renderDeltaSeconds,
    const std::vector<std::vector<TickBoundPlayerCommand>>& commandBatches) {
    const FixedStepFramePlan plan = planFixedStepFrame(
        accumulatedSeconds_,
        renderDeltaSeconds,
        tickDriver_.fixedStepSeconds(),
        maxSubsteps_);

    if (commandBatches.size() != plan.substepsToExecute) {
        throw std::invalid_argument(
            "host must supply exactly one command batch for each planned fixed-step tick");
    }

    MatchFrameAdvanceResult result{};
    result.plannedSubsteps = plan.substepsToExecute;
    result.ticks.reserve(plan.substepsToExecute);

    for (const auto& batch : commandBatches) {
        try {
            result.ticks.push_back(tickDriver_.advanceNextTick(batch));
        } catch (...) {
            // Earlier ticks in this render frame are already authoritative.
            // Retain the failed tick and all later planned time for a retry;
            // never replay successfully committed substeps.
            accumulatedSeconds_ = backlogAfterCompletedSubsteps(
                plan, result.ticks.size(), tickDriver_.fixedStepSeconds());
            throw;
        }
    }

    accumulatedSeconds_ = plan.retainedBacklogSeconds;
    result.retainedBacklogSeconds = accumulatedSeconds_;
    return result;
}

}  // namespace footballsim
