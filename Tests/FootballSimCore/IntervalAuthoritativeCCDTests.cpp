#include "FootballSimCore/IntervalAuthoritativeCCD.h"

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
                  << static_cast<int>(result.status) << '\\n';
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
    testAmbiguousAndInvalidInputsFailClosed();
    if (failures != 0) return 1;
    std::cout << "All interval authoritative CCD tests passed\n";
    return 0;
}
