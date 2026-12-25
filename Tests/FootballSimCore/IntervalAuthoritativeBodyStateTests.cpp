#include "FootballSimCore/IntervalAuthoritativeBodyState.h"

#include <iostream>
#include <limits>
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

IntervalAuthoritativeBodyState makeBody() {
    return {
        {{{1.0L, 1.0L}, {2.0L, 2.0L}, {3.0L, 3.0L}},
         {{4.0L, 4.0L}, {-2.0L, -2.0L}, {0.5L, 0.5L}}},
        {{2.0L, 2.0L}, {4.0L, 4.0L}, {-8.0L, -8.0L}},
        {0.5L, 0.5L},
        {0.25L, 0.25L}
    };
}

void testFreeFlightKeepsStateEnclosedAndPhysicalProperties() {
    const auto body = makeBody();
    const auto next = advanceIntervalAuthoritativeBody(body, {0.25L, 0.5L});
    expect(next.has_value(), "valid body advances over a physical-time interval");
    if (!next) return;

    for (const long double t : {0.25L, 0.375L, 0.5L}) {
        expect(next->motion.position.x.contains(1.0L + 4.0L*t + t*t),
               "x position encloses analytic free flight");
        expect(next->motion.position.y.contains(2.0L - 2.0L*t + 2.0L*t*t),
               "y position encloses analytic free flight");
        expect(next->motion.position.z.contains(3.0L + 0.5L*t - 4.0L*t*t),
               "z position encloses analytic free flight");
        expect(next->motion.velocity.x.contains(4.0L + 2.0L*t),
               "x velocity encloses analytic free flight");
        expect(next->motion.velocity.y.contains(-2.0L + 4.0L*t),
               "y velocity encloses analytic free flight");
        expect(next->motion.velocity.z.contains(0.5L - 8.0L*t),
               "z velocity encloses analytic free flight");
    }
    expect(next->inverseMass.lower == body.inverseMass.lower &&
           next->inverseMass.upper == body.inverseMass.upper,
           "inverse mass is preserved exactly across free flight");
    expect(next->radius.lower == body.radius.lower &&
           next->radius.upper == body.radius.upper,
           "collision radius is preserved exactly across free flight");
    expect(next->acceleration.x.lower == body.acceleration.x.lower &&
           next->acceleration.z.upper == body.acceleration.z.upper,
           "acceleration enclosure is preserved across free flight");
}

void testInvalidBodyPropertiesFailClosed() {
    auto body = makeBody();
    body.inverseMass = {-0.1L, 0.1L};
    expect(!body.isValid(), "negative inverse-mass enclosure is invalid");
    expect(!advanceIntervalAuthoritativeBody(body, {0.0L, 0.1L}),
           "invalid inverse mass prevents state transition");

    body = makeBody();
    body.radius = {0.0L, 0.25L};
    expect(!body.isValid(), "radius enclosure touching zero is invalid");

    body = makeBody();
    body.radius = {0.25L, 0.2L};
    expect(!body.isValid(), "reversed radius interval is invalid");

    body = makeBody();
    body.inverseMass = {0.0L, 0.0L};
    expect(body.isValid(), "exact zero inverse mass represents an immovable body");
}

void testInvalidTimeAndOverflowFailClosed() {
    const auto body = makeBody();
    expect(!advanceIntervalAuthoritativeBody(body, {-0.01L, 0.1L}),
           "negative physical time is rejected");
    expect(!advanceIntervalAuthoritativeBody(body, {0.2L, 0.1L}),
           "reversed physical-time interval is rejected");

    auto overflow = makeBody();
    const long double maximum = std::numeric_limits<long double>::max();
    overflow.motion.position.x = {maximum, maximum};
    overflow.motion.velocity.x = {0.0L, 0.0L};
    overflow.acceleration.x = {0.0L, 0.0L};
    expect(!advanceIntervalAuthoritativeBody(overflow, {0.0L, 0.0L}),
           "outward-rounding overflow fails closed");
}
}  // namespace

int main() {
    if (!intervalEnvironmentSupported()) {
        std::cerr << "Unsupported interval environment; refusing uncertified test execution\n";
        return 1;
    }
    testFreeFlightKeepsStateEnclosedAndPhysicalProperties();
    testInvalidBodyPropertiesFailClosed();
    testInvalidTimeAndOverflowFailClosed();
    if (failures != 0) {
        std::cerr << failures << " interval authoritative state test(s) failed\n";
        return 1;
    }
    std::cout << "All interval authoritative state tests passed\n";
    return 0;
}
