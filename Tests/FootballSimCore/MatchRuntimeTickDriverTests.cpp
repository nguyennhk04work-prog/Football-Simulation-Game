#include "FootballSimCore/MatchRuntimeTickDriver.h"

#include <cmath>
#include <cstdint>
#include <exception>
#include <iostream>
#include <limits>
#include <string_view>

using namespace footballsim;

namespace {
int failures = 0;

void expect(bool value, std::string_view message) {
    if (!value) {
        ++failures;
        std::cerr << "FAIL: " << message << '\n';
    }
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
    state.ball = {99U, {{0.0, 0.0, 5.0}, 0.11}, {0.0, 0.0, 0.0}, 1.0};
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
    const std::uint64_t playerId,
    const MovementInput movement) {
    return {commandId, tick, playerId, CommandOwner::Human, {playerId, movement}};
}

void eachCatchUpTickReceivesItsOwnCommandBatch() {
    MatchRuntimeTickDriver driver(makeState());
    const auto first = driver.advanceNextTick({
        command(1U, 1U, 1U, {{10.0, 0.0}, 0.0, 0.0})
    });
    expect(first.tick == 1U && first.advance.substepsExecuted == 1U,
           "first host call advances exactly tick one");
    expect(first.advance.state.players.front().motion.position.x > 0.0,
           "tick-one command moves its selected player");

    const double secondPlayerBefore = driver.state().players[1U].motion.position.x;
    const auto second = driver.advanceNextTick({
        command(2U, 2U, 2U, {{10.0, 0.0}, 0.0, 0.0})
    });
    expect(second.tick == 2U && second.advance.substepsExecuted == 1U,
           "second host call advances exactly tick two");
    expect(second.advance.state.players[1U].motion.position.x > secondPlayerBefore,
           "tick-two command moves its own selected player");
    expect(driver.currentTick() == 2U,
           "driver owns a monotonic authoritative tick identity");
    expect(driver.state().accumulatedSeconds == 0.0,
           "each successful host tick ends on a fixed-step boundary");
}

void invalidTickAndDuplicateCommandsAreRejectedWithoutAdvancing() {
    MatchRuntimeTickDriver driver(makeState());
    throws([&] {
        (void)driver.advanceNextTick({command(1U, 2U, 1U, {{1.0, 0.0}, 0.0, 0.0})});
    }, "future tick command is rejected");
    expect(driver.currentTick() == 0U, "rejected future command does not advance tick");

    throws([&] {
        (void)driver.advanceNextTick({
            command(7U, 1U, 1U, {{1.0, 0.0}, 0.0, 0.0}),
            command(7U, 1U, 2U, {{1.0, 0.0}, 0.0, 0.0})
        });
    }, "duplicate command IDs in a tick are rejected");
    expect(driver.currentTick() == 0U, "duplicate command batch does not advance tick");

    throws([&] {
        (void)driver.advanceNextTick({
            command(8U, 1U, 1U, {{1.0, 0.0}, 0.0, 0.0}),
            command(9U, 1U, 1U, {{2.0, 0.0}, 0.0, 0.0})
        });
    }, "two commands for one player in a tick are rejected");
    expect(driver.currentTick() == 0U, "duplicate player batch does not advance tick");
}

void invalidIdentityAndStaleTicksAreRejected() {
    MatchRuntimeTickDriver driver(makeState());
    throws([&] {
        (void)driver.advanceNextTick({command(0U, 1U, 1U, {{1.0, 0.0}, 0.0, 0.0})});
    }, "zero command ID is rejected");

    (void)driver.advanceNextTick({});
    throws([&] {
        (void)driver.advanceNextTick({command(2U, 1U, 1U, {{1.0, 0.0}, 0.0, 0.0})});
    }, "stale command tick is rejected after the driver advances");
    expect(driver.currentTick() == 1U, "stale command does not advance state");
}

void invalidInitialBoundaryAndTickOverflowAreRejected() {
    MatchState backlog = makeState();
    backlog.accumulatedSeconds = 0.001;
    throws([&] { MatchRuntimeTickDriver driver(backlog); },
           "driver rejects initial state that is not on a fixed-step boundary");

    throws([&] {
        MatchRuntimeTickDriver driver(makeState(), {}, std::numeric_limits<std::uint64_t>::max());
        (void)driver.advanceNextTick({});
    }, "tick identity overflow is rejected");
}

}  // namespace

int main() {
    eachCatchUpTickReceivesItsOwnCommandBatch();
    invalidTickAndDuplicateCommandsAreRejectedWithoutAdvancing();
    invalidIdentityAndStaleTicksAreRejected();
    invalidInitialBoundaryAndTickOverflowAreRejected();
    if (failures != 0) {
        std::cerr << failures << " MatchRuntimeTickDriver test(s) failed\n";
        return 1;
    }
    std::cout << "All MatchRuntimeTickDriver tests passed\n";
    return 0;
}
