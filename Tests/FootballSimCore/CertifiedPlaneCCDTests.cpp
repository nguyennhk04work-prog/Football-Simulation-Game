#include "FootballSimCore/Collision.h"

#include <cmath>
#include <iostream>
#include <limits>
#include <string_view>

using namespace footballsim;

namespace {
int failures = 0;

void expect(bool condition, std::string_view message) {
    if (!condition) {
        ++failures;
        std::cerr << "FAIL: " << message << '\n';
    }
}

void testAcceleratedPlaneImpactReturnsCertifiedBracket() {
    const auto result = queryCertifiedAcceleratedSphereAgainstPlane(
        {0.0, 0.0, 2.0}, {}, {0.0, 0.0, -8.0},
        1.0, 0.5, {{0.0, 0.0, 1.0}, 0.0});
    const double expected = std::sqrt(1.5 / 4.0);
    expect(result.status == CCDQueryStatus::Hit && result.hit.has_value(),
           "accelerated plane impact returns typed Hit");
    if (result.hit) {
        expect(result.hit->timeLowerFraction <= expected &&
               result.hit->timeUpperFraction >= expected,
               "certified time bracket contains the analytic plane impact");
        expect(result.hit->timeUpperFraction - result.hit->timeLowerFraction <= 1e-12,
               "plane impact bracket meets default tolerance");
        expect(std::abs(result.hit->contact.point.z) < 1e-8,
               "representative contact point lies on the plane");
        expect(result.hit->intervalPlaneContact.has_value(),
               "plane CCD returns interval contact geometry");
        if (result.hit->intervalPlaneContact) {
            const auto& geometry = *result.hit->intervalPlaneContact;
            expect(geometry.normal.x.contains(0.0L) &&
                   geometry.normal.y.contains(0.0L) &&
                   geometry.normal.z.contains(1.0L),
                   "interval plane normal encloses analytic unit normal");
            expect(geometry.planePoint.z.contains(0.0L),
                   "interval plane contact point encloses the plane surface");
            expect(geometry.planePoint.x.contains(0.0L) &&
                   geometry.planePoint.y.contains(0.0L),
                   "interval plane contact point encloses analytic impact projection");
        }
    }
}

void testSeparatingTrajectoryReturnsNoHit() {
    const auto result = queryCertifiedAcceleratedSphereAgainstPlane(
        {0.0, 0.0, 2.0}, {0.0, 0.0, 1.0}, {},
        1.0, 0.5, {{0.0, 0.0, 1.0}, 0.0});
    expect(result.status == CCDQueryStatus::NoHit && !result.hit,
           "separating plane trajectory is certified root-free");
}

void testInitialOverlapReturnsTimeZeroHit() {
    const auto result = queryCertifiedAcceleratedSphereAgainstPlane(
        {0.0, 0.0, 0.25}, {}, {},
        1.0, 0.5, {{0.0, 0.0, 1.0}, 0.0});
    expect(result.status == CCDQueryStatus::Hit && result.hit.has_value(),
           "definite initial plane overlap returns Hit");
    if (result.hit) {
        expect(result.hit->timeLowerFraction == 0.0 &&
               result.hit->timeUpperFraction == 0.0,
               "initial overlap reports zero-time bracket");
        expect(result.hit->contact.penetration > 0.0,
               "initial overlap reports positive conservative penetration");
        expect(result.hit->intervalPlaneContact.has_value(),
               "initial overlap returns interval plane contact geometry");
        if (result.hit->intervalPlaneContact) {
            const auto& geometry = *result.hit->intervalPlaneContact;
            expect(geometry.normal.z.contains(1.0L) &&
                   geometry.planePoint.z.contains(0.0L),
                   "initial-overlap interval geometry encloses plane normal and surface");
        }
    }
}

void testInitialOverlapContactPointLiesOnPlane() {
    const auto result = queryCertifiedAcceleratedSphereAgainstPlane(
        {0.0, 0.0, 0.25}, {}, {}, 1.0, 0.5,
        {{0.0, 0.0, 1.0}, 0.0});
    expect(result.status == CCDQueryStatus::Hit && result.hit.has_value(),
           "initial plane overlap returns a contact");
    if (result.hit) {
        expect(std::abs(result.hit->contact.point.z) < 1e-12,
               "initial-overlap contact point is projected onto the plane surface");
        expect(result.hit->contact.penetration > 0.0,
               "initial-overlap contact retains positive penetration");
    }
}

void testNearTangentMissReturnsCertifiedNoHit() {
    const auto result = queryCertifiedAcceleratedSphereAgainstPlane(
        {0.0, 0.0, 1.500001}, {0.0, 0.0, -4.0}, {0.0, 0.0, 8.0},
        1.0, 0.5, {{0.0, 0.0, 1.0}, 0.0});
    expect(result.status == CCDQueryStatus::NoHit && !result.hit,
           "near-tangent trajectory with positive minimum clearance is certified NoHit");
}

void testNearTangentSecantReturnsEarliestBracket() {
    const auto result = queryCertifiedAcceleratedSphereAgainstPlane(
        {0.0, 0.0, 1.499999}, {0.0, 0.0, -4.0}, {0.0, 0.0, 8.0},
        1.0, 0.5, {{0.0, 0.0, 1.0}, 0.0});
    const double expected = 0.5 - std::sqrt(1.0e-6 / 4.0);
    if constexpr (std::numeric_limits<long double>::digits >
                  std::numeric_limits<double>::digits) {
        expect(result.status == CCDQueryStatus::Hit && result.hit.has_value(),
               "extended precision certifies the near-tangent secant as Hit");
        if (result.hit) {
            expect(result.hit->timeLowerFraction <= expected &&
                   result.hit->timeUpperFraction >= expected,
                   "near-tangent secant bracket encloses the earlier analytic root");
        }
    } else {
        expect(result.status == CCDQueryStatus::Uncertain && !result.hit,
               "double-width long double fails closed when near-tangent root cannot be enclosed tightly");
    }
}

void testTangentialPlaneContactReturnsUncertain() {
    const auto result = queryCertifiedAcceleratedSphereAgainstPlane(
        {0.0, 0.0, 1.5}, {0.0, 0.0, -4.0}, {0.0, 0.0, 8.0},
        1.0, 0.5, {{0.0, 0.0, 1.0}, 0.0});
    expect(result.status == CCDQueryStatus::Uncertain && !result.hit,
           "tangent plane contact is not guessed as Hit or NoHit");
}

void testInitialTouchAndInvalidPlaneFailClosed() {
    const auto touching = queryCertifiedAcceleratedSphereAgainstPlane(
        {0.0, 0.0, 0.5}, {}, {},
        1.0, 0.5, {{0.0, 0.0, 1.0}, 0.0});
    expect(touching.status == CCDQueryStatus::Uncertain,
           "initial touching without a certified contact-state policy is Uncertain");

    const auto invalid = queryCertifiedAcceleratedSphereAgainstPlane(
        {0.0, 0.0, 2.0}, {}, {},
        1.0, 0.5, {{0.0, 0.0, 2.0}, 0.0});
    expect(invalid.status == CCDQueryStatus::InvalidInput,
           "non-unit plane normal returns InvalidInput");
}

void testAcceptedNearUnitNormalUsesTrueSphereClearance() {
    // This normal is inside the documented 1e-6 acceptance tolerance, but
    // its length is greater than one. The sphere center is penetrating the
    // actual plane by 1e-7; omitting the |normal| factor falsely reports NoHit.
    const auto result = queryCertifiedAcceleratedSphereAgainstPlane(
        {0.0, 0.0, 0.4999999}, {}, {}, 1.0, 0.5,
        {{0.0, 0.0, 1.0000005}, 0.0});
    expect(result.status == CCDQueryStatus::Hit && result.hit.has_value(),
           "accepted near-unit normal preserves true initial sphere penetration");
    if (result.hit) {
        expect(result.hit->contact.penetration > 0.0,
               "near-unit normal reports positive physical penetration");
        expect(std::abs(result.hit->contact.normal.length() - 1.0) < 1e-12,
               "near-unit input returns a unit contact normal");
        expect(std::abs(result.hit->contact.point.z) < 1e-12,
               "near-unit input projects contact onto the actual plane");
    }
}

void testZeroDurationSeparatedSphereReturnsNoHit() {
    const auto result = queryCertifiedAcceleratedSphereAgainstPlane(
        {0.0, 0.0, 2.0}, {}, {},
        0.0, 0.5, {{0.0, 0.0, 1.0}, 0.0});
    expect(result.status == CCDQueryStatus::NoHit,
           "zero-duration separated query returns NoHit");
}

}  // namespace

int main() {
    testAcceleratedPlaneImpactReturnsCertifiedBracket();
    testSeparatingTrajectoryReturnsNoHit();
    testInitialOverlapReturnsTimeZeroHit();
    testInitialOverlapContactPointLiesOnPlane();
    testNearTangentMissReturnsCertifiedNoHit();
    testNearTangentSecantReturnsEarliestBracket();
    testTangentialPlaneContactReturnsUncertain();
    testInitialTouchAndInvalidPlaneFailClosed();
    testAcceptedNearUnitNormalUsesTrueSphereClearance();
    testZeroDurationSeparatedSphereReturnsNoHit();
    if (failures != 0) {
        std::cerr << failures << " certified plane CCD test(s) failed\n";
        return 1;
    }
    std::cout << "All certified plane CCD tests passed\n";
    return 0;
}
