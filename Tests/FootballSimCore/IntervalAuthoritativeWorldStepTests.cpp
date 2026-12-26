#include "FootballSimCore/IntervalAuthoritativeWorldStep.h"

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

IntervalAuthoritativeBodyState stationaryBody() {
    return {{point(0.0L, 0.0L, 5.0L), point(0.0L, 0.0L, 0.0L)},
            point(0.0L, 0.0L, 0.0L), {1.0L, 1.0L}, {0.25L, 0.25L}};
}

void testEmptyColliderInventoryCompletesZeroDurationStep() {
    IntervalWorldStepInput input{};
    input.ballId = 1;
    input.durationSeconds = {0.0L, 0.0L};
    input.bodies = {{1, stationaryBody()}};
    input.maxContactIterations = 4;

    const auto result = stepIntervalAuthoritativeWorld(input);
    expect(result.status == IntervalWorldStepStatus::Completed,
           "empty eligible collider inventory completes a zero-duration step");
    expect(result.bodies.size() == 1 && result.events.empty(),
           "no-event step preserves body and emits no contact event");
    expect(result.time.elapsedSeconds.contains(0.0L) &&
           result.time.remainingSeconds.contains(0.0L),
           "completed zero-duration step closes the time ledger");
}

void testInvalidDuplicateColliderIdsRejected() {
    IntervalWorldStepInput input{};
    input.ballId = 1;
    input.durationSeconds = {0.0L, 0.0L};
    input.bodies = {{1, stationaryBody()}};
    input.maxContactIterations = 4;
    const IntervalCapsuleState capsule{point(2.0L, -1.0L, 0.0L),
                                       point(2.0L, 1.0L, 0.0L),
                                       {0.5L, 0.5L}};
    input.capsules = {
        {7, capsule, point(0.0L, 0.0L, 0.0L), {0.5L, 0.5L}, {0.0L, 0.0L}},
        {7, capsule, point(0.0L, 0.0L, 0.0L), {0.5L, 0.5L}, {0.0L, 0.0L}}
    };

    const auto result = stepIntervalAuthoritativeWorld(input);
    expect(result.status == IntervalWorldStepStatus::InvalidInput,
           "duplicate eligible collider IDs are rejected before stepping");
    expect(result.events.empty(),
           "invalid world inventory cannot publish contact events");
}

void testLinkedCapsuleAndDynamicBodyCompleteNoEventStep() {
    IntervalWorldStepInput input{};
    input.ballId = 1;
    input.durationSeconds = {0.0L, 0.0L};
    input.bodies = {{1, stationaryBody()}, {7, stationaryBody()}};
    input.maxContactIterations = 4;
    input.capsules = {{
        7,
        {point(2.0L, -1.0L, 0.0L), point(2.0L, 1.0L, 0.0L),
         {0.5L, 0.5L}},
        point(0.0L, 0.0L, 0.0L),
        {0.5L, 0.5L},
        {0.0L, 0.0L}
    }};

    const auto result = stepIntervalAuthoritativeWorld(input);
    expect(result.status == IntervalWorldStepStatus::Completed,
           "linked dynamic capsule with matching constant body motion completes");
    expect(result.capsules.size() == 1 && result.events.empty(),
           "capsule is retained and no unsupported event is invented");
}

void testBallMustResolveExactlyOnce() {
    IntervalWorldStepInput input{};
    input.ballId = 1;
    input.durationSeconds = {0.0L, 0.0L};
    input.bodies = {{2, stationaryBody()}};
    input.maxContactIterations = 4;

    const auto result = stepIntervalAuthoritativeWorld(input);
    expect(result.status == IntervalWorldStepStatus::InvalidInput,
           "missing ball identity is rejected");
}
}  // namespace

int main() {
    if (!intervalEnvironmentSupported()) return 1;
    testEmptyColliderInventoryCompletesZeroDurationStep();
    testInvalidDuplicateColliderIdsRejected();
    testLinkedCapsuleAndDynamicBodyCompleteNoEventStep();
    testBallMustResolveExactlyOnce();
    if (failures != 0) return 1;
    std::cout << "All interval authoritative WorldStep coordinator tests passed\n";
    return 0;
}
