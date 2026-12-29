#include "FootballSimCore/ShootingSelection.h"

#include <cmath>
#include <exception>
#include <iostream>
#include <limits>
#include <string_view>

using namespace footballsim;

namespace {
int failures = 0;
void expect(bool value, std::string_view message) {
    if (!value) { ++failures; std::cerr << "FAIL: " << message << '\n'; }
}
void near(double actual, double expected, std::string_view message) {
    expect(std::isfinite(actual) && std::abs(actual - expected) < 1e-9, message);
}
template <typename F> void throws(F&& function, std::string_view message) {
    try { function(); expect(false, message); } catch (const std::exception&) {}
}
ShootingSelectionConfig config() {
    return {{1.0, 0.0}, {10.0, -2.0}, {10.0, 2.0},
            1.0, 20.0, 0.0, 0.0, 5U};
}
void testEmptyLaneChoosesCenterOfCallerGoalMouth() {
    PlayerPerceptionSnapshot perception{};
    const auto selected = selectShootingTarget(config(), 1U, {}, perception);
    expect(selected.has_value(), "valid caller-defined goal mouth yields a target");
    if (selected) {
        expect(selected->targetSampleIndex == 2U, "clear lane prefers central sample");
        near(selected->targetPosition.x, 10.0, "target X lies on supplied goal line");
        near(selected->targetPosition.y, 0.0, "target Y is goal-mouth center");
        expect(!selected->nearestOpponentClearance,
               "no visible opponent remains explicitly unknown");
    }
}
void testVisibleOpponentBlocksShotLaneAndSelectionUsesOpenSide() {
    PlayerPerceptionSnapshot perception{};
    perception.visiblePlayers = {
        {90U, 2U, 5.0, 0.0, {5.0, 0.0}, {}}
    };
    auto selectionConfig = config();
    selectionConfig.minimumOpponentClearance = 0.1;
    const auto selected = selectShootingTarget(selectionConfig, 1U, {}, perception);
    expect(selected.has_value(), "unblocked side of goal remains eligible");
    if (selected) {
        expect(selected->targetSampleIndex != 2U,
               "center shot lane is rejected by visible opponent");
        expect(selected->nearestOpponentClearance &&
               *selected->nearestOpponentClearance >= 0.1,
               "selected lane meets configured opponent clearance");
    }
}
void testAllShotLanesCanBeRejected() {
    PlayerPerceptionSnapshot perception{};
    perception.visiblePlayers = {
        {90U, 2U, 5.0, 0.0, {5.0, 0.0}, {}}
    };
    auto selectionConfig = config();
    selectionConfig.minimumOpponentClearance = 100.0;
    expect(!selectShootingTarget(selectionConfig, 1U, {}, perception),
           "clearance threshold can reject every sampled lane");
}
void testDistanceAndForwardProgressConstraints() {
    PlayerPerceptionSnapshot perception{};
    auto selectionConfig = config();
    selectionConfig.minimumShotDistance = 11.0;
    expect(!selectShootingTarget(selectionConfig, 1U, {}, perception),
           "minimum distance rejects all targets beyond configured range");
    selectionConfig = config();
    selectionConfig.attackDirection = {-1.0, 0.0};
    expect(!selectShootingTarget(selectionConfig, 1U, {}, perception),
           "backward target direction is rejected by forward progress");
}
void testInputPermutationDoesNotChangeSelection() {
    PlayerPerceptionSnapshot first{};
    first.visiblePlayers = {
        {90U, 2U, 5.0, 0.0, {5.0, 0.2}, {}},
        {91U, 2U, 5.0, 0.0, {5.0, -0.2}, {}}
    };
    PlayerPerceptionSnapshot second{};
    second.visiblePlayers = {first.visiblePlayers[1], first.visiblePlayers[0]};
    auto selectionConfig = config();
    selectionConfig.minimumOpponentClearance = 0.01;
    const auto a = selectShootingTarget(selectionConfig, 1U, {}, first);
    const auto b = selectShootingTarget(selectionConfig, 1U, {}, second);
    expect(a && b && a->targetSampleIndex == b->targetSampleIndex,
           "permuting perceived opponents does not change selected target");
}
void testInvalidConfigurationAndObservationAreRejected() {
    PlayerPerceptionSnapshot perception{};
    auto invalid = config();
    invalid.targetSampleCount = 1U;
    throws([&] { (void)selectShootingTarget(invalid, 1U, {}, perception); },
           "fewer than two samples is invalid");
    invalid = config();
    invalid.goalPostA = invalid.goalPostB;
    throws([&] { (void)selectShootingTarget(invalid, 1U, {}, perception); },
           "degenerate goal mouth is invalid");
    invalid = config();
    invalid.attackDirection = {};
    throws([&] { (void)selectShootingTarget(invalid, 1U, {}, perception); },
           "zero attack direction is invalid");
    perception.visiblePlayers = {
        {90U, 2U, 1.0, 0.0,
         {std::numeric_limits<double>::infinity(), 0.0}, {}}
    };
    throws([&] { (void)selectShootingTarget(config(), 1U, {}, perception); },
           "non-finite perceived opponent position is invalid");
}
}  // namespace

int main() {
    testEmptyLaneChoosesCenterOfCallerGoalMouth();
    testVisibleOpponentBlocksShotLaneAndSelectionUsesOpenSide();
    testAllShotLanesCanBeRejected();
    testDistanceAndForwardProgressConstraints();
    testInputPermutationDoesNotChangeSelection();
    testInvalidConfigurationAndObservationAreRejected();
    if (failures != 0) {
        std::cerr << failures << " shooting selection test(s) failed\n";
        return 1;
    }
    std::cout << "Shooting selection: all tests passed\n";
}
