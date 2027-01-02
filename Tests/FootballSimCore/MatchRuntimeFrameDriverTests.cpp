#include "FootballSimCore/MatchRuntimeFrameDriver.h"

#include <cmath>
#include <cstdint>
#include <exception>
#include <iostream>
#include <limits>
#include <string_view>
#include <vector>

using namespace footballsim;

namespace {
int failures = 0;

void expect(bool value, std::string_view message) {
    if (!value) {
        ++failures;
        std::cerr << "FAIL: " << message << '\n';
    }
}

void near(double actual, double expected, double tolerance, std::string_view message) {
    expect(std::abs(actual - expected) <= tolerance, message);
}

template <typename F>
void throws(F&& action, std::string_view message) {
    try {
        action();
        expect(false, message);
    } catch (const std::exception&) {
    }
}

MatchState makeState() {
    MatchState state{};
    state.ball = {99U, {{0.0, 0.0, 5.0}, 0.11}, {}, 1.0};
    for (std::uint64_t i = 0U; i < 22U; ++i) {
        MatchPlayerState player{};
        player.id = i + 1U;
        player.teamId = static_cast<std::uint8_t>(i / 11U);
        player.motion.position = {
            static_cast<double>(i % 11U) * 4.0,
            static_cast<double>(i / 11U) * 20.0
        };
        player.movement = {20.0, 8.0, 8.0, 12.0};
        state.players.push_back(player);
    }
    return state;
}

TickBoundPlayerCommand command(
    const std::uint64_t commandId,
    const std::uint64_t tick,
    const std::uint64_t playerId) {
    return {commandId, tick, playerId, CommandOwner::Human,
            {playerId, {{10.0, 0.0}, 0.0, 0.0}}};
}

void framePlannerDrivesEachFixedTickWithItsOwnCommandBatch() {
    MatchRuntimeConfig config{};
    config.fixedStepSeconds = 0.1;
    config.maxSubstepsPerAdvance = 3U;
    MatchRuntimeFrameDriver driver(makeState(), config);

    const auto frame = driver.advanceFrame(0.3, {
        {command(1U, 1U, 1U)},
        {command(2U, 2U, 2U)},
        {command(3U, 3U, 3U)}
    });

    expect(frame.plannedSubsteps == 3U && frame.ticks.size() == 3U,
           "one render frame executes the planner's three fixed ticks");
    expect(frame.ticks[0].tick == 1U && frame.ticks[1].tick == 2U &&
           frame.ticks[2].tick == 3U,
           "frame driver returns monotonic tick identities");
    expect(driver.currentTick() == 3U,
           "authoritative runtime advances exactly three ticks");
    expect(driver.state().players[0].motion.position.x > 0.0 &&
           driver.state().players[1].motion.position.x > 4.0 &&
           driver.state().players[2].motion.position.x > 8.0,
           "each fixed tick receives only its own player's command batch");
    near(driver.accumulatedSeconds(), 0.0, 1e-12,
         "fully consumed frame leaves no retained backlog");
}

void overloadBacklogIsRetainedAndDrainedOnLaterFrames() {
    MatchRuntimeConfig config{};
    config.fixedStepSeconds = 0.1;
    config.maxSubstepsPerAdvance = 2U;
    MatchRuntimeFrameDriver driver(makeState(), config);

    const auto first = driver.advanceFrame(0.5, {{}, {}});
    expect(first.plannedSubsteps == 2U && first.ticks.size() == 2U,
           "overloaded frame is bounded by configured max substeps");
    near(first.retainedBacklogSeconds, 0.3, 1e-12,
         "unprocessed frame time is retained rather than discarded");

    const auto second = driver.advanceFrame(0.0, {{}, {}});
    expect(second.plannedSubsteps == 2U && driver.currentTick() == 4U,
           "subsequent frame drains two more fixed ticks");
    near(second.retainedBacklogSeconds, 0.1, 1e-12,
         "remaining overload backlog is preserved exactly");

    const auto third = driver.advanceFrame(0.0, {{}});
    expect(third.plannedSubsteps == 1U && driver.currentTick() == 5U,
           "later frame drains the final retained tick");
    near(driver.accumulatedSeconds(), 0.0, 1e-12,
         "backlog is fully drained without changing the fixed timestep");
}

void invalidBatchCountDoesNotMutateTickOrBacklog() {
    MatchRuntimeConfig config{};
    config.fixedStepSeconds = 0.1;
    config.maxSubstepsPerAdvance = 4U;
    MatchRuntimeFrameDriver driver(makeState(), config);

    throws([&] { (void)driver.advanceFrame(0.2, {{}}); },
           "missing per-tick batch is rejected before execution");
    expect(driver.currentTick() == 0U,
           "batch-count mismatch does not advance simulation");
    near(driver.accumulatedSeconds(), 0.0, 0.0,
         "batch-count mismatch does not commit frame time");

    const auto frame = driver.advanceFrame(0.05, {});
    expect(frame.plannedSubsteps == 0U,
           "sub-step render delta does not advance simulation");
    near(driver.accumulatedSeconds(), 0.05, 1e-12,
         "sub-step render delta is retained for the next frame");
}

void batchCountMismatchPreservesPreviouslyRetainedBacklog() {
    MatchRuntimeConfig config{};
    config.fixedStepSeconds = 0.1;
    config.maxSubstepsPerAdvance = 3U;
    MatchRuntimeFrameDriver driver(makeState(), config, 0U, 0.15);

    throws([&] { (void)driver.advanceFrame(0.05, {{}}); },
           "batch-count mismatch is rejected when a prior frame already retained time");
    expect(driver.currentTick() == 0U,
           "rejected frame leaves tick identity unchanged with existing backlog");
    near(driver.accumulatedSeconds(), 0.15, 1e-12,
         "rejected frame preserves the exact pre-existing backlog");

    const auto recovered = driver.advanceFrame(0.0, {{}});
    expect(recovered.ticks.size() == 1U && recovered.ticks[0].tick == 1U,
           "corrected batch count executes the previously planned tick");
    near(driver.accumulatedSeconds(), 0.05, 1e-12,
         "successful retry consumes one tick and retains only the fractional remainder");
}

void partialFrameFailureRetainsOnlyUncommittedTickTime() {
    MatchRuntimeConfig config{};
    config.fixedStepSeconds = 0.1;
    config.maxSubstepsPerAdvance = 3U;
    MatchRuntimeFrameDriver driver(makeState(), config);

    throws([&] {
        (void)driver.advanceFrame(0.3, {
            {command(1U, 1U, 1U)},
            {command(2U, 99U, 2U)},
            {command(3U, 3U, 3U)}
        });
    }, "invalid second-tick envelope fails the frame");

    expect(driver.currentTick() == 1U,
           "first successful tick remains committed after a later tick fails");
    near(driver.accumulatedSeconds(), 0.2, 1e-12,
         "failed tick and later time remain queued without replaying tick one");

    const auto recovered = driver.advanceFrame(0.0, {
        {command(4U, 2U, 2U)},
        {command(5U, 3U, 3U)}
    });
    expect(recovered.ticks.size() == 2U &&
           recovered.ticks[0].tick == 2U && recovered.ticks[1].tick == 3U,
           "retry resumes from the first uncommitted tick");
    near(driver.accumulatedSeconds(), 0.0, 1e-12,
         "successful retry consumes the retained backlog");
}

void invalidInitialBacklogIsRejected() {
    MatchRuntimeConfig config{};
    config.fixedStepSeconds = 0.1;
    throws([&] {
        MatchRuntimeFrameDriver driver(
            makeState(), config, 0U, std::numeric_limits<double>::infinity());
    }, "non-finite initial frame backlog is rejected");
}

}  // namespace

int main() {
    framePlannerDrivesEachFixedTickWithItsOwnCommandBatch();
    overloadBacklogIsRetainedAndDrainedOnLaterFrames();
    invalidBatchCountDoesNotMutateTickOrBacklog();
    batchCountMismatchPreservesPreviouslyRetainedBacklog();
    partialFrameFailureRetainsOnlyUncommittedTickTime();
    invalidInitialBacklogIsRejected();
    if (failures != 0) {
        std::cerr << failures << " MatchRuntimeFrameDriver test(s) failed\n";
        return 1;
    }
    std::cout << "All MatchRuntimeFrameDriver tests passed\n";
    return 0;
}
