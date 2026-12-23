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


void testAcceleratedCapsuleToiIsInvariantToQueryWindowPartition() {
    const CapsuleCollider capsule{{0.0, -2.0, 0.0}, {0.0, 2.0, 0.0}, 0.5};
    const Vec3 start{-2.0, 0.0, 0.0};
    const Vec3 velocity{};
    const Vec3 acceleration{4.0, 0.0, 0.0};
    constexpr double fullDuration = 1.0;
    constexpr double splitDuration = 0.3;
    constexpr double expectedAbsoluteTime = 0.7071067811865475244;

    const auto full = footballsim::sweepAcceleratedSphereAgainstAcceleratedCapsuleCertified(
        start, velocity, acceleration, fullDuration, 0.5, capsule, {}, {}, 1e-9);
    expect(full.status == CcdQueryStatus::Hit && full.hit.has_value(),
           "full-window accelerated capsule query finds the impact");

    const auto first = footballsim::sweepAcceleratedSphereAgainstAcceleratedCapsuleCertified(
        start, velocity, acceleration, splitDuration, 0.5, capsule, {}, {}, 1e-9);
    expect(first.status == CcdQueryStatus::NoHit,
           "first partition proves the accelerated bodies remain separated");

    const Vec3 splitStart{
        start.x + velocity.x * splitDuration +
            0.5 * acceleration.x * splitDuration * splitDuration,
        start.y + velocity.y * splitDuration +
            0.5 * acceleration.y * splitDuration * splitDuration,
        start.z + velocity.z * splitDuration +
            0.5 * acceleration.z * splitDuration * splitDuration};
    const Vec3 splitVelocity{
        velocity.x + acceleration.x * splitDuration,
        velocity.y + acceleration.y * splitDuration,
        velocity.z + acceleration.z * splitDuration};
    const auto second = footballsim::sweepAcceleratedSphereAgainstAcceleratedCapsuleCertified(
        splitStart, splitVelocity, acceleration, fullDuration - splitDuration,
        0.5, capsule, {}, {}, 1e-9);
    expect(second.status == CcdQueryStatus::Hit && second.hit.has_value(),
           "second partition finds the same accelerated impact");
    if (full.hit && second.hit) {
        const double fullAbsolute = full.hit->representativeTimeFraction * fullDuration;
        const double splitAbsolute = splitDuration +
            second.hit->representativeTimeFraction * (fullDuration - splitDuration);
        expect(std::abs(fullAbsolute - expectedAbsoluteTime) <= 1e-7,
               "full-window TOI agrees with the analytic accelerated reference");
        expect(std::abs(splitAbsolute - expectedAbsoluteTime) <= 1e-7,
               "partitioned-window TOI agrees with the analytic accelerated reference");
        expect(std::abs(fullAbsolute - splitAbsolute) <= 1e-7,
               "accelerated CCD absolute TOI is invariant to query-window partition");
        const double fullLower = full.hit->timeFraction.lower() * fullDuration;
        const double fullUpper = full.hit->timeFraction.upper() * fullDuration;
        const double splitLower = splitDuration +
            second.hit->timeFraction.lower() * (fullDuration - splitDuration);
        const double splitUpper = splitDuration +
            second.hit->timeFraction.upper() * (fullDuration - splitDuration);
        expect(fullLower <= expectedAbsoluteTime && fullUpper >= expectedAbsoluteTime &&
                   splitLower <= expectedAbsoluteTime && splitUpper >= expectedAbsoluteTime,
               "both certified absolute-time brackets enclose the analytic impact time");
    }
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
    testAcceleratedCapsuleToiIsInvariantToQueryWindowPartition();
    testCertifiedQueriesReturnUncertainOnArithmeticOverflow();
    if (failures != 0) {
        std::cerr << failures << " certified CCD assertion(s) failed\n";
        return 1;
    }
    std::cout << "Certified CCD: all tests passed\n";
    return 0;
}
