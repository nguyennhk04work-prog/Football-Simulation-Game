#include "FootballSimCore/BallMotion.h"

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

void testGroundImpactClampsPenetrationAndBounces() {
    const BallMotionSimulator simulator({10.0, 0.0, 0.5, 1.0});
    const auto next = simulator.step(
        {{0.0, 0.0, 0.1}, {0.0, 0.0, -2.0}},
        0.1
    );
    expectNear(next.position.z, 0.0, "ground collision prevents penetration");
    expectNear(next.velocity.z, 1.5, "impact reflects incoming velocity by restitution");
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

    const BallMotionSimulator simulator({9.8, 0.0, 0.5, 0.8});
    expectThrows([&] { (void)simulator.step({}, 0.0); },
                 "zero timestep is rejected");
    expectThrows([&] {
        (void)simulator.step({{NAN, 0.0, 0.0}, {}}, 1.0 / 60.0);
    }, "non-finite position is rejected");
}

}  // namespace

int main() {
    testFreeFlightUsesSemiImplicitEuler();
    testGroundImpactClampsPenetrationAndBounces();
    testGroundImpactAppliesTangentialRetention();
    testZeroRestitutionRemovesDownwardVelocity();
    testDeterministicReplay();
    testInvalidInputsAreRejected();

    if (failures != 0) {
        std::cerr << failures << " test assertion(s) failed\n";
        return 1;
    }
    std::cout << "BallMotion: all tests passed\n";
    return 0;
}
