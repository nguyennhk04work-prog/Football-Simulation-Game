#include "FootballSimCore/IntervalKinematics.h"

#include <cmath>
#include <iostream>
#include <limits>
#include <string_view>

using namespace footballsim::detail;
using footballsim::Vec3;

namespace {
int failures = 0;

void expect(bool value, std::string_view message) {
    if (!value) {
        ++failures;
        std::cerr << "FAIL: " << message << '\n';
    }
}

void testPointConversionPreservesRepresentedInputs() {
    const auto point = pointIntervalVector({1.25, -2.5, 0.125});
    expect(point.has_value(), "finite Vec3 converts to point intervals");
    if (point) {
        expect(point->x.contains(1.25L) && point->x.lower == 1.25L &&
               point->x.upper == 1.25L,
               "x point interval exactly represents its double input");
        expect(point->y.contains(-2.5L) && point->y.lower == -2.5L &&
               point->y.upper == -2.5L,
               "y point interval exactly represents its double input");
        expect(point->z.contains(0.125L) && point->z.lower == 0.125L &&
               point->z.upper == 0.125L,
               "z point interval exactly represents its double input");
    }
    expect(!pointIntervalVector({NAN, 0.0, 0.0}),
           "non-finite point input is rejected");
}

void testPropagationEnclosesBothTimeEndpoints() {
    const IntervalVector3 position{{1.0L, 1.0L}, {2.0L, 2.0L}, {3.0L, 3.0L}};
    const IntervalVector3 velocity{{4.0L, 4.0L}, {-2.0L, -2.0L}, {0.5L, 0.5L}};
    const IntervalVector3 acceleration{{2.0L, 2.0L}, {4.0L, 4.0L}, {-8.0L, -8.0L}};
    const auto result = propagateConstantAcceleration(
        position, velocity, acceleration, {0.25L, 0.5L});
    expect(result.has_value(), "finite TOI bracket propagates successfully");
    if (!result) return;

    const long double times[] = {0.25L, 0.375L, 0.5L};
    for (const long double t : times) {
        const long double expectedX = 1.0L + 4.0L*t + 0.5L*2.0L*t*t;
        const long double expectedY = 2.0L - 2.0L*t + 0.5L*4.0L*t*t;
        const long double expectedZ = 3.0L + 0.5L*t - 0.5L*8.0L*t*t;
        const long double expectedVx = 4.0L + 2.0L*t;
        const long double expectedVy = -2.0L + 4.0L*t;
        const long double expectedVz = 0.5L - 8.0L*t;
        expect(result->position.x.contains(expectedX),
               "x position encloses analytic endpoint");
        expect(result->position.y.contains(expectedY),
               "y position encloses analytic endpoint");
        expect(result->position.z.contains(expectedZ),
               "z position encloses analytic endpoint");
        expect(result->velocity.x.contains(expectedVx),
               "x velocity encloses analytic endpoint");
        expect(result->velocity.y.contains(expectedVy),
               "y velocity encloses analytic endpoint");
        expect(result->velocity.z.contains(expectedVz),
               "z velocity encloses analytic endpoint");
    }
}

void testDenseTimeSamplingAndIntervalInputs() {
    const IntervalVector3 position{{0.9L, 1.1L}, {-2.1L, -1.9L}, {2.9L, 3.1L}};
    const IntervalVector3 velocity{{3.9L, 4.1L}, {-2.1L, -1.9L}, {0.4L, 0.6L}};
    const IntervalVector3 acceleration{{1.9L, 2.1L}, {3.9L, 4.1L}, {-8.1L, -7.9L}};
    const auto result = propagateConstantAcceleration(
        position, velocity, acceleration, {0.1L, 0.9L});
    expect(result.has_value(), "non-singleton state intervals propagate");
    if (!result) return;
    for (int i = 0; i <= 100; ++i) {
        const long double t = 0.1L + 0.008L * static_cast<long double>(i);
        for (int p = 0; p <= 4; ++p) {
            const long double alpha = 0.25L * static_cast<long double>(p);
            const long double x0 = 0.9L + 0.2L * alpha;
            const long double vx = 3.9L + 0.2L * alpha;
            const long double ax = 1.9L + 0.2L * alpha;
            const long double x = x0 + vx*t + 0.5L*ax*t*t;
            const long double y0 = -2.1L + 0.2L * alpha;
            const long double vy = -2.1L + 0.2L * alpha;
            const long double ay = 3.9L + 0.2L * alpha;
            const long double y = y0 + vy*t + 0.5L*ay*t*t;
            expect(result->position.x.contains(x),
                   "dense x trajectory samples remain enclosed");
            expect(result->position.y.contains(y),
                   "dense y trajectory samples remain enclosed");
        }
    }
}

void testTranslatingCapsuleEndpointEnclosures() {
    const IntervalVector3 endpointA{{1.0L, 1.0L}, {2.0L, 2.0L}, {3.0L, 3.0L}};
    const IntervalVector3 endpointB{{-1.0L, -1.0L}, {4.0L, 4.0L}, {0.0L, 0.0L}};
    const IntervalVector3 velocity{{2.0L, 2.0L}, {-3.0L, -3.0L}, {0.5L, 0.5L}};
    const NumericInterval time{0.2L, 0.7L};
    const auto a = propagateLinearPosition(endpointA, velocity, time);
    const auto b = propagateLinearPosition(endpointB, velocity, time);
    expect(a.has_value() && b.has_value(),
           "both translating capsule endpoints obtain enclosures");
    if (a) {
        expect(a->x.contains(1.4L) && a->x.contains(2.4L),
               "capsule endpoint A x encloses both time bounds");
        expect(a->y.contains(-0.1L) && a->y.contains(1.4L),
               "capsule endpoint A y encloses both time bounds");
    }
    if (b) {
        expect(b->x.contains(-0.6L) && b->x.contains(0.4L),
               "capsule endpoint B x encloses both time bounds");
        expect(b->z.contains(0.1L) && b->z.contains(0.35L),
               "capsule endpoint B z encloses both time bounds");
    }
    expect(!propagateLinearPosition(endpointA, velocity, {-0.1L, 0.2L}),
           "negative time is rejected for translating endpoints");
}

void testStableCapsuleContactGeometryIsEnclosed() {
    const IntervalVector3 center{{0.999L, 1.001L}, {-0.001L, 0.001L},
                                 {-0.001L, 0.001L}};
    const IntervalVector3 start{{0.0L, 0.0L}, {0.0L, 0.0L}, {-1.0L, -1.0L}};
    const IntervalVector3 end{{0.0L, 0.0L}, {0.0L, 0.0L}, {1.0L, 1.0L}};
    const auto contact = encloseSphereCapsuleContactGeometry(
        center, start, end, {0.249L, 0.251L});
    expect(contact.has_value(),
           "stable cylinder feature produces interval contact geometry");
    if (contact) {
        expect(contact->normal.x.contains(1.0L) &&
               contact->normal.y.contains(0.0L) &&
               contact->normal.z.contains(0.0L),
               "normal enclosure contains exact radial normal");
        expect(contact->capsuleSurfacePoint.x.contains(0.25L) &&
               contact->capsuleSurfacePoint.y.contains(0.0L) &&
               contact->capsuleSurfacePoint.z.contains(0.0L),
               "capsule surface-point enclosure contains exact contact");
    }
}

void testCapsuleFeatureTransitionFailsClosed() {
    const IntervalVector3 center{{-0.1L, 0.1L}, {-0.001L, 0.001L},
                                 {0.999L, 1.001L}};
    const IntervalVector3 start{{0.0L, 0.0L}, {0.0L, 0.0L}, {0.0L, 0.0L}};
    const IntervalVector3 end{{0.0L, 0.0L}, {0.0L, 0.0L}, {1.0L, 1.0L}};
    expect(!encloseSphereCapsuleContactGeometry(
               center, start, end, {0.25L, 0.25L}),
           "projection interval crossing a feature boundary fails closed");
}

void testPhysicalToiErrorBoundsEncloseAnalyticVariation() {
    const IntervalVector3 velocity{{3.0L, 3.0L}, {4.0L, 4.0L}, {0.0L, 0.0L}};
    const IntervalVector3 acceleration{{0.0L, 0.0L}, {0.0L, 0.0L}, {2.0L, 2.0L}};
    const auto bounds = enclosePhysicalToiErrorBounds(
        velocity, acceleration, {0.1L, 0.1L});
    expect(bounds.has_value(), "finite physical TOI uncertainty obtains bounds");
    if (!bounds) return;
    expect(bounds->positionMagnitude.isValid() &&
           bounds->positionMagnitude.lower >= 0.0L &&
           bounds->positionMagnitude.upper >= 0.501L,
           "position error bound encloses ||v||h + 0.5||a||h^2");
    expect(bounds->velocityMagnitude.isValid() &&
           bounds->velocityMagnitude.lower >= 0.0L &&
           bounds->velocityMagnitude.upper >= 0.2L,
           "velocity error bound encloses ||a||h");
}

void testPhysicalToiErrorBoundsHandleIntervalSignsAndRejectInvalidTime() {
    const IntervalVector3 velocity{{-3.1L, 3.1L}, {-0.1L, 0.1L}, {-2.0L, -1.0L}};
    const IntervalVector3 acceleration{{-1.0L, 1.0L}, {-2.0L, 2.0L}, {0.0L, 0.0L}};
    const auto bounds = enclosePhysicalToiErrorBounds(
        velocity, acceleration, {0.0L, 0.25L});
    expect(bounds.has_value(),
           "norm bounds remain valid when vector components cross zero");
    if (bounds) {
        expect(bounds->positionMagnitude.lower >= 0.0L &&
               bounds->velocityMagnitude.lower >= 0.0L,
               "physical uncertainty magnitudes are non-negative");
    }
    expect(!enclosePhysicalToiErrorBounds(
               velocity, acceleration, {-0.01L, 0.25L}),
           "negative TOI half-width is rejected");
    expect(!enclosePhysicalToiErrorBounds(
               velocity, acceleration, {0.0L, std::numeric_limits<long double>::infinity()}),
           "non-finite TOI half-width is rejected");
}


void testImpactStateFromToiBracketEnclosesWholeBracket() {
    const Vec3 p{1.0, -2.0, 0.5};
    const Vec3 v{3.0, 4.0, -1.0};
    const Vec3 a{2.0, -4.0, 6.0};
    const auto impact = encloseImpactStateFromToiBracket(p, v, a, 2.0, 0.2L, 0.4L);
    expect(impact.has_value(), "valid normalized TOI bracket produces impact-state enclosure");
    if (!impact) return;
    for (int i = 0; i <= 100; ++i) {
        const long double fraction = 0.2L + 0.002L * static_cast<long double>(i);
        const long double time = 2.0L * fraction;
        const long double px = 1.0L + 3.0L*time + time*time;
        const long double py = -2.0L + 4.0L*time - 2.0L*time*time;
        const long double pz = 0.5L - time + 3.0L*time*time;
        const long double vx = 3.0L + 2.0L*time;
        const long double vy = 4.0L - 4.0L*time;
        const long double vz = -1.0L + 6.0L*time;
        expect(impact->position.x.contains(px) && impact->position.y.contains(py) &&
               impact->position.z.contains(pz), "impact position encloses every sampled TOI");
        expect(impact->velocity.x.contains(vx) && impact->velocity.y.contains(vy) &&
               impact->velocity.z.contains(vz), "impact velocity encloses every sampled TOI");
    }
}
void testImpactStateFromToiBracketRejectsInvalidFractions() {
    const Vec3 zero{};
    expect(!encloseImpactStateFromToiBracket(zero, zero, zero, 1.0, -0.1L, 0.2L),
           "negative normalized TOI fraction is rejected");
    expect(!encloseImpactStateFromToiBracket(zero, zero, zero, 1.0, 0.8L, 0.7L),
           "reversed normalized TOI bracket is rejected");
    expect(!encloseImpactStateFromToiBracket(zero, zero, zero, 1.0, 0.2L, 1.1L),
           "TOI fraction above one is rejected");
    expect(!encloseImpactStateFromToiBracket(zero, zero, zero, -1.0, 0.0L, 1.0L),
           "negative step duration is rejected");
}

void testZeroDurationPreservesState() {
    const IntervalVector3 position{{1.0L, 1.0L}, {-2.0L, -2.0L}, {3.0L, 3.0L}};
    const IntervalVector3 velocity{{4.0L, 4.0L}, {5.0L, 5.0L}, {-6.0L, -6.0L}};
    const IntervalVector3 acceleration{{7.0L, 7.0L}, {-8.0L, -8.0L}, {9.0L, 9.0L}};
    const auto result = propagateConstantAcceleration(
        position, velocity, acceleration, {0.0L, 0.0L});
    expect(result.has_value(), "zero-duration interval is supported");
    if (result) {
        expect(result->position.x.contains(1.0L) &&
               result->position.y.contains(-2.0L) &&
               result->position.z.contains(3.0L),
               "zero-duration position encloses initial position");
        expect(result->velocity.x.contains(4.0L) &&
               result->velocity.y.contains(5.0L) &&
               result->velocity.z.contains(-6.0L),
               "zero-duration velocity encloses initial velocity");
    }
}

void testInvalidAndNegativeTimeFailClosed() {
    const IntervalVector3 point{{1.0L, 1.0L}, {2.0L, 2.0L}, {3.0L, 3.0L}};
    expect(!propagateConstantAcceleration(point, point, point, {-0.1L, 0.2L}),
           "time interval containing negative physical time is rejected");
    expect(!propagateConstantAcceleration(point, point, point, {2.0L, 1.0L}),
           "reversed time interval is rejected");
    const IntervalVector3 invalid{{1.0L, -1.0L}, {2.0L, 2.0L}, {3.0L, 3.0L}};
    expect(!propagateConstantAcceleration(invalid, point, point, {0.0L, 1.0L}),
           "invalid state interval is rejected");
}

void testOverflowFailsClosed() {
    const long double maximum = std::numeric_limits<long double>::max();
    const IntervalVector3 position{{maximum, maximum}, {0.0L, 0.0L}, {0.0L, 0.0L}};
    const IntervalVector3 zero{{0.0L, 0.0L}, {0.0L, 0.0L}, {0.0L, 0.0L}};
    expect(!propagateConstantAcceleration(position, zero, zero, {0.0L, 0.0L}),
           "outward overflow in propagated position fails closed");
}
}  // namespace

int main() {
    if (!intervalEnvironmentSupported()) {
        std::cerr << "Interval environment unsupported; certified kinematics test cannot run\n";
        return 1;
    }
    testPointConversionPreservesRepresentedInputs();
    testPropagationEnclosesBothTimeEndpoints();
    testStableCapsuleContactGeometryIsEnclosed();
    testCapsuleFeatureTransitionFailsClosed();
    testPhysicalToiErrorBoundsEncloseAnalyticVariation();
    testPhysicalToiErrorBoundsHandleIntervalSignsAndRejectInvalidTime();
    testImpactStateFromToiBracketEnclosesWholeBracket();
    testImpactStateFromToiBracketRejectsInvalidFractions();
    testDenseTimeSamplingAndIntervalInputs();
    testTranslatingCapsuleEndpointEnclosures();
    testZeroDurationPreservesState();
    testInvalidAndNegativeTimeFailClosed();
    testOverflowFailsClosed();
    if (failures != 0) {
        std::cerr << failures << " interval kinematics test(s) failed\n";
        return 1;
    }
    std::cout << "All interval kinematics tests passed\n";
    return 0;
}
