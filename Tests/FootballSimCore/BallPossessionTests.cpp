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

void testReleasedPlayerCannotImmediatelyReacquireDuringCooldown() {
    BallPossessionInput input{};
    input.state.playerId = 7U;
    input.ballPosition = {0.0, 0.0, 0.0};
    input.players = {
        {7U, {3.0, 0.0, 0.0}, {}},
        {8U, {0.1, 0.0, 0.0}, {}}
    };
    input.config.reacquisitionCooldownSeconds = 1.0;
    input.simulationTimeSeconds = 5.0;
    const auto released = updateBallPossession(input);
    expect(released.event == PossessionEventType::Acquired, "other player can acquire immediately after release");
    expect(released.state.playerId == 8U, "cooldown excludes only the released player");
    expect(released.state.recentlyReleasedPlayerId == 7U, "released player identity is retained");
    near(*released.state.lastReleaseTimeSeconds, 5.0, "release timestamp is recorded");

    input.state = released.state;
    input.state.playerId.reset();
    input.players = {{7U, {0.1, 0.0, 0.0}, {}}, {8U, {3.0, 0.0, 0.0}, {}}};
    input.simulationTimeSeconds = 5.5;
    const auto duringCooldown = updateBallPossession(input);
    expect(!duringCooldown.state.playerId, "released player remains ineligible during cooldown");

    input.simulationTimeSeconds = 6.0;
    const auto afterCooldown = updateBallPossession(input);
    expect(afterCooldown.state.playerId == 7U, "released player becomes eligible when cooldown expires");
}

void testExplicitKickOrPassReleaseStartsCooldownEvenInsideRetentionRadius() {
    BallPossessionInput input{};
    input.state.playerId = 4U;
    input.players = {{4U, {0.1, 0.0, 0.0}, {}}, {5U, {0.2, 0.0, 0.0}, {}}};
    input.config.reacquisitionCooldownSeconds = 0.75;
    input.simulationTimeSeconds = 2.0;
    input.releaseRequested = true;
    const auto result = updateBallPossession(input);
    expect(result.state.recentlyReleasedPlayerId == 4U, "explicit release records kicker/passer");
    expect(result.state.playerId == 5U, "another eligible player may collect after explicit release");
}

void testNonOwningPlayerListOverloadMatchesCompatibilityInput() {
    const BallPossessionState state{};
    const Vec3 ballPosition{0.0, 0.0, 0.0};
    const Vec3 ballVelocity{3.0, 0.0, 0.0};
    const std::vector<BallControlPlayer> players{
        {20U, {0.4, 0.0, 0.0}, {1.0, 0.0, 0.0}},
        {10U, {0.2, 0.0, 0.0}, {0.5, 0.0, 0.0}}
    };
    BallPossessionConfig config{};
    config.firstTouchVelocityRetention = 0.25;
    const auto direct = updateBallPossession(
        state, ballPosition, ballVelocity, players, config, 4.0, false);

    BallPossessionInput compatibility{};
    compatibility.state = state;
    compatibility.ballPosition = ballPosition;
    compatibility.ballVelocity = ballVelocity;
    compatibility.players = players;
    compatibility.config = config;
    compatibility.simulationTimeSeconds = 4.0;
    const auto wrapped = updateBallPossession(compatibility);

    expect(direct.event == wrapped.event, "non-owning overload preserves transition type");
    expect(direct.state.playerId == wrapped.state.playerId,
           "non-owning overload preserves selected owner");
    near(direct.ballVelocity.x, wrapped.ballVelocity.x,
         "non-owning overload preserves first-touch velocity");
}

void testInvalidCooldownAndNonMonotonicReleaseTimeAreRejected() {
    BallPossessionInput input{};
    input.config.reacquisitionCooldownSeconds = -1.0;
    throws([&] { (void)updateBallPossession(input); }, "negative reacquisition cooldown is rejected");
    input.config.reacquisitionCooldownSeconds = 0.5;
    input.state.recentlyReleasedPlayerId = 1U;
    input.state.lastReleaseTimeSeconds = 2.0;
    input.simulationTimeSeconds = 1.0;
    throws([&] { (void)updateBallPossession(input); }, "release timestamp in the future is rejected");
}

}

int main() {
    testNearestEligiblePlayerAcquiresAndFirstTouchDampsVelocity();
    testStableIdBreaksExactDistanceTie();
    testExistingOwnerRetainsUntilRetentionRadiusExceeded();
    testReleaseCanBeFollowedByNewAcquisition();
    testFastBallCannotBeAcquired();
    testInvalidOwnerAndConfigurationAreRejected();
    testReleasedPlayerCannotImmediatelyReacquireDuringCooldown();
    testExplicitKickOrPassReleaseStartsCooldownEvenInsideRetentionRadius();
    testNonOwningPlayerListOverloadMatchesCompatibilityInput();
    testInvalidCooldownAndNonMonotonicReleaseTimeAreRejected();
    if (failures != 0) { std::cerr << failures << " test assertion(s) failed\n"; return 1; }
    std::cout << "Ball possession: all tests passed\n";
    return 0;
}
