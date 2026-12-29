#include "FootballSimCore/BallPossession.h"

#include <cmath>
#include <exception>
#include <iostream>
#include <string_view>

using namespace footballsim;

namespace {
int failures = 0;
void expect(bool value, std::string_view message) {
    if (!value) { ++failures; std::cerr << "FAIL: " << message << '\n'; }
}
void near(double actual, double expected, std::string_view message) {
    expect(std::abs(actual - expected) < 1e-9, message);
}
template <typename F> void throws(F&& f, std::string_view message) {
    try { f(); expect(false, message); } catch (const std::exception&) {}
}

void testNearestEligiblePlayerAcquiresAndFirstTouchDampsVelocity() {
    BallPossessionInput input{};
    input.ballPosition = {0.0, 0.0, 0.0};
    input.ballVelocity = {5.0, 0.0, 0.0};
    input.players = {
        {20U, {0.5, 0.0, 0.0}, {1.0, 0.0, 0.0}},
        {10U, {0.2, 0.0, 0.0}, {1.0, 0.0, 0.0}}
    };
    input.config.firstTouchVelocityRetention = 0.0;
    const auto result = updateBallPossession(input);
    expect(result.event == PossessionEventType::Acquired, "eligible player acquires possession");
    expect(result.state.playerId == 10U, "nearest eligible player becomes owner");
    near(result.ballVelocity.x, 1.0, "first touch matches player velocity");
}

void testStableIdBreaksExactDistanceTie() {
    BallPossessionInput input{};
    input.players = {
        {20U, {0.5, 0.0, 0.0}, {}},
        {10U, {-0.5, 0.0, 0.0}, {}}
    };
    const auto result = updateBallPossession(input);
    expect(result.state.playerId == 10U, "lower stable ID wins equal-distance tie");
}

void testExistingOwnerRetainsUntilRetentionRadiusExceeded() {
    BallPossessionInput input{};
    input.state.playerId = 7U;
    input.players = {{7U, {1.0, 0.0, 0.0}, {}}};
    const auto result = updateBallPossession(input);
    expect(result.state.playerId == 7U, "owner retains possession inside retention radius");
    expect(result.event == PossessionEventType::None, "retention emits no transition event");
}

void testReleaseCanBeFollowedByNewAcquisition() {
    BallPossessionInput input{};
    input.state.playerId = 7U;
    input.players = {
        {7U, {3.0, 0.0, 0.0}, {}},
        {8U, {0.1, 0.0, 0.0}, {}}
    };
    const auto result = updateBallPossession(input);
    expect(result.event == PossessionEventType::Acquired, "new nearby player acquires after release");
    expect(result.previousPlayerId == 7U, "transition preserves previous owner");
    expect(result.currentPlayerId == 8U, "transition reports new owner");
}

void testFastBallCannotBeAcquired() {
    BallPossessionInput input{};
    input.ballVelocity = {30.0, 0.0, 0.0};
    input.players = {{1U, {}, {}}};
    const auto result = updateBallPossession(input);
    expect(!result.state.playerId, "relative speed gate prevents unrealistic acquisition");
}

void testInvalidOwnerAndConfigurationAreRejected() {
    BallPossessionInput input{};
    input.state.playerId = 99U;
    throws([&] { (void)updateBallPossession(input); }, "unknown owner is rejected");
    input.state.playerId.reset();
    input.config.retentionRadius = 0.1;
    throws([&] { (void)updateBallPossession(input); }, "retention radius below acquisition is rejected");
}
}

int main() {
    testNearestEligiblePlayerAcquiresAndFirstTouchDampsVelocity();
    testStableIdBreaksExactDistanceTie();
    testExistingOwnerRetainsUntilRetentionRadiusExceeded();
    testReleaseCanBeFollowedByNewAcquisition();
    testFastBallCannotBeAcquired();
    testInvalidOwnerAndConfigurationAreRejected();
    if (failures != 0) { std::cerr << failures << " test assertion(s) failed\n"; return 1; }
    std::cout << "Ball possession: all tests passed\n";
    return 0;
}
