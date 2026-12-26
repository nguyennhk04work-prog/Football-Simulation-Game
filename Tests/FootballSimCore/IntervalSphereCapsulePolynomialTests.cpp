#include "FootballSimCore/IntervalSphereCapsuleCCD.h"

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
IntervalVector3 point(long double x, long double y, long double z) {
    return {{x, x}, {y, y}, {z, z}};
}
IntervalAuthoritativeBodyState sphere() {
    return {{point(2.0L, 0.0L, 0.0L), point(-2.0L, 0.0L, 0.0L)},
            point(0.0L, 0.0L, 0.0L), {1.0L, 1.0L}, {0.25L, 0.25L}};
}
void testFeaturePolynomialConstruction() {
    const auto result = buildIntervalSphereCapsuleFeaturePolynomials(
        sphere(), point(0.0L, -1.0L, 0.0L), point(0.0L, 1.0L, 0.0L),
        point(0.0L, 0.0L, 0.0L), {0.25L, 0.25L}, {1.0L, 1.0L});
    expect(result.has_value(), "point-valued inputs construct all feature polynomials");
    if (!result) return;
    expect(result->segmentLengthSquared.contains(4.0L),
           "segment squared length is enclosed");
    expect(result->capA[0].contains(4.75L) && result->capA[1].contains(-8.0L) &&
           result->capA[2].contains(4.0L),
           "cap A polynomial matches analytic relative trajectory");
    expect(result->body[0].contains(15.0L) && result->body[1].contains(-32.0L) &&
           result->body[2].contains(16.0L),
           "body polynomial uses division-free feature clearance");
    expect(result->projection[0].contains(2.0L) &&
           result->projectionMinusSegmentLengthSquared[0].contains(-2.0L),
           "projection boundary polynomials encode cap/body feature regions");
    expect(result->capB[0].contains(4.75L) && result->capB[1].contains(-8.0L) &&
           result->capB[2].contains(4.0L),
           "cap B polynomial is built from the second endpoint");
}
void testWholeBracketFeatureClassification() {
    const auto built = buildIntervalSphereCapsuleFeaturePolynomials(
        sphere(), point(0.0L, -1.0L, 0.0L), point(0.0L, 1.0L, 0.0L),
        point(0.0L, 0.0L, 0.0L), {0.25L, 0.25L}, {1.0L, 1.0L});
    expect(built.has_value(), "feature classification fixture is constructed");
    if (!built) return;

    auto capA = *built;
    capA.projection[0] = {-3.0L, -2.0L};
    expect(classifyCapsuleFeatureOverBracket(capA, {0.0L, 0.5L}) ==
               CapsuleFeatureRegion::CapA,
           "entire bracket strictly before segment projection is cap A");

    auto body = *built;
    expect(classifyCapsuleFeatureOverBracket(body, {0.0L, 0.5L}) ==
               CapsuleFeatureRegion::Body,
           "entire bracket strictly inside projection bounds is body");

    auto capB = *built;
    capB.projectionMinusSegmentLengthSquared[0] = {1.0L, 2.0L};
    expect(classifyCapsuleFeatureOverBracket(capB, {0.0L, 0.5L}) ==
               CapsuleFeatureRegion::CapB,
           "entire bracket strictly beyond segment projection is cap B");

    auto boundary = *built;
    boundary.projection[0] = {0.0L, 0.0L};
    expect(classifyCapsuleFeatureOverBracket(boundary, {0.0L, 0.5L}) ==
               CapsuleFeatureRegion::Uncertain,
           "bracket touching cap/body boundary remains uncertain");

    auto degenerate = *built;
    degenerate.segmentLengthSquared = {0.0L, 0.0L};
    expect(classifyCapsuleFeatureOverBracket(degenerate, {0.0L, 0.5L}) ==
               CapsuleFeatureRegion::Uncertain,
           "unproven degenerate segment remains uncertain");
}

void testFeatureRootIsolation() {
    const auto built = buildIntervalSphereCapsuleFeaturePolynomials(
        sphere(), point(0.0L, -1.0L, 0.0L), point(0.0L, 1.0L, 0.0L),
        point(0.0L, 0.0L, 0.0L), {0.25L, 0.25L}, {1.0L, 1.0L});
    expect(built.has_value(), "root isolation fixture is constructed");
    if (!built) return;

    RootIsolationConfig config{};
    config.maximumBracketWidth = 1.0e-8L;
    config.allowIntervalCoefficientProbe = true;
    const auto result = isolateEarliestIntervalSphereCapsuleFeatureRoot(
        *built, {0.0L, 1.0L}, config);
    if (result.status != RootIsolationStatus::RootBracket) {
        std::cerr << "DEBUG aggregate status=" << static_cast<int>(result.status) << '\n';
        for (std::size_t i = 0; i < result.featureRoots.size(); ++i) {
            const auto& candidate = result.featureRoots[i];
            std::cerr << "DEBUG candidate[" << i << "] status="
                      << static_cast<int>(candidate.root.status)
                      << " feature=" << static_cast<int>(candidate.feature)
                      << " bracket=[" << candidate.root.lower << ","
                      << candidate.root.upper << "] processed="
                      << candidate.root.processedIntervals << '\n';
        }
    }
    expect(result.status == RootIsolationStatus::RootBracket,
           "feature root aggregation certifies the earliest body root");
    if (result.status != RootIsolationStatus::RootBracket) return;
    expect(result.feature == CapsuleFeatureRegion::Body,
           "earliest certified feature is the capsule body");
    expect(result.normalizedTimeBracket.lower <= 0.75L &&
           result.normalizedTimeBracket.upper >= 0.75L,
           "body impact bracket encloses analytic normalized time 0.75");
    expect(result.normalizedTimeBracket.upper -
               result.normalizedTimeBracket.lower <= config.maximumBracketWidth,
           "body impact bracket respects configured width");
}


void testIntervalCapsuleImpactEnclosure() {
    const auto start = point(0.0L, -1.0L, 0.0L);
    const auto end = point(0.0L, 1.0L, 0.0L);
    const auto capsuleVelocity = point(0.0L, 0.0L, 0.0L);
    const NumericInterval duration{1.0L, 1.0L};
    RootIsolationConfig config{};
    config.maximumBracketWidth = 1.0e-8L;
    config.allowIntervalCoefficientProbe = true;
    const auto toi = queryIntervalSphereCapsuleToi(
        sphere(), start, end, capsuleVelocity, {0.25L, 0.25L},
        duration, config);
    expect(toi.status == RootIsolationStatus::RootBracket,
           "impact enclosure fixture obtains a certified TOI bracket");
    if (toi.status != RootIsolationStatus::RootBracket) return;
    const auto impact = encloseIntervalSphereCapsuleImpact(
        sphere(), start, end, capsuleVelocity, {0.25L, 0.25L},
        duration, toi);
    expect(impact.status == RootIsolationStatus::RootBracket,
           "impact enclosure propagates sphere and capsule without scalar time");
    if (impact.status != RootIsolationStatus::RootBracket) return;
    expect(impact.physicalTimeBracket.lower <= 0.75L &&
           impact.physicalTimeBracket.upper >= 0.75L,
           "physical impact time encloses analytic time");
    expect(impact.sphereAtImpact.motion.position.x.contains(0.5L) &&
           impact.sphereAtImpact.motion.velocity.x.contains(-2.0L),
           "sphere impact position and velocity enclose analytic state");
    expect(impact.capsuleStartAtImpact.y.contains(-1.0L) &&
           impact.capsuleEndAtImpact.y.contains(1.0L),
           "both capsule endpoints are propagated to impact");
    expect(impact.contact.normal.x.contains(1.0L) &&
           impact.contact.capsuleAxisPoint.x.contains(0.0L),
           "contact geometry encloses analytic normal and axis point");
}


IntervalAuthoritativeBodyState movingSphere(long double x, long double y,
                                             long double vx) {
    return {{point(x, y, 0.0L), point(vx, 0.0L, 0.0L)},
            point(0.0L, 0.0L, 0.0L), {1.0L, 1.0L}, {0.25L, 0.25L}};
}

void testCapImpactEnclosures() {
    const auto start = point(0.0L, 0.0L, 0.0L);
    const auto end = point(0.0L, 2.0L, 0.0L);
    const auto capsuleVelocity = point(0.0L, 0.0L, 0.0L);
    const NumericInterval duration{1.0L, 1.0L};
    RootIsolationConfig config{};
    config.maximumBracketWidth = 1.0e-8L;
    config.allowIntervalCoefficientProbe = true;

    const auto capAState = movingSphere(-1.9L, -0.3L, 2.0L);
    const auto capA = queryIntervalSphereCapsuleToi(
        capAState, start, end, capsuleVelocity, {0.25L, 0.25L},
        duration, config);
    expect(capA.status == RootIsolationStatus::RootBracket &&
           capA.feature == CapsuleFeatureRegion::CapA,
           "cap A fixture identifies the first endpoint feature");
    if (capA.status == RootIsolationStatus::RootBracket) {
        const auto impact = encloseIntervalSphereCapsuleImpact(
            capAState, start, end, capsuleVelocity, {0.25L, 0.25L},
            duration, capA);
        expect(impact.status == RootIsolationStatus::RootBracket,
               "cap A impact geometry is enclosed");
        if (impact.status == RootIsolationStatus::RootBracket) {
            expect(impact.physicalTimeBracket.lower <= 0.75L &&
                   impact.physicalTimeBracket.upper >= 0.75L,
                   "cap A physical time contains the independent analytic value");
            expect(impact.sphereAtImpact.motion.position.x.contains(-0.4L) &&
                   impact.sphereAtImpact.motion.position.y.contains(-0.3L),
                   "cap A sphere position contains the independent analytic impact");
            expect(impact.contact.normal.x.contains(-0.8L) &&
                   impact.contact.capsuleAxisPoint.y.contains(0.0L),
                   "cap A normal points away from endpoint A");
        }
    }

    const auto capBState = movingSphere(-1.9L, 2.3L, 2.0L);
    const auto capB = queryIntervalSphereCapsuleToi(
        capBState, start, end, capsuleVelocity, {0.25L, 0.25L},
        duration, config);
    expect(capB.status == RootIsolationStatus::RootBracket &&
           capB.feature == CapsuleFeatureRegion::CapB,
           "cap B fixture identifies the second endpoint feature");
    if (capB.status == RootIsolationStatus::RootBracket) {
        const auto impact = encloseIntervalSphereCapsuleImpact(
            capBState, start, end, capsuleVelocity, {0.25L, 0.25L},
            duration, capB);
        expect(impact.status == RootIsolationStatus::RootBracket,
               "cap B impact geometry is enclosed");
        if (impact.status == RootIsolationStatus::RootBracket) {
            expect(impact.physicalTimeBracket.lower <= 0.75L &&
                   impact.physicalTimeBracket.upper >= 0.75L,
                   "cap B physical time contains the independent analytic value");
            expect(impact.sphereAtImpact.motion.position.x.contains(-0.4L) &&
                   impact.sphereAtImpact.motion.position.y.contains(2.3L),
                   "cap B sphere position contains the independent analytic impact");
            expect(impact.contact.normal.x.contains(-0.8L) &&
                   impact.contact.capsuleAxisPoint.y.contains(2.0L),
                   "cap B normal points away from endpoint B");
        }
    }
}

void testNonPointIntervalImpactEnclosure() {
    auto uncertainSphere = sphere();
    uncertainSphere.motion.position.y = {-1.0e-6L, 1.0e-6L};
    const auto start = point(0.0L, -1.0L, 0.0L);
    const auto end = point(0.0L, 1.0L, 0.0L);
    const auto capsuleVelocity = point(0.0L, 0.0L, 0.0L);
    RootIsolationConfig config{};
    // The input enclosure represents a family of impact times, not one exact
    // root. Allow a bracket wide enough to contain that certified root spread.
    config.maximumBracketWidth = 1.0e-5L;
    config.allowIntervalCoefficientProbe = true;

    const auto toi = queryIntervalSphereCapsuleToi(
        uncertainSphere, start, end, capsuleVelocity, {0.25L, 0.25L},
        {1.0L, 1.0L}, config);
    expect(toi.status == RootIsolationStatus::RootBracket,
           "small non-point position enclosure retains a certified impact");
    if (toi.status != RootIsolationStatus::RootBracket) return;
    expect(toi.normalizedTimeBracket.lower <= 0.75L &&
           toi.normalizedTimeBracket.upper >= 0.75L,
           "non-point TOI bracket contains the nominal analytic impact");

    const auto impact = encloseIntervalSphereCapsuleImpact(
        uncertainSphere, start, end, capsuleVelocity, {0.25L, 0.25L},
        {1.0L, 1.0L}, toi);
    expect(impact.status == RootIsolationStatus::RootBracket,
           "non-point impact state and contact geometry remain enclosed");
    if (impact.status == RootIsolationStatus::RootBracket) {
        expect(impact.sphereAtImpact.motion.position.y.lower <= -1.0e-6L &&
               impact.sphereAtImpact.motion.position.y.upper >= 1.0e-6L,
               "impact position preserves the full initial y enclosure");
        expect(impact.contact.normal.y.lower <= -1.0e-6L &&
               impact.contact.normal.y.upper >= 1.0e-6L,
               "impact normal preserves uncertainty in the contact direction");
    }
}

void testQueryFailsClosedForInitialTangencyAndFeatureBoundary() {
    const auto start = point(0.0L, -1.0L, 0.0L);
    const auto end = point(0.0L, 1.0L, 0.0L);
    const auto stationaryCapsule = point(0.0L, 0.0L, 0.0L);
    RootIsolationConfig config{};
    config.maximumBracketWidth = 1.0e-8L;
    config.allowIntervalCoefficientProbe = true;

    auto tangent = movingSphere(0.5L, 0.0L, -1.0L);
    const auto tangentResult = queryIntervalSphereCapsuleToi(
        tangent, start, end, stationaryCapsule, {0.25L, 0.25L},
        {1.0L, 1.0L}, config);
    expect(tangentResult.status == RootIsolationStatus::Uncertain,
           "initial tangency is not silently classified as hit or no-hit");

    auto boundary = movingSphere(2.0L, -1.0L, -1.0L);
    const auto boundaryResult = queryIntervalSphereCapsuleToi(
        boundary, start, end, stationaryCapsule, {0.25L, 0.25L},
        {1.0L, 1.0L}, config);
    expect(boundaryResult.status == RootIsolationStatus::Uncertain,
           "initial cap/body feature boundary remains unresolved");
}

void testIntervalInputsRemainEnclosures() {
    auto uncertainSphere = sphere();
    uncertainSphere.motion.position.x = {1.9L, 2.1L};
    const auto result = buildIntervalSphereCapsuleFeaturePolynomials(
        uncertainSphere, point(0.0L, -1.0L, 0.0L), point(0.0L, 1.0L, 0.0L),
        point(0.0L, 0.0L, 0.0L), {0.24L, 0.26L}, {0.9L, 1.1L});
    expect(result.has_value(), "non-point input enclosures remain supported");
    if (!result) return;
    expect(result->capA[0].contains(4.75L),
           "initial cap clearance contains the nominal exact value");
    expect(result->capA[1].isValid() && result->capA[2].isValid(),
           "uncertain velocity and duration propagate to valid coefficients");
}
}
int main() {
    if (!intervalEnvironmentSupported()) return 1;
    testFeaturePolynomialConstruction();
    testWholeBracketFeatureClassification();
    testFeatureRootIsolation();
    testIntervalCapsuleImpactEnclosure();
    testCapImpactEnclosures();
    testNonPointIntervalImpactEnclosure();
    testQueryFailsClosedForInitialTangencyAndFeatureBoundary();
    testIntervalInputsRemainEnclosures();
    if (failures != 0) return 1;
    std::cout << "All interval sphere-capsule polynomial tests passed\n";
    return 0;
}
