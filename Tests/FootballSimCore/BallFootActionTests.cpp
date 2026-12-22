#include "FootballSimCore/BallFootAction.h"

#include <cmath>
#include <exception>
#include <iostream>
#include <limits>
#include <string_view>

using footballsim::BallActionInput;
using footballsim::BallActionType;
using footballsim::BallFootActionInput;
using footballsim::SweptBallFootActionInput;
using footballsim::applySweptBallFootAction;
using footballsim::applyBallFootAction;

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

void testKickRequiresFootOverlap() {
    const BallFootActionInput input{
        {BallActionType::Kick, {{0.0, 0.0, 0.0}, {1.0, 0.0, 0.0}},
         {}, {4.0, 0.0, 0.0}, 2.0, 0.0},
        {{1.0, 0.0, 0.0}, {1.0, 0.0, 0.0}, 0.5},
        0.5
    };
    const auto result = applyBallFootAction(input);
    expect(result.contact.has_value(), "overlapping ball and foot proxy report contact");
    expect(result.action.applied, "kick is applied when contact exists");
    expectNear(result.action.ball.velocity.x, 3.0, "contact kick applies supplied impulse");
    expectNear(result.contact->normal.x, -1.0, "normal points from foot toward ball");
}

void testSeparatedFootDoesNotApplyAction() {
    const BallFootActionInput input{
        {BallActionType::Pass, {{}, {2.0, 0.0, 0.0}}, {},
         {0.0, 6.0, 0.0}, 1.0, 0.0},
        {{3.0, 0.0, 0.0}, {3.0, 0.0, 0.0}, 0.25},
        0.25
    };
    const auto result = applyBallFootAction(input);
    expect(!result.contact.has_value(), "separated foot proxy has no contact");
    expect(!result.action.applied, "pass is not applied without foot contact");
    expectNear(result.action.ball.velocity.x, 2.0, "no-contact action preserves velocity");
    expectNear(result.action.ball.velocity.y, 0.0, "no-contact action discards strike impulse");
}

void testExactTouchCountsAsContact() {
    const BallFootActionInput input{
        {BallActionType::Trap, {{}, {4.0, 0.0, 0.0}}, {1.0, 0.0, 0.0},
         {}, 0.43, 0.0},
        {{1.0, 0.0, 0.0}, {1.0, 0.0, 0.0}, 0.5},
        0.5
    };
    const auto result = applyBallFootAction(input);
    expect(result.contact.has_value(), "exactly touching ball and foot count as contact");
    expect(result.action.applied, "trap runs on exact touch");
    expectNear(result.action.ball.velocity.x, 1.0, "touching trap uses existing trap response");
}

void testCapsuleSegmentContactUsesClosestPoint() {
    const BallFootActionInput input{
        {BallActionType::Kick, {{0.0, 0.6, 0.0}, {}},
         {}, {0.0, 2.0, 0.0}, 1.0, 0.0},
        {{-1.0, 0.0, 0.0}, {1.0, 0.0, 0.0}, 0.25},
        0.5
    };
    const auto result = applyBallFootAction(input);
    expect(result.contact.has_value(), "ball contacts capsule along its segment");
    expect(result.action.applied, "capsule segment contact permits kick");
    expectNear(result.contact->normal.x, 0.0, "segment contact normal has no x component");
    expectNear(result.contact->normal.y, 1.0, "segment contact normal points from capsule toward ball");
}


void testSweptActionDetectsFastPassThrough() {
    const SweptBallFootActionInput input{
        {BallActionType::Kick, {{}, {}}, {}, {2.0, 0.0, 0.0}, 1.0, 0.0},
        {-5.0, 0.0, 0.0},
        {5.0, 0.0, 0.0},
        {{0.0, -1.0, 0.0}, {0.0, 1.0, 0.0}, 0.25},
        0.25
    };
    const auto result = applySweptBallFootAction(input);
    expect(result.hit.has_value(), "sweep detects ball crossing a stationary capsule");
    expect(result.action.applied, "swept contact permits kick");
    expectNear(result.hit->timeFraction, 0.45, "sweep reports earliest capsule impact time");
    expectNear(result.action.ball.position.x, -0.5, "action is evaluated at ball impact position");
    expectNear(result.action.ball.velocity.x, 2.0, "swept contact applies supplied kick impulse");
}

void testSweptActionMissPreservesBallAtEndPosition() {
    const SweptBallFootActionInput input{
        {BallActionType::Pass, {{}, {1.0, 0.0, 0.0}}, {}, {0.0, 4.0, 0.0}, 1.0, 0.0},
        {-5.0, 2.0, 0.0},
        {5.0, 2.0, 0.0},
        {{0.0, -1.0, 0.0}, {0.0, 1.0, 0.0}, 0.25},
        0.25
    };
    const auto result = applySweptBallFootAction(input);
    expect(!result.hit.has_value(), "sweep misses capsule when path stays outside combined radius");
    expect(!result.action.applied, "missed swept contact rejects pass");
    expectNear(result.action.ball.position.x, 5.0, "miss preserves end-of-step ball position");
    expectNear(result.action.ball.velocity.x, 1.0, "miss preserves original ball velocity");
    expectNear(result.action.ball.velocity.y, 0.0, "miss discards candidate pass impulse");
}


void testTranslatingFootSweepDetectsContactWithStationaryBall() {
    const SweptBallFootActionInput input{
        {BallActionType::Trap, {{}, {3.0, 0.0, 0.0}}, {}, {}, 1.0, 0.0},
        {0.0, 0.0, 0.0},
        {0.0, 0.0, 0.0},
        {{-5.0, -1.0, 0.0}, {-5.0, 1.0, 0.0}, 0.25},
        0.25,
        {10.0, 0.0, 0.0}
    };
    const auto result = applySweptBallFootAction(input);
    expect(result.hit.has_value(), "translating foot sweep detects contact with stationary ball");
    expect(result.action.applied, "moving-foot contact permits trap");
    expectNear(result.hit->timeFraction, 0.45, "moving-foot sweep reports earliest impact time");
    expectNear(result.hit->contact.normal.x, 1.0, "moving-foot contact normal points toward ball");
    expectNear(result.hit->contact.point.x, -0.25, "moving-foot contact point is transformed to world space");
}

void testTranslatingFootSweepCanMiss() {
    const SweptBallFootActionInput input{
        {BallActionType::Kick, {{}, {}}, {}, {2.0, 0.0, 0.0}, 1.0, 0.0},
        {0.0, 0.0, 0.0},
        {0.0, 0.0, 0.0},
        {{5.0, -1.0, 0.0}, {5.0, 1.0, 0.0}, 0.25},
        0.25,
        {1.0, 0.0, 0.0}
    };
    const auto result = applySweptBallFootAction(input);
    expect(!result.hit.has_value(), "translating foot moving away does not create false contact");
    expect(!result.action.applied, "missed moving-foot sweep rejects kick");
}


void testNonFiniteFootDisplacementIsRejected() {
    SweptBallFootActionInput input{
        {BallActionType::Kick, {{}, {}}, {}, {1.0, 0.0, 0.0}, 1.0, 0.0},
        {},
        {1.0, 0.0, 0.0},
        {{0.0, -1.0, 0.0}, {0.0, 1.0, 0.0}, 0.25},
        0.25
    };
    input.footDisplacement.x = std::numeric_limits<double>::infinity();
    expectThrows([&input] {
        (void)applySweptBallFootAction(input);
    }, "non-finite foot translation is rejected");
}

void testInvalidRadiusIsRejected() {
    expectThrows([] {
        (void)applyBallFootAction({
            {BallActionType::Kick, {}, {}, {}, 1.0, 0.0},
            {{}, {}, 0.5},
            0.0
        });
    }, "zero ball radius is rejected");
}

}  // namespace

int main() {
    testKickRequiresFootOverlap();
    testSeparatedFootDoesNotApplyAction();
    testExactTouchCountsAsContact();
    testCapsuleSegmentContactUsesClosestPoint();
    testSweptActionDetectsFastPassThrough();
    testSweptActionMissPreservesBallAtEndPosition();
    testTranslatingFootSweepDetectsContactWithStationaryBall();
    testTranslatingFootSweepCanMiss();
    testNonFiniteFootDisplacementIsRejected();
    testInvalidRadiusIsRejected();

    if (failures != 0) {
        std::cerr << failures << " test assertion(s) failed\n";
        return 1;
    }
    std::cout << "BallFootAction: all tests passed\n";
    return 0;
}
