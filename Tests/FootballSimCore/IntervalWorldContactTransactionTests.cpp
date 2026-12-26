#include "FootballSimCore/IntervalWorldContactTransaction.h"

#include <iostream>
#include <string_view>
#include <vector>

using namespace footballsim::detail;

namespace {
int failures = 0;
void expect(bool condition, std::string_view message) {
    if (!condition) {
        ++failures;
        std::cerr << "FAIL: " << message << '\n';
    }
}

IntervalAuthoritativeBodyState body(
    long double vx, long double vy = 0.0L,
    NumericInterval inverseMass = {1.0L, 1.0L}) {
    return {
        {{{0.0L, 0.0L}, {0.0L, 0.0L}, {0.0L, 0.0L}},
         {{vx, vx}, {vy, vy}, {0.0L, 0.0L}}},
        {{0.0L, 0.0L}, {0.0L, 0.0L}, {0.0L, 0.0L}},
        inverseMass, {0.25L, 0.25L}
    };
}

IntervalContactEventCandidate event(
    std::uint64_t ballId = 10, std::uint64_t playerId = 20) {
    return {{0.25L, 0.25L}, ballId, playerId,
            IntervalWorldContactTarget::Player};
}

const IntervalVector3 normal{
    {-1.0L, -1.0L}, {0.0L, 0.0L}, {0.0L, 0.0L}
};

void testContactCommitsBothBodiesAndPreservesUnrelatedBodies() {
    const std::vector<IntervalIdentifiedBodyState> initial{
        {10, body(2.0L, 1.0L)},
        {20, body(0.0L, 0.0L)},
        {30, body(7.0L, -3.0L)}
    };
    const auto result = applyIntervalWorldContactTransaction(
        initial, event(), normal, {1.0L, 1.0L}, {0.0L, 0.0L});
    expect(result.status == IntervalWorldContactTransitionStatus::Applied,
           "certified pair response commits successfully");
    if (result.status != IntervalWorldContactTransitionStatus::Applied) return;
    expect(result.bodies.size() == 3U, "world body count is preserved");
    expect(result.bodies[0].body.motion.velocity.x.contains(0.0L) &&
           result.bodies[1].body.motion.velocity.x.contains(2.0L),
           "both participating bodies receive the elastic response");
    expect(result.bodies[2].body.motion.velocity.x.lower == 7.0L &&
           result.bodies[2].body.motion.velocity.y.upper == -3.0L,
           "unrelated body remains unchanged");
    expect(result.normalImpulse.lower > 0.0L,
           "normal impulse enclosure is returned with committed state");
}

void testStaticSecondBodyRemainsImmovable() {
    const std::vector<IntervalIdentifiedBodyState> initial{
        {10, body(2.0L)},
        {20, body(0.0L, 0.0L, {0.0L, 0.0L})}
    };
    const auto result = applyIntervalWorldContactTransaction(
        initial, event(), normal, {1.0L, 1.0L}, {0.0L, 0.0L});
    expect(result.status == IntervalWorldContactTransitionStatus::Applied,
           "dynamic body can contact an exactly static body");
    if (result.status != IntervalWorldContactTransitionStatus::Applied) return;
    expect(result.bodies[0].body.motion.velocity.x.contains(-2.0L),
           "dynamic body reflects from static body");
    expect(result.bodies[1].body.motion.velocity.x.contains(0.0L),
           "static body's velocity remains zero");
}

void testAmbiguousFrictionRollsBackWholeWorld() {
    auto uncertainTangent = body(2.0L, 0.5L);
    uncertainTangent.motion.velocity.y = {0.49L, 0.51L};
    const std::vector<IntervalIdentifiedBodyState> initial{
        {10, uncertainTangent},
        {20, body(0.0L)},
        {30, body(4.0L)}
    };
    const auto result = applyIntervalWorldContactTransaction(
        initial, event(), normal, {1.0L, 1.0L}, {0.125L, 0.125L});
    expect(result.status == IntervalWorldContactTransitionStatus::Uncertain,
           "ambiguous friction branch rejects the complete world transaction");
    expect(result.bodies.size() == initial.size() &&
           result.bodies[0].body.motion.velocity.x.lower ==
               initial[0].body.motion.velocity.x.lower &&
           result.bodies[0].body.motion.velocity.y.upper ==
               initial[0].body.motion.velocity.y.upper &&
           result.bodies[1].body.motion.velocity.x.upper ==
               initial[1].body.motion.velocity.x.upper &&
           result.bodies[2].body.motion.velocity.x.lower ==
               initial[2].body.motion.velocity.x.lower,
           "failure returns every original body without partial commit");
}

void testInvalidIdentityAndDuplicateIdsFailClosed() {
    const std::vector<IntervalIdentifiedBodyState> initial{
        {10, body(2.0L)}, {20, body(0.0L)}
    };
    const auto missing = applyIntervalWorldContactTransaction(
        initial, event(10, 99), normal, {1.0L, 1.0L}, {0.0L, 0.0L});
    expect(missing.status == IntervalWorldContactTransitionStatus::InvalidInput,
           "missing body identity is rejected");

    const std::vector<IntervalIdentifiedBodyState> duplicate{
        {10, body(2.0L)}, {20, body(0.0L)}, {20, body(3.0L)}
    };
    const auto duplicated = applyIntervalWorldContactTransaction(
        duplicate, event(), normal, {1.0L, 1.0L}, {0.0L, 0.0L});
    expect(duplicated.status == IntervalWorldContactTransitionStatus::InvalidInput,
           "duplicate world identity is rejected");
}

void testInvalidEventAndSelfContactAreRejected() {
    const std::vector<IntervalIdentifiedBodyState> initial{
        {10, body(2.0L)}, {20, body(0.0L)}
    };
    auto self = event(10, 10);
    const auto selfResult = applyIntervalWorldContactTransaction(
        initial, self, normal, {1.0L, 1.0L}, {0.0L, 0.0L});
    expect(selfResult.status == IntervalWorldContactTransitionStatus::InvalidInput,
           "self-contact cannot address one body twice");

    auto staticTarget = event();
    staticTarget.target = IntervalWorldContactTarget::StaticPlane;
    const auto staticResult = applyIntervalWorldContactTransaction(
        initial, staticTarget, normal, {1.0L, 1.0L}, {0.0L, 0.0L});
    expect(staticResult.status == IntervalWorldContactTransitionStatus::InvalidInput,
           "static-plane event is not misinterpreted as a dynamic player pair");
}

void testSeparatingContactDoesNotMutateWorld() {
    const std::vector<IntervalIdentifiedBodyState> initial{
        {10, body(-2.0L)}, {20, body(0.0L)}
    };
    const auto result = applyIntervalWorldContactTransaction(
        initial, event(), normal, {1.0L, 1.0L}, {0.0L, 0.0L});
    expect(result.status == IntervalWorldContactTransitionStatus::NoImpulse,
           "proven separating pair returns no-impulse status");
    expect(result.bodies[0].body.motion.velocity.x.lower ==
               initial[0].body.motion.velocity.x.lower &&
           result.bodies[1].body.motion.velocity.x.upper ==
               initial[1].body.motion.velocity.x.upper,
           "no-impulse result leaves world unchanged");
}
}  // namespace

int main() {
    if (!intervalEnvironmentSupported()) {
        std::cerr << "Unsupported interval environment; refusing uncertified test execution\n";
        return 1;
    }
    testContactCommitsBothBodiesAndPreservesUnrelatedBodies();
    testStaticSecondBodyRemainsImmovable();
    testAmbiguousFrictionRollsBackWholeWorld();
    testInvalidIdentityAndDuplicateIdsFailClosed();
    testInvalidEventAndSelfContactAreRejected();
    testSeparatingContactDoesNotMutateWorld();
    if (failures != 0) return 1;
    std::cout << "All interval world contact transaction tests passed\n";
    return 0;
}
