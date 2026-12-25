#include "FootballSimCore/CertifiedCollisionResponse.h"

#include <iostream>
#include <limits>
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
    expect(result.impulseMagnitude.lower <= 4.0L &&
               result.impulseMagnitude.upper >= 4.0L,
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
    expect(result.impulseMagnitude.lower <= 2.0L &&
               result.impulseMagnitude.upper >= 2.0L,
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

void testCertifiedFrictionUnclampedBranch() {
    const auto result = resolveCertifiedFrictionImpulse(
        point(0.0, 2.0, 0.0), point(0.0, 0.0, 0.0), point(-1.0, 0.0, 0.0),
        1.0, 0.0, 2.0, NumericInterval{4.0L, 4.0L});
    expect(result.status == CertifiedResponseStatus::Applied,
           "friction below Coulomb cap applies a certified impulse");
    expect(result.impulseMagnitude.lower <= 2.0L &&
               result.impulseMagnitude.upper >= 2.0L,
           "unclamped friction magnitude encloses analytic value");
    expect(result.firstVelocity.y.lower <= 0.0L &&
               result.firstVelocity.y.upper >= 0.0L,
           "unclamped friction response encloses zero post-impact tangent speed");
}

void testCertifiedFrictionClampedBranch() {
    const auto result = resolveCertifiedFrictionImpulse(
        point(0.0, 2.0, 0.0), point(0.0, 0.0, 0.0), point(-1.0, 0.0, 0.0),
        1.0, 0.0, 0.25, NumericInterval{4.0L, 4.0L});
    expect(result.status == CertifiedResponseStatus::Applied,
           "friction above Coulomb cap applies a certified capped impulse");
    expect(result.impulseMagnitude.lower <= 1.0L &&
               result.impulseMagnitude.upper >= 1.0L,
           "clamped friction magnitude encloses Coulomb limit");
    expect(result.firstVelocity.y.lower <= 1.0L &&
               result.firstVelocity.y.upper >= 1.0L,
           "clamped friction response encloses analytic post-impact tangent speed");
}

void testZeroFrictionCoefficientProducesNoImpulse() {
    const auto result = resolveCertifiedFrictionImpulse(
        point(0.0, 2.0, 0.0), point(0.0, 0.0, 0.0), point(-1.0, 0.0, 0.0),
        1.0, 0.0, 0.0, NumericInterval{4.0L, 4.0L});
    expect(result.status == CertifiedResponseStatus::NoImpulse,
           "zero friction coefficient produces no friction impulse");
}

void testInvalidFrictionParametersAreRejected() {
    const auto result = resolveCertifiedFrictionImpulse(
        point(0.0, 2.0, 0.0), point(0.0, 0.0, 0.0), point(-1.0, 0.0, 0.0),
        1.0, 0.0, -0.1, NumericInterval{4.0L, 4.0L});
    expect(result.status == CertifiedResponseStatus::InvalidInput,
           "negative friction coefficient is rejected");
}


void testCertifiedFrictionAmbiguousClampFailsClosed() {
    const auto result = resolveCertifiedFrictionImpulse(
        point(0.0, 2.0, 0.0), point(0.0, 0.0, 0.0), point(-1.0, 0.0, 0.0),
        1.0, 0.0, 0.5, NumericInterval{3.0L, 5.0L});
    expect(result.status == CertifiedResponseStatus::Uncertain,
           "overlapping tangent and Coulomb-limit enclosures do not guess a clamp branch");
}

void testCertifiedFrictionAcceptsNonUnitNormal() {
    const auto result = resolveCertifiedFrictionImpulse(
        point(0.0, 2.0, 0.0), point(0.0, 0.0, 0.0), point(-2.0, 0.0, 0.0),
        1.0, 0.0, 2.0, NumericInterval{4.0L, 4.0L});
    expect(result.status == CertifiedResponseStatus::Applied,
           "friction projection supports non-unit contact normals");
    expect(result.impulseMagnitude.lower <= 2.0L &&
               result.impulseMagnitude.upper >= 2.0L,
           "non-unit normal friction encloses analytic impulse magnitude");
}

void testCertifiedFrictionRejectsNegativeNormalImpulse() {
    const auto result = resolveCertifiedFrictionImpulse(
        point(0.0, 2.0, 0.0), point(0.0, 0.0, 0.0), point(-1.0, 0.0, 0.0),
        1.0, 0.0, 0.5, NumericInterval{-1.0L, 4.0L});
    expect(result.status == CertifiedResponseStatus::InvalidInput,
           "normal impulse enclosure with negative lower bound is rejected");
}


void testTwoImmovableBodiesProduceNoImpulse() {
    const auto result = resolveCertifiedNormalImpulse(
        point(1.0, 0.0, 0.0), point(0.0, 0.0, 0.0), point(-1.0, 0.0, 0.0),
        0.0, 0.0, 0.0);
    expect(result.status == CertifiedResponseStatus::NoImpulse,
           "two exactly immovable bodies are classified as requiring no impulse");
}

void testTwoDynamicBodiesConserveMomentumAcrossNormalImpulse() {
    const auto result = resolveCertifiedNormalImpulse(
        point(2.0, 0.0, 0.0), point(0.0, 0.0, 0.0), point(-1.0, 0.0, 0.0),
        1.0, 1.0, 1.0);
    expect(result.status == CertifiedResponseStatus::Applied,
           "two dynamic bodies receive a certified normal impulse");
    expect(result.firstVelocity.x.lower <= 0.0L &&
               result.firstVelocity.x.upper >= 0.0L &&
               result.secondVelocity.x.lower <= -2.0L &&
               result.secondVelocity.x.upper >= -2.0L,
           "equal-mass elastic response encloses both analytic velocities");
    const auto momentum = intervalAdd(result.firstVelocity.x, result.secondVelocity.x);
    expect(momentum && momentum->lower <= 0.0L && momentum->upper >= 0.0L,
           "equal-mass response encloses conserved total x momentum");
}

void testTwoDynamicBodiesShareCertifiedFrictionResponse() {
    const auto result = resolveCertifiedFrictionImpulse(
        point(0.0, 2.0, 0.0), point(0.0, 0.0, 0.0), point(-1.0, 0.0, 0.0),
        1.0, 1.0, 2.0, NumericInterval{4.0L, 4.0L});
    expect(result.status == CertifiedResponseStatus::Applied,
           "two dynamic bodies receive a certified tangential impulse");
    expect(result.firstVelocity.y.lower <= 1.0L &&
               result.firstVelocity.y.upper >= 1.0L &&
               result.secondVelocity.y.lower <= 1.0L &&
               result.secondVelocity.y.upper >= 1.0L,
           "equal-mass friction response encloses both analytic tangent velocities");
    const auto momentum = intervalAdd(result.firstVelocity.y, result.secondVelocity.y);
    expect(momentum && momentum->lower <= 2.0L && momentum->upper >= 2.0L,
           "friction response encloses conserved total tangent momentum");
}

void testSubnormalPositiveInverseMassIsNotMisclassifiedAsNoImpulse() {
    const double tinyInverseMass = std::numeric_limits<double>::denorm_min();
    const auto result = resolveCertifiedNormalImpulse(
        point(1.0, 0.0, 0.0), point(0.0, 0.0, 0.0), point(-1.0, 0.0, 0.0),
        tinyInverseMass, 0.0, 0.0);
    expect(result.status != CertifiedResponseStatus::NoImpulse,
           "positive subnormal inverse mass is never mistaken for two immovable bodies");
}

}  // namespace

int main() {
    testApproachingUnitNormalAppliesCertifiedImpulse();
    testNonUnitNormalUsesItsSquaredNorm();
    testSeparatingBodiesReceiveNoImpulse();
    testAmbiguousNormalSpeedFailsClosed();
    testZeroNormalFailsClosed();
    testInvalidParametersAreRejected();
    testTwoImmovableBodiesProduceNoImpulse();
    testTwoDynamicBodiesConserveMomentumAcrossNormalImpulse();
    testTwoDynamicBodiesShareCertifiedFrictionResponse();
    testSubnormalPositiveInverseMassIsNotMisclassifiedAsNoImpulse();
    testCertifiedFrictionUnclampedBranch();
    testCertifiedFrictionClampedBranch();
    testZeroFrictionCoefficientProducesNoImpulse();
    testInvalidFrictionParametersAreRejected();
    testCertifiedFrictionAmbiguousClampFailsClosed();
    testCertifiedFrictionAcceptsNonUnitNormal();
    testCertifiedFrictionRejectsNegativeNormalImpulse();
    if (failures != 0) {
        std::cerr << failures << " certified collision response test(s) failed\n";
        return 1;
    }
    std::cout << "All certified collision response tests passed\n";
    return 0;
}
