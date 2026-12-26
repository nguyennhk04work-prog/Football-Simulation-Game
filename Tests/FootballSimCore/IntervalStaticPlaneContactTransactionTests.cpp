#include "FootballSimCore/IntervalStaticPlaneContactTransaction.h"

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
IntervalVector3 point(long double x, long double y, long double z) {
    return {{x, x}, {y, y}, {z, z}};
}
IntervalAuthoritativeBodyState body(long double vx, long double vz,
                                    long double inverseMass = 1.0L) {
    return {{point(0.0L, 0.0L, 0.5L), point(vx, 0.0L, vz)},
            point(0.0L, 0.0L, 0.0L), {inverseMass, inverseMass},
            {0.5L, 0.5L}};
}
IntervalSpherePlaneContactGeometry floorContact() {
    return {point(0.0L, 0.0L, 1.0L), point(0.0L, 0.0L, 0.0L)};
}

void testElasticPlaneImpactCommitsOnlyBall() {
    const std::vector<IntervalIdentifiedBodyState> world{
        {1, body(0.0L, -2.0L)}, {2, body(1.0L, 0.0L)}};
    const auto result = applyIntervalStaticPlaneContactTransaction(
        world, 1, 90, floorContact(), {1.0L, 1.0L}, {0.0L, 0.0L});
    expect(result.status == IntervalStaticPlaneContactStatus::Applied,
           "elastic static-plane contact applies");
    if (result.status != IntervalStaticPlaneContactStatus::Applied) return;
    expect(result.bodies.size() == 2 && result.bodies[1].body.motion.velocity.x.contains(1.0L),
           "unrelated world body remains unchanged");
    expect(result.bodies[0].body.motion.velocity.z.contains(2.0L),
           "elastic plane response reverses incoming normal velocity");
    expect(result.normalImpulse.lower > 0.0L,
           "normal impulse is positive");
}

void testSeparatingBallDoesNotReceiveImpulse() {
    const std::vector<IntervalIdentifiedBodyState> world{{1, body(0.0L, 2.0L)}};
    const auto result = applyIntervalStaticPlaneContactTransaction(
        world, 1, 90, floorContact(), {1.0L, 1.0L}, {0.2L, 0.2L});
    expect(result.status == IntervalStaticPlaneContactStatus::NoImpulse,
           "separating ball receives no plane impulse");
    expect(result.bodies[0].body.motion.velocity.z.contains(2.0L),
           "no-impulse path leaves ball unchanged");
}

void testAmbiguousNormalSpeedRollsBackWorld() {
    auto uncertainBall = body(0.0L, -0.1L);
    uncertainBall.motion.velocity.z = {-0.1L, 0.1L};
    const std::vector<IntervalIdentifiedBodyState> world{{1, uncertainBall}};
    const auto result = applyIntervalStaticPlaneContactTransaction(
        world, 1, 90, floorContact(), {1.0L, 1.0L}, {0.0L, 0.0L});
    expect(result.status == IntervalStaticPlaneContactStatus::Uncertain,
           "ambiguous approach direction fails closed");
    expect(result.bodies[0].body.motion.velocity.z.lower == -0.1L &&
           result.bodies[0].body.motion.velocity.z.upper == 0.1L,
           "uncertain response rolls back original world");
}

void testInvalidAndMissingIdentityRejected() {
    const std::vector<IntervalIdentifiedBodyState> world{{1, body(0.0L, -2.0L)}};
    const auto missing = applyIntervalStaticPlaneContactTransaction(
        world, 2, 90, floorContact(), {1.0L, 1.0L}, {0.0L, 0.0L});
    expect(missing.status == IntervalStaticPlaneContactStatus::InvalidInput,
           "missing ball ID rejected");
    const auto same = applyIntervalStaticPlaneContactTransaction(
        world, 1, 1, floorContact(), {1.0L, 1.0L}, {0.0L, 0.0L});
    expect(same.status == IntervalStaticPlaneContactStatus::InvalidInput,
           "ball and plane IDs must differ");
}

void testDuplicateWorldIdentityRejected() {
    const std::vector<IntervalIdentifiedBodyState> world{
        {1, body(0.0L, -2.0L)}, {1, body(0.0L, 0.0L)}};
    const auto result = applyIntervalStaticPlaneContactTransaction(
        world, 1, 90, floorContact(), {1.0L, 1.0L}, {0.0L, 0.0L});
    expect(result.status == IntervalStaticPlaneContactStatus::InvalidInput,
           "duplicate world body IDs rejected");
}
}  // namespace

int main() {
    if (!intervalEnvironmentSupported()) return 1;
    testElasticPlaneImpactCommitsOnlyBall();
    testSeparatingBallDoesNotReceiveImpulse();
    testAmbiguousNormalSpeedRollsBackWorld();
    testInvalidAndMissingIdentityRejected();
    testDuplicateWorldIdentityRejected();
    if (failures != 0) return 1;
    std::cout << "All interval static-plane contact transaction tests passed\n";
    return 0;
}
