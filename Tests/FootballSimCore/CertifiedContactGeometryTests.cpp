#include "FootballSimCore/CertifiedContactGeometry.h"

#include <algorithm>
#include <cmath>
#include <iostream>
#include <limits>

using footballsim::CertifiedGeometryStatus;
using footballsim::CertifiedContactGeometryTolerances;
using footballsim::CapsuleCollider;
using footballsim::Vec3;
using footballsim::numeric::Interval;

namespace {
int failures = 0;

void expect(bool condition, const char* message) {
    if (!condition) {
        ++failures;
        std::cerr << "FAIL: " << message << '\n';
    }
}

CertifiedContactGeometryTolerances ordinaryTolerances() {
    return {1e-5, 1e-5, 1e-5, 1e-8};
}

void testStaticSideContactProducesEnclosure() {
    const auto result = footballsim::encloseSphereCapsuleContactGeometry(
        {-1.0, 0.0, 0.0}, {}, {}, 1.0, 0.5,
        {{0.0, -2.0, 0.0}, {0.0, 2.0, 0.0}, 0.5}, {},
        Interval::bounds(0.5, 0.5), ordinaryTolerances());

    expect(result.status == CertifiedGeometryStatus::Certified,
           "static side contact has a certified narrow enclosure");
    expect(result.point[0].contains(-0.5) &&
               result.point[1].contains(0.0) &&
               result.point[2].contains(0.0),
           "contact point enclosure contains exact capsule surface point");
    expect(result.normal[0].contains(-1.0) &&
               result.normal[1].contains(0.0) &&
               result.normal[2].contains(0.0),
           "normal enclosure contains exact outward normal");
    expect(result.signedSeparation.contains(0.0),
           "signed separation enclosure contains touching residual");
}

void testMovingGeometryUsesOneSharedTimeInterval() {
    const auto result = footballsim::encloseSphereCapsuleContactGeometry(
        {-1.0, 0.0, 0.0}, {0.0, 0.25, 0.0}, {}, 2.0, 0.5,
        {{0.0, -2.0, 0.0}, {0.0, 2.0, 0.0}, 0.5},
        {0.0, 0.25, 0.0}, Interval::bounds(0.499999, 0.500001),
        {1e-4, 1e-4, 1e-4, 1e-8});

    expect(result.status == CertifiedGeometryStatus::Certified,
           "small shared-time bracket certifies moving contact geometry");
    expect(result.eventTimeFraction.lower() == 0.499999 &&
               result.eventTimeFraction.upper() == 0.500001,
           "result preserves the caller's shared event-time bracket");
    expect(result.signedSeparation.contains(0.0),
           "co-moving sphere and capsule retain zero separation");
}

void testWideTimeBracketFailsTolerance() {
    const auto result = footballsim::encloseSphereCapsuleContactGeometry(
        {-1.0, -1.0, 0.0}, {0.0, 2.0, 0.0}, {}, 1.0, 0.5,
        {{0.0, -2.0, 0.0}, {0.0, 2.0, 0.0}, 0.5}, {},
        Interval::bounds(0.0, 1.0), ordinaryTolerances());

    expect(result.status == CertifiedGeometryStatus::Uncertain,
           "wide time bracket cannot silently pass geometric tolerance");
}


void testEndpointProjectionIsEnclosed() {
    const auto result = footballsim::encloseSphereCapsuleContactGeometry(
        {-0.7071067811865476, -2.7071067811865475, 0.0}, {}, {}, 1.0, 0.5,
        {{0.0, -2.0, 0.0}, {0.0, 2.0, 0.0}, 0.5}, {},
        Interval::bounds(0.5, 0.5), {1e-5, 1e-5, 1e-5, 1e-8});

    expect(result.status == CertifiedGeometryStatus::Certified,
           "endpoint contact produces a certified enclosure");
    expect(result.point[0].contains(-0.3535533905932738) &&
               result.point[1].contains(-2.353553390593274),
           "endpoint enclosure contains capsule surface contact");
}

void testProjectionIntervalCrossingEndpointClampFailsSafely() {
    const auto result = footballsim::encloseSphereCapsuleContactGeometry(
        {-1.0, -2.0, 0.0}, {0.0, 1.0, 0.0}, {}, 1.0, 0.5,
        {{0.0, -2.0, 0.0}, {0.0, 2.0, 0.0}, 0.5}, {},
        Interval::bounds(0.0, 0.1), {10.0, 10.0, 10.0, 1e-8});

    expect(result.status == CertifiedGeometryStatus::Certified,
           "projection interval crossing endpoint clamp is conservatively enclosed");
    expect(result.point[1].lower() <= -2.0 && result.point[1].upper() >= -2.0,
           "clamped endpoint surface point remains inside the enclosure");
}

void testAccelerationWidensTemporalGeometryBound() {
    const auto slow = footballsim::encloseSphereCapsuleContactGeometry(
        {-1.0, 0.0, 0.0}, {}, {}, 1.0, 0.5,
        {{0.0, -2.0, 0.0}, {0.0, 2.0, 0.0}, 0.5}, {},
        Interval::bounds(0.0, 0.001), {1.0, 1.0, 1.0, 1e-8});
    const auto accelerated = footballsim::encloseSphereCapsuleContactGeometry(
        {-1.0, 0.0, 0.0}, {}, {1000.0, 0.0, 0.0}, 1.0, 0.5,
        {{0.0, -2.0, 0.0}, {0.0, 2.0, 0.0}, 0.5}, {},
        Interval::bounds(0.0, 0.001), {1.0, 1.0, 1.0, 1e-8});

    expect(slow.pointDeviationUpperBound > 0.0 &&
               accelerated.pointDeviationUpperBound > slow.pointDeviationUpperBound,
           "larger acceleration increases conservative point enclosure width");
}

void testDegenerateCapsuleIsTreatedAsSphere() {
    const auto result = footballsim::encloseSphereCapsuleContactGeometry(
        {-1.0, 0.0, 0.0}, {}, {}, 1.0, 0.5,
        {{0.0, 0.0, 0.0}, {0.0, 0.0, 0.0}, 0.5}, {},
        Interval::bounds(0.25, 0.25), ordinaryTolerances());

    expect(result.status == CertifiedGeometryStatus::Certified,
           "zero-length capsule segment is handled as a sphere");
    expect(result.point[0].contains(-0.5) && result.normal[0].contains(-1.0),
           "degenerate capsule enclosure contains sphere contact geometry");
}


void testSharedTimeResidualMustMeetItsOwnTolerance() {
    const auto result = footballsim::encloseSphereCapsuleContactGeometry(
        {-1.01, 0.0, 0.0}, {}, {}, 1.0, 0.5,
        {{0.0, -2.0, 0.0}, {0.0, 2.0, 0.0}, 0.5}, {},
        Interval::bounds(0.5, 0.5), {1e-4, 1e-4, 1e-5, 1e-8});

    expect(result.status == CertifiedGeometryStatus::Uncertain,
           "shared-time contact residual outside its own tolerance is rejected");
    expect(result.signedSeparationAbsUpperBound > 1e-5,
           "result exposes conservative absolute shared-time residual bound");
}

void testNearAxisNormalFailsClosed() {
    const auto result = footballsim::encloseSphereCapsuleContactGeometry(
        {0.0, 0.0, 0.0}, {}, {}, 1.0, 0.5,
        {{0.0, -2.0, 0.0}, {0.0, 2.0, 0.0}, 0.5}, {},
        Interval::bounds(0.5, 0.5), ordinaryTolerances());

    expect(result.status == CertifiedGeometryStatus::Uncertain,
           "non-unique centerline normal fails closed");
}

void testOverlyStrictToleranceReturnsUncertain() {
    const auto result = footballsim::encloseSphereCapsuleContactGeometry(
        {-1.0, 0.0, 0.0}, {}, {}, 1.0, 0.5,
        {{0.0, -2.0, 0.0}, {0.0, 2.0, 0.0}, 0.5}, {},
        Interval::bounds(0.0, 1e-3), {1e-15, 1e-15, 1e-15, 1e-8});

    expect(result.status == CertifiedGeometryStatus::Uncertain,
           "enclosure wider than caller tolerance is not certified");
}

void testInvalidInputsAreDistinguished() {
    const auto badBracket = footballsim::encloseSphereCapsuleContactGeometry(
        {-1.0, 0.0, 0.0}, {}, {}, 1.0, 0.5,
        {{0.0, -2.0, 0.0}, {0.0, 2.0, 0.0}, 0.5}, {},
        Interval::bounds(-0.1, 0.1), ordinaryTolerances());
    const auto badTolerance = footballsim::encloseSphereCapsuleContactGeometry(
        {-1.0, 0.0, 0.0}, {}, {}, 1.0, 0.5,
        {{0.0, -2.0, 0.0}, {0.0, 2.0, 0.0}, 0.5}, {},
        Interval::bounds(0.0, 0.0), {0.0, 1e-5, 1e-5, 1e-8});

    expect(badBracket.status == CertifiedGeometryStatus::InvalidInput,
           "event-time interval outside normalized range is invalid input");
    expect(badTolerance.status == CertifiedGeometryStatus::InvalidInput,
           "non-positive geometric tolerance is invalid input");
}

void testNonFiniteMotionFailsAsInvalidInput() {
    const auto result = footballsim::encloseSphereCapsuleContactGeometry(
        {-1.0, 0.0, 0.0}, {std::numeric_limits<double>::infinity(), 0.0, 0.0},
        {}, 1.0, 0.5, {{0.0, -2.0, 0.0}, {0.0, 2.0, 0.0}, 0.5}, {},
        Interval::bounds(0.0, 0.0), ordinaryTolerances());

    expect(result.status == CertifiedGeometryStatus::InvalidInput,
           "non-finite motion is rejected as invalid input");
}

void testIndependentSamplesAreContainedByEnclosures() {
    const Vec3 sphereStart{-1.0, 0.1, 0.0};
    const Vec3 sphereVelocity{0.03, 0.2, 0.0};
    const Vec3 sphereAcceleration{0.1, -0.05, 0.0};
    const CapsuleCollider capsule{{0.0, -2.0, 0.0}, {0.0, 2.0, 0.0}, 0.5};
    const Vec3 capsuleVelocity{0.02, -0.1, 0.0};
    const Interval bracket = Interval::bounds(0.499, 0.501);
    const auto result = footballsim::encloseSphereCapsuleContactGeometry(
        sphereStart, sphereVelocity, sphereAcceleration, 1.0, 0.5,
        capsule, capsuleVelocity, bracket, {0.01, 0.01, 0.1, 1e-8});

    expect(result.status == CertifiedGeometryStatus::Certified,
           "moving accelerated geometry produces a sample-checkable enclosure");
    if (result.status != CertifiedGeometryStatus::Certified) return;

    for (int sample = 0; sample <= 100; ++sample) {
        const double t = bracket.lower() +
            (bracket.upper() - bracket.lower()) * static_cast<double>(sample) / 100.0;
        const Vec3 ball{
            sphereStart.x + sphereVelocity.x * t + 0.5 * sphereAcceleration.x * t * t,
            sphereStart.y + sphereVelocity.y * t + 0.5 * sphereAcceleration.y * t * t,
            sphereStart.z + sphereVelocity.z * t + 0.5 * sphereAcceleration.z * t * t};
        const Vec3 start{
            capsule.segmentStart.x + capsuleVelocity.x * t,
            capsule.segmentStart.y + capsuleVelocity.y * t,
            capsule.segmentStart.z + capsuleVelocity.z * t};
        const Vec3 end{
            capsule.segmentEnd.x + capsuleVelocity.x * t,
            capsule.segmentEnd.y + capsuleVelocity.y * t,
            capsule.segmentEnd.z + capsuleVelocity.z * t};
        const Vec3 axis{end.x - start.x, end.y - start.y, end.z - start.z};
        const Vec3 offset{ball.x - start.x, ball.y - start.y, ball.z - start.z};
        const double axisSquared = axis.x * axis.x + axis.y * axis.y + axis.z * axis.z;
        const double projection = std::max(0.0, std::min(1.0,
            (offset.x * axis.x + offset.y * axis.y + offset.z * axis.z) / axisSquared));
        const Vec3 closest{
            start.x + projection * axis.x,
            start.y + projection * axis.y,
            start.z + projection * axis.z};
        const Vec3 delta{ball.x - closest.x, ball.y - closest.y, ball.z - closest.z};
        const double distance = std::sqrt(
            delta.x * delta.x + delta.y * delta.y + delta.z * delta.z);
        const Vec3 normal{delta.x / distance, delta.y / distance, delta.z / distance};
        const Vec3 surface{
            closest.x + capsule.radius * normal.x,
            closest.y + capsule.radius * normal.y,
            closest.z + capsule.radius * normal.z};
        const double points[3]{surface.x, surface.y, surface.z};
        const double normals[3]{normal.x, normal.y, normal.z};
        for (int axisIndex = 0; axisIndex < 3; ++axisIndex) {
            expect(result.point[axisIndex].lower() <= points[axisIndex] - 1e-12 &&
                       result.point[axisIndex].upper() >= points[axisIndex] + 1e-12,
                   "independent sampled surface point is inside interval enclosure");
            expect(result.normal[axisIndex].lower() <= normals[axisIndex] - 1e-12 &&
                       result.normal[axisIndex].upper() >= normals[axisIndex] + 1e-12,
                   "independent sampled normal is inside interval enclosure");
        }
    }
}
}  // namespace

int main() {
    testStaticSideContactProducesEnclosure();
    testMovingGeometryUsesOneSharedTimeInterval();
    testWideTimeBracketFailsTolerance();
    testEndpointProjectionIsEnclosed();
    testProjectionIntervalCrossingEndpointClampFailsSafely();
    testAccelerationWidensTemporalGeometryBound();
    testSharedTimeResidualMustMeetItsOwnTolerance();
    testDegenerateCapsuleIsTreatedAsSphere();
    testNearAxisNormalFailsClosed();
    testOverlyStrictToleranceReturnsUncertain();
    testInvalidInputsAreDistinguished();
    testNonFiniteMotionFailsAsInvalidInput();
    testIndependentSamplesAreContainedByEnclosures();
    if (failures != 0) {
        std::cerr << failures << " certified geometry assertion(s) failed\n";
        return 1;
    }
    std::cout << "Certified contact geometry: all tests passed\n";
    return 0;
}
