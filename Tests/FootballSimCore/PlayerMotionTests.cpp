#include "FootballSimCore/PlayerMotion.h"

#include <cmath>
#include <exception>
#include <iostream>
#include <limits>
#include <string_view>

using footballsim::MovementConfig;
using footballsim::MovementInput;
using footballsim::PlayerMotionSimulator;
using footballsim::PlayerMotionState;
using footballsim::Vec2;

namespace {

int failures = 0;

void expect(bool condition, std::string_view message) {
    if (!condition) {
        ++failures;
        std::cerr << "FAIL: " << message << '\n';
    }
}

void expectNear(double actual, double expected, std::string_view message) {
    expect(std::abs(actual - expected) < 1e-9, message);
}

template <typename Callable>
void expectThrows(Callable&& callable, std::string_view message) {
    try {
        callable();
        expect(false, message);
    } catch (const std::exception&) {
        // Expected invalid-input rejection.
    }
}

template <typename Callable>
void expectOverflow(Callable&& callable, std::string_view message) {
    try {
        callable();
        expect(false, message);
    } catch (const std::overflow_error&) {
        // The numerical contract specifically requires overflow rejection.
    } catch (const std::exception&) {
        expect(false, message);
    }
}

void testSemiImplicitIntegration() {
    const PlayerMotionSimulator simulator({10.0, 20.0});
    const auto next = simulator.step(
        {{0.0, 0.0}, {0.0, 0.0}},
        {{10.0, 0.0}},
        0.1
    );
    expectNear(next.velocity.x, 1.0, "acceleration updates velocity");
    expectNear(next.position.x, 0.1, "position uses updated velocity");
}

void testAccelerationLimit() {
    const PlayerMotionSimulator simulator({2.0, 100.0});
    const auto next = simulator.step(
        {},
        {{100.0, 0.0}},
        0.5
    );
    expectNear(next.velocity.x, 1.0, "requested acceleration is magnitude-clamped");
}

void testSpeedLimit() {
    const PlayerMotionSimulator simulator({100.0, 3.0});
    const auto next = simulator.step(
        {{0.0, 0.0}, {2.0, 0.0}},
        {{10.0, 0.0}},
        1.0
    );
    expectNear(next.velocity.length(), 3.0, "velocity magnitude respects configured cap");
    expectNear(next.position.x, 3.0, "position advances at capped speed");
}

void testZeroInputPreservesMomentum() {
    const PlayerMotionSimulator simulator({10.0, 20.0});
    const auto next = simulator.step(
        {{4.0, -2.0}, {3.0, 1.0}},
        {},
        0.25
    );
    expectNear(next.velocity.x, 3.0, "zero input preserves x velocity");
    expectNear(next.velocity.y, 1.0, "zero input preserves y velocity");
    expectNear(next.position.x, 4.75, "zero input still advances x position");
    expectNear(next.position.y, -1.75, "zero input still advances y position");
}

void testDeterministicReplay() {
    const PlayerMotionSimulator simulator({7.5, 9.0});
    PlayerMotionState a{};
    PlayerMotionState b{};
    const MovementInput inputs[] = {
        {{3.0, 1.0}}, {{0.0, 5.0}}, {{-2.0, 0.0}}, {{0.0, 0.0}}
    };
    for (const auto& input : inputs) {
        a = simulator.step(a, input, 1.0 / 60.0);
        b = simulator.step(b, input, 1.0 / 60.0);
    }
    expectNear(a.position.x, b.position.x, "replay position x is repeatable");
    expectNear(a.position.y, b.position.y, "replay position y is repeatable");
    expectNear(a.velocity.x, b.velocity.x, "replay velocity x is repeatable");
    expectNear(a.velocity.y, b.velocity.y, "replay velocity y is repeatable");
}

void testBrakingReducesSpeedWithoutReversing() {
    const PlayerMotionSimulator simulator({0.0, 20.0, 0.0, 4.0});
    const auto next = simulator.step(
        {{0.0, 0.0}, {3.0, 4.0}},
        {{0.0, 0.0}, {}, 1.0},
        0.5
    );
    expectNear(next.velocity.length(), 3.0, "braking reduces speed by deceleration times dt");
    expectNear(next.velocity.x, 1.8, "braking preserves velocity direction x");
    expectNear(next.velocity.y, 2.4, "braking preserves velocity direction y");
}

void testBrakingStopsAtZeroWithoutReversing() {
    const PlayerMotionSimulator simulator({0.0, 20.0, 0.0, 10.0});
    const auto next = simulator.step(
        {{0.0, 0.0}, {1.0, 0.0}},
        {{0.0, 0.0}, {}, 1.0},
        1.0
    );
    expectNear(next.velocity.length(), 0.0, "braking clamps speed at zero");
    expectNear(next.velocity.x, 0.0, "braking does not reverse direction");
}

void testPartialBrakingIntensityScalesDeceleration() {
    const PlayerMotionSimulator simulator({0.0, 20.0, 0.0, 8.0});
    const auto next = simulator.step(
        {{0.0, 0.0}, {5.0, 0.0}},
        {{0.0, 0.0}, {}, 0.25},
        0.5
    );
    expectNear(next.velocity.x, 4.0, "partial braking scales configured deceleration");
}

void testBrakingIntensityMustBeNormalized() {
    const PlayerMotionSimulator simulator({0.0, 20.0, 0.0, 4.0});
    expectThrows([&] {
        (void)simulator.step({}, {{0.0, 0.0}, {}, 1.01}, 0.1);
    }, "braking intensity above one is rejected");
    expectThrows([&] {
        (void)simulator.step({}, {{0.0, 0.0}, {}, -0.01}, 0.1);
    }, "negative braking intensity is rejected");
}

void testHeadingUsesShortestAngularPath() {
    constexpr double pi = 3.14159265358979323846;
    const PlayerMotionSimulator simulator({0.0, 0.0, 10.0});
    const auto next = simulator.step(
        {{0.0, 0.0}, {0.0, 0.0}, pi - 0.1},
        {{0.0, 0.0}, -pi + 0.1},
        0.1
    );
    expectNear(next.headingRadians, -pi + 0.1, "heading takes short path across wrap boundary");
}

void testHeadingRespectsTurnRateLimit() {
    const PlayerMotionSimulator simulator({0.0, 0.0, 1.0});
    const auto next = simulator.step(
        {},
        {{0.0, 0.0}, 2.0},
        0.25
    );
    expectNear(next.headingRadians, 0.25, "heading change is limited by configured turn rate");
}

void testHeadingRemainsWhenNoTargetIsProvided() {
    const PlayerMotionSimulator simulator({0.0, 0.0, 5.0});
    const auto next = simulator.step(
        {{0.0, 0.0}, {0.0, 0.0}, 0.75},
        {},
        0.1
    );
    expectNear(next.headingRadians, 0.75, "heading remains unchanged without desired heading");
}

void testInvalidInputsAreRejected() {
    expectThrows([] { PlayerMotionSimulator invalid({-1.0, 10.0}); },
                 "negative acceleration limit is rejected");
    expectThrows([] { PlayerMotionSimulator invalid({1.0, -1.0}); },
                 "negative speed limit is rejected");
    expectThrows([] { PlayerMotionSimulator invalid({1.0, 1.0, -1.0}); },
                 "negative turn-rate limit is rejected");
    expectThrows([] { PlayerMotionSimulator invalid({1.0, 1.0, 1.0, -1.0}); },
                 "negative braking deceleration is rejected");
    const PlayerMotionSimulator simulator({1.0, 1.0});
    expectThrows([&] { (void)simulator.step({}, {}, 0.0); },
                 "zero timestep is rejected");
    expectThrows([&] { (void)simulator.step({}, {}, -0.01); },
                 "negative timestep is rejected");
    expectThrows([&] {
        (void)simulator.step({}, {{NAN, 0.0}}, 1.0 / 60.0);
    }, "non-finite acceleration is rejected");
    expectThrows([&] {
        (void)simulator.step({}, {{0.0, 0.0}, NAN}, 1.0 / 60.0);
    }, "non-finite desired heading is rejected");
}


void testMagnitudeClampHandlesFiniteComponentsWhoseNormOverflows() {
    const double maximum = std::numeric_limits<double>::max();
    const PlayerMotionSimulator simulator({0.0, 10.0});
    const auto next = simulator.step(
        {{0.0, 0.0}, {maximum, maximum}},
        {},
        0.01
    );
    expect(std::isfinite(next.velocity.x) && std::isfinite(next.velocity.y),
           "finite extreme velocity is clamped without intermediate norm overflow");
    expectNear(next.velocity.length(), 10.0,
               "extreme velocity magnitude is clamped to configured maximum");
}

void testAccelerationIntegrationRejectsOverflowBeforeProducingInvalidVelocity() {
    const double maximum = std::numeric_limits<double>::max();
    const PlayerMotionSimulator simulator({maximum, maximum});
    expectOverflow([&] {
        (void)simulator.step({}, {{maximum, 0.0}}, maximum);
    }, "finite acceleration and timestep whose product overflows are rejected");
}

void testVelocityAndPositionAdditionOverflowAreRejected() {
    const double maximum = std::numeric_limits<double>::max();
    const PlayerMotionSimulator velocitySimulator({maximum, maximum});
    expectOverflow([&] {
        (void)velocitySimulator.step(
            {{}, {maximum, 0.0}},
            {{maximum, 0.0}},
            1.0
        );
    }, "velocity addition overflow is rejected before clamping");

    const PlayerMotionSimulator positionSimulator({0.0, maximum});
    expectOverflow([&] {
        (void)positionSimulator.step(
            {{maximum, 0.0}, {maximum / 2.0, 0.0}},
            {},
            2.0
        );
    }, "position addition overflow is rejected after finite displacement integration");
}

void testPositionIntegrationRejectsOverflow() {
    const double maximum = std::numeric_limits<double>::max();
    const PlayerMotionSimulator simulator({0.0, maximum});
    expectOverflow([&] {
        (void)simulator.step(
            {{maximum, 0.0}, {maximum, 0.0}},
            {},
            2.0
        );
    }, "position integration rejects a finite velocity and timestep whose displacement overflows");
}

void testBrakingWithExtremeFiniteTimestepStopsWithoutOverflow() {
    const double maximum = std::numeric_limits<double>::max();
    const PlayerMotionSimulator simulator({0.0, 20.0, 0.0, maximum});
    const auto next = simulator.step(
        {{}, {3.0, 4.0}},
        {{}, {}, 1.0},
        maximum
    );
    expect(next.velocity.isFinite(),
           "extreme finite braking timestep keeps velocity finite");
    expectNear(next.velocity.length(), 0.0,
               "extreme finite braking timestep stops without reversing");
}

void testHeadingReachesTargetWithExtremeFiniteTurnBudget() {
    const double maximum = std::numeric_limits<double>::max();
    const PlayerMotionSimulator simulator({0.0, 0.0, maximum});
    const auto next = simulator.step(
        {},
        {{}, 1.25},
        maximum
    );
    expectNear(next.headingRadians, 1.25,
               "extreme finite turn budget reaches the normalized target without non-finite heading");
}

void testHeadingDifferenceHandlesExtremeFiniteAngles() {
    const double maximum = std::numeric_limits<double>::max();
    const PlayerMotionSimulator simulator({0.0, 0.0, 1.0});
    const auto next = simulator.step(
        {{}, {}, -maximum},
        {{}, maximum},
        0.25
    );
    expect(std::isfinite(next.headingRadians),
           "opposite-sign extreme finite headings produce finite normalized heading");
    expect(std::abs(next.headingRadians) <= 3.14159265358979323846,
           "extreme heading remains in the normalized angular range");
}

}  // namespace

int main() {
    testSemiImplicitIntegration();
    testAccelerationLimit();
    testSpeedLimit();
    testZeroInputPreservesMomentum();
    testDeterministicReplay();
    testBrakingReducesSpeedWithoutReversing();
    testBrakingStopsAtZeroWithoutReversing();
    testPartialBrakingIntensityScalesDeceleration();
    testBrakingIntensityMustBeNormalized();
    testHeadingUsesShortestAngularPath();
    testHeadingRespectsTurnRateLimit();
    testHeadingRemainsWhenNoTargetIsProvided();
    testInvalidInputsAreRejected();
    testMagnitudeClampHandlesFiniteComponentsWhoseNormOverflows();
    testAccelerationIntegrationRejectsOverflowBeforeProducingInvalidVelocity();
    testVelocityAndPositionAdditionOverflowAreRejected();
    testPositionIntegrationRejectsOverflow();
    testBrakingWithExtremeFiniteTimestepStopsWithoutOverflow();
    testHeadingReachesTargetWithExtremeFiniteTurnBudget();
    testHeadingDifferenceHandlesExtremeFiniteAngles();

    if (failures != 0) {
        std::cerr << failures << " test assertion(s) failed\n";
        return 1;
    }
    std::cout << "FootballSimCore: all tests passed\n";
    return 0;
}
