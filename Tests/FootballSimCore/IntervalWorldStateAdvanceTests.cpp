#include "FootballSimCore/IntervalWorldStateAdvance.h"

#include <iostream>
#include <limits>
#include <string_view>
#include <vector>

using namespace footballsim::detail;

namespace {
int failures = 0;

void expect(bool condition, std::string_view message) {
    if (!condition) {
        ++failures;
        std::cerr << "FAIL: " << message << '\n';
    }
}

IntervalAuthoritativeBodyState bodyAt(long double x, long double vx,
                                      long double ax, long double inverseMass) {
    return {
        {{{x, x}, {0.0L, 0.0L}, {0.0L, 0.0L}},
         {{vx, vx}, {0.0L, 0.0L}, {0.0L, 0.0L}}},
        {{ax, ax}, {0.0L, 0.0L}, {0.0L, 0.0L}},
        {inverseMass, inverseMass},
        {0.25L, 0.25L}
    };
}

void testAdvancesAllBodiesOverSameTimeEnclosure() {
    const std::vector<IntervalAuthoritativeBodyState> bodies{
        bodyAt(0.0L, 2.0L, 0.0L, 1.0L),
        bodyAt(10.0L, -1.0L, 2.0L, 0.5L)
    };
    const auto result = advanceIntervalAuthoritativeBodies(bodies, {0.5L, 1.0L});
    expect(result.status == IntervalWorldAdvanceStatus::Advanced,
           "all valid bodies advance successfully");
    expect(result.bodies.size() == 2U, "body collection size is preserved");
    if (result.status != IntervalWorldAdvanceStatus::Advanced) return;

    for (const long double t : {0.5L, 0.75L, 1.0L}) {
        expect(result.bodies[0].motion.position.x.contains(2.0L * t),
               "first body position encloses analytic free flight");
        expect(result.bodies[1].motion.position.x.contains(
                   10.0L - t + t * t),
               "second body position encloses analytic accelerated free flight");
        expect(result.bodies[1].motion.velocity.x.contains(-1.0L + 2.0L * t),
               "second body velocity encloses analytic free flight");
    }
    expect(result.bodies[0].inverseMass.lower == 1.0L &&
           result.bodies[1].inverseMass.lower == 0.5L,
           "mass properties remain attached to their bodies");
}

void testFailureDoesNotPublishPartiallyAdvancedCollection() {
    auto valid = bodyAt(0.0L, 1.0L, 0.0L, 1.0L);
    auto overflowing = bodyAt(1.0L, 0.0L, 0.0L, 1.0L);
    const long double maximum = std::numeric_limits<long double>::max();
    overflowing.motion.position.x = {maximum, maximum};
    const std::vector<IntervalAuthoritativeBodyState> bodies{valid, overflowing};

    const auto result = advanceIntervalAuthoritativeBodies(bodies, {0.0L, 0.0L});
    expect(result.status == IntervalWorldAdvanceStatus::Uncertain,
           "arithmetic failure in one body fails the complete world advance");
    expect(result.bodies.size() == bodies.size(),
           "failed transaction retains original collection size");
    expect(result.bodies[0].motion.position.x.lower ==
               bodies[0].motion.position.x.lower &&
           result.bodies[0].motion.position.x.upper ==
               bodies[0].motion.position.x.upper,
           "earlier successfully computed body is not partially committed");
    expect(result.bodies[1].motion.position.x.lower ==
               bodies[1].motion.position.x.lower,
           "failing body's original state is retained");
}

void testInvalidInputIsRejectedBeforeAdvancement() {
    const std::vector<IntervalAuthoritativeBodyState> bodies{
        bodyAt(0.0L, 1.0L, 0.0L, 1.0L)
    };
    const auto invalidTime = advanceIntervalAuthoritativeBodies(bodies, {-0.1L, 0.2L});
    expect(invalidTime.status == IntervalWorldAdvanceStatus::InvalidInput,
           "negative physical time is invalid");

    auto invalidBody = bodyAt(0.0L, 1.0L, 0.0L, 1.0L);
    invalidBody.inverseMass = {-0.1L, 0.5L};
    const auto invalidState = advanceIntervalAuthoritativeBodies(
        {invalidBody}, {0.0L, 0.1L});
    expect(invalidState.status == IntervalWorldAdvanceStatus::InvalidInput,
           "invalid member prevents whole-world advancement");
}

void testEmptyWorldIsAValidNoOp() {
    const auto result = advanceIntervalAuthoritativeBodies({}, {0.0L, 1.0L});
    expect(result.status == IntervalWorldAdvanceStatus::Advanced &&
           result.bodies.empty(),
           "empty body collection is a valid transactional no-op");
}
}  // namespace

int main() {
    if (!intervalEnvironmentSupported()) {
        std::cerr << "Unsupported interval environment; refusing uncertified test execution\n";
        return 1;
    }
    testAdvancesAllBodiesOverSameTimeEnclosure();
    testFailureDoesNotPublishPartiallyAdvancedCollection();
    testInvalidInputIsRejectedBeforeAdvancement();
    testEmptyWorldIsAValidNoOp();
    if (failures != 0) return 1;
    std::cout << "All interval world-state advance tests passed\n";
    return 0;
}
