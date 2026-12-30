#include "FootballSimCore/PerceptionSensor.h"

#include <cmath>
#include <cstdlib>
#include <iostream>
#include <stdexcept>
#include <vector>

using namespace footballsim;

namespace {
void require(bool condition, const char* message) {
    if (!condition) throw std::runtime_error(message);
}
void testRangeAndFieldOfView() {
    PerceptionSensor sensor({10.0, 1.5707963267948966});
    const PerceptionObserver observer{1, {0.0, 0.0}, 0.0};
    const std::vector<PerceptionTarget> targets{
        {2, 1, {5.0, 0.0}, {0.0, 0.0}, 0.3},
        {3, 1, {0.0, 5.0}, {0.0, 0.0}, 0.3},
        {4, 1, {11.0, 0.0}, {0.0, 0.0}, 0.3},
        {1, 0, {1.0, 0.0}, {0.0, 0.0}, 0.3}
    };
    const auto seen = sensor.observe(observer, targets, {}, 2.0);
    require(seen.size() == 1 && seen[0].entityId == 2, "range/FOV/self filtering failed");
    require(seen[0].observedAtSeconds == 2.0, "observation timestamp not propagated");
}
void testOcclusionAndDeterministicOrdering() {
    PerceptionSensor sensor({20.0, 6.28318530717958647692});
    const PerceptionObserver observer{1, {0.0, 0.0}, 0.0};
    const std::vector<PerceptionTarget> targets{
        {9, 1, {8.0, 0.0}, {1.0, 0.0}, 0.3},
        {4, 0, {4.0, 2.0}, {0.0, 0.0}, 0.3},
        {7, 1, {0.0, 5.0}, {0.0, 0.0}, 0.3}
    };
    const std::vector<PerceptionOccluder> occluders{{{2.0, 0.0}, 0.5}};
    const auto seen = sensor.observe(observer, targets, occluders, 1.0);
    require(seen.size() == 2, "occlusion should hide only the target behind blocker");
    require(seen[0].entityId == 4 && seen[1].entityId == 7,
            "observations must be sorted by entity ID");
}
void testInvalidInputsRejected() {
    bool threw = false;
    try { PerceptionSensor invalid({0.0, 1.0}); } catch (const std::invalid_argument&) { threw = true; }
    require(threw, "zero range must be rejected");
    PerceptionSensor sensor({10.0, 1.0});
    threw = false;
    try {
        (void)sensor.observe({1, {0.0, 0.0}, 0.0}, {}, {{{1.0, 1.0}, -1.0}}, 0.0);
    } catch (const std::invalid_argument&) { threw = true; }
    require(threw, "negative occluder radius must be rejected");
}
}

int main() {
    try {
        testRangeAndFieldOfView();
        testOcclusionAndDeterministicOrdering();
        testInvalidInputsRejected();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
