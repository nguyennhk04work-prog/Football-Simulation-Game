#include "FootballSimCore/PlayerPerception.h"

#include <algorithm>

#include <cmath>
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

void near(double actual, double expected, std::string_view message) {
    expect(std::abs(actual - expected) < 1e-9, message);
}

template <typename F>
void throws(F&& function, std::string_view message) {
    try {
        function();
        expect(false, message);
    } catch (const std::exception&) {
    }
}

PlayerPerceptionInput makeInput() {
    PlayerPerceptionInput input{};
    input.playerId = 10U;
    input.teamId = 1U;
    input.motion = {{0.0, 0.0}, {1.0, 0.0}, 0.0};
    input.ballPosition = {5.0, 0.0, 0.0};
    input.ballVelocity = {3.0, 1.0, 0.0};
    input.players = {
        {11U, 1U, {2.0, 0.0}, {1.0, 1.0}},
        {12U, 2U, {0.0, 3.0}, {-1.0, 0.0}},
        {13U, 2U, {4.0, 0.0}, {0.0, 0.0}},
        {14U, 1U, {-2.0, 0.0}, {0.0, 0.0}}
    };
    return input;
}

PlayerPerceptionConfig makeConfig() {
    return {10.0, 6.28318530717958647692};
}

void testBallAndPlayersArePerceivedWithRelativeKinematics() {
    const auto result = perceivePlayer(makeConfig(), makeInput());
    expect(result.ball.has_value(), "ball inside range and FOV is visible");
    if (result.ball) {
        near(result.ball->distance, 5.0, "ball distance is measured from observer");
        near(result.ball->bearingRadians, 0.0, "ball directly ahead has zero relative bearing");
        near(result.ball->relativeVelocity.x, 2.0, "ball relative X velocity is exposed");
        near(result.ball->relativeVelocity.y, 1.0, "ball relative Y velocity is exposed");
    }
    expect(result.visiblePlayers.size() == 4U, "all in-range players are visible in full FOV");
    if (result.visiblePlayers.size() == 4U) {
        expect(result.visiblePlayers[0].playerId == 11U,
               "visible players are ordered by distance");
        expect(result.visiblePlayers[1].playerId == 14U,
               "equal-distance players are ordered by stable player ID");
        near(result.visiblePlayers[0].relativeVelocity.y, 1.0,
             "player relative velocity is exposed");
    }
    expect(result.nearestTeammate && result.nearestTeammate->playerId == 11U,
           "nearest teammate is identified");
    expect(result.nearestOpponent && result.nearestOpponent->playerId == 12U,
           "nearest opponent is identified");
}

void testFieldOfViewAndRangeFilterObjects() {
    auto input = makeInput();
    input.motion.headingRadians = 0.0;
    input.players = {
        {21U, 1U, {0.0, 2.0}, {}},
        {22U, 2U, {-2.0, 0.0}, {}},
        {23U, 2U, {20.0, 0.0}, {}}
    };
    input.ballPosition = {-2.0, 0.0, 0.0};
    const auto result = perceivePlayer({5.0, 3.1415926535897932}, input);
    expect(!result.ball, "ball outside the observer FOV is not exposed");
    expect(result.visiblePlayers.size() == 1U,
           "objects outside FOV or view distance are filtered");
    if (!result.visiblePlayers.empty()) {
        expect(result.visiblePlayers.front().playerId == 21U,
               "object on the FOV boundary remains visible");
    }
}

void testEqualDistanceOrderingUsesStablePlayerId() {
    auto input = makeInput();
    input.playerId = 1U;
    input.players = {
        {30U, 2U, {0.0, 2.0}, {}},
        {20U, 1U, {2.0, 0.0}, {}},
        {10U, 2U, {2.0, 0.0}, {}}
    };
    const auto result = perceivePlayer(makeConfig(), input);
    expect(result.visiblePlayers.size() == 3U, "all tie-break players are visible");
    if (result.visiblePlayers.size() == 3U) {
        expect(result.visiblePlayers[0].playerId == 10U &&
               result.visiblePlayers[1].playerId == 20U &&
               result.visiblePlayers[2].playerId == 30U,
               "equal-distance observations are ordered by stable player ID");
    }
    expect(result.nearestOpponent && result.nearestOpponent->playerId == 10U,
           "nearest opponent tie resolves by stable player ID");
    expect(result.nearestTeammate && result.nearestTeammate->playerId == 20U,
           "nearest teammate is independent of input vector order");
}

void testObserverIsNeverReturnedAsAnOtherPlayer() {
    auto input = makeInput();
    input.players.push_back({10U, 1U, {1.0, 0.0}, {}});
    throws([&] { (void)perceivePlayer(makeConfig(), input); },
           "observer duplicated in observations is rejected");
}

void testDuplicateObservedPlayerIdsAreRejected() {
    auto input = makeInput();
    input.players.push_back({11U, 2U, {3.0, 1.0}, {}});
    throws([&] { (void)perceivePlayer(makeConfig(), input); },
           "duplicate observed player IDs are rejected");
}

void testInvalidConfigurationAndNonFiniteObservationsAreRejected() {
    auto input = makeInput();
    throws([&] { (void)perceivePlayer({0.0, 1.0}, input); },
           "zero view distance is rejected");
    throws([&] { (void)perceivePlayer({10.0, 7.0}, input); },
           "FOV greater than a full circle is rejected");
    input.players.front().position.x = INFINITY;
    throws([&] { (void)perceivePlayer(makeConfig(), input); },
           "non-finite observed player position is rejected");
}

void testPerceptionIsDeterministicUnderInputPermutation() {
    auto firstInput = makeInput();
    auto secondInput = firstInput;
    std::reverse(secondInput.players.begin(), secondInput.players.end());
    const auto first = perceivePlayer(makeConfig(), firstInput);
    const auto second = perceivePlayer(makeConfig(), secondInput);
    expect(first.visiblePlayers.size() == second.visiblePlayers.size(),
           "permuted input yields same visible-player count");
    if (first.visiblePlayers.size() == second.visiblePlayers.size()) {
        for (std::size_t i = 0U; i < first.visiblePlayers.size(); ++i) {
            expect(first.visiblePlayers[i].playerId == second.visiblePlayers[i].playerId,
                   "permuted input yields identical deterministic player order");
            near(first.visiblePlayers[i].distance, second.visiblePlayers[i].distance,
                 "permuted input yields identical distances");
        }
    }
}


void testNonFiniteRelativeVelocityFromFiniteInputsIsRejected() {
    auto input = makeInput();
    input.ballVelocity.x = std::numeric_limits<double>::max();
    input.motion.velocity.x = -std::numeric_limits<double>::max();
    throws([&] { (void)perceivePlayer(makeConfig(), input); },
           "overflowing ball relative velocity is rejected");
}

}  // namespace

int main() {
    testBallAndPlayersArePerceivedWithRelativeKinematics();
    testFieldOfViewAndRangeFilterObjects();
    testEqualDistanceOrderingUsesStablePlayerId();
    testObserverIsNeverReturnedAsAnOtherPlayer();
    testDuplicateObservedPlayerIdsAreRejected();
    testInvalidConfigurationAndNonFiniteObservationsAreRejected();
    testPerceptionIsDeterministicUnderInputPermutation();
    testNonFiniteRelativeVelocityFromFiniteInputsIsRejected();
    if (failures != 0) {
        std::cerr << failures << " test assertion(s) failed\n";
        return 1;
    }
    std::cout << "Player perception: all tests passed\n";
    return 0;
}
