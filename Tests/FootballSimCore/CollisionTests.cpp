#include "FootballSimCore/Collision.h"
#include "FootballSimCore/CollisionResponse.h"

#include <cmath>
#include <exception>
#include <iostream>
#include <limits>
#include <string_view>

using footballsim::CapsuleCollider;
using footballsim::CollisionFilter;
using footballsim::SphereCollider;
using footballsim::shouldCollide;
using footballsim::sweepSphereAgainstSphere;
using footballsim::sweepSphereAgainstPlane;
using footballsim::sweepSphereAgainstCapsule;
using footballsim::querySphereCapsuleContact;
using footballsim::querySphereSphereContact;
using footballsim::CollisionBodyState;
using footballsim::resolveNormalImpulse;
using footballsim::computePositionalCorrection;
using footballsim::resolveFrictionImpulse;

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





void testFrictionImpulseClampsToCoulombLimit() {
    const auto result = resolveFrictionImpulse(
        {{1.0, 2.0, 0.0}, 1.0},
        {{0.0, 0.0, 0.0}, 1.0},
        {{0.0, 1.0, 0.0}, {}, 0.0},
        0.5, 0.5
    );
    expect(result.applied, "friction impulse applies to tangential relative motion");
    expectNear(result.impulseMagnitude, 0.25, "friction impulse is clamped by coefficient times normal impulse");
    expectNear(result.firstVelocity.x, 0.75, "friction reduces first body's tangential velocity");
    expectNear(result.firstVelocity.y, 2.0, "friction leaves normal velocity component unchanged");
    expectNear(result.secondVelocity.x, 0.25, "friction transfers tangential momentum to second body");
}

void testFrictionImpulseUnclampedAndNoOpCases() {
    const auto unclamped = resolveFrictionImpulse(
        {{1.0, 0.0, 0.0}, 1.0},
        {{0.0, 0.0, 0.0}, 1.0},
        {{0.0, 1.0, 0.0}, {}, 0.0},
        10.0, 1.0
    );
    expectNear(unclamped.impulseMagnitude, 0.5, "friction uses unconstrained tangential cancellation below Coulomb limit");
    expectNear(unclamped.firstVelocity.x, 0.5, "unclamped friction reduces tangential speed");

    const auto noNormalImpulse = resolveFrictionImpulse(
        {{1.0, 0.0, 0.0}, 1.0},
        {{0.0, 0.0, 0.0}, 1.0},
        {{0.0, 1.0, 0.0}, {}, 0.0},
        0.0, 1.0
    );
    expect(!noNormalImpulse.applied, "friction without normal impulse is skipped");

    const auto staticPair = resolveFrictionImpulse(
        {{1.0, 0.0, 0.0}, 0.0},
        {{0.0, 0.0, 0.0}, 0.0},
        {{0.0, 1.0, 0.0}, {}, 0.0},
        1.0, 1.0
    );
    expect(!staticPair.applied, "two static bodies receive no friction impulse");
}

void testFrictionImpulseRejectsInvalidCoefficients() {
    expectThrows([] {
        (void)resolveFrictionImpulse(
            {{}, 1.0}, {{}, 1.0}, {{0.0, 1.0, 0.0}, {}, 0.0}, 1.0, -0.1
        );
    }, "negative friction coefficient is rejected");
}

void testNormalImpulseEqualMassHeadOnAndMomentum() {
    const auto result = resolveNormalImpulse(
        {{2.0, 0.0, 0.0}, 1.0},
        {{0.0, 0.0, 0.0}, 1.0},
        {{-1.0, 0.0, 0.0}, {}, 0.0},
        1.0
    );
    expect(result.applied, "approaching equal-mass bodies receive normal impulse");
    expectNear(result.impulseMagnitude, 2.0, "elastic equal-mass impulse magnitude");
    expectNear(result.firstVelocity.x, 0.0, "first body stops after equal-mass elastic impact");
    expectNear(result.secondVelocity.x, 2.0, "second body receives first body's speed");
    expectNear(result.firstVelocity.x + result.secondVelocity.x, 2.0,
               "equal-mass total momentum component is conserved");
}

void testNormalImpulseInelasticAndStaticBody() {
    const auto result = resolveNormalImpulse(
        {{3.0, 0.0, 0.0}, 1.0},
        {{0.0, 0.0, 0.0}, 0.0},
        {{-1.0, 0.0, 0.0}, {}, 0.0},
        0.0
    );
    expect(result.applied, "moving body collides with static body");
    expectNear(result.firstVelocity.x, 0.0, "zero restitution removes incoming normal speed");
    expectNear(result.secondVelocity.x, 0.0, "static body velocity remains unchanged");
}

void testNormalImpulseSkipsSeparatingAndBothStatic() {
    const auto separating = resolveNormalImpulse(
        {{-1.0, 0.0, 0.0}, 1.0},
        {{0.0, 0.0, 0.0}, 1.0},
        {{-1.0, 0.0, 0.0}, {}, 0.0},
        0.5
    );
    expect(!separating.applied, "separating pair receives no impulse");

    const auto staticPair = resolveNormalImpulse(
        {{1.0, 0.0, 0.0}, 0.0},
        {{0.0, 0.0, 0.0}, 0.0},
        {{-1.0, 0.0, 0.0}, {}, 0.0},
        0.5
    );
    expect(!staticPair.applied, "two static bodies receive no impulse");
}

void testPositionalCorrectionIsMassWeighted() {
    const auto result = computePositionalCorrection(
        1.0, 0.5, {{1.0, 0.0, 0.0}, {}, 2.0}, 0.0, 0.8
    );
    expect(result.applied, "penetrating dynamic pair receives positional correction");
    expectNear(result.correctedPenetration, 1.6, "correction percentage determines corrected depth");
    expectNear(result.firstOffset.x, 1.0666666666666667, "first offset follows inverse mass");
    expectNear(result.secondOffset.x, -0.5333333333333333, "second offset follows inverse mass");
}

void testPositionalCorrectionSlopAndStaticCases() {
    const auto withinSlop = computePositionalCorrection(
        1.0, 1.0, {{1.0, 0.0, 0.0}, {}, 0.05}, 0.1, 0.8
    );
    expect(!withinSlop.applied, "penetration below slop is not corrected");

    const auto staticPair = computePositionalCorrection(
        0.0, 0.0, {{1.0, 0.0, 0.0}, {}, 1.0}, 0.0, 0.8
    );
    expect(!staticPair.applied, "two static bodies are not positionally corrected");
}

void testCollisionResponseRejectsInvalidInputs() {
    expectThrows([] {
        (void)resolveNormalImpulse(
            {{}, 1.0}, {{}, 1.0}, {{2.0, 0.0, 0.0}, {}, 0.0}, 0.5
        );
    }, "non-unit contact normal is rejected");
    expectThrows([] {
        (void)resolveNormalImpulse(
            {{}, 1.0}, {{}, 1.0}, {{1.0, 0.0, 0.0}, {}, 0.0}, 1.1
        );
    }, "out-of-range restitution is rejected");
    expectThrows([] {
        (void)computePositionalCorrection(
            -1.0, 1.0, {{1.0, 0.0, 0.0}, {}, 1.0}, 0.0, 0.8
        );
    }, "negative inverse mass is rejected");
}

void testSweptSphereDetectsCapsuleCylinderCrossing() {
    const auto hit = sweepSphereAgainstCapsule(
        {-5.0, 0.0, 0.0}, {5.0, 0.0, 0.0}, 0.5,
        {{0.0, -2.0, 0.0}, {0.0, 2.0, 0.0}, 0.5}
    );
    expect(hit.has_value(), "fast sweep through capsule cylinder is detected");
    if (hit) {
        expectNear(hit->timeFraction, 0.4, "capsule cylinder TOI is correct");
        expectNear(hit->contact.normal.x, -1.0, "capsule cylinder normal points toward moving sphere");
        expectNear(hit->contact.point.x, -0.5, "capsule cylinder contact lies on capsule surface");
    }
}

void testSweptSphereCapsuleCylinderHandlesExtremeFiniteGeometry() {
    const auto large = sweepSphereAgainstCapsule(
        {0.0, 3.0e200, 0.0}, {0.0, 0.0, 0.0}, 5.0e199,
        {{-1.0e200, 0.0, 0.0}, {1.0e200, 0.0, 0.0}, 5.0e199}
    );
    expect(large.has_value(),
           "large finite capsule cylinder sweep avoids quadratic overflow");
    if (large) {
        expect(std::abs(large->timeFraction - (2.0 / 3.0)) < 1.0e-12,
               "large capsule cylinder sweep retains expected TOI");
        expectNear(large->contact.normal.y, 1.0,
                   "large capsule cylinder sweep retains radial normal");
        expectNear(large->contact.point.y, 5.0e199,
                   "large capsule cylinder contact remains on capsule surface");
    }

    const double diagonalOffset = 3.0e200 / std::sqrt(2.0);
    const auto oppositeExtremeObliqueSegment = sweepSphereAgainstCapsule(
        {-diagonalOffset, diagonalOffset, 0.0}, {0.0, 0.0, 0.0}, 5.0e199,
        {{-std::numeric_limits<double>::max(), -std::numeric_limits<double>::max(), 0.0},
         { std::numeric_limits<double>::max(),  std::numeric_limits<double>::max(), 0.0},
         5.0e199}
    );
    expect(oppositeExtremeObliqueSegment.has_value(),
           "opposite-extreme oblique capsule retains finite radial sweep");
    if (oppositeExtremeObliqueSegment) {
        expect(std::abs(oppositeExtremeObliqueSegment->timeFraction - (2.0 / 3.0)) < 1.0e-12,
               "opposite-extreme oblique capsule retains expected TOI");
        expect(oppositeExtremeObliqueSegment->contact.normal.isFinite() &&
               oppositeExtremeObliqueSegment->contact.point.isFinite(),
               "opposite-extreme oblique capsule contact geometry remains finite");
    }

    const double maximum = std::numeric_limits<double>::max();
    const auto extremeInitialOverlap = sweepSphereAgainstCapsule(
        {0.0, 0.5, 0.0}, {0.0, 2.0, 0.0}, 0.5,
        {{-maximum, 0.0, 0.0}, {maximum, 0.0, 0.0}, 0.5}
    );
    expect(extremeInitialOverlap.has_value(),
           "opposite-extreme capsule retains separating initial cylinder overlap");
    if (extremeInitialOverlap) {
        expectNear(extremeInitialOverlap->timeFraction, 0.0,
                   "opposite-extreme capsule initial overlap reports zero TOI");
        expectNear(extremeInitialOverlap->contact.penetration, 0.5,
                   "opposite-extreme capsule initial overlap reports penetration");
        expectNear(extremeInitialOverlap->contact.normal.y, 1.0,
                   "opposite-extreme capsule initial overlap retains radial normal");
        expectNear(extremeInitialOverlap->contact.point.y, 0.5,
                   "opposite-extreme capsule initial contact lies on its surface");
    }

    const auto extremeAxisOverlap = sweepSphereAgainstCapsule(
        {0.0, 0.0, 0.0}, {0.0, 0.0, 0.0}, 0.5,
        {{-maximum, 0.0, 0.0}, {maximum, 0.0, 0.0}, 0.5}
    );
    expect(extremeAxisOverlap.has_value(),
           "opposite-extreme capsule handles initial overlap on its axis");
    if (extremeAxisOverlap) {
        expectNear(extremeAxisOverlap->timeFraction, 0.0,
                   "on-axis extreme capsule overlap reports zero TOI");
        expectNear(extremeAxisOverlap->contact.penetration, 1.0,
                   "on-axis extreme capsule overlap reports full radial penetration");
        expect(extremeAxisOverlap->contact.normal.isFinite() &&
               std::abs(extremeAxisOverlap->contact.normal.length() - 1.0) < 1.0e-12,
               "on-axis extreme capsule overlap chooses a finite unit normal");
        expectNear(extremeAxisOverlap->contact.point.length(), 0.5,
                   "on-axis extreme capsule contact lies on capsule surface");
    }

    const auto extremeInitialTangency = sweepSphereAgainstCapsule(
        {0.0, 1.0, 0.0}, {0.0, 1.0, 0.0}, 0.5,
        {{-maximum, 0.0, 0.0}, {maximum, 0.0, 0.0}, 0.5}
    );
    expect(extremeInitialTangency.has_value(),
           "opposite-extreme capsule retains initial cylinder tangency");
    if (extremeInitialTangency) {
        expectNear(extremeInitialTangency->timeFraction, 0.0,
                   "extreme capsule initial tangency reports zero TOI");
        expectNear(extremeInitialTangency->contact.penetration, 0.0,
                   "extreme capsule initial tangency has zero penetration");
        expectNear(extremeInitialTangency->contact.normal.y, 1.0,
                   "extreme capsule initial tangency retains radial normal");
    }

    const auto oppositeExtremeSegment = sweepSphereAgainstCapsule(
        {0.0, 3.0e200, 0.0}, {0.0, 0.0, 0.0}, 5.0e199,
        {{-maximum, 0.0, 0.0}, {maximum, 0.0, 0.0}, 5.0e199}
    );
    expect(oppositeExtremeSegment.has_value(),
           "opposite-sign finite capsule endpoints remain sweepable when subtraction overflows double");
    if (oppositeExtremeSegment) {
        expect(std::abs(oppositeExtremeSegment->timeFraction - (2.0 / 3.0)) < 1.0e-12,
               "opposite-extreme capsule segment retains expected TOI");
        expect(oppositeExtremeSegment->contact.point.isFinite(),
               "opposite-extreme capsule contact point remains finite");
    }
}

void testSweptSphereDetectsCapsuleEndCap() {
    const auto hit = sweepSphereAgainstCapsule(
        {0.0, 5.0, 0.0}, {0.0, -5.0, 0.0}, 0.5,
        {{0.0, 0.0, 0.0}, {0.0, 2.0, 0.0}, 0.5}
    );
    expect(hit.has_value(), "sweep through capsule end cap is detected");
    if (hit) {
        expectNear(hit->timeFraction, 0.2, "capsule end-cap TOI is correct");
        expectNear(hit->contact.normal.y, 1.0, "end-cap normal points toward moving sphere");
    }
}

void testSweptSphereCapsuleInitialOverlapAndMiss() {
    const auto overlap = sweepSphereAgainstCapsule(
        {0.0, 0.0, 0.0}, {5.0, 0.0, 0.0}, 0.5,
        {{0.0, -2.0, 0.0}, {0.0, 2.0, 0.0}, 0.5}
    );
    expect(overlap.has_value(), "initial sphere-capsule overlap is detected");
    if (overlap) {
        expectNear(overlap->timeFraction, 0.0, "initial sphere-capsule overlap time is zero");
    }

    expect(!sweepSphereAgainstCapsule(
        {-5.0, 3.1, 0.0}, {5.0, 3.1, 0.0}, 0.5,
        {{0.0, -2.0, 0.0}, {0.0, 2.0, 0.0}, 0.5}
    ).has_value(), "sweep outside capsule radius misses");
}

void testSweptSphereDetectsFastCrossing() {
    const auto hit = sweepSphereAgainstSphere(
        {-10.0, 0.0, 0.0}, {10.0, 0.0, 0.0}, 1.0,
        {{0.0, 0.0, 0.0}, 1.0}
    );
    expect(hit.has_value(), "fast sphere crossing is detected despite no endpoint overlap");
    if (hit) {
        expectNear(hit->timeFraction, 0.4, "time of impact is the first contact fraction");
        expectNear(hit->contact.normal.x, -1.0, "sweep normal points from target toward moving sphere");
        expectNear(hit->contact.point.x, -1.0, "sweep contact point lies on target surface");
        expectNear(hit->contact.penetration, 0.0, "first impact has zero penetration");
    }
}

void testSweptSphereAgainstSphereHandlesExtremeFiniteGeometry() {
    const auto large = sweepSphereAgainstSphere(
        {3.0e200, 0.0, 0.0}, {0.0, 0.0, 0.0}, 5.0e199,
        {{0.0, 0.0, 0.0}, 5.0e199}
    );
    expect(large.has_value(),
           "large finite sphere sweep avoids quadratic coefficient overflow");
    if (large) {
        expect(std::abs(large->timeFraction - (2.0 / 3.0)) < 1.0e-12,
               "large sphere sweep retains the expected time of impact");
        expectNear(large->contact.normal.x, 1.0,
                   "large sphere sweep retains its outward contact normal");
        expectNear(large->contact.point.x, 5.0e199,
                   "large sphere sweep contact point remains on the target surface");
    }

    const auto overflowingDisplacement = sweepSphereAgainstSphere(
        {1.7e308, 0.0, 0.0}, {-1.7e308, 0.0, 0.0}, 5.0e307,
        {{0.0, 0.0, 0.0}, 5.0e307}
    );
    expect(overflowingDisplacement.has_value(),
           "finite opposite-sign endpoints remain sweepable when their subtraction overflows double");
    if (overflowingDisplacement) {
        expect(std::abs(overflowingDisplacement->timeFraction - (0.7 / 3.4)) < 1.0e-12,
               "opposite-sign extreme endpoint sweep retains its expected time of impact");
        expect(overflowingDisplacement->contact.normal.isFinite() &&
               overflowingDisplacement->contact.point.isFinite(),
               "opposite-sign extreme endpoint contact geometry remains finite");
    }
}

void testSweptSphereInitialOverlapAndStationaryCases() {
    const auto overlap = sweepSphereAgainstSphere(
        {0.5, 0.0, 0.0}, {5.0, 0.0, 0.0}, 1.0,
        {{0.0, 0.0, 0.0}, 1.0}
    );
    expect(overlap.has_value(), "initial overlap returns a hit");
    if (overlap) {
        expectNear(overlap->timeFraction, 0.0, "initial overlap time is zero");
        expectNear(overlap->contact.penetration, 1.5, "initial overlap reports penetration");
    }

    expect(!sweepSphereAgainstSphere({3.0, 0.0, 0.0}, {3.0, 0.0, 0.0}, 1.0,
                                     {{0.0, 0.0, 0.0}, 1.0}).has_value(),
           "stationary separated sphere has no hit");
}

void testSweptSphereMissAndTangency() {
    expect(!sweepSphereAgainstSphere(
        {-10.0, 3.0, 0.0}, {10.0, 3.0, 0.0}, 1.0,
        {{0.0, 0.0, 0.0}, 1.0}
    ).has_value(), "sweep passing outside combined radius misses");

    const auto tangent = sweepSphereAgainstSphere(
        {-10.0, 2.0, 0.0}, {10.0, 2.0, 0.0}, 1.0,
        {{0.0, 0.0, 0.0}, 1.0}
    );
    expect(tangent.has_value(), "exact tangential sweep is detected");
    if (tangent) {
        expectNear(tangent->timeFraction, 0.5, "tangent time of impact is centered");
        expectNear(tangent->contact.penetration, 0.0, "tangency has zero penetration");
    }
}

void testSweptSphereRejectsInvalidInputs() {
    expectThrows([] {
        (void)sweepSphereAgainstSphere({NAN, 0.0, 0.0}, {}, 1.0, {{}, 1.0});
    }, "non-finite sweep start is rejected");
    expectThrows([] {
        (void)sweepSphereAgainstSphere({}, {1.0, 0.0, 0.0}, 0.0, {{}, 1.0});
    }, "non-positive moving radius is rejected");
}

void testSweptSphereDetectsPlaneCrossing() {
    const auto hit = sweepSphereAgainstPlane(
        {0.0, 0.0, 5.0}, {0.0, 0.0, -5.0}, 1.0,
        {{0.0, 0.0, 1.0}, 0.0}
    );
    expect(hit.has_value(), "fast sphere crossing a plane is detected");
    if (hit) {
        expectNear(hit->timeFraction, 0.4, "plane time of impact is correct");
        expectNear(hit->contact.normal.z, 1.0, "plane normal points toward sphere");
        expectNear(hit->contact.point.z, 0.0, "plane contact point lies on plane");
        expectNear(hit->contact.penetration, 0.0, "first plane impact has zero penetration");
    }
}

void testSweptSpherePlaneInitialOverlapAndMiss() {
    const auto overlap = sweepSphereAgainstPlane(
        {0.0, 0.0, 0.5}, {0.0, 0.0, 5.0}, 1.0,
        {{0.0, 0.0, 1.0}, 0.0}
    );
    expect(overlap.has_value(), "initial sphere-plane overlap is detected");
    if (overlap) {
        expectNear(overlap->timeFraction, 0.0, "initial plane overlap time is zero");
        expectNear(overlap->contact.penetration, 0.5, "initial plane overlap reports penetration");
    }
    expect(!sweepSphereAgainstPlane(
        {0.0, 0.0, 5.0}, {2.0, 0.0, 4.0}, 1.0,
        {{0.0, 0.0, 1.0}, 0.0}
    ).has_value(), "sweep remaining above plane misses");
}

void testSweptSpherePlaneReportsDeepInitialPenetration() {
    const auto overlap = sweepSphereAgainstPlane(
        {0.0, 0.0, -0.5}, {0.0, 0.0, 2.0}, 1.0,
        {{0.0, 0.0, 1.0}, 0.0}
    );
    expect(overlap.has_value(), "sphere starting behind plane reports initial overlap");
    if (overlap) {
        expectNear(overlap->timeFraction, 0.0, "deep initial overlap is reported at time zero");
        expectNear(overlap->contact.penetration, 1.5,
                   "deep initial overlap reports signed-distance penetration");
    }
}

void testSweptSpherePlaneSupportsArbitraryOrientation() {
    const auto hit = sweepSphereAgainstPlane(
        {5.0, 0.0, 0.0}, {-5.0, 0.0, 0.0}, 1.0,
        {{1.0, 0.0, 0.0}, 0.0}
    );
    expect(hit.has_value(), "plane sweep supports non-horizontal plane");
    if (hit) {
        expectNear(hit->timeFraction, 0.4, "oriented plane time of impact is correct");
        expectNear(hit->contact.normal.x, 1.0, "oriented plane normal is preserved");
        expectNear(hit->contact.point.x, 0.0, "oriented plane contact point lies on plane");
    }
}

void testAcceleratedSpherePlaneNormalizesExtremeFiniteQuadraticCoefficients() {
    const double large = std::ldexp(1.0, 600);
    const auto hit = footballsim::sweepAcceleratedSphereAgainstPlane(
        {0.0, 0.0, large},
        {0.0, 0.0, -large / 2.0},
        {0.0, 0.0, large / 4.0},
        2.0,
        large / 2.0,
        {{0.0, 0.0, 1.0}, 0.0}
    );
    expect(hit.has_value(),
           "finite accelerated plane trajectory survives discriminant-square overflow");
    if (hit) {
        expectNear(hit->timeFraction, 1.0,
                   "extreme finite quadratic coefficients retain the tangent interval-end TOI");
        expectNear(hit->contact.point.z, 0.0,
                   "extreme finite accelerated plane contact remains on the plane");
    }
}

void testAcceleratedSpherePlanePreservesExtremeCoefficientRatios() {
    const double startZ = 2.0e-308;
    const double radius = 1.0e-308;
    const double accelerationZ = -1.7e308;
    const auto hit = footballsim::sweepAcceleratedSphereAgainstPlane(
        {0.0, 0.0, startZ},
        {},
        {0.0, 0.0, accelerationZ},
        1.0,
        radius,
        {{0.0, 0.0, 1.0}, 0.0}
    );
    expect(hit.has_value(),
           "accelerated plane CCD preserves a tiny clearance beside huge acceleration");
    if (hit) {
        const double expectedTime =
            std::sqrt(startZ - radius) / std::sqrt(-0.5 * accelerationZ);
        expect(std::abs(hit->timeFraction / expectedTime - 1.0) < 1.0e-12,
               "extreme coefficient ratio retains the representable early TOI");
        expect(std::abs(hit->contact.point.z) <= 1.0e-320,
               "extreme coefficient ratio reconstructs contact on the plane");
    }
}

void testAcceleratedSpherePlaneFindsGravityImpact() {
    const auto hit = footballsim::sweepAcceleratedSphereAgainstPlane(
        {0.0, 0.0, 2.0}, {0.0, 0.0, 0.0}, {0.0, 0.0, -10.0},
        1.0, 0.5, {{0.0, 0.0, 1.0}, 0.0}
    );
    expect(hit.has_value(), "accelerated sphere detects gravity-driven plane impact");
    if (hit) {
        expectNear(hit->timeFraction, std::sqrt(0.3),
                   "gravity-driven plane TOI follows the quadratic trajectory");
        expectNear(hit->contact.point.z, 0.0,
                   "accelerated sphere contact point lies on plane");
    }
}

void testAcceleratedSpherePlaneChoosesFirstOfTwoRoots() {
    const auto hit = footballsim::sweepAcceleratedSphereAgainstPlane(
        {0.0, 0.0, 1.0}, {0.0, 0.0, -4.0}, {0.0, 0.0, 8.0},
        1.0, 0.5, {{0.0, 0.0, 1.0}, 0.0}
    );
    expect(hit.has_value(), "accelerated sphere detects first crossing when trajectory later rises");
    if (hit) {
        expectNear(hit->timeFraction, (1.0 - std::sqrt(0.5)) / 2.0,
                   "accelerated plane sweep chooses earliest quadratic root");
    }
}

void testAcceleratedSpherePlaneDetectsTangentialDoubleRoot() {
    const auto hit = footballsim::sweepAcceleratedSphereAgainstPlane(
        {0.0, 0.0, 2.0}, {0.0, 0.0, -2.0}, {0.0, 0.0, 2.0},
        1.5, 1.0, {{0.0, 0.0, 1.0}, 0.0}
    );
    expect(hit.has_value(), "accelerated sphere detects a tangential double-root contact");
    if (hit) {
        expectNear(hit->timeFraction, 2.0 / 3.0,
                   "tangential double-root contact reports normalized time");
        expectNear(hit->contact.point.z, 0.0,
                   "tangential double-root contact lies on the plane");
    }
}

void testAcceleratedSpherePlaneZeroAccelerationMatchesLinearSweep() {
    const auto accelerated = footballsim::sweepAcceleratedSphereAgainstPlane(
        {0.0, 0.0, 5.0}, {0.0, 0.0, -4.0}, {},
        1.0, 1.0, {{0.0, 0.0, 1.0}, 0.0}
    );
    const auto linear = footballsim::sweepSphereAgainstPlane(
        {0.0, 0.0, 5.0}, {0.0, 0.0, 1.0}, 1.0,
        {{0.0, 0.0, 1.0}, 0.0}
    );
    expect(accelerated.has_value() && linear.has_value(),
           "zero-acceleration query and equivalent linear sweep both hit");
    if (accelerated && linear) {
        expectNear(accelerated->timeFraction, linear->timeFraction,
                   "zero-acceleration query matches linear normalized TOI");
        expectNear(accelerated->contact.point.z, linear->contact.point.z,
                   "zero-acceleration query matches linear contact point");
    }
}

void testAcceleratedSpherePlaneHandlesNearLinearQuadratic() {
    const auto hit = footballsim::sweepAcceleratedSphereAgainstPlane(
        {0.0, 0.0, 2.0}, {0.0, 0.0, -2.0}, {0.0, 0.0, 2e-18},
        1.0, 1.0, {{0.0, 0.0, 1.0}, 0.0}
    );
    expect(hit.has_value(), "near-linear accelerated trajectory still detects impact");
    if (hit) {
        expectNear(hit->timeFraction, 0.5,
                   "near-linear quadratic solver retains the finite earliest root");
        expectNear(hit->contact.point.z, 0.0,
                   "near-linear accelerated contact lies on plane");
    }
}

void testAcceleratedSpherePlaneAcceptsImpactAtIntervalBoundary() {
    const auto hit = footballsim::sweepAcceleratedSphereAgainstPlane(
        {0.0, 0.0, 2.0}, {0.0, 0.0, -1.0}, {},
        1.0, 1.0, {{0.0, 0.0, 1.0}, 0.0}
    );
    expect(hit.has_value(), "accelerated sphere accepts contact exactly at interval end");
    if (hit) {
        expectNear(hit->timeFraction, 1.0,
                   "interval-boundary contact reports time fraction one");
        expectNear(hit->contact.point.z, 0.0,
                   "interval-boundary contact point lies on plane");
    }
}

void testAcceleratedSpherePlaneZeroDurationOnlyReportsInitialContact() {
    const auto touching = footballsim::sweepAcceleratedSphereAgainstPlane(
        {0.0, 0.0, 1.0}, {}, {0.0, 0.0, -10.0},
        0.0, 1.0, {{0.0, 0.0, 1.0}, 0.0}
    );
    expect(touching.has_value(),
           "zero-duration accelerated query reports initial touching contact");
    if (touching) {
        expectNear(touching->timeFraction, 0.0,
                   "zero-duration initial contact reports time zero");
    }
    expect(!footballsim::sweepAcceleratedSphereAgainstPlane(
        {0.0, 0.0, 2.0}, {0.0, 0.0, -10.0}, {},
        0.0, 1.0, {{0.0, 0.0, 1.0}, 0.0}
    ).has_value(), "zero-duration query does not predict future contact");
}

void testAcceleratedSpherePlaneHandlesMissOverlapAndInvalidInputs() {
    expect(!footballsim::sweepAcceleratedSphereAgainstPlane(
        {0.0, 0.0, 2.0}, {0.0, 0.0, 1.0}, {0.0, 0.0, 2.0},
        1.0, 0.5, {{0.0, 0.0, 1.0}, 0.0}
    ).has_value(), "accelerated sphere moving away from plane misses");
    const auto overlap = footballsim::sweepAcceleratedSphereAgainstPlane(
        {0.0, 0.0, 0.25}, {}, {0.0, 0.0, -9.8},
        0.5, 0.5, {{0.0, 0.0, 1.0}, 0.0}
    );
    expect(overlap.has_value(), "accelerated sweep reports initial overlap");
    if (overlap) {
        expectNear(overlap->timeFraction, 0.0, "initial accelerated overlap occurs at time zero");
        expectNear(overlap->contact.penetration, 0.25,
                   "initial accelerated overlap reports penetration");
    }
    expectThrows([] {
        (void)footballsim::sweepAcceleratedSphereAgainstPlane(
            {}, {}, {}, -1.0, 0.5, {{0.0, 0.0, 1.0}, 0.0}
        );
    }, "negative accelerated sweep duration is rejected");
    expectThrows([] {
        (void)footballsim::sweepAcceleratedSphereAgainstPlane(
            {}, {}, {}, 1.0, 0.5, {{0.0, 0.0, 2.0}, 0.0}
        );
    }, "accelerated sweep rejects non-unit plane normal");
}

void testSweptSpherePlaneRejectsInvalidInputs() {
    expectThrows([] {
        (void)sweepSphereAgainstPlane({}, {0.0, 0.0, -1.0}, 1.0,
                                      {{0.0, 0.0, 2.0}, 0.0});
    }, "non-unit plane normal is rejected");
    expectThrows([] {
        (void)sweepSphereAgainstPlane({}, {0.0, 0.0, -1.0}, 0.0,
                                      {{0.0, 0.0, 1.0}, 0.0});
    }, "non-positive swept sphere radius is rejected");
}

void testMutualCollisionFiltering() {
    expect(shouldCollide({0x1U, 0x2U}, {0x2U, 0x1U}),
           "mutual category/mask match enables collision");
    expect(!shouldCollide({0x1U, 0x2U}, {0x4U, 0x1U}),
           "missing first-to-second mask match disables collision");
    expect(!shouldCollide({0x1U, 0x0U}, {0x2U, 0x1U}),
           "zero mask disables collision");
}

void testSphereSphereOverlapGeometry() {
    const auto contact = querySphereSphereContact(
        {{2.5, 0.0, 0.0}, 1.0},
        {{0.0, 0.0, 0.0}, 2.0}
    );
    expect(contact.has_value(), "overlapping spheres produce contact");
    if (contact) {
        expectNear(contact->normal.x, 1.0, "normal points from second sphere to first");
        expectNear(contact->point.x, 2.0, "contact point lies on second sphere surface");
        expectNear(contact->penetration, 0.5, "penetration equals radius sum minus distance");
    }
}

void testSphereSphereTouchingAndSeparation() {
    expect(querySphereSphereContact({{2.0, 0.0, 0.0}, 1.0},
                                    {{0.0, 0.0, 0.0}, 1.0}).has_value(),
           "exact touching counts as contact");
    expect(!querySphereSphereContact({{2.01, 0.0, 0.0}, 1.0},
                                     {{0.0, 0.0, 0.0}, 1.0}).has_value(),
           "separated spheres do not contact");
}

void testCoincidentSphereCentersUseDeterministicNormal() {
    const auto contact = querySphereSphereContact({{}, 1.0}, {{}, 1.0});
    expect(contact.has_value(), "coincident spheres overlap");
    if (contact) {
        expectNear(contact->normal.x, 1.0, "coincident centers use deterministic fallback normal");
        expectNear(contact->penetration, 2.0, "coincident penetration equals radius sum");
    }
}

void testSphereSphereExtremeGeometryAndOverflow() {
    const double tiny = 1.0e-320;
    const auto subnormalContact = querySphereSphereContact(
        {{tiny, 0.0, 0.0}, tiny}, {{0.0, 0.0, 0.0}, tiny}
    );
    expect(subnormalContact.has_value(),
           "subnormal sphere separation remains a valid contact");
    if (subnormalContact) {
        expectNear(subnormalContact->normal.x, 1.0,
                   "subnormal sphere separation produces a finite unit normal");
        expect(std::isfinite(subnormalContact->point.x),
               "subnormal sphere contact point remains finite");
    }

    const auto largeContact = querySphereSphereContact(
        {{1.5e200, 0.0, 0.0}, 1.0e200},
        {{0.0, 0.0, 0.0}, 1.0e200}
    );
    expect(largeContact.has_value(),
           "large finite sphere geometry avoids squared-distance overflow");
    if (largeContact) {
        expectNear(largeContact->normal.x, 1.0,
                   "large sphere geometry retains its contact normal");
        expectNear(largeContact->point.x, 1.0e200,
                   "large sphere contact point remains on the target surface");
        expectNear(largeContact->penetration, 5.0e199,
                   "large sphere penetration remains finite and correct");
    }

    const double maximum = std::numeric_limits<double>::max();
    expectThrows([&] {
        (void)querySphereSphereContact(
            {{maximum, 0.0, 0.0}, 1.0},
            {{-maximum, 0.0, 0.0}, 1.0}
        );
    }, "sphere center subtraction overflow is reported");

    expectThrows([&] {
        (void)querySphereSphereContact(
            {{maximum * 0.9, maximum * 0.9, 0.0}, 1.0},
            {{0.0, 0.0, 0.0}, 1.0}
        );
    }, "finite sphere separation with an unrepresentable Euclidean distance is reported");

    expectThrows([&] {
        (void)querySphereSphereContact(
            {{0.0, 0.0, 0.0}, maximum},
            {{0.0, 0.0, 0.0}, maximum}
        );
    }, "sphere combined radius overflow is reported");

    expectThrows([&] {
        (void)querySphereSphereContact(
            {{maximum * 0.9, 0.0, 0.0}, maximum * 0.2},
            {{maximum * 0.75, 0.0, 0.0}, maximum * 0.5}
        );
    }, "sphere contact point overflow is reported");
}

void testSphereCapsuleUsesClosestSegmentPoint() {
    const auto contact = querySphereCapsuleContact(
        {{1.5, 0.0, 0.0}, 1.0},
        {{0.0, -2.0, 0.0}, {0.0, 2.0, 0.0}, 1.0}
    );
    expect(contact.has_value(), "sphere overlapping capsule produces contact");
    if (contact) {
        expectNear(contact->normal.x, 1.0, "capsule contact normal points toward sphere");
        expectNear(contact->point.x, 1.0, "contact point lies on capsule surface");
        expectNear(contact->penetration, 0.5, "capsule penetration uses closest segment point");
    }
}

void testSphereCapsuleClampsToSegmentEndpoint() {
    const auto contact = querySphereCapsuleContact(
        {{0.0, 2.5, 0.0}, 1.0},
        {{0.0, 0.0, 0.0}, {0.0, 1.0, 0.0}, 1.0}
    );
    expect(contact.has_value(), "sphere can contact capsule endpoint cap");
    if (contact) {
        expectNear(contact->normal.y, 1.0, "endpoint contact normal uses endpoint-to-sphere direction");
        expectNear(contact->penetration, 0.5, "endpoint cap penetration is correct");
    }
}

void testDegenerateCapsuleActsAsSphere() {
    const auto contact = querySphereCapsuleContact(
        {{1.5, 0.0, 0.0}, 1.0},
        {{0.0, 0.0, 0.0}, {0.0, 0.0, 0.0}, 1.0}
    );
    expect(contact.has_value(), "zero-length capsule segment is supported");
    if (contact) {
        expectNear(contact->normal.x, 1.0, "degenerate capsule has deterministic radial normal");
        expectNear(contact->penetration, 0.5, "degenerate capsule uses sphere overlap");
    }
}

void testSphereCapsuleProjectionHandlesLargeAndTinySegments() {
    const auto largeSegment = querySphereCapsuleContact(
        {{0.0, 1.5, 0.0}, 1.0},
        {{-1.0e200, 0.0, 0.0}, {1.0e200, 0.0, 0.0}, 1.0}
    );
    expect(largeSegment.has_value(),
           "large finite capsule segment avoids squared-length overflow");
    if (largeSegment) {
        expectNear(largeSegment->normal.y, 1.0,
                   "large segment projection retains the perpendicular contact normal");
        expectNear(largeSegment->point.y, 1.0,
                   "large segment contact point remains on capsule surface");
        expectNear(largeSegment->penetration, 0.5,
                   "large segment penetration is computed without overflow");
    }

    const auto tinySegment = querySphereCapsuleContact(
        {{5.0e-201, 1.5e-200, 0.0}, 1.0e-200},
        {{0.0, 0.0, 0.0}, {1.0e-200, 0.0, 0.0}, 1.0e-200}
    );
    expect(tinySegment.has_value(),
           "tiny non-degenerate capsule segment retains its interior projection");
    if (tinySegment) {
        expect(std::abs(tinySegment->normal.y - 1.0) < 1.0e-12,
               "tiny segment contact normal remains normalized");
        expect(std::abs(tinySegment->penetration - 5.0e-201) < 1.0e-212,
               "tiny segment penetration retains subnormal-scale geometry");
    }
}

void testSphereCapsuleRejectsUnrepresentableRelativeGeometry() {
    const double largest = std::numeric_limits<double>::max();
    expectThrows([&] {
        (void)querySphereCapsuleContact(
            {{0.0, 0.0, 0.0}, 1.0},
            {{-largest, 0.0, 0.0}, {largest, 0.0, 0.0}, 1.0}
        );
    }, "capsule segment difference overflow is reported");

    expectThrows([&] {
        (void)querySphereCapsuleContact(
            {{largest, 0.0, 0.0}, 1.0},
            {{-largest, 0.0, 0.0}, {-largest, 0.0, 0.0}, 1.0}
        );
    }, "sphere-to-capsule relative difference overflow is reported");
}

void testInvalidGeometryIsRejected() {
    expectThrows([] { (void)querySphereSphereContact({{}, 0.0}, {{}, 1.0}); },
                 "zero sphere radius is rejected");
    expectThrows([] { (void)querySphereSphereContact({{NAN, 0.0, 0.0}, 1.0}, {{}, 1.0}); },
                 "non-finite sphere center is rejected");
    expectThrows([] {
        (void)querySphereCapsuleContact({{}, 1.0}, {{}, {1.0, 0.0, 0.0}, -1.0});
    }, "negative capsule radius is rejected");
}


void testAcceleratedSphereCapsuleFindsCurvedCylinderImpact() {
    const auto hit=footballsim::sweepAcceleratedSphereAgainstTranslatingCapsule(
        {-2.0,0.0,0.0},{0.0,0.0,0.0},{8.0,0.0,0.0},1.0,0.5,
        {{0.0,-2.0,0.0},{0.0,2.0,0.0},0.5},{});
    expect(hit.has_value(),"accelerated sphere detects curved-path capsule cylinder impact");
    if(hit) {
        expectNear(hit->timeFraction,0.5,"accelerated cylinder TOI is earliest root");
        expectNear(hit->contact.normal.x,-1.0,"accelerated cylinder normal points toward ball");
        expectNear(hit->contact.point.x,-0.5,"accelerated cylinder contact lies on capsule surface");
    }
}

void testAcceleratedSphereCapsuleDetectsTangencyAndEndpointCap() {
    const auto tangent=footballsim::sweepAcceleratedSphereAgainstTranslatingCapsule(
        {-2.0,0.0,1.0},{4.0,0.0,0.0},{},1.0,0.5,
        {{0.0,-2.0,0.0},{0.0,2.0,0.0},0.5},{});
    expect(tangent.has_value(),"accelerated sphere detects quartic tangential contact");
    if(tangent) expectNear(tangent->timeFraction,0.5,"quartic tangent TOI is correct");

    const auto cap=footballsim::sweepAcceleratedSphereAgainstTranslatingCapsule(
        {-2.0,2.0,0.0},{0.0,0.0,0.0},{8.0,0.0,0.0},1.0,0.5,
        {{0.0,-2.0,0.0},{0.0,2.0,0.0},0.5},{});
    expect(cap.has_value(),"accelerated sphere detects endpoint-cap impact");
    if(cap) expectNear(cap->timeFraction,0.5,"accelerated endpoint-cap TOI is correct");
}

void testAcceleratedSphereCapsuleMatchesLinearAndTranslatingCases() {
    const CapsuleCollider capsule{{0.0,-2.0,0.0},{0.0,2.0,0.0},0.5};
    const auto accelerated=footballsim::sweepAcceleratedSphereAgainstTranslatingCapsule(
        {-2.0,0.0,0.0},{4.0,0.0,0.0},{},1.0,0.5,capsule,{});
    const auto linear=sweepSphereAgainstCapsule(
        {-2.0,0.0,0.0},{2.0,0.0,0.0},0.5,capsule);
    expect(accelerated.has_value()&&linear.has_value(),
           "zero acceleration accelerated query matches linear capsule sweep");
    if(accelerated&&linear)
        expectNear(accelerated->timeFraction,linear->timeFraction,
                   "zero-acceleration capsule TOI agrees with linear sweep");

    const auto moving=footballsim::sweepAcceleratedSphereAgainstTranslatingCapsule(
        {-2.0,0.0,0.0},{4.0,0.0,0.0},{},1.0,0.5,capsule,{1.0,0.0,0.0});
    expect(moving.has_value(),"accelerated query handles translating capsule");
    if(moving) expectNear(moving->timeFraction,1.0/3.0,
                          "relative-motion translating capsule TOI is correct");
}

void testAcceleratedSphereCapsuleDegenerateAndInvalidCases() {
    const auto degenerate=footballsim::sweepAcceleratedSphereAgainstTranslatingCapsule(
        {-2.0,0.0,0.0},{0.0,0.0,0.0},{8.0,0.0,0.0},1.0,0.5,
        {{0.0,0.0,0.0},{0.0,0.0,0.0},0.5},{});
    expect(degenerate.has_value(),"accelerated query supports zero-length capsule segment");
    if(degenerate) expectNear(degenerate->timeFraction,0.5,
                              "degenerate capsule sphere TOI is correct");
    expectThrows([] {
        (void)footballsim::sweepAcceleratedSphereAgainstTranslatingCapsule(
            {},{}, {},-1.0,0.5,{{},{1.0,0.0,0.0},0.5},{});
    },"accelerated capsule query rejects negative duration");
    expect(!footballsim::sweepAcceleratedSphereAgainstTranslatingCapsule(
        {-3.0,3.0,0.0},{},{},1.0,0.5,
        {{0.0,-2.0,0.0},{0.0,2.0,0.0},0.5},{}).has_value(),
        "accelerated capsule query reports a separated miss");
}


void testAcceleratedSphereCapsuleInitialTouchAndLaterRecontact() {
    const CapsuleCollider capsule{{0.0,-2.0,0.0},{0.0,2.0,0.0},0.5};
    const auto approaching=footballsim::sweepAcceleratedSphereAgainstTranslatingCapsule(
        {-1.0,0.0,0.0},{2.0,0.0,0.0},{},1.0,0.5,capsule,{});
    expect(approaching.has_value(),"initial touching while approaching reports time zero");
    if(approaching) expectNear(approaching->timeFraction,0.0,
                               "initial approaching touch is reported at zero");

    const auto separating=footballsim::sweepAcceleratedSphereAgainstTranslatingCapsule(
        {-1.0,0.0,0.0},{-2.0,0.0,0.0},{},1.0,0.5,capsule,{});
    expect(!separating.has_value(),"initial touch while separating is skipped without later return");

    const auto returnHit=footballsim::sweepAcceleratedSphereAgainstTranslatingCapsule(
        {-1.0,0.0,0.0},{-4.0,0.0,0.0},{8.0,0.0,0.0},1.0,0.5,capsule,{});
    expect(returnHit.has_value(),"initial separating touch can detect a later re-contact");
    if(returnHit) expectNear(returnHit->timeFraction,1.0,
                             "later re-contact at interval boundary is selected");

    const auto roundoffOverlapSeparating =
        footballsim::sweepAcceleratedSphereAgainstTranslatingCapsule(
            {-1.0 + 1e-15,0.0,0.0},{-2.0,0.0,0.0},{},1.0,0.5,capsule,{});
    expect(!roundoffOverlapSeparating.has_value(),
           "round-off-sized initial overlap while separating is not a false time-zero hit");

    const auto roundoffOverlapReturn =
        footballsim::sweepAcceleratedSphereAgainstTranslatingCapsule(
            {-1.0 + 1e-15,0.0,0.0},{-4.0,0.0,0.0},{8.0,0.0,0.0},
            1.0,0.5,capsule,{});
    expect(roundoffOverlapReturn.has_value(),
           "round-off-sized initial overlap still detects a later inward re-contact");
    if(roundoffOverlapReturn)
        expectNear(roundoffOverlapReturn->timeFraction,1.0,
                   "round-off-sized initial overlap selects the later re-contact");

    const auto deepOverlapSeparating =
        footballsim::sweepAcceleratedSphereAgainstTranslatingCapsule(
            {-0.9,0.0,0.0},{-2.0,0.0,0.0},{},1.0,0.5,capsule,{});
    expect(deepOverlapSeparating.has_value(),
           "genuine initial penetration remains a time-zero contact");
    if(deepOverlapSeparating)
        expectNear(deepOverlapSeparating->timeFraction,0.0,
                   "deep initial penetration is preserved at time zero");

    // A small but representable penetration must not be reclassified as
    // round-off merely because the entire collision is far from the origin.
    const double worldOffset = 1.0e9;
    const CapsuleCollider translatedCapsule{
        {worldOffset,-2.0,0.0},{worldOffset,2.0,0.0},0.5
    };
    const auto translatedDeepOverlap =
        footballsim::sweepAcceleratedSphereAgainstTranslatingCapsule(
            {worldOffset - 0.999999,0.0,0.0},{-2.0,0.0,0.0},{},
            1.0,0.5,translatedCapsule,{});
    expect(translatedDeepOverlap.has_value(),
           "representable penetration remains a time-zero contact at large world coordinates");
    if(translatedDeepOverlap)
        expectNear(translatedDeepOverlap->timeFraction,0.0,
                   "large-coordinate penetration is not mistaken for round-off overlap");

    // Segment length must not inflate the tolerance used to classify radial
    // penetration: this overlap is real even though the capsule is enormous.
    const CapsuleCollider veryLongCapsule{
        {0.0,-1.0e200,0.0},{0.0,1.0e200,0.0},0.5
    };
    const auto longCapsulePenetration =
        footballsim::sweepAcceleratedSphereAgainstTranslatingCapsule(
            {-0.999999,0.0,0.0},{-2.0,0.0,0.0},{},
            1.0,0.5,veryLongCapsule,{});
    expect(longCapsulePenetration.has_value(),
           "long capsule does not hide a small representable initial penetration");
    if(longCapsulePenetration) {
        expectNear(longCapsulePenetration->timeFraction,0.0,
                   "small penetration against a long capsule remains a time-zero contact");
        expect(std::abs(longCapsulePenetration->contact.penetration - 1.0e-6) < 1.0e-9,
               "long-capsule initial contact retains its radial penetration depth");
    }
}

void testAcceleratedSphereCapsuleSmallAccelerationAndLargeCoordinates() {
    const CapsuleCollider capsule{{0.0,-2.0,0.0},{0.0,2.0,0.0},0.5};
    const auto nearLinear=footballsim::sweepAcceleratedSphereAgainstTranslatingCapsule(
        {-2.0,0.0,0.0},{4.0,0.0,0.0},{1e-18,0.0,0.0},
        1.0,0.5,capsule,{});
    expect(nearLinear.has_value(),"tiny non-zero acceleration retains a finite capsule TOI");
    if(nearLinear) expectNear(nearLinear->timeFraction,0.25,
                              "tiny-acceleration capsule TOI remains near linear result");

    const auto large=footballsim::sweepAcceleratedSphereAgainstTranslatingCapsule(
        {1e9-2.0,0.0,0.0},{4.0,0.0,0.0},{},1.0,0.5,
        {{1e9,-2.0,0.0},{1e9,2.0,0.0},0.5},{});
    expect(large.has_value(),"large translated world coordinates preserve capsule collision");
    if(large) expectNear(large->timeFraction,0.25,
                         "large-coordinate capsule TOI remains correct");

    // Repeat the same perpendicular impact against a non-axis-aligned capsule
    // translated in all world axes. This exercises the interior closest-point
    // projection rather than only an axis-aligned segment.
    const CapsuleCollider translatedOblique{
        {1.0e9 - 1.6, 2.0e9 - 1.2, -3.0e9},
        {1.0e9 + 1.6, 2.0e9 + 1.2, -3.0e9},
        0.5
    };
    const auto translatedObliqueHit =
        footballsim::sweepAcceleratedSphereAgainstTranslatingCapsule(
            {1.0e9 - 1.2, 2.0e9 + 1.6, -3.0e9},
            {2.4, -3.2, 0.0}, {}, 1.0, 0.5, translatedOblique, {});
    expect(translatedObliqueHit.has_value(),
           "large translated oblique capsule preserves interior closest-point impact");
    if(translatedObliqueHit) {
        // At 1e9 world coordinates, double ULP is larger than at the origin;
        // allow the TOI uncertainty induced by the representable input geometry.
        expect(std::abs(translatedObliqueHit->timeFraction - 0.25) < 1.0e-6,
               "large translated oblique capsule retains the expected TOI within input precision");
    }
}

void testAcceleratedSphereCapsuleProjectsVeryLongSegmentsWithoutSquaredOverflow() {
    const CapsuleCollider veryLongCapsule{
        {0.0,-1.0e200,0.0},{0.0,1.0e200,0.0},0.5
    };
    const auto hit = footballsim::sweepAcceleratedSphereAgainstTranslatingCapsule(
        {-2.0,0.0,0.0},{4.0,0.0,0.0},{},1.0,0.5,veryLongCapsule,{});
    expect(hit.has_value(),
           "accelerated CCD detects cylinder-interior impact on a very long capsule");
    if(hit) {
        expectNear(hit->timeFraction,0.25,
                   "very long capsule interior impact retains the expected TOI");
        expectNear(hit->contact.normal.x,-1.0,
                   "very long capsule interior impact retains its radial normal");
        expectNear(hit->contact.point.x,-0.5,
                   "very long capsule contact point remains on the capsule surface");
        expectNear(hit->contact.point.y,0.0,
                   "very long capsule projection selects the segment interior");
    }
}


void testAcceleratedSphereCapsuleReusableWorkspaceMatchesConvenienceOverload() {
    footballsim::AcceleratedCapsuleCcdWorkspace workspace;
    const CapsuleCollider capsule{{0.0,-2.0,0.0},{0.0,2.0,0.0},0.5};
    for (int iteration = 0; iteration < 12; ++iteration) {
        const auto reusable = footballsim::sweepAcceleratedSphereAgainstTranslatingCapsule(
            {-2.0,0.0,0.0},{4.0,0.0,0.0},{0.25,0.0,0.0},
            1.0,0.5,capsule,{0.1,0.0,0.0},workspace);
        const auto convenience = footballsim::sweepAcceleratedSphereAgainstTranslatingCapsule(
            {-2.0,0.0,0.0},{4.0,0.0,0.0},{0.25,0.0,0.0},
            1.0,0.5,capsule,{0.1,0.0,0.0});
        expect(reusable.has_value() == convenience.has_value(),
               "reusable CCD workspace preserves hit/miss result");
        if (reusable && convenience) {
            expectNear(reusable->timeFraction, convenience->timeFraction,
                       "reusable CCD workspace preserves time of impact");
            expectNear(reusable->contact.normal.x, convenience->contact.normal.x,
                       "reusable CCD workspace preserves contact normal");
            expectNear(reusable->contact.point.x, convenience->contact.point.x,
                       "reusable CCD workspace preserves contact point");
        }
    }
    const auto miss = footballsim::sweepAcceleratedSphereAgainstTranslatingCapsule(
        {-3.0,3.0,0.0},{},{},1.0,0.5,capsule,{},workspace);
    expect(!miss.has_value(), "reusable CCD workspace clears prior roots between miss queries");
    const auto hitAgain = footballsim::sweepAcceleratedSphereAgainstTranslatingCapsule(
        {-2.0,0.0,0.0},{4.0,0.0,0.0},{},1.0,0.5,capsule,{},workspace);
    expect(hitAgain.has_value(), "reusable CCD workspace remains valid after a miss");
}


void testAcceleratedSphereCapsuleWorkspaceMatchesAcrossChangingGeometry() {
    footballsim::AcceleratedCapsuleCcdWorkspace workspace;
    for (int iteration = 0; iteration < 32; ++iteration) {
        const double offset = static_cast<double>((iteration % 9) - 4) * 0.12;
        const double x = static_cast<double>(iteration % 5) * 0.15;
        const CapsuleCollider capsule{
            {x, offset - 0.4, 0.1 * static_cast<double>(iteration % 3)},
            {x, offset + 0.4, 0.1 * static_cast<double>(iteration % 3)},
            0.22 + 0.01 * static_cast<double>(iteration % 4)
        };
        const footballsim::Vec3 velocity{3.0 + 0.1 * iteration, 0.0, 0.0};
        const footballsim::Vec3 acceleration{0.0, 0.0, (iteration % 2 == 0) ? -0.3 : 0.15};
        const footballsim::Vec3 capsuleVelocity{0.05 * (iteration % 4), 0.02 * (iteration % 3), 0.0};
        const auto reusable = footballsim::sweepAcceleratedSphereAgainstTranslatingCapsule(
            {-1.0, 0.0, 0.5}, velocity, acceleration, 0.75, 0.12,
            capsule, capsuleVelocity, workspace);
        const auto convenience = footballsim::sweepAcceleratedSphereAgainstTranslatingCapsule(
            {-1.0, 0.0, 0.5}, velocity, acceleration, 0.75, 0.12,
            capsule, capsuleVelocity);
        expect(reusable.has_value() == convenience.has_value(),
               "changing geometry preserves workspace hit/miss equivalence");
        if (reusable && convenience) {
            expectNear(reusable->timeFraction, convenience->timeFraction,
                       "changing geometry preserves workspace time of impact");
            expectNear(reusable->contact.penetration, convenience->contact.penetration,
                       "changing geometry preserves workspace penetration");
            expectNear(reusable->contact.normal.z, convenience->contact.normal.z,
                       "changing geometry preserves workspace contact normal");
        }
    }
}

void testAcceleratedSphereCapsuleRejectsNonFiniteAndOverflowInputs() {
    const CapsuleCollider capsule{{0.0,-2.0,0.0},{0.0,2.0,0.0},0.5};
    // MSVC's long double has the same exponent range as double. Verify that
    // finite inputs whose derived relative geometry cannot be represented
    // are rejected explicitly instead of contaminating the CCD polynomial.
    if (std::numeric_limits<long double>::max_exponent ==
        std::numeric_limits<double>::max_exponent) {
        const double largest = std::numeric_limits<double>::max();
        expectThrows([&] {
            (void)footballsim::sweepAcceleratedSphereAgainstTranslatingCapsule(
                {}, {}, {}, 1.0, 0.5,
                {{-largest,0.0,0.0},{largest,0.0,0.0},0.5}, {});
        }, "accelerated capsule query rejects unrepresentable endpoint subtraction");

        expectThrows([&] {
            (void)footballsim::sweepAcceleratedSphereAgainstTranslatingCapsule(
                {largest,0.0,0.0}, {}, {}, 1.0, 0.5,
                {{-largest,0.0,0.0},{-largest,0.0,0.0},0.5}, {});
        }, "accelerated capsule query rejects unrepresentable relative position");

        const double largeComponent = largest * 0.75;
        expectThrows([&] {
            (void)footballsim::sweepAcceleratedSphereAgainstTranslatingCapsule(
                {}, {}, {}, 1.0, 0.5,
                {{0.0,0.0,0.0},{largeComponent,largeComponent,0.0},0.5}, {});
        }, "accelerated capsule query rejects unrepresentable segment length");
    }
    expectThrows([] {
        (void)footballsim::sweepAcceleratedSphereAgainstTranslatingCapsule(
            {},{}, {NAN,0.0,0.0},1.0,0.5,
            {{0.0,-1.0,0.0},{0.0,1.0,0.0},0.5},{});
    },"accelerated capsule query rejects non-finite acceleration");
    expectThrows([&] {
        (void)footballsim::sweepAcceleratedSphereAgainstTranslatingCapsule(
            {-2.0,0.0,0.0},{},{},1.0,0.5,capsule,
            {INFINITY,0.0,0.0});
    },"accelerated capsule query rejects non-finite capsule velocity");
}

}  // namespace

int main() {
    testFrictionImpulseClampsToCoulombLimit();
    testFrictionImpulseUnclampedAndNoOpCases();
    testFrictionImpulseRejectsInvalidCoefficients();
    testNormalImpulseEqualMassHeadOnAndMomentum();
    testNormalImpulseInelasticAndStaticBody();
    testNormalImpulseSkipsSeparatingAndBothStatic();
    testPositionalCorrectionIsMassWeighted();
    testPositionalCorrectionSlopAndStaticCases();
    testCollisionResponseRejectsInvalidInputs();
    testSweptSphereDetectsCapsuleCylinderCrossing();
    testSweptSphereCapsuleCylinderHandlesExtremeFiniteGeometry();
    testSweptSphereDetectsCapsuleEndCap();
    testSweptSphereCapsuleInitialOverlapAndMiss();
    testSweptSphereDetectsFastCrossing();
    testSweptSphereAgainstSphereHandlesExtremeFiniteGeometry();
    testSweptSphereInitialOverlapAndStationaryCases();
    testSweptSphereMissAndTangency();
    testSweptSphereRejectsInvalidInputs();
    testSweptSphereDetectsPlaneCrossing();
    testSweptSpherePlaneInitialOverlapAndMiss();
    testSweptSpherePlaneReportsDeepInitialPenetration();
    testSweptSpherePlaneSupportsArbitraryOrientation();
    testSweptSpherePlaneRejectsInvalidInputs();
    testAcceleratedSpherePlaneNormalizesExtremeFiniteQuadraticCoefficients();
    testAcceleratedSpherePlanePreservesExtremeCoefficientRatios();
    testAcceleratedSpherePlaneFindsGravityImpact();
    testAcceleratedSpherePlaneChoosesFirstOfTwoRoots();
    testAcceleratedSpherePlaneDetectsTangentialDoubleRoot();
    testAcceleratedSpherePlaneZeroAccelerationMatchesLinearSweep();
    testAcceleratedSpherePlaneHandlesNearLinearQuadratic();
    testAcceleratedSpherePlaneAcceptsImpactAtIntervalBoundary();
    testAcceleratedSpherePlaneZeroDurationOnlyReportsInitialContact();
    testAcceleratedSpherePlaneHandlesMissOverlapAndInvalidInputs();
    testAcceleratedSphereCapsuleFindsCurvedCylinderImpact();
    testAcceleratedSphereCapsuleDetectsTangencyAndEndpointCap();
    testAcceleratedSphereCapsuleMatchesLinearAndTranslatingCases();
    testAcceleratedSphereCapsuleDegenerateAndInvalidCases();
    testAcceleratedSphereCapsuleInitialTouchAndLaterRecontact();
    testAcceleratedSphereCapsuleSmallAccelerationAndLargeCoordinates();
    testAcceleratedSphereCapsuleProjectsVeryLongSegmentsWithoutSquaredOverflow();
    testAcceleratedSphereCapsuleRejectsNonFiniteAndOverflowInputs();
    testAcceleratedSphereCapsuleReusableWorkspaceMatchesConvenienceOverload();
    testAcceleratedSphereCapsuleWorkspaceMatchesAcrossChangingGeometry();
    testMutualCollisionFiltering();
    testSphereSphereExtremeGeometryAndOverflow();
    testSphereSphereOverlapGeometry();
    testSphereSphereTouchingAndSeparation();
    testCoincidentSphereCentersUseDeterministicNormal();
    testSphereCapsuleUsesClosestSegmentPoint();
    testSphereCapsuleClampsToSegmentEndpoint();
    testSphereCapsuleProjectionHandlesLargeAndTinySegments();
    testSphereCapsuleRejectsUnrepresentableRelativeGeometry();
    testDegenerateCapsuleActsAsSphere();
    testInvalidGeometryIsRejected();

    if (failures != 0) {
        std::cerr << failures << " test assertion(s) failed\n";
        return 1;
    }
    std::cout << "Collision: all tests passed\n";
    return 0;
}