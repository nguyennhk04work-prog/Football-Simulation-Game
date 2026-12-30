#include "FootballSimCore/BallMotion.h"
#include "FootballSimCore/BallSurfaceConfig.h"

#include <cmath>
#include <exception>
#include <iostream>
#include <string_view>

using footballsim::BallMotionConfig;
using footballsim::BallMotionSimulator;
using footballsim::BallMotionState;
using footballsim::Vec3;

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

void testSharedBallSurfaceAdaptersKeepModelSpecificSemantics() {
    const footballsim::BallSurfaceConfig surface{0.42, 0.83, 1.7, 0.26};
    const auto motion = footballsim::makeBallMotionConfig(surface, 9.81, -0.25);
    expectNear(motion.gravityAcceleration, 9.81,
               "shared surface BallMotion adapter preserves gravity");
    expectNear(motion.groundHeight, -0.25,
               "shared surface BallMotion adapter preserves ground height");
    expectNear(motion.restitution, 0.42,
               "shared surface BallMotion adapter maps normal restitution");
    expectNear(motion.groundTangentialRetention, 0.83,
               "shared surface BallMotion adapter maps impact tangential retention");
    expectNear(motion.rollingDeceleration, 1.7,
               "shared surface BallMotion adapter maps rolling deceleration");

    footballsim::WorldStepInput world{};
    world.durationSeconds = 0.02;
    world.restitution = 0.1;
    world.frictionCoefficient = 0.9;
    const auto adapted = footballsim::applyBallSurfaceConfig(world, surface);
    expectNear(adapted.restitution, 0.42,
               "shared surface WorldStep adapter maps normal restitution");
    expectNear(adapted.frictionCoefficient, 0.26,
               "shared surface WorldStep adapter maps dynamic friction coefficient");
    expectNear(adapted.durationSeconds, world.durationSeconds,
               "shared surface WorldStep adapter preserves unrelated step inputs");
}

void testFreeFlightUsesSemiImplicitEuler() {
    const BallMotionSimulator simulator({10.0, 0.0, 0.5, 0.8});
    const auto next = simulator.step(
        {{0.0, 0.0, 5.0}, {2.0, 0.0, 3.0}},
        0.1
    );
    expectNear(next.velocity.z, 2.0, "gravity updates vertical velocity");
    expectNear(next.position.z, 5.2, "position uses updated vertical velocity");
    expectNear(next.position.x, 0.2, "horizontal free flight is constant without contact");
}

void testConstantAccelerationUsesKinematicEquation() {
    const auto next = footballsim::integrateConstantAcceleration(
        {{1.0, -2.0, 5.0}, {3.0, 4.0, 2.0}},
        {2.0, -4.0, -10.0}, 0.5
    );
    expectNear(next.position.x, 2.75, "constant acceleration position x uses v*t + half*a*t^2");
    expectNear(next.position.y, -0.5, "constant acceleration position y is integrated");
    expectNear(next.position.z, 4.75, "constant acceleration position z is integrated");
    expectNear(next.velocity.x, 4.0, "constant acceleration updates velocity x");
    expectNear(next.velocity.y, 2.0, "constant acceleration updates velocity y");
    expectNear(next.velocity.z, -3.0, "constant acceleration updates velocity z");
}

void testConstantAccelerationIsPartitionInvariant() {
    const BallMotionState initial{{-3.0, 2.0, 8.0}, {5.0, -1.0, 3.0}};
    const Vec3 acceleration{0.5, 2.0, -9.8};
    const auto whole = footballsim::integrateConstantAcceleration(initial, acceleration, 1.0);
    auto split = initial;
    for (int i = 0; i < 10; ++i) {
        split = footballsim::integrateConstantAcceleration(split, acceleration, 0.1);
    }
    expectNear(split.position.x, whole.position.x,
               "constant acceleration position x is invariant under equal-time partition");
    expectNear(split.position.y, whole.position.y,
               "constant acceleration position y is invariant under equal-time partition");
    expectNear(split.position.z, whole.position.z,
               "constant acceleration position z is invariant under equal-time partition");
    expectNear(split.velocity.z, whole.velocity.z,
               "constant acceleration velocity is invariant under equal-time partition");
}

void testConstantAccelerationZeroDurationAndInvalidInputs() {
    const BallMotionState initial{{1.0, 2.0, 3.0}, {4.0, 5.0, 6.0}};
    const auto unchanged = footballsim::integrateConstantAcceleration(initial, {9.0, 8.0, 7.0}, 0.0);
    expectNear(unchanged.position.x, initial.position.x, "zero duration preserves position");
    expectNear(unchanged.velocity.z, initial.velocity.z, "zero duration preserves velocity");
    expectThrows([&] {
        (void)footballsim::integrateConstantAcceleration(initial, {}, -0.1);
    }, "negative integration duration is rejected");
    expectThrows([&] {
        (void)footballsim::integrateConstantAcceleration(initial, {NAN, 0.0, 0.0}, 0.1);
    }, "non-finite acceleration is rejected");
    expectThrows([&] {
        (void)footballsim::integrateConstantAcceleration(
            {{0.0, 0.0, 0.0}, {1e308, 0.0, 0.0}}, {}, 1e308
        );
    }, "integration overflow is rejected");
}

void testGroundImpactClampsPenetrationAndBounces() {
    const BallMotionSimulator simulator({10.0, 0.0, 0.5, 1.0});
    const auto next = simulator.step(
        {{0.0, 0.0, 0.1}, {0.0, 0.0, -2.0}},
        0.1
    );
    expectNear(next.position.z, 0.0, "ground collision prevents penetration");
    expectNear(next.velocity.z, 1.5, "impact reflects incoming velocity by restitution");
}

void testExactGroundPlaneArrivalReportsImpact() {
    const BallMotionSimulator simulator({0.0, 0.0, 0.5, 1.0});
    const auto result = simulator.stepWithEvents(
        {{0.0, 0.0, 0.1}, {0.0, 0.0, -1.0}},
        0.1
    );
    expect(result.groundImpact, "arrival exactly on ground plane reports impact");
    expectNear(result.state.position.z, 0.0, "exact ground-plane arrival is resolved");
    expectNear(result.state.velocity.z, 0.5, "exact arrival applies restitution");
}

void testGroundImpactAppliesTangentialRetention() {
    const BallMotionSimulator simulator({0.0, 0.0, 0.5, 0.25});
    const auto next = simulator.step(
        {{0.0, 0.0, 0.05}, {4.0, -2.0, -1.0}},
        0.1
    );
    expectNear(next.velocity.x, 1.0, "impact scales tangential x velocity");
    expectNear(next.velocity.y, -0.5, "impact scales tangential y velocity");
    expectNear(next.velocity.z, 0.5, "impact applies vertical restitution");
}

void testZeroRestitutionRemovesDownwardVelocity() {
    const BallMotionSimulator simulator({0.0, 0.0, 0.0, 1.0});
    const auto next = simulator.step(
        {{0.0, 0.0, 0.01}, {1.0, 0.0, -1.0}},
        0.1
    );
    expectNear(next.position.z, 0.0, "zero restitution impact stays on ground");
    expectNear(next.velocity.z, 0.0, "zero restitution removes downward velocity");
}

void testGroundImpactEventIsReported() {
    const BallMotionSimulator simulator({10.0, 0.0, 0.5, 1.0});
    const auto result = simulator.stepWithEvents(
        {{0.0, 0.0, 0.1}, {0.0, 0.0, -2.0}},
        0.1
    );
    expect(result.groundImpact, "ground impact event is reported");
    expect(!result.restingContact, "impact event is distinct from resting contact");
    expectNear(result.state.position.z, 0.0, "event result contains resolved state");
    expectNear(result.impactEvent.contactPoint.z, 0.0, "impact event reports contact point");
    expectNear(result.impactEvent.contactNormal.x, 0.0, "ground normal x component");
    expectNear(result.impactEvent.contactNormal.z, 1.0, "ground normal points upward");
    expectNear(result.impactEvent.incomingVelocity.z, -3.0,
               "event records incoming velocity after gravity integration");
    expectNear(result.impactEvent.outgoingVelocity.z, 1.5,
               "event records resolved outgoing velocity");
    expectNear(result.impactEvent.normalVelocityChange, 4.5,
               "event reports normal velocity change, not physical impulse");
}

void testRestingContactEventIsReported() {
    const BallMotionSimulator simulator({9.8, 0.0, 0.5, 1.0, 1.0});
    const auto result = simulator.stepWithEvents(
        {{0.0, 0.0, 0.0}, {2.0, 0.0, 0.0}},
        0.1
    );
    expect(!result.groundImpact, "resting contact is not mislabeled as impact");
    expect(result.restingContact, "resting contact event/state is reported");
}

void testAirborneStepReportsNoGroundContact() {
    const BallMotionSimulator simulator({0.0, 0.0, 0.5, 1.0});
    const auto result = simulator.stepWithEvents(
        {{0.0, 0.0, 2.0}, {1.0, 0.0, 0.0}},
        0.1
    );
    expect(!result.groundImpact, "airborne step has no ground impact");
    expect(!result.restingContact, "airborne step has no resting contact");
}

void testRollingDecelerationSlowsBallWithoutReversal() {
    const BallMotionSimulator simulator({9.8, 0.0, 0.5, 1.0, 2.0});
    const auto next = simulator.step(
        {{0.0, 0.0, 0.0}, {1.2, 1.6, 0.0}},
        0.5
    );
    expectNear(std::hypot(next.velocity.x, next.velocity.y), 1.0,
               "rolling deceleration reduces horizontal speed by deceleration times dt");
    expectNear(next.velocity.x, 0.6, "rolling deceleration preserves x direction");
    expectNear(next.velocity.y, 0.8, "rolling deceleration preserves y direction");
    expectNear(next.velocity.z, 0.0, "resting ball does not receive artificial gravity bounce");
    expectNear(next.position.z, 0.0, "resting ball remains on ground plane");
}

void testRollingDecelerationStopsWithoutReversing() {
    const BallMotionSimulator simulator({9.8, 0.0, 0.5, 1.0, 10.0});
    const auto next = simulator.step(
        {{0.0, 0.0, 0.0}, {1.0, 0.0, 0.0}},
        1.0
    );
    expectNear(std::hypot(next.velocity.x, next.velocity.y), 0.0,
               "rolling deceleration clamps horizontal speed at zero");
}

void testRollingDecelerationDoesNotAffectAirborneBall() {
    const BallMotionSimulator simulator({0.0, 0.0, 0.5, 1.0, 100.0});
    const auto next = simulator.step(
        {{0.0, 0.0, 2.0}, {3.0, 4.0, 0.0}},
        0.1
    );
    expectNear(next.velocity.x, 3.0, "rolling deceleration does not affect airborne x velocity");
    expectNear(next.velocity.y, 4.0, "rolling deceleration does not affect airborne y velocity");
}

void testImpulseChangesVelocityAccordingToMass() {
    const BallMotionSimulator simulator({0.0, 0.0, 0.5, 1.0});
    const BallMotionState initial{{3.0, 4.0, 1.0}, {1.0, 2.0, -1.0}};
    const auto result = simulator.applyImpulse(initial, {4.0, -2.0, 6.0}, 2.0);
    expectNear(result.position.x, 3.0, "impulse does not change position x");
    expectNear(result.position.z, 1.0, "impulse does not change position z");
    expectNear(result.velocity.x, 3.0, "impulse adds x impulse divided by mass");
    expectNear(result.velocity.y, 1.0, "impulse adds y impulse divided by mass");
    expectNear(result.velocity.z, 2.0, "impulse adds z impulse divided by mass");
}

void testImpulseScalesInverselyWithMass() {
    const BallMotionSimulator simulator({0.0, 0.0, 0.5, 1.0});
    const BallMotionState initial{};
    const auto light = simulator.applyImpulse(initial, {10.0, 0.0, 0.0}, 1.0);
    const auto heavy = simulator.applyImpulse(initial, {10.0, 0.0, 0.0}, 2.0);
    expectNear(light.velocity.x, 10.0, "unit mass receives full impulse-to-velocity change");
    expectNear(heavy.velocity.x, 5.0, "doubling mass halves velocity change");
}

void testZeroImpulseLeavesStateUnchanged() {
    const BallMotionSimulator simulator({0.0, 0.0, 0.5, 1.0});
    const BallMotionState initial{{1.0, 2.0, 3.0}, {4.0, 5.0, 6.0}};
    const auto result = simulator.applyImpulse(initial, {}, 2.0);
    expectNear(result.position.y, initial.position.y, "zero impulse preserves position");
    expectNear(result.velocity.z, initial.velocity.z, "zero impulse preserves velocity");
}

void testImpulseRejectsInvalidInputs() {
    const BallMotionSimulator simulator({0.0, 0.0, 0.5, 1.0});
    expectThrows([&] { (void)simulator.applyImpulse({}, {}, 0.0); },
                 "zero mass is rejected");
    expectThrows([&] { (void)simulator.applyImpulse({}, {}, -1.0); },
                 "negative mass is rejected");
    expectThrows([&] { (void)simulator.applyImpulse({}, {NAN, 0.0, 0.0}, 1.0); },
                 "non-finite impulse is rejected");
    expectThrows([&] {
        (void)simulator.applyImpulse({{0.0, 0.0, 0.0}, {NAN, 0.0, 0.0}}, {}, 1.0);
    }, "non-finite incoming velocity is rejected");
}

void testDeterministicReplay() {
    const BallMotionSimulator simulator({9.8, 0.0, 0.55, 0.92});
    BallMotionState a{{0.0, 0.0, 2.0}, {3.0, 1.0, 4.0}};
    BallMotionState b = a;
    for (int i = 0; i < 120; ++i) {
        a = simulator.step(a, 1.0 / 120.0);
        b = simulator.step(b, 1.0 / 120.0);
    }
    expectNear(a.position.x, b.position.x, "replay position x is repeatable");
    expectNear(a.position.z, b.position.z, "replay position z is repeatable");
    expectNear(a.velocity.y, b.velocity.y, "replay velocity y is repeatable");
}

void testInvalidInputsAreRejected() {
    expectThrows([] { BallMotionSimulator invalid({-1.0, 0.0, 0.5, 0.8}); },
                 "negative gravity is rejected");
    expectThrows([] { BallMotionSimulator invalid({9.8, NAN, 0.5, 0.8}); },
                 "non-finite ground height is rejected");
    expectThrows([] { BallMotionSimulator invalid({9.8, 0.0, 1.1, 0.8}); },
                 "restitution above one is rejected");
    expectThrows([] { BallMotionSimulator invalid({9.8, 0.0, 0.5, -0.1}); },
                 "negative tangential retention is rejected");
    expectThrows([] { BallMotionSimulator invalid({9.8, 0.0, 0.5, 0.8, -0.1}); },
                 "negative rolling deceleration is rejected");

    const BallMotionSimulator simulator({9.8, 0.0, 0.5, 0.8});
    expectThrows([&] { (void)simulator.step({}, 0.0); },
                 "zero timestep is rejected");
    expectThrows([&] {
        (void)simulator.step({{NAN, 0.0, 0.0}, {}}, 1.0 / 60.0);
    }, "non-finite position is rejected");
}

}  // namespace

int main() {
    testSharedBallSurfaceAdaptersKeepModelSpecificSemantics();
    testFreeFlightUsesSemiImplicitEuler();
    testConstantAccelerationUsesKinematicEquation();
    testConstantAccelerationIsPartitionInvariant();
    testConstantAccelerationZeroDurationAndInvalidInputs();
    testGroundImpactClampsPenetrationAndBounces();
    testExactGroundPlaneArrivalReportsImpact();
    testGroundImpactAppliesTangentialRetention();
    testZeroRestitutionRemovesDownwardVelocity();
    testGroundImpactEventIsReported();
    testRestingContactEventIsReported();
    testAirborneStepReportsNoGroundContact();
    testRollingDecelerationSlowsBallWithoutReversal();
    testRollingDecelerationStopsWithoutReversing();
    testRollingDecelerationDoesNotAffectAirborneBall();
    testImpulseChangesVelocityAccordingToMass();
    testImpulseScalesInverselyWithMass();
    testZeroImpulseLeavesStateUnchanged();
    testImpulseRejectsInvalidInputs();
    testDeterministicReplay();
    testInvalidInputsAreRejected();

    if (failures != 0) {
        std::cerr << failures << " test assertion(s) failed\n";
        return 1;
    }
    std::cout << "BallMotion: all tests passed\n";
    return 0;
}
