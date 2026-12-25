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

void testCylinderBodyImpactReturnsBracket() {
    const CapsuleCollider capsule{{0.0, 0.0, -1.0}, {0.0, 0.0, 1.0}, 0.25};
    const auto result = queryCertifiedAcceleratedSphereAgainstTranslatingCapsule(
        {2.0, 0.0, 0.0}, {-3.7, 0.0, 0.0}, {}, 1.0, 0.25,
        capsule, {});
    constexpr double expected = 1.5 / 3.7;
    expect(result.status == CCDQueryStatus::Hit && result.hit.has_value(),
        "cylinder-body impact returns typed Hit");
    if (result.hit) {
        expect(result.hit->timeLowerFraction <= expected &&
               result.hit->timeUpperFraction >= expected,
            "body impact bracket encloses analytic time");
        expect(result.hit->timeUpperFraction - result.hit->timeLowerFraction <= 1e-12,
            "body impact bracket meets requested width");
        expect(std::abs(result.hit->contact.point.x - 0.25) < 1e-8,
            "body contact point lies on capsule surface");
        expect(result.hit->intervalContact.has_value(),
            "body impact publishes interval-enclosed contact geometry");
        if (result.hit->intervalContact) {
            const auto& geometry = *result.hit->intervalContact;
            expect(geometry.normal.x.lower <= 1.0L &&
                   geometry.normal.x.upper >= 1.0L,
                "body impact normal enclosure contains analytic normal");
            expect(geometry.capsuleSurfacePoint.x.lower <= 0.25L &&
                   geometry.capsuleSurfacePoint.x.upper >= 0.25L,
                "body impact surface-point enclosure contains analytic point");
        }
    }
}

void testEndCapImpactReturnsBracket() {
    const CapsuleCollider capsule{{0.0, 0.0, 0.0}, {0.0, 0.0, 1.0}, 0.25};
    // The center is beyond endpoint B, so the entire impact bracket is inside
    // the cap region rather than exactly on the cap/body feature boundary.
    const auto result = queryCertifiedAcceleratedSphereAgainstTranslatingCapsule(
        {2.0, 0.0, 1.3}, {-3.7, 0.0, 0.0}, {}, 1.0, 0.25,
        capsule, {});
    constexpr double expected = 1.6 / 3.7;
    expect(result.status == CCDQueryStatus::Hit && result.hit.has_value(),
        "interior end-cap impact returns typed Hit");
    if (result.hit) {
        expect(result.hit->timeLowerFraction <= expected &&
               result.hit->timeUpperFraction >= expected,
            "end-cap impact bracket encloses analytic time");
        expect(std::abs(result.hit->contact.point.x - 0.2) < 1e-8 &&
               std::abs(result.hit->contact.point.z - 1.15) < 1e-8,
            "end-cap contact geometry lies on the spherical cap");
        expect(result.hit->intervalContact.has_value(),
            "end-cap impact publishes interval-enclosed contact geometry");
        if (result.hit->intervalContact) {
            const auto& geometry = *result.hit->intervalContact;
            expect(geometry.normal.x.lower <= 0.8L &&
                   geometry.normal.x.upper >= 0.8L,
                "end-cap normal enclosure contains analytic x component");
            expect(geometry.normal.z.lower <= 0.6L &&
                   geometry.normal.z.upper >= 0.6L,
                "end-cap normal enclosure contains analytic z component");
            expect(geometry.capsuleSurfacePoint.x.lower <= 0.2L &&
                   geometry.capsuleSurfacePoint.x.upper >= 0.2L,
                "end-cap surface-point enclosure contains analytic point");
            expect(geometry.capsuleSurfacePoint.z.lower <= 1.15L &&
                   geometry.capsuleSurfacePoint.z.upper >= 1.15L,
                "end-cap surface-point enclosure contains analytic height");
        }
    }
}

void testCapsuleTranslationIsIncluded() {
    const CapsuleCollider capsule{{0.0, 0.0, -1.0}, {0.0, 0.0, 1.0}, 0.25};
    const auto result = queryCertifiedAcceleratedSphereAgainstTranslatingCapsule(
        {2.0, 0.0, 0.0}, {}, {}, 1.0, 0.25,
        capsule, {1.7, 0.0, 0.0});
    expect(result.status == CCDQueryStatus::Hit && result.hit.has_value(),
        "linearly translating capsule is evaluated in relative motion");
    if (result.hit) {
        expect(result.hit->timeLowerFraction <= (1.5 / 1.7) &&
               result.hit->timeUpperFraction >= (1.5 / 1.7),
            "translating capsule TOI bracket encloses expected time");
    }
}

void testSeparatedTrajectoryReturnsNoHit() {
    const CapsuleCollider capsule{{0.0, 0.0, -1.0}, {0.0, 0.0, 1.0}, 0.25};
    const auto result = queryCertifiedAcceleratedSphereAgainstTranslatingCapsule(
        {2.0, 0.0, 2.0}, {-4.0, 0.0, 0.0}, {}, 1.0, 0.25,
        capsule, {});
    expect(result.status == CCDQueryStatus::NoHit && !result.hit,
        "separated trajectory is certified root-free");
}

void testTangencyAndInitialTouchFailClosed() {
    const CapsuleCollider capsule{{0.0, 0.0, -1.0}, {0.0, 0.0, 1.0}, 0.25};
    const auto tangent = queryCertifiedAcceleratedSphereAgainstTranslatingCapsule(
        {2.0, 0.5, 0.0}, {-4.0, 0.0, 0.0}, {}, 1.0, 0.25,
        capsule, {});
    expect(tangent.status == CCDQueryStatus::Uncertain && !tangent.hit,
        "tangent capsule contact is not guessed as Hit or NoHit");

    const auto touching = queryCertifiedAcceleratedSphereAgainstTranslatingCapsule(
        {0.5, 0.0, 0.0}, {}, {}, 1.0, 0.25,
        capsule, {});
    expect(touching.status == CCDQueryStatus::Uncertain,
        "initial touch without contact-state proof is Uncertain");
}

void testInitialTouchWithAxialAccelerationCannotProveRadialSeparation() {
    const CapsuleCollider capsule{{0.0, -1.0, 0.0}, {0.0, 1.0, 0.0}, 0.25};
    const auto result = queryCertifiedAcceleratedSphereAgainstTranslatingCapsule(
        {0.5, 0.0, 0.0}, {}, {-0.1, 1.0, 0.0},
        1.0, 0.25, capsule, {});
    expect(result.status == CCDQueryStatus::Uncertain && !result.hit,
        "axial acceleration cannot hide inward radial acceleration at initial capsule touch");
}

void testDefiniteInitialOverlapReturnsTimeZeroHit() {
    const CapsuleCollider capsule{{0.0, 0.0, -1.0}, {0.0, 0.0, 1.0}, 0.25};
    const auto result = queryCertifiedAcceleratedSphereAgainstTranslatingCapsule(
        {0.4, 0.0, 0.0}, {1.0, 0.0, 0.0}, {1.0, 0.0, 0.0},
        1.0, 0.25, capsule, {});
    expect(result.status == CCDQueryStatus::Hit && result.hit.has_value(),
        "definite initial capsule penetration is a certified Hit even while separating");
    if (result.hit) {
        expect(result.hit->timeLowerFraction == 0.0 &&
               result.hit->timeUpperFraction == 0.0,
            "definite initial capsule penetration is reported at time zero");
        expect(result.hit->contact.penetration > 0.0,
            "definite initial capsule Hit carries positive penetration");
    }
}

void testUnresolvedInitialOverlapCannotBecomeNoHit() {
    // The exact represented geometry is initially penetrating by 2^-65:
    // 0.5 < 0.5 + capsule.radius. That increment is below half an ULP at
    // 0.5 for common long-double/double implementations, so outward interval
    // arithmetic can legitimately produce a clearance enclosure containing 0.
    // Outward acceleration must not convert that unresolved overlap into NoHit.
    const CapsuleCollider pointCapsule{
        {0.0, 0.0, 0.0}, {0.0, 0.0, 0.0}, std::ldexp(1.0, -65)};
    const auto result = queryCertifiedAcceleratedSphereAgainstTranslatingCapsule(
        {0.5, 0.0, 0.0}, {}, {1.0, 0.0, 0.0}, 1.0, 0.5,
        pointCapsule, {});
    expect(result.status == CCDQueryStatus::Hit ||
           result.status == CCDQueryStatus::Uncertain,
        "unresolved initial penetration is never certified NoHit");
    if (result.status == CCDQueryStatus::Hit) {
        expect(result.hit.has_value() &&
               result.hit->timeLowerFraction == 0.0 &&
               result.hit->timeUpperFraction == 0.0,
            "proven initial penetration is reported at time zero");
    }
}

void testStartCapProjectionBoundary() {
    const CapsuleCollider capsule{{0.0, 0.0, 0.0}, {0.0, 0.0, 1.0}, 0.25};
    const auto result = queryCertifiedAcceleratedSphereAgainstTranslatingCapsule(
        {2.0, 0.0, 0.0}, {-3.7, 0.0, 0.0}, {}, 1.0, 0.25,
        capsule, {});
    expect(result.status != CCDQueryStatus::NoHit &&
           result.status != CCDQueryStatus::InvalidInput,
        "start-cap projection boundary is Hit or explicitly Uncertain, never silent NoHit");
    if (result.hit) {
        expect(result.hit->timeLowerFraction <= (1.5 / 3.7) &&
               result.hit->timeUpperFraction >= (1.5 / 3.7),
            "start-cap boundary hit bracket encloses analytic time");
    }
}

void testProjectionRegionSwitchAtImpactFailsClosed() {
    const CapsuleCollider capsule{{0.0, 0.0, 0.0}, {0.0, 0.0, 1.0}, 0.25};
    constexpr double impactTime = 1.5 / 3.7;

    const auto capATransition = queryCertifiedAcceleratedSphereAgainstTranslatingCapsule(
        {2.0, 0.0, -impactTime}, {-3.7, 0.0, 1.0}, {}, 1.0, 0.25,
        capsule, {});
    expect(capATransition.status == CCDQueryStatus::Uncertain &&
           !capATransition.hit,
        "impact bracket crossing cap-A/body projection boundary fails closed");

    const auto capBTransition = queryCertifiedAcceleratedSphereAgainstTranslatingCapsule(
        {2.0, 0.0, 1.0 - impactTime}, {-3.7, 0.0, 1.0}, {}, 1.0, 0.25,
        capsule, {});
    expect(capBTransition.status == CCDQueryStatus::Uncertain &&
           !capBTransition.hit,
        "impact bracket crossing body/cap-B projection boundary fails closed");
}

void testNearDegenerateSegmentFailsClosed() {
    const CapsuleCollider almostPoint{{0.0, 0.0, 0.0}, {0.0, 0.0, 1.0e-300}, 0.25};
    const auto result = queryCertifiedAcceleratedSphereAgainstTranslatingCapsule(
        {2.0, 0.0, 0.0}, {-3.7, 0.0, 0.0}, {}, 1.0, 0.25,
        almostPoint, {});
    expect(result.status == CCDQueryStatus::Uncertain ||
           (result.status == CCDQueryStatus::Hit && result.hit.has_value()),
        "near-degenerate segment is resolved or explicitly uncertain, never NoHit");
}

void testTranslatedSceneKeepsClassification() {
    const CapsuleCollider capsule{{1000000.0, -2000000.0, -1.0},
        {1000000.0, -2000000.0, 1.0}, 0.25};
    const auto result = queryCertifiedAcceleratedSphereAgainstTranslatingCapsule(
        {1000002.0, -2000000.0, 0.0}, {-3.7, 0.0, 0.0}, {}, 1.0, 0.25,
        capsule, {});
    expect(result.status == CCDQueryStatus::Hit && result.hit.has_value(),
        "translated scene preserves capsule impact classification");
    if (result.hit) {
        expect(result.hit->timeLowerFraction <= (1.5 / 3.7) &&
               result.hit->timeUpperFraction >= (1.5 / 3.7),
            "translated scene TOI bracket remains enclosing");
    }
}

void testNearTangentMissReturnsCertifiedNoHit() {
    const CapsuleCollider capsule{{0.0, 0.0, -1.0}, {0.0, 0.0, 1.0}, 0.25};
    const auto result = queryCertifiedAcceleratedSphereAgainstTranslatingCapsule(
        {1.500001, 0.0, 0.0}, {-4.0, 0.0, 0.0}, {8.0, 0.0, 0.0},
        1.0, 0.25, capsule, {});
    if (result.status != CCDQueryStatus::NoHit || result.hit) {
        std::cerr << "near-tangent miss diagnostic: status="
                  << static_cast<int>(result.status)
                  << ", hasHit=" << (result.hit.has_value() ? "true" : "false") << '\n';
    }
    expect(result.status == CCDQueryStatus::NoHit && !result.hit,
        "near-tangent capsule miss with positive clearance is certified NoHit");
}

void testNearTangentSecantReturnsEarliestBracket() {
    const CapsuleCollider capsule{{0.0, 0.0, -1.0}, {0.0, 0.0, 1.0}, 0.25};
    const auto result = queryCertifiedAcceleratedSphereAgainstTranslatingCapsule(
        {1.499999, 0.0, 0.0}, {-4.0, 0.0, 0.0}, {8.0, 0.0, 0.0},
        1.0, 0.25, capsule, {});
    const double expected = 0.5 - std::sqrt(1.0e-6 / 4.0);
    if (result.status != CCDQueryStatus::Hit || !result.hit) {
        std::cerr << "near-tangent secant diagnostic: status="
                  << static_cast<int>(result.status)
                  << ", hasHit=" << (result.hit.has_value() ? "true" : "false") << '\n';
    }
    if constexpr (std::numeric_limits<long double>::digits >
                  std::numeric_limits<double>::digits) {
        expect(result.status == CCDQueryStatus::Hit && result.hit.has_value(),
            "extended precision certifies the near-tangent capsule secant as Hit");
        if (result.hit) {
            expect(result.hit->timeLowerFraction <= expected &&
                   result.hit->timeUpperFraction >= expected,
                "near-tangent capsule bracket encloses the earlier analytic root");
        }
    } else {
        expect(result.status == CCDQueryStatus::Uncertain && !result.hit,
            "double-width long double fails closed for an unresolved near-tangent capsule secant");
    }
}

void testNearTangentSecantScaleInvariance() {
    const double expected = 0.5 - std::sqrt(1.0e-6 / 4.0);
    for (const double scale : {1.0e-150, 1.0, 1.0e150}) {
        const CapsuleCollider capsule{{0.0, 0.0, -scale},
            {0.0, 0.0, scale}, 0.25 * scale};
        const auto result = queryCertifiedAcceleratedSphereAgainstTranslatingCapsule(
            {1.499999 * scale, 0.0, 0.0}, {-4.0 * scale, 0.0, 0.0},
            {8.0 * scale, 0.0, 0.0}, 1.0, 0.25 * scale, capsule, {});
        if constexpr (std::numeric_limits<long double>::digits >
                      std::numeric_limits<double>::digits) {
            expect(result.status == CCDQueryStatus::Hit && result.hit.has_value(),
                "extended precision certifies near-tangent secants across scales");
            if (result.hit) {
                expect(result.hit->timeLowerFraction <= expected &&
                       result.hit->timeUpperFraction >= expected,
                    "scaled near-tangent secant bracket encloses the earliest analytic root");
                expect(result.hit->timeUpperFraction - result.hit->timeLowerFraction <= 1.0e-12,
                    "scaled near-tangent secant bracket respects the width bound");
            }
        } else {
            expect(result.status == CCDQueryStatus::Uncertain && !result.hit,
                "double-width long double fails closed for unresolved near-tangent secants across scales");
        }
    }
}

void testScaleInvarianceAcrossWideFiniteRange() {
    constexpr double expected = 1.5 / 3.7;
    for (const double scale : {1.0e-150, 1.0, 1.0e150}) {
        const CapsuleCollider capsule{
            {0.0, 0.0, -scale}, {0.0, 0.0, scale}, 0.25 * scale};
        const auto result = queryCertifiedAcceleratedSphereAgainstTranslatingCapsule(
            {2.0 * scale, 0.0, 0.0}, {-3.7 * scale, 0.0, 0.0}, {},
            1.0, 0.25 * scale, capsule, {});
        expect(result.status == CCDQueryStatus::Hit && result.hit.has_value(),
            "uniformly scaled finite scene preserves certified capsule Hit");
        if (result.hit) {
            expect(result.hit->timeLowerFraction <= expected &&
                   result.hit->timeUpperFraction >= expected,
                "uniformly scaled scene preserves enclosing TOI bracket");
        }
    }
}

void testAxisPermutationAndEndpointReversalPreserveTOI() {
    constexpr double expected = 1.5 / 3.7;
    const CapsuleCollider yAxisCapsule{
        {0.0, -1.0, 0.0}, {0.0, 1.0, 0.0}, 0.25};
    const auto yAxis = queryCertifiedAcceleratedSphereAgainstTranslatingCapsule(
        {2.0, 0.0, 0.0}, {-3.7, 0.0, 0.0}, {}, 1.0, 0.25,
        yAxisCapsule, {});
    expect(yAxis.status == CCDQueryStatus::Hit && yAxis.hit.has_value(),
        "axis-permuted capsule preserves certified Hit");
    if (yAxis.hit) {
        expect(yAxis.hit->timeLowerFraction <= expected &&
               yAxis.hit->timeUpperFraction >= expected,
            "axis-permuted capsule preserves enclosing TOI");
    }

    const CapsuleCollider reversedCapsule{
        {0.0, 1.0, 0.0}, {0.0, -1.0, 0.0}, 0.25};
    const auto reversed = queryCertifiedAcceleratedSphereAgainstTranslatingCapsule(
        {2.0, 0.0, 0.0}, {-3.7, 0.0, 0.0}, {}, 1.0, 0.25,
        reversedCapsule, {});
    expect(reversed.status == CCDQueryStatus::Hit && reversed.hit.has_value(),
        "reversing capsule endpoints preserves certified Hit");
    if (reversed.hit) {
        expect(reversed.hit->timeLowerFraction <= expected &&
               reversed.hit->timeUpperFraction >= expected,
            "reversing capsule endpoints preserves enclosing TOI");
    }
}

void testExactEndpointAndSubdivisionBoundaryContactsFailClosed() {
    const CapsuleCollider capsule{{0.0, 0.0, -1.0}, {0.0, 0.0, 1.0}, 0.25};
    const auto atEnd = queryCertifiedAcceleratedSphereAgainstTranslatingCapsule(
        {2.0, 0.0, 0.0}, {-1.5, 0.0, 0.0}, {}, 1.0, 0.25,
        capsule, {});
    expect(atEnd.status == CCDQueryStatus::Uncertain && !atEnd.hit,
        "exact contact at normalized time one remains explicitly Uncertain");

    const auto atMidpoint = queryCertifiedAcceleratedSphereAgainstTranslatingCapsule(
        {2.0, 0.0, 0.0}, {-3.0, 0.0, 0.0}, {}, 1.0, 0.25,
        capsule, {});
    expect(atMidpoint.status == CCDQueryStatus::Uncertain && !atMidpoint.hit,
        "exact contact on a subdivision boundary remains explicitly Uncertain");
}

void testNearTangentMissScaleInvariance() {
    const CapsuleCollider unitCapsule{{0.0, 0.0, -1.0},
        {0.0, 0.0, 1.0}, 0.25};
    for (const double scale : {1.0e-150, 1.0, 1.0e150}) {
        const CapsuleCollider capsule{
            {0.0, 0.0, -scale}, {0.0, 0.0, scale}, 0.25 * scale};
        const auto result = queryCertifiedAcceleratedSphereAgainstTranslatingCapsule(
            {1.500001 * scale, 0.0, 0.0}, {-4.0 * scale, 0.0, 0.0},
            {8.0 * scale, 0.0, 0.0}, 1.0, 0.25 * scale, capsule, {});
        expect(result.status == CCDQueryStatus::NoHit && !result.hit,
            "near-tangent positive-clearance miss remains certified across scales");
    }
    (void)unitCapsule;
}

void testDegenerateCapsuleAndInvalidInput() {
    const CapsuleCollider pointCapsule{{0.0, 0.0, 0.0}, {0.0, 0.0, 0.0}, 0.25};
    const auto hit = queryCertifiedAcceleratedSphereAgainstTranslatingCapsule(
        {2.0, 0.0, 0.0}, {-3.7, 0.0, 0.0}, {}, 1.0, 0.25,
        pointCapsule, {});
    expect(hit.status == CCDQueryStatus::Hit && hit.hit.has_value(),
        "zero-length capsule reduces to point-like sphere contact");

    const auto invalid = queryCertifiedAcceleratedSphereAgainstTranslatingCapsule(
        {0.0, 0.0, 0.0}, {}, {}, -1.0, 0.25, pointCapsule, {});
    expect(invalid.status == CCDQueryStatus::InvalidInput,
        "negative duration returns InvalidInput");
}

} // namespace

int main() {
    testCylinderBodyImpactReturnsBracket();
    testEndCapImpactReturnsBracket();
    testCapsuleTranslationIsIncluded();
    testSeparatedTrajectoryReturnsNoHit();
    testTangencyAndInitialTouchFailClosed();
    testInitialTouchWithAxialAccelerationCannotProveRadialSeparation();
    testDefiniteInitialOverlapReturnsTimeZeroHit();
    testUnresolvedInitialOverlapCannotBecomeNoHit();
    testStartCapProjectionBoundary();
    testProjectionRegionSwitchAtImpactFailsClosed();
    testNearDegenerateSegmentFailsClosed();
    testTranslatedSceneKeepsClassification();
    testNearTangentMissReturnsCertifiedNoHit();
    testNearTangentSecantReturnsEarliestBracket();
    testNearTangentSecantScaleInvariance();
    testScaleInvarianceAcrossWideFiniteRange();
    testAxisPermutationAndEndpointReversalPreserveTOI();
    testExactEndpointAndSubdivisionBoundaryContactsFailClosed();
    testNearTangentMissScaleInvariance();
    testDegenerateCapsuleAndInvalidInput();
    if (failures != 0) {
        std::cerr << failures << " certified capsule CCD test(s) failed\n";
        return 1;
    }
    std::cout << "All certified capsule CCD tests passed\n";
    return 0;
}
