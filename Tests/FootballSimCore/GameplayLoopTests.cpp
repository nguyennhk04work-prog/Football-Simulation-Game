#include "FootballSimCore/GameplayLoop.h"

#include <cmath>
#include <exception>
#include <iostream>

using namespace footballsim;

namespace {
int failures = 0;
void expect(bool value, const char* message) {
    if (!value) { ++failures; std::cerr << "FAIL: " << message << '\n'; }
}
template<class F> void throws(F&& f, const char* message) {
    try { f(); expect(false, message); } catch (const std::exception&) {}
}
MatchState makeState() {
    MatchState state{};
    state.ball = {99U, {{-20.0, -20.0, 0.5}, 0.11}, {}, 1.0};
    for (std::uint64_t i=0; i<22U; ++i) {
        MatchPlayerState p{};
        p.id=i+1U; p.teamId=static_cast<std::uint8_t>(i/11U);
        p.motion.position={static_cast<double>(i%11U)*3.0,static_cast<double>(i/11U)*18.0};
        p.movement={20.0,8.0,8.0,12.0};
        state.players.push_back(p);
    }
    return state;
}
}

int main() {
    auto state = makeState();
    state.players.front().movement.maxSpeed = 0.1;
    GameplayLoopConfig config{};
    config.runtime.fixedStepSeconds = 1.0 / 60.0;
    config.maxCatchUpSteps = 4U;

    PlayerInputSnapshot move{};
    move.moveX = 1.0;
    move.sprint = true;
    auto first = advanceGameplayFrame(state, {}, 1.0 / 120.0,
        {{1U, move}}, 0U, config);
    expect(first.simulationSteps == 0U, "sub-step render frame does not advance simulation");
    expect(std::abs(first.loopState.accumulatorSeconds - 1.0/120.0) < 1e-9,
           "retains fractional frame time");

    auto second = advanceGameplayFrame(first.state, first.loopState, 1.0 / 120.0,
        {{1U, move}}, 0U, config);
    expect(second.simulationSteps == 1U, "two half frames produce one fixed simulation step");
    expect(second.state.players.front().motion.position.x > state.players.front().motion.position.x,
           "human input is mapped into the fixed-step match controller");
    expect(second.state.players.front().motion.velocity.length() > 0.1,
           "sprint raises the active player's speed cap for the simulation step");
    expect(second.state.players.front().movement.maxSpeed == state.players.front().movement.maxSpeed,
           "temporary sprint speed does not leak into persistent player configuration");

    PlayerInputSnapshot tap{};
    tap.pass = true;
    tap.passReceiverId = 2U;
    auto buffered = advanceGameplayFrame(state, {}, 1.0/120.0, {{1U,tap}}, 0U, config);
    PlayerInputSnapshot released{};
    auto consumed = advanceGameplayFrame(buffered.state, buffered.loopState, 1.0/120.0,
        {{1U,released}}, 0U, config);
    expect(consumed.simulationSteps == 1U, "buffered input waits for the next fixed tick");
    expect(!consumed.loopState.bufferedActions.at(1U).passPending,
           "one-shot action is consumed after one simulation step");

    throws([&] {
        (void)advanceGameplayFrame(state, {}, 1.0, {}, 0U, config);
    }, "rejects an excessive render-frame delta");
    throws([&] {
        (void)advanceGameplayFrame(state, {}, 1.0/60.0, {{12U,move}}, 0U, config);
    }, "rejects controlling a player on the opposing team");

    if (failures) { std::cerr << failures << " assertion(s) failed\n"; return 1; }
    std::cout << "Gameplay loop: all tests passed\n";
    return 0;
}
