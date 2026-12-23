#include "FootballSimCore/CertifiedCollisionResponse.h"

#include <iostream>
#include <string_view>

using namespace footballsim::detail;

namespace {
int failures = 0;
void expect(bool value, std::string_view message) {
    if (!value) {
        ++failures;
        std::cerr << "FAIL: " << message << '\n';
    }
}

IntervalVector3 point(double x, double y, double z) {
    const auto value = pointIntervalVector({x, y, z});
    return value.value_or(IntervalVector3{});
}

void testApproachingUnitNormalAppliesCertifiedImpulse() {
    const auto result = resolveCertifiedNormalImpulse(
        point(2.0, 0.0, 0.0), point(0.0, 0.0, 0.0), point(-1.0, 0.0, 0.0),
        1.0, 0.0, 1.0);
    expect(result.status == CertifiedResponseStatus::Applied,
           "approaching bodies with unit normal receive a certified impulse");
    expect(result.impulseCoefficient.lower <= 4.0L &&
               result.impulseCoefficient.upper >= 4.0L,
           "certified impulse interval encloses analytic elastic impulse");
    expect(result.firstVelocity.x.lower <= -2.0L &&
               result.firstVelocity.x.upper >= -2.0L,
           "updated velocity interval encloses the analytic post-impact velocity");
}

void testNonUnitNormalUsesItsSquaredNorm() {
    const auto result = resolveCertifiedNormalImpulse(
        point(2.0, 0.0, 0.0), point(0.0, 0.0, 0.0), point(-2.0, 0.0, 0.0),
        1.0, 0.0, 1.0);
    expect(result.status == CertifiedResponseStatus::Applied,
           "non-unit normal enclosure is accepted without unit-vector assumption");
    expect(result.impulseCoefficient.lower <= 2.0L &&
               result.impulseCoefficient.upper >= 2.0L,
           "general n dot n denominator gives scale-invariant impulse magnitude");
    expect(result.firstVelocity.x.lower <= -2.0L &&
               result.firstVelocity.x.upper >= -2.0L,
           "non-unit normal response encloses the analytic post-impact velocity");
}

void testSeparatingBodiesReceiveNoImpulse() {
    const auto result = resolveCertifiedNormalImpulse(
        point(-2.0, 0.0, 0.0), point(0.0, 0.0, 0.0), point(-1.0, 0.0, 0.0),
        1.0, 0.0, 0.5);
    expect(result.status == CertifiedResponseStatus::NoImpulse,
           "proven separating motion receives no impulse");
}

void testAmbiguousNormalSpeedFailsClosed() {
    IntervalVector3 first = point(0.0, 0.0, 0.0);
    first.x = NumericInterval{-1.0L, 1.0L};
    const auto result = resolveCertifiedNormalImpulse(
        first, point(0.0, 0.0, 0.0), point(-1.0, 0.0, 0.0),
        1.0, 0.0, 0.5);
    expect(result.status == CertifiedResponseStatus::Uncertain,
           "normal-speed interval crossing zero is not assigned a branch");
}

void testZeroNormalFailsClosed() {
    const auto result = resolveCertifiedNormalImpulse(
        point(1.0, 0.0, 0.0), point(0.0, 0.0, 0.0), point(0.0, 0.0, 0.0),
        1.0, 0.0, 0.5);
    expect(result.status == CertifiedResponseStatus::Uncertain,
           "zero contact normal cannot produce a certified impulse");
}

void testInvalidParametersAreRejected() {
    const auto result = resolveCertifiedNormalImpulse(
        point(1.0, 0.0, 0.0), point(0.0, 0.0, 0.0), point(-1.0, 0.0, 0.0),
        -1.0, 0.0, 0.5);
    expect(result.status == CertifiedResponseStatus::InvalidInput,
           "negative inverse mass is rejected");
}
}  // namespace

int main() {
    testApproachingUnitNormalAppliesCertifiedImpulse();
    testNonUnitNormalUsesItsSquaredNorm();
    testSeparatingBodiesReceiveNoImpulse();
    testAmbiguousNormalSpeedFailsClosed();
    testZeroNormalFailsClosed();
    testInvalidParametersAreRejected();
    if (failures != 0) {
        std::cerr << failures << " certified collision response test(s) failed\n";
        return 1;
    }
    std::cout << "All certified collision response tests passed\n";
    return 0;
}
