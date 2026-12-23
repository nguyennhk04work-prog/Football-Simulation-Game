#include "FootballSimCore/IntervalKinematics.h"

#include <cmath>
#include <iostream>
#include <limits>
#include <string_view>

using namespace footballsim::detail;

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
