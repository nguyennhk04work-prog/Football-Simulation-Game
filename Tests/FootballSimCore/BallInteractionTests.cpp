#include "FootballSimCore/BallInteraction.h"

#include <cmath>
#include <exception>
#include <iostream>
#include <string_view>

using footballsim::BallActionInput;
using footballsim::BallActionType;
using footballsim::applyBallAction;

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
    }
}

void testKickUsesCallerSuppliedImpulseAndMass() {
    const auto result = applyBallAction({
        BallActionType::Kick, {{1.0, 2.0, 0.0}, {1.0, 0.0, 0.0}},
        {}, {6.0, 0.0, 2.0}, 2.0, 0.0
    });
    expect(result.applied, "non-zero kick impulse is applied");
    expectNear(result.ball.velocity.x, 4.0, "kick changes velocity by impulse divided by mass");
    expectNear(result.ball.velocity.z, 1.0, "kick can add caller-supplied lift");
    expectNear(result.ball.position.x, 1.0, "kick does not teleport ball position");
}

void testPassUsesSamePhysicalStrikePrimitive() {
    const auto result = applyBallAction({
        BallActionType::Pass, {{}, {}}, {}, {0.0, 4.0, 0.0}, 2.0, 0.0
    });
    expect(result.applied, "pass applies its caller-supplied impulse");
    expectNear(result.ball.velocity.y, 2.0, "pass direction and strength come from supplied impulse");
    expect(result.type == BallActionType::Pass, "pass action identity is preserved");
}

void testZeroImpulseIsNoOp() {
    const auto result = applyBallAction({
        BallActionType::Kick, {{}, {2.0, 3.0, 4.0}}, {}, {}, 1.0, 0.0
    });
    expect(!result.applied, "zero strike impulse reports no action");
    expectNear(result.ball.velocity.y, 3.0, "zero strike leaves velocity unchanged");
}

void testTrapMatchesPlayerVelocityWhenRetentionZero() {
    const auto result = applyBallAction({
        BallActionType::Trap, {{}, {8.0, -2.0, 1.0}}, {1.0, 2.0, 0.0},
        {}, 0.43, 0.0
    });
    expect(result.applied, "full trap reports velocity adjustment");
    expectNear(result.ball.velocity.x, 1.0, "zero retention matches player x velocity");
    expectNear(result.ball.velocity.y, 2.0, "zero retention matches player y velocity");
    expectNear(result.ball.velocity.z, 0.0, "zero retention matches player z velocity");
}

void testTrapRetainsConfiguredRelativeVelocity() {
    const auto result = applyBallAction({
        BallActionType::Trap, {{}, {8.0, 2.0, 0.0}}, {2.0, 0.0, 0.0},
        {}, 0.43, 0.5
    });
    expectNear(result.ball.velocity.x, 5.0, "trap retains half relative x velocity");
    expectNear(result.ball.velocity.y, 1.0, "trap retains half relative y velocity");
}

void testTrapRetentionOneIsNoOp() {
    const auto result = applyBallAction({
        BallActionType::Trap, {{}, {4.0, 5.0, 0.0}}, {1.0, 1.0, 0.0},
        {}, 0.43, 1.0
    });
    expect(!result.applied, "full relative retention is a no-op");
    expectNear(result.ball.velocity.x, 4.0, "no-op trap preserves ball velocity");
}

void testInvalidInputsAreRejected() {
    expectThrows([] {
        (void)applyBallAction({BallActionType::Pass, {}, {}, {1.0, 0.0, 0.0}, 0.0, 0.0});
    }, "non-positive ball mass is rejected");
    expectThrows([] {
        (void)applyBallAction({BallActionType::Trap, {}, {}, {}, 1.0, 1.1});
    }, "trap retention above one is rejected");
    expectThrows([] {
        (void)applyBallAction({BallActionType::Trap, {}, {}, {}, 1.0, -0.1});
    }, "negative trap retention is rejected");
}

}  // namespace

int main() {
    testKickUsesCallerSuppliedImpulseAndMass();
    testPassUsesSamePhysicalStrikePrimitive();
    testZeroImpulseIsNoOp();
    testTrapMatchesPlayerVelocityWhenRetentionZero();
    testTrapRetainsConfiguredRelativeVelocity();
    testTrapRetentionOneIsNoOp();
    testInvalidInputsAreRejected();

    if (failures != 0) {
        std::cerr << failures << " test assertion(s) failed\n";
        return 1;
    }
    std::cout << "BallInteraction: all tests passed\n";
    return 0;
}
