#include "FootballSimCore/Collision.h"

#include <cmath>
#include <exception>
#include <iostream>
#include <string_view>

using footballsim::CapsuleCollider;
using footballsim::CollisionFilter;
using footballsim::SphereCollider;
using footballsim::shouldCollide;
using footballsim::sweepSphereAgainstSphere;
using footballsim::sweepSphereAgainstCapsule;
using footballsim::querySphereCapsuleContact;
using footballsim::querySphereSphereContact;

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
        {-5.0, 3.0, 0.0}, {5.0, 3.0, 0.0}, 0.5,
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

}  // namespace

int main() {
    testSweptSphereDetectsCapsuleCylinderCrossing();
    testSweptSphereDetectsCapsuleEndCap();
    testSweptSphereCapsuleInitialOverlapAndMiss();
    testSweptSphereDetectsFastCrossing();
    testSweptSphereInitialOverlapAndStationaryCases();
    testSweptSphereMissAndTangency();
    testSweptSphereRejectsInvalidInputs();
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
