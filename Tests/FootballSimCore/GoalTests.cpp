#include "FootballSimCore/Goal.h"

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
    expect(std::abs(actual - expected) < 1e-10, message);
}
template <typename F> void throws(F&& f, std::string_view message) {
    try { f(); expect(false, message); } catch (const std::exception&) {}
}

GoalDefinition positiveGoal() {
    return {10U, 1U, 50.0, 1, 3.66, 0.0, 2.44};
}

void testPositiveXGoalScoresWhenWholeBallCrosses() {
    const auto event = detectGoalCrossing({49.0, 0.0, 1.0}, {51.0, 0.0, 1.0}, 0.11, positiveGoal());
    expect(event.has_value(), "ball crossing inside positive-X goal mouth scores");
    if (event) {
        expect(event->goalId == 10U && event->defendingTeamId == 1U,
               "goal event identifies goal and defending team");
        near(event->timeFraction, 0.555, "goal crossing fraction waits for the entire ball to clear the plane");
        near(event->ballCenterAtFullCrossing.x, 50.11, "crossing position places the entire ball beyond the goal plane");
    }
}

void testNegativeXGoalUsesOppositeDirection() {
    GoalDefinition goal{11U, 0U, -50.0, -1, 3.66, 0.0, 2.44};
    const auto event = detectGoalCrossing({-49.0, 0.0, 1.0}, {-51.0, 0.0, 1.0}, 0.11, goal);
    expect(event.has_value(), "ball crossing inside negative-X goal mouth scores");
    const auto reverse = detectGoalCrossing({-51.0, 0.0, 1.0}, {-49.0, 0.0, 1.0}, 0.11, goal);
    expect(!reverse, "movement back into pitch does not score");
}

void testBallMustClearPostsAndCrossbar() {
    const auto postOverlap = detectGoalCrossing({49.0, 3.60, 1.0}, {51.0, 3.60, 1.0}, 0.11, positiveGoal());
    const auto barOverlap = detectGoalCrossing({49.0, 0.0, 2.40}, {51.0, 0.0, 2.40}, 0.11, positiveGoal());
    const auto clear = detectGoalCrossing({49.0, 3.54, 1.0}, {51.0, 3.54, 1.0}, 0.11, positiveGoal());
    expect(!postOverlap, "ball intersecting a post is not a goal");
    expect(!barOverlap, "ball intersecting the crossbar is not a goal");
    expect(clear.has_value(), "ball tangent to inner mouth boundary is accepted");
}

void testRequiresEntireBallToClearGoalPlane() {
    const auto partial = detectGoalCrossing({49.0, 0.0, 1.0}, {50.05, 0.0, 1.0}, 0.11, positiveGoal());
    expect(!partial, "ball center crossing the line is insufficient while part of the sphere remains on the pitch");
}

void testRequiresInsideToOutsidePlaneCrossing() {
    expect(!detectGoalCrossing({49.0, 0.0, 1.0}, {49.5, 0.0, 1.0}, 0.11, positiveGoal()),
           "remaining inside pitch does not score");
    expect(!detectGoalCrossing({51.0, 0.0, 1.0}, {52.0, 0.0, 1.0}, 0.11, positiveGoal()),
           "starting beyond goal plane does not score");
    expect(!detectGoalCrossing({51.0, 0.0, 1.0}, {49.0, 0.0, 1.0}, 0.11, positiveGoal()),
           "outside-to-inside crossing does not score");
}

void testTrajectoryQueryUsesCurvedPathAndFindsOutwardCrossing() {
    BallTrajectorySegment segment{};
    segment.durationSeconds = 1.0;
    segment.start = {{49.0, 0.0, 1.0}, {7.992, 0.0, 0.0}};
    segment.end = {{49.0, 0.0, 1.0}, {-7.992, 0.0, 0.0}};
    segment.acceleration = {-15.984, 0.0, 0.0};
    const auto event = detectGoalCrossing(segment, 0.11, positiveGoal());
    expect(event.has_value(),
           "curved trajectory detects an outward crossing even when it returns before segment end");
    if (event) {
        near(event->timeFraction, 1.0 / 6.0,
             "curved trajectory selects the first outward full-clearance root");
        near(event->ballCenterAtFullCrossing.x, 50.11,
             "curved trajectory crossing lies on the goal plane");
    }
}

void testTrajectoryQueryUsesVerticalAccelerationAtPlane() {
    BallTrajectorySegment segment{};
    segment.durationSeconds = 1.0;
    segment.start = {{49.0, 0.0, 1.0}, {2.0, 0.0, -1.0}};
    segment.end = {{51.0, 0.0, 0.0}, {2.0, 0.0, -1.0}};
    segment.acceleration = {};
    const auto event = detectGoalCrossing(segment, 0.11, positiveGoal());
    expect(event.has_value(), "trajectory crossing evaluates the exact accelerated height");
    if (event) near(event->ballCenterAtFullCrossing.z, 0.445,
                    "goal-mouth height is evaluated at exact full-clearance time");
}

void testRejectsInvalidGoalGeometry() {
    auto goal = positiveGoal();
    goal.outwardDirection = 0;
    throws([&] { (void)detectGoalCrossing({49.0, 0.0, 1.0}, {51.0, 0.0, 1.0}, 0.11, goal); },
           "invalid outward direction is rejected");
    goal = positiveGoal();
    goal.crossbarHeight = goal.groundHeight;
    throws([&] { (void)detectGoalCrossing({49.0, 0.0, 1.0}, {51.0, 0.0, 1.0}, 0.11, goal); },
           "invalid goal height is rejected");
}

}  // namespace

int main() {
    testPositiveXGoalScoresWhenWholeBallCrosses();
    testNegativeXGoalUsesOppositeDirection();
    testBallMustClearPostsAndCrossbar();
    testRequiresInsideToOutsidePlaneCrossing();
    testRequiresEntireBallToClearGoalPlane();
    testTrajectoryQueryUsesCurvedPathAndFindsOutwardCrossing();
    testTrajectoryQueryUsesVerticalAccelerationAtPlane();
    testRejectsInvalidGoalGeometry();
    if (failures != 0) { std::cerr << failures << " test assertion(s) failed\n"; return 1; }
    std::cout << "Goal detection: all tests passed\n";
    return 0;
}
