#include "FootballSimCore/IntervalAuthoritativeCCD.h"
#include "FootballSimCore/IntervalAuthoritativeCollisionTransition.h"
#include "FootballSimCore/IntervalKinematics.h"

#include <iostream>
#include <string_view>

using namespace footballsim::detail;

namespace {
int failures = 0;
void expect(bool condition, std::string_view message) {
    if (!condition) {
        ++failures;
        std::cerr << "FAIL: " << message << '\n';
    }
}
IntervalAuthoritativeBodyState makeSphere() {
    return {
        {{{0.0L, 0.0L}, {0.0L, 0.0L}, {2.0L, 2.0L}},
         {{0.0L, 0.0L}, {0.0L, 0.0L}, {-2.0L, -2.0L}}},
        {{0.0L, 0.0L}, {0.0L, 0.0L}, {0.0L, 0.0L}},
        {1.0L, 1.0L}, {0.5L, 0.5L}
    };
}
IntervalPlaneState makeGround() {
    IntervalPlaneState plane{};
    plane.normal.x = {0.0L, 0.0L};
    plane.normal.y = {0.0L, 0.0L};
    plane.normal.z = {1.0L, 1.0L};
    plane.offset = {0.0L, 0.0L};
    return plane;
}
void testCertifiedImpactKeepsIntervalState() {
    const auto result = queryIntervalSphereAgainstPlane(
        makeSphere(), makeGround(), {2.0L, 2.0L});
    if (result.status != IntervalCCDStatus::Hit) {
        std::cerr << "CCD diagnostic status="
                  << static_cast<int>(result.status) << '\n';
    }
    expect(result.status == IntervalCCDStatus::Hit,
           "descending interval sphere produces a certified plane hit");
    if (result.status != IntervalCCDStatus::Hit) return;
    expect(result.normalizedTime.lower <= 0.375L &&
           result.normalizedTime.upper >= 0.375L,
           "TOI bracket contains the analytic impact fraction");
    expect(result.physicalTime.lower <= 0.75L &&
           result.physicalTime.upper >= 0.75L,
           "physical TOI enclosure contains analytic impact time");
    expect(result.impactState.motion.position.z.lower <= 0.5L &&
           result.impactState.motion.position.z.upper >= 0.5L,
           "impact position remains an interval enclosure");
}

void testImpactProducesConsistentlyOrientedContactGeometry() {
    const auto impact = queryIntervalSphereAgainstPlane(
        makeSphere(), makeGround(), {2.0L, 2.0L});
    expect(impact.status == IntervalCCDStatus::Hit,
           "contact geometry test starts from a certified impact");
    if (impact.status != IntervalCCDStatus::Hit) return;

    const auto geometry = makeIntervalSpherePlaneContactGeometry(
        impact.impactState, makeGround());
    expect(geometry.has_value(),
           "certified sphere-plane impact yields interval contact geometry");
    if (!geometry) return;

    expect(geometry->normalFromPlaneToSphere.z.contains(1.0L),
           "contact normal enclosure contains the plane-to-sphere unit direction");
    expect(geometry->point.z.contains(0.0L),
           "sphere contact point enclosure lies on the ground plane");

    IntervalAuthoritativeBodyState planeBody{};
    planeBody.motion.position = {{0.0L, 0.0L}, {0.0L, 0.0L}, {0.0L, 0.0L}};
    planeBody.motion.velocity = {{0.0L, 0.0L}, {0.0L, 0.0L}, {0.0L, 0.0L}};
    planeBody.acceleration = {{0.0L, 0.0L}, {0.0L, 0.0L}, {0.0L, 0.0L}};
    planeBody.inverseMass = {0.0L, 0.0L};
    planeBody.radius = {0.5L, 0.5L};

    const auto response = applyIntervalAuthoritativeContactTransition(
        impact.impactState, planeBody, geometry->normalFromPlaneToSphere,
        {0.5L, 0.5L}, {0.0L, 0.0L});
    expect(response.status == CertifiedResponseStatus::Applied,
           "approaching impact applies normal response with derived contact orientation");
}

IntervalVector3 point(long double x, long double y, long double z) {
    return {{x, x}, {y, y}, {z, z}};
}
void testSphereCapsuleContactGeometryFeatureRegions() {
    const auto start = point(1.0L, 0.0L, 0.0L);
    const auto end = point(1.0L, 0.0L, 2.0L);
    const NumericInterval radius{0.25L, 0.25L};

    const auto startCap = encloseSphereCapsuleContactGeometry(
        point(0.0L, 0.0L, -1.0L), start, end, radius);
    expect(startCap.has_value(), "sphere outside start cap has certified contact geometry");
    if (startCap) {
        expect(startCap->capsuleAxisPoint.z.contains(0.0L) &&
               startCap->normal.z.upper < 0.0L,
               "start-cap geometry clamps to the first endpoint with correct orientation");
    }

    const auto body = encloseSphereCapsuleContactGeometry(
        point(0.0L, 0.0L, 1.0L), start, end, radius);
    expect(body.has_value(), "sphere beside cylindrical body has certified contact geometry");
    if (body) {
        expect(body->capsuleAxisPoint.z.contains(1.0L) &&
               body->normal.x.contains(-1.0L) &&
               body->capsuleSurfacePoint.x.contains(0.75L),
               "body geometry projects onto the segment interior");
    }

    const auto endCap = encloseSphereCapsuleContactGeometry(
        point(1.0L, 0.0L, 3.0L), start, end, radius);
    expect(endCap.has_value(), "sphere outside end cap has certified contact geometry");
    if (endCap) {
        expect(endCap->capsuleAxisPoint.z.contains(2.0L) &&
               endCap->normal.z.lower > 0.0L,
               "end-cap geometry clamps to the second endpoint");
    }
}
void testSphereCapsuleAmbiguityAndDegeneracyFailClosed() {
    const auto start = point(1.0L, 0.0L, 0.0L);
    const auto end = point(1.0L, 0.0L, 2.0L);
    const auto ambiguousCenter = IntervalVector3{
        {-0.1L, 0.1L}, {0.0L, 0.0L}, {-0.1L, 0.1L}};
    expect(!encloseSphereCapsuleContactGeometry(
               ambiguousCenter, start, end, {0.25L, 0.25L}),
           "enclosure crossing cap/body feature boundary is unresolved");

    expect(!encloseSphereCapsuleContactGeometry(
               point(1.0L, 0.0L, 1.0L), start, end, {0.25L, 0.25L}),
           "zero separation cannot produce an invented contact normal");

    expect(!encloseSphereCapsuleContactGeometry(
               point(0.0L, 0.0L, 0.0L), start, end, {0.0L, 0.25L}),
           "capsule radius enclosure touching zero is rejected");

    const IntervalVector3 uncertainStart{
        {-0.1L, 0.1L}, {0.0L, 0.0L}, {0.0L, 0.0L}};
    const IntervalVector3 uncertainEnd{
        {-0.1L, 0.1L}, {0.0L, 0.0L}, {0.0L, 0.0L}};
    expect(!encloseSphereCapsuleContactGeometry(
               point(1.0L, 0.0L, 0.0L), uncertainStart, uncertainEnd,
               {0.25L, 0.25L}),
           "matching non-point endpoint intervals do not prove a degenerate capsule");
}

void testIntervalDurationUsesPhysicalTimeAndFailsClosedAtPartialHorizon() {
    const auto allHorizonsContainImpact = queryIntervalSphereAgainstPlane(
        makeSphere(), makeGround(), {1.0L, 1.1L});
    expect(allHorizonsContainImpact.status == IntervalCCDStatus::Hit,
           "physical-time CCD certifies a contact shared by every interval horizon");
    if (allHorizonsContainImpact.status == IntervalCCDStatus::Hit) {
        expect(allHorizonsContainImpact.physicalTime.lower <= 0.75L &&
               allHorizonsContainImpact.physicalTime.upper >= 0.75L,
               "physical-time interval-duration witness encloses the analytic contact");
    }

    const auto onlySomeHorizonsContainImpact = queryIntervalSphereAgainstPlane(
        makeSphere(), makeGround(), {0.5L, 1.0L});
    expect(onlySomeHorizonsContainImpact.status == IntervalCCDStatus::Uncertain,
           "CCD remains uncertain when only part of the represented horizons contain contact");

    const auto noHorizonContainsImpact = queryIntervalSphereAgainstPlane(
        makeSphere(), makeGround(), {0.1L, 0.2L});
    expect(noHorizonContainsImpact.status == IntervalCCDStatus::NoHit,
           "CCD certifies no hit when the entire interval horizon ends before contact");
}

void testAmbiguousAndInvalidInputsFailClosed() {
    auto sphere = makeSphere();
    sphere.motion.position.z = {0.49L, 0.51L};
    const auto ambiguous = queryIntervalSphereAgainstPlane(
        sphere, makeGround(), {0.0L, 1.0L});
    expect(ambiguous.status == IntervalCCDStatus::Uncertain,
           "initial contact ambiguity is not guessed as hit or no-hit");

    auto plane = makeGround();
    plane.normal.z = {0.0L, 0.0L};
    const auto invalidNormal = queryIntervalSphereAgainstPlane(
        makeSphere(), plane, {0.0L, 1.0L});
    expect(invalidNormal.status == IntervalCCDStatus::Uncertain,
           "zero plane normal fails closed");
}
}
int main() {
    if (!intervalEnvironmentSupported()) return 1;
    testCertifiedImpactKeepsIntervalState();
    testImpactProducesConsistentlyOrientedContactGeometry();
    testSphereCapsuleContactGeometryFeatureRegions();
    testSphereCapsuleAmbiguityAndDegeneracyFailClosed();
    testIntervalDurationUsesPhysicalTimeAndFailsClosedAtPartialHorizon();
    testAmbiguousAndInvalidInputsFailClosed();
    if (failures != 0) return 1;
    std::cout << "All interval authoritative CCD tests passed\n";
    return 0;
}
