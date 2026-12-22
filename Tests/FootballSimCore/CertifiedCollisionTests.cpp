#include "FootballSimCore/CertifiedCollision.h"

#include <cmath>
#include <iostream>
#include <limits>

using footballsim::CcdQueryStatus;
using footballsim::CapsuleCollider;
using footballsim::PlaneCollider;
using footballsim::Vec3;

namespace {
int failures = 0;

void expect(bool condition, const char* message) {
    if (!condition) {
        ++failures;
        std::cerr << "FAIL: " << message << '\n';
    }
}

void testCertifiedPlaneFindsAcceleratedImpact() {
    const auto result = footballsim::sweepAcceleratedSphereAgainstPlaneCertified(
        {0.0, 0.0, 2.0}, {0.0, 0.0, -1.0}, {0.0, 0.0, -2.0},
        2.0, 0.5, {{0.0, 0.0, 1.0}, 0.0}, 1e-8);
    expect(result.status == CcdQueryStatus::Hit && result.hit.has_value(),
           "certified plane query finds accelerated impact");
    if (result.hit) {
        expect(result.hit->timeFraction.contains(result.hit->representativeTimeFraction) &&
                   result.hit->timeFraction.upper() - result.hit->timeFraction.lower() <= 1e-8,
               "certified plane hit exposes a bounded normalized TOI");
    }
}

void testCertifiedPlaneProvesMiss() {
    const auto result = footballsim::sweepAcceleratedSphereAgainstPlaneCertified(
        {0.0, 0.0, 2.0}, {0.0, 0.0, 1.0}, {},
        2.0, 0.5, {{0.0, 0.0, 1.0}, 0.0});
    expect(result.status == CcdQueryStatus::NoHit && !result.hit,
           "certified plane query proves a separated miss");
}

void testCertifiedPlaneTangencyIsUncertain() {
    const auto result = footballsim::sweepAcceleratedSphereAgainstPlaneCertified(
        {0.0, 0.0, 1.5}, {0.0, 0.0, -4.0}, {0.0, 0.0, 8.0},
        1.0, 0.5, {{0.0, 0.0, 1.0}, 0.0}, 1e-8);
    expect(result.status == CcdQueryStatus::Uncertain && !result.hit,
           "certified plane tangency is not mislabeled as a miss or definite hit");
}

void testCertifiedPlaneInitialTouchIsUncertain() {
    const auto result = footballsim::sweepAcceleratedSphereAgainstPlaneCertified(
        {0.0, 0.0, 0.5}, {}, {}, 1.0, 0.5,
        {{0.0, 0.0, 1.0}, 0.0});
    expect(result.status == CcdQueryStatus::Uncertain,
           "ambiguous initial plane touch fails closed");
}

void testCertifiedPlaneRejectsInvalidInput() {
    const auto result = footballsim::sweepAcceleratedSphereAgainstPlaneCertified(
        {NAN, 0.0, 1.0}, {}, {}, 1.0, 0.5,
        {{0.0, 0.0, 1.0}, 0.0});
    expect(result.status == CcdQueryStatus::InvalidInput,
           "certified plane query distinguishes invalid input");
}

void testCertifiedCapsuleFindsMovingBallImpact() {
    const auto result = footballsim::sweepAcceleratedSphereAgainstTranslatingCapsuleCertified(
        {-2.2, 0.0, 0.0}, {4.0, 0.0, 0.0}, {}, 1.0, 0.5,
        {{0.0, -2.0, 0.0}, {0.0, 2.0, 0.0}, 0.5}, {}, 1e-8);
    expect(result.status == CcdQueryStatus::Hit && result.hit.has_value(),
           "certified capsule query finds sphere-cylinder impact");
    if (result.hit) {
        expect(result.hit->timeFraction.contains(0.3) &&
                   result.hit->timeFraction.upper() - result.hit->timeFraction.lower() <= 1e-8,
               "certified capsule TOI bracket encloses first impact");
    }
}

void testCertifiedCapsuleProvesMissAndSupportsMovingTarget() {
    const auto miss = footballsim::sweepAcceleratedSphereAgainstTranslatingCapsuleCertified(
        {-2.0, 4.0, 0.0}, {}, {}, 1.0, 0.5,
        {{0.0, -2.0, 0.0}, {0.0, 2.0, 0.0}, 0.5}, {});
    expect(miss.status == CcdQueryStatus::NoHit,
           "certified capsule query proves separated miss");

    const auto moving = footballsim::sweepAcceleratedSphereAgainstTranslatingCapsuleCertified(
        {-2.0, 0.0, 0.0}, {}, {}, 1.0, 0.5,
        {{0.0, -2.0, 0.0}, {0.0, 2.0, 0.0}, 0.5},
        {-2.2, 0.0, 0.0}, 1e-8);
    expect(moving.status == CcdQueryStatus::Hit && moving.hit.has_value(),
           "certified capsule query handles linearly translating target");
}

void testCertifiedCapsuleTangencyAndInvalidInput() {
    const auto tangent = footballsim::sweepAcceleratedSphereAgainstTranslatingCapsuleCertified(
        {-2.0, 3.0, 0.0}, {4.0, 0.0, 0.0}, {}, 1.0, 0.5,
        {{0.0, -2.0, 0.0}, {0.0, 2.0, 0.0}, 0.5}, {}, 1e-8);
    expect(tangent.status == CcdQueryStatus::Uncertain,
           "certified capsule tangency returns uncertainty");

    const auto invalid = footballsim::sweepAcceleratedSphereAgainstTranslatingCapsuleCertified(
        {-2.0, 0.0, 0.0}, {}, {}, 1.0, -0.5,
        {{0.0, -2.0, 0.0}, {0.0, 2.0, 0.0}, 0.5}, {});
    expect(invalid.status == CcdQueryStatus::InvalidInput,
           "certified capsule query distinguishes invalid radius");
}

void testCertifiedPlaneInitialOverlapReturnsZeroTimeHit() {
    const auto result = footballsim::sweepAcceleratedSphereAgainstPlaneCertified(
        {0.0, 0.0, 0.25}, {}, {}, 1.0, 0.5,
        {{0.0, 0.0, 1.0}, 0.0});
    expect(result.status == CcdQueryStatus::Hit && result.hit.has_value() &&
               result.hit->timeFraction.lower() == 0.0 &&
               result.hit->timeFraction.upper() == 0.0,
           "definite initial plane penetration returns a zero-time hit");
}

void testCertifiedCapsuleInitialOverlapAndTouch() {
    const CapsuleCollider capsule{{0.0, -2.0, 0.0}, {0.0, 2.0, 0.0}, 0.5};
    const auto overlap = footballsim::sweepAcceleratedSphereAgainstTranslatingCapsuleCertified(
        {-0.25, 0.0, 0.0}, {}, {}, 1.0, 0.5, capsule, {});
    expect(overlap.status == CcdQueryStatus::Hit && overlap.hit.has_value() &&
               overlap.hit->timeFraction.upper() == 0.0,
           "definite initial capsule penetration returns a zero-time hit");

    const auto touch = footballsim::sweepAcceleratedSphereAgainstTranslatingCapsuleCertified(
        {-1.0, 0.0, 0.0}, {}, {}, 1.0, 0.5, capsule, {});
    expect(touch.status == CcdQueryStatus::Uncertain,
           "ambiguous initial capsule touch fails closed");
}

void testCertifiedCapsuleHandlesDegenerateSegment() {
    const auto result = footballsim::sweepAcceleratedSphereAgainstTranslatingCapsuleCertified(
        {-2.2, 0.0, 0.0}, {4.0, 0.0, 0.0}, {}, 1.0, 0.5,
        {{0.0, 0.0, 0.0}, {0.0, 0.0, 0.0}, 0.5}, {}, 1e-8);
    expect(result.status == CcdQueryStatus::Hit && result.hit.has_value(),
           "certified capsule query supports a degenerate segment as a sphere");
}

void testCertifiedQueriesReturnUncertainOnArithmeticOverflow() {
    const auto result = footballsim::sweepAcceleratedSphereAgainstPlaneCertified(
        {1e308, 0.0, 0.0}, {1e308, 0.0, 0.0}, {1e308, 0.0, 0.0},
        1e308, 0.5, {{1.0, 0.0, 0.0}, 0.0});
    expect(result.status == CcdQueryStatus::Uncertain,
           "arithmetic overflow is uncertainty rather than a false no-hit");
}


void testCertifiedAcceleratedCapsuleUsesRelativeAcceleration() {
    const CapsuleCollider capsule{{0.0, -2.0, 0.0}, {0.0, 2.0, 0.0}, 0.5};
    const auto acceleratedTarget =
        footballsim::sweepAcceleratedSphereAgainstAcceleratedCapsuleCertified(
            {-2.0, 0.0, 0.0}, {}, {}, 1.0, 0.5, capsule, {}, {-4.0, 0.0, 0.0}, 1e-8);
    expect(acceleratedTarget.status == CcdQueryStatus::Hit &&
               acceleratedTarget.hit.has_value(),
           "accelerated target CCD finds impact caused by target acceleration");
    if (acceleratedTarget.hit) {
        expect(acceleratedTarget.hit->timeFraction.contains(std::sqrt(0.5)) &&
                   acceleratedTarget.hit->timeFraction.upper() -
                       acceleratedTarget.hit->timeFraction.lower() <= 1e-8,
               "accelerated target TOI bracket encloses analytic root");
    }

    const auto sharedAcceleration =
        footballsim::sweepAcceleratedSphereAgainstAcceleratedCapsuleCertified(
            {-2.0, 0.0, 0.0}, {}, {3.0, 0.0, 0.0}, 1.0, 0.5, capsule,
            {}, {3.0, 0.0, 0.0}, 1e-8);
    expect(sharedAcceleration.status == CcdQueryStatus::NoHit,
           "equal ball and capsule acceleration cancels in relative frame");

    const auto relativeVelocity =
        footballsim::sweepAcceleratedSphereAgainstAcceleratedCapsuleCertified(
            {-2.0, 0.0, 0.0}, {}, {}, 1.0, 0.5, capsule,
            {-2.2, 0.0, 0.0}, {}, 1e-8);
    expect(relativeVelocity.status == CcdQueryStatus::Hit &&
               relativeVelocity.hit.has_value(),
           "accelerated-target query retains linear relative-motion behavior");

    const auto touchingImpact =
        footballsim::sweepAcceleratedSphereAgainstAcceleratedCapsuleCertified(
            {-1.0, 0.0, 0.0}, {1.0, 0.0, 0.0}, {}, 1.0, 0.5,
            capsule, {}, {}, 1e-8);
    expect(touchingImpact.status == CcdQueryStatus::Hit &&
               touchingImpact.hit.has_value() &&
               touchingImpact.hit->timeFraction.lower() == 0.0 &&
               touchingImpact.hit->timeFraction.upper() == 0.0,
           "initial touching with inward normal velocity is an impact at time zero");

    const auto separatingTouch =
        footballsim::sweepAcceleratedSphereAgainstAcceleratedCapsuleCertified(
            {-1.0, 0.0, 0.0}, {-1.0, 0.0, 0.0}, {-1.0, 0.0, 0.0},
            1.0, 0.5, capsule, {}, {}, 1e-8);
    expect(separatingTouch.status == CcdQueryStatus::NoHit,
           "initial touching with outward normal velocity and acceleration certifies separation");

    const auto possibleReimpact =
        footballsim::sweepAcceleratedSphereAgainstAcceleratedCapsuleCertified(
            {-1.0, 0.0, 0.0}, {-1.0, 0.0, 0.0}, {4.0, 0.0, 0.0},
            1.0, 0.5, capsule, {}, {}, 1e-8);
    expect(possibleReimpact.status == CcdQueryStatus::Uncertain,
           "outward touch with inward acceleration fails closed when later reimpact is possible");
}

}  // namespace

int main() {
    testCertifiedPlaneFindsAcceleratedImpact();
    testCertifiedPlaneProvesMiss();
    testCertifiedPlaneTangencyIsUncertain();
    testCertifiedPlaneInitialTouchIsUncertain();
    testCertifiedPlaneRejectsInvalidInput();
    testCertifiedCapsuleFindsMovingBallImpact();
    testCertifiedCapsuleProvesMissAndSupportsMovingTarget();
    testCertifiedCapsuleTangencyAndInvalidInput();
    testCertifiedPlaneInitialOverlapReturnsZeroTimeHit();
    testCertifiedCapsuleInitialOverlapAndTouch();
    testCertifiedCapsuleHandlesDegenerateSegment();
    testCertifiedAcceleratedCapsuleUsesRelativeAcceleration();
    testCertifiedQueriesReturnUncertainOnArithmeticOverflow();
    if (failures != 0) {
        std::cerr << failures << " certified CCD assertion(s) failed\n";
        return 1;
    }
    std::cout << "Certified CCD: all tests passed\n";
    return 0;
}
