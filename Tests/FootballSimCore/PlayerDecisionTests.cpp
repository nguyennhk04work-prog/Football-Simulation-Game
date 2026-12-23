#include "FootballSimCore/PlayerDecision.h"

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

PlayerDecisionContext makeContext() {
    return {1U, std::nullopt, {10.0, 20.0}, {12.0, 24.0}};
}

PlayerPerceptionSnapshot makePerception() {
    PlayerPerceptionSnapshot perception{};
    perception.ball = PerceivedBall{5.0, 0.0, {3.0, 4.0}, {-1.0, 0.0}};
    perception.nearestOpponent = PerceivedPlayer{
        42U, 2U, 2.0, 0.5, {-2.0, 1.0}, {0.0, 0.0}
    };
    perception.nearestTeammate = PerceivedPlayer{
        11U, 1U, 1.0, 0.0, {1.0, 0.0}, {0.0, 0.0}
    };
    return perception;
}

void testUnknownPossessionMovesTowardVisibleBall() {
    const auto result = decidePlayerAction(makeContext(), makePerception());
    expect(result.action == PlayerDecisionAction::MoveToBall,
           "unknown possession with visible ball selects move-to-ball");
    near(result.targetPosition.x, 13.0, "move-to-ball target X is world-space");
    near(result.targetPosition.y, 24.0, "move-to-ball target Y is world-space");
    expect(!result.targetPlayerId, "move-to-ball has no player target");
}

void testTeamPossessionSelectsSupportDestination() {
    auto context = makeContext();
    context.possessionTeamId = 1U;
    const auto result = decidePlayerAction(context, makePerception());
    expect(result.action == PlayerDecisionAction::Support,
           "own-team possession selects support");
    near(result.targetPosition.x, 12.0, "support uses supplied tactical X target");
    near(result.targetPosition.y, 24.0, "support uses supplied tactical Y target");
}

void testOpponentPossessionPressesNearestOpponent() {
    auto context = makeContext();
    context.possessionTeamId = 2U;
    const auto result = decidePlayerAction(context, makePerception());
    expect(result.action == PlayerDecisionAction::PressOpponent,
           "opponent possession selects press when an opponent is perceived");
    near(result.targetPosition.x, 8.0, "press target X is reconstructed in world space");
    near(result.targetPosition.y, 21.0, "press target Y is reconstructed in world space");
    expect(result.targetPlayerId && *result.targetPlayerId == 42U,
           "press action identifies the stable opponent player ID");
}

void testOpponentPossessionWithoutVisibleOpponentHoldsPosition() {
    auto context = makeContext();
    context.possessionTeamId = 2U;
    auto perception = makePerception();
    perception.nearestOpponent.reset();
    const auto result = decidePlayerAction(context, perception);
    expect(result.action == PlayerDecisionAction::HoldPosition,
           "opponent possession without a visible opponent safely holds position");
    near(result.targetPosition.x, 10.0, "hold target X is current position");
    near(result.targetPosition.y, 20.0, "hold target Y is current position");
}

void testUnknownPossessionWithoutVisibleBallHoldsPosition() {
    auto perception = makePerception();
    perception.ball.reset();
    const auto result = decidePlayerAction(makeContext(), perception);
    expect(result.action == PlayerDecisionAction::HoldPosition,
           "unknown possession without visible ball holds position");
}

void testDecisionRejectsNonFiniteContextAndPerception() {
    auto context = makeContext();
    context.supportPosition.x = std::numeric_limits<double>::infinity();
    throws([&] { (void)decidePlayerAction(context, makePerception()); },
           "non-finite support position is rejected");

    context = makeContext();
    auto perception = makePerception();
    perception.ball->relativePosition.y = std::numeric_limits<double>::quiet_NaN();
    throws([&] { (void)decidePlayerAction(context, perception); },
           "non-finite perceived ball data is rejected");
}

void testDecisionIsIndependentOfVisiblePlayerVectorOrder() {
    auto first = makePerception();
    auto second = first;
    second.visiblePlayers = {
        {9U, 2U, 3.0, 0.2, {3.0, 0.0}, {},},
        {7U, 1U, 1.0, 0.1, {1.0, 0.0}, {},}
    };
    first.visiblePlayers = {
        {7U, 1U, 1.0, 0.1, {1.0, 0.0}, {},},
        {9U, 2U, 3.0, 0.2, {3.0, 0.0}, {},}
    };
    auto context = makeContext();
    context.possessionTeamId = 2U;
    const auto a = decidePlayerAction(context, first);
    const auto b = decidePlayerAction(context, second);
    expect(a.action == b.action && a.targetPlayerId == b.targetPlayerId,
           "decision output is invariant under visible-player input permutation");
    near(a.targetPosition.x, b.targetPosition.x,
         "permuted visible players preserve target X");
    near(a.targetPosition.y, b.targetPosition.y,
         "permuted visible players preserve target Y");
}


void testDecisionRejectsInconsistentTeamClassification() {
    auto perception = makePerception();
    perception.nearestOpponent->teamId = 1U;
    auto context = makeContext();
    context.possessionTeamId = 2U;
    throws([&] { (void)decidePlayerAction(context, perception); },
           "nearest opponent with observer team ID is rejected");
}

void testDecisionRejectsOverflowedWorldTarget() {
    auto context = makeContext();
    context.playerPosition.x = std::numeric_limits<double>::max();
    auto perception = makePerception();
    perception.ball->relativePosition.x = std::numeric_limits<double>::max();
    throws([&] { (void)decidePlayerAction(context, perception); },
           "finite relative position that overflows world target is rejected");
}

}  // namespace

int main() {
    testUnknownPossessionMovesTowardVisibleBall();
    testTeamPossessionSelectsSupportDestination();
    testOpponentPossessionPressesNearestOpponent();
    testOpponentPossessionWithoutVisibleOpponentHoldsPosition();
    testUnknownPossessionWithoutVisibleBallHoldsPosition();
    testDecisionRejectsNonFiniteContextAndPerception();
    testDecisionIsIndependentOfVisiblePlayerVectorOrder();
    testDecisionRejectsInconsistentTeamClassification();
    testDecisionRejectsOverflowedWorldTarget();
    if (failures != 0) {
        std::cerr << failures << " test assertion(s) failed\n";
        return 1;
    }
    std::cout << "Player decision: all tests passed\n";
    return 0;
}
