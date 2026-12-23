#include "FootballSimCore/Collision.h"
#include "FootballSimCore/CollisionResponse.h"

#include <cmath>
#include <exception>
#include <iostream>
#include <initializer_list>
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

void testFrictionImpulseIsScaleInvariantBelowFormerAbsoluteCutoff() {
    for (const double speed : {1e-13, 1e-100, 1e-200, 1e-320}) {
        const auto result = resolveFrictionImpulse(
            {{speed, 0.0, 0.0}, 1.0},
            {{0.0, 0.0, 0.0}, 1.0},
            {{0.0, 1.0, 0.0}, {}, 0.0},
            1.0, 1.0
        );
        expect(result.applied,
               "non-zero tangential speed receives friction below former absolute cutoff");
        expect(result.impulseMagnitude > 0.0,
               "tiny but representable tangential speed produces positive friction impulse");
        expect(result.firstVelocity.x < speed,
               "tiny tangential speed is reduced by friction");
        expect(result.secondVelocity.x > 0.0,
               "tiny tangential momentum is transferred to the second body");
    }
}

void testCollisionResponseRejectsDerivedOverflow() {
    const double maximum = std::numeric_limits<double>::max();
    expectThrows([&] {
        (void)resolveFrictionImpulse(
            {{maximum, 0.0, 0.0}, 1.0},
            {{-maximum, 0.0, 0.0}, 1.0},
            {{0.0, 1.0, 0.0}, {}, 0.0},
            1.0, 1.0
        );
    }, "friction rejects overflow while deriving relative tangential velocity");

    expectThrows([&] {
        (void)resolveFrictionImpulse(
            {{maximum, maximum, 0.0}, 1.0},
            {{0.0, 0.0, 0.0}, 1.0},
            {{0.0, 0.0, 1.0}, {}, 0.0},
            1.0, 1.0
        );
    }, "friction rejects overflow when finite tangent components have an unrepresentable norm");

    expectThrows([&] {
        (void)resolveNormalImpulse(
            {{1.0, 0.0, 0.0}, maximum},
            {{0.0, 0.0, 0.0}, maximum},
            {{-1.0, 0.0, 0.0}, {}, 0.0},
            0.5
        );
    }, "normal response rejects overflow in inverse-mass sum");

    expectThrows([&] {
        (void)resolveNormalImpulse(
            {{maximum, 0.0, 0.0}, 1.0},
            {{-maximum, 0.0, 0.0}, 1.0},
            {{-1.0, 0.0, 0.0}, {}, 0.0},
            0.5
        );
    }, "normal response rejects overflow while deriving relative velocity");

    expectThrows([&] {
        (void)resolveFrictionImpulse(
            {{1.0, 0.0, 0.0}, maximum},
            {{0.0, 0.0, 0.0}, maximum},
            {{0.0, 1.0, 0.0}, {}, 0.0},
            1.0, 1.0
        );
    }, "friction response rejects overflow in inverse-mass sum");

    expectThrows([&] {
        (void)computePositionalCorrection(
            maximum, maximum, {{1.0, 0.0, 0.0}, {}, 1.0}, 0.0, 0.8
        );
    }, "positional correction rejects overflow in inverse-mass sum");
}

void testPositionalCorrectionAvoidsIntermediateOverflowForTinyInverseMass() {
    const auto result = computePositionalCorrection(
        1e-320, 0.0, {{1.0, 0.0, 0.0}, {}, 1e100}, 0.0, 0.8
    );
    expect(result.applied,
           "positional correction remains applicable for a tiny finite inverse mass");
    expectNear(result.correctedPenetration / 1e100, 0.8,
               "tiny inverse mass preserves the requested corrected penetration");
    expectNear(result.firstOffset.x / 1e100, 0.8,
               "single dynamic body receives the full finite correction");
    expectNear(result.secondOffset.x, 0.0,
               "static body receives no positional correction");
}

void testFrictionImpulseRejectsInvalidCoefficients() {
    expectThrows([] {
        (void)resolveFrictionImpulse(
            {{}, 1.0}, {{}, 1.0}, {{0.0, 1.0, 0.0}, {}, 0.0}, 1.0, -0.1
        );
    }, "negative friction coefficient is rejected");
}

void testNormalImpulseDotProductAvoidsIntermediateOverflow() {
    const double maximum = std::numeric_limits<double>::max();
    const double component = 1.0 / std::sqrt(3.0);
    const auto result = resolveNormalImpulse(
        {{-maximum, -maximum, -0.5 * maximum}, 1.0},
        {{0.0, 0.0, 0.0}, 1.0},
        {{component, component, -component}, {}, 0.0},
        0.0
    );
    expect(result.applied,
           "finite normal dot product is not rejected due to intermediate sum overflow");
    expect(std::isfinite(result.impulseMagnitude),
           "scaled normal dot product produces a finite impulse");
    expectNear(result.impulseMagnitude / (component * maximum), 0.75,
               "scaled normal dot product preserves the finite mathematical result");
    expect(result.firstVelocity.isFinite() && result.secondVelocity.isFinite(),
           "finite dot-product regression keeps both updated velocities representable");
}

void testNormalImpulseDoesNotReportRoundedAwayVelocityChanges() {
    const double base = 1e308;
    const double lower = std::nextafter(base, -std::numeric_limits<double>::infinity());
    const double component = 1.0 / std::sqrt(6.0);
    const auto result = resolveNormalImpulse(
        {{lower, base, base}, 1.0},
        {{0.0, 0.0, 0.0}, 0.0},
        {{component, component, -2.0 * component}, {}, 0.0},
        0.0
    );
    expect(result.impulseMagnitude > 0.0,
           "mathematical normal impulse remains positive in the rounding-limit case");
    expect(result.firstVelocity.x == lower &&
           result.firstVelocity.y == base &&
           result.firstVelocity.z == base,
           "sub-ULP normal response leaves the representable velocity unchanged");
    expect(!result.applied,
           "normal response is not reported as applied when every velocity delta rounds to zero");
}

void testFrictionImpulseDoesNotReportRoundedAwayVelocityChanges() {
    const double base = 1e308;
    const double smallest = std::numeric_limits<double>::denorm_min();
    const auto result = resolveFrictionImpulse(
        {{base, 0.0, 0.0}, 1.0},
        {{0.0, 0.0, 0.0}, 0.0},
        {{0.0, 1.0, 0.0}, {}, 0.0},
        smallest, 1.0
    );
    expect(result.impulseMagnitude == smallest,
           "friction impulse remains positive at the subnormal Coulomb limit");
    expect(result.firstVelocity.x == base && result.secondVelocity.x == 0.0,
           "sub-ULP friction response leaves both velocities unchanged");
    expect(!result.applied,
           "friction response is not reported as applied when every velocity delta rounds to zero");
}

void testNormalImpulsePreservesTinyDirectionComponentAfterMassScaling() {
    const double tinyDirection = 1e-300;
    const auto result = resolveNormalImpulse(
        {{0.0, -1e8, 0.0}, 1e-300},
        {{0.0, 0.0, 0.0}, 0.0},
        {{tinyDirection, 1.0, 0.0}, {}, 0.0},
        0.0
    );
    expect(result.applied,
           "normal response applies when a tiny directional component remains representable");
    expect(result.firstVelocity.x > 0.0,
           "inverse mass and impulse are combined before the tiny normal component is scaled");
    expectNear(result.firstVelocity.x / 1e-292, 1.0,
               "tiny normal velocity component is preserved at its expected magnitude");
    expectNear(result.firstVelocity.y, 0.0,
               "dominant normal component is resolved without changing the expected outcome");
}

void testNormalImpulseAvoidsIntermediateOverflowInVelocityUpdate() {
    const double magnitude = 1e308;
    const auto result = resolveNormalImpulse(
        {{-magnitude, 0.0, 0.0}, magnitude},
        {{0.0, 0.0, 0.0}, 0.0},
        {{1.0, 0.0, 0.0}, {}, 0.0},
        1.0
    );
    expect(result.applied,
           "normal response applies a representable final velocity after an oversized intermediate delta");
    expectNear(result.impulseMagnitude, 2.0,
               "extreme inverse mass produces the expected finite impulse magnitude");
    expect(std::isfinite(result.firstVelocity.x),
           "fused normal velocity update avoids intermediate overflow");
    expectNear(result.firstVelocity.x / magnitude, 1.0,
               "fused normal velocity update preserves the finite final velocity");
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

void testNormalImpulseAvoidsIntermediateNumeratorOverflow() {
    const auto result = resolveNormalImpulse(
        {{-5.0e307, 0.0, 0.0}, 2.0},
        {{5.0e307, 0.0, 0.0}, 2.0},
        {{1.0, 0.0, 0.0}, {}, 0.0},
        1.0
    );
    expect(result.applied,
           "representable normal impulse is not rejected due to numerator intermediate overflow");
    expect(std::isfinite(result.impulseMagnitude),
           "reordered normal impulse calculation remains finite");
    expectNear(result.impulseMagnitude / 5.0e307, 1.0,
               "normal impulse retains the mathematically expected magnitude");
    expect(std::isfinite(result.firstVelocity.x) && std::isfinite(result.secondVelocity.x),
           "large but representable collision response keeps both velocities finite");
    expectNear(result.firstVelocity.x / 5.0e307, 1.0,
               "large collision response produces expected first-body velocity");
    expectNear(result.secondVelocity.x / -5.0e307, 1.0,
               "large collision response produces expected second-body velocity");
}

void testNormalImpulsePreservesSubnormalAfterMassScaling() {
    const double smallest = std::numeric_limits<double>::denorm_min();
    const auto result = resolveNormalImpulse(
        {{-smallest, 0.0, 0.0}, 1.0},
        {{0.0, 0.0, 0.0}, 2.0},
        {{1.0, 0.0, 0.0}, {}, 0.0},
        1.0
    );
    expect(result.applied,
           "normal impulse remains representable when scaling before division");
    expect(result.impulseMagnitude == smallest,
           "subnormal normal impulse is rounded only after the complete product quotient");
}

void testNormalImpulseUnderflowIsReportedAsNoOp() {
    const double smallest = std::numeric_limits<double>::denorm_min();
    const auto result = resolveNormalImpulse(
        {{smallest, 0.0, 0.0}, 1.0},
        {{0.0, 0.0, 0.0}, 1.0},
        {{-1.0, 0.0, 0.0}, {}, 0.0},
        0.0
    );
    expect(!result.applied,
           "normal impulse that underflows to zero is not reported as applied");
    expect(result.impulseMagnitude == 0.0,
           "unrepresentable normal impulse is reported as zero");
    expect(result.firstVelocity.x == smallest && result.secondVelocity.x == 0.0,
           "underflow no-op preserves both input velocities exactly");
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

void testAcceptedApproximateContactNormalIsNormalizedBeforeResponse() {
    const auto normalImpulse = resolveNormalImpulse(
        {{2.0, 0.0, 0.0}, 1.0},
        {{0.0, 0.0, 0.0}, 1.0},
        {{-1.0000005, 0.0, 0.0}, {}, 0.0},
        1.0
    );
    expect(normalImpulse.applied, "accepted near-unit normal still resolves impact");
    expectNear(normalImpulse.impulseMagnitude, 2.0,
               "normal impulse uses normalized contact normal");
    expectNear(normalImpulse.firstVelocity.x, 0.0,
               "normalization removes residual first-body normal velocity");
    expectNear(normalImpulse.secondVelocity.x, 2.0,
               "normalization preserves expected second-body velocity");

    const auto friction = resolveFrictionImpulse(
        {{1.0, 1.0, 0.0}, 1.0},
        {{0.0, 0.0, 0.0}, 1.0},
        {{0.0, 1.0000005, 0.0}, {}, 0.0},
        1.0, 0.5
    );
    expectNear(friction.firstVelocity.y, 1.0,
               "friction projection uses normalized contact normal");

    const auto correction = computePositionalCorrection(
        1.0, 1.0, {{1.0000005, 0.0, 0.0}, {}, 1.0}, 0.0, 0.5
    );
    expectNear(correction.firstOffset.x, 0.25,
               "positional correction uses normalized contact normal");
    expectNear(correction.secondOffset.x, -0.25,
               "opposite positional correction uses normalized contact normal");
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
}

void testAcceleratedSphereCapsuleRejectsNonFiniteAndOverflowInputs() {
    const CapsuleCollider capsule{{0.0,-2.0,0.0},{0.0,2.0,0.0},0.5};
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
    testFrictionImpulseIsScaleInvariantBelowFormerAbsoluteCutoff();
    testCollisionResponseRejectsDerivedOverflow();
    testPositionalCorrectionAvoidsIntermediateOverflowForTinyInverseMass();
    testNormalImpulseAvoidsIntermediateNumeratorOverflow();
    testNormalImpulsePreservesSubnormalAfterMassScaling();
    testNormalImpulseUnderflowIsReportedAsNoOp();
    testNormalImpulseDotProductAvoidsIntermediateOverflow();
    testNormalImpulseDoesNotReportRoundedAwayVelocityChanges();
    testFrictionImpulseDoesNotReportRoundedAwayVelocityChanges();
    testNormalImpulseAvoidsIntermediateOverflowInVelocityUpdate();
    testNormalImpulsePreservesTinyDirectionComponentAfterMassScaling();
    testNormalImpulseEqualMassHeadOnAndMomentum();
    testNormalImpulseInelasticAndStaticBody();
    testNormalImpulseSkipsSeparatingAndBothStatic();
    testPositionalCorrectionIsMassWeighted();
    testPositionalCorrectionSlopAndStaticCases();
    testCollisionResponseRejectsInvalidInputs();
    testAcceptedApproximateContactNormalIsNormalizedBeforeResponse();
    testSweptSphereDetectsCapsuleCylinderCrossing();
    testSweptSphereDetectsCapsuleEndCap();
    testSweptSphereCapsuleInitialOverlapAndMiss();
    testSweptSphereDetectsFastCrossing();
    testSweptSphereInitialOverlapAndStationaryCases();
    testSweptSphereMissAndTangency();
    testSweptSphereRejectsInvalidInputs();
    testSweptSphereDetectsPlaneCrossing();
    testSweptSpherePlaneInitialOverlapAndMiss();
    testSweptSpherePlaneReportsDeepInitialPenetration();
    testSweptSpherePlaneSupportsArbitraryOrientation();
    testSweptSpherePlaneRejectsInvalidInputs();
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
    testAcceleratedSphereCapsuleRejectsNonFiniteAndOverflowInputs();
    testMutualCollisionFiltering();
    testSphereSphereOverlapGeometry();
    testSphereSphereTouchingAndSeparation();
    testCoincidentSphereCentersUseDeterministicNormal();
    testSphereCapsuleUsesClosestSegmentPoint();
    testSphereCapsuleClampsToSegmentEndpoint();
    testDegenerateCapsuleActsAsSphere();
    testInvalidGeometryIsRejected();

    if (failures != 0) {
        std::cerr << failures << " test assertion(s) failed\n";
        return 1;
    }
    std::cout << "Collision: all tests passed\n";
    return 0;
}
