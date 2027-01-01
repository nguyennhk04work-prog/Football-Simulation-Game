#include "FootballSimCore/PerceptionMemory.h"

#include <cmath>
#include <exception>
#include <iostream>
#include <limits>
#include <string_view>
#include <vector>

using footballsim::EntityObservation;
using footballsim::PerceptionMemory;
using footballsim::PerceptionMemoryConfig;

namespace {
int failures = 0;
void expect(bool condition, std::string_view message) {
    if (!condition) {
        ++failures;
        std::cerr << "FAIL: " << message << '\n';
    }
}
void near(double actual, double expected, std::string_view message) {
    expect(std::abs(actual - expected) < 1e-9, message);
}
template <typename F>
void throws(F&& function, std::string_view message) {
    try { function(); expect(false, message); }
    catch (const std::exception&) {}
}

void testObservationAndLookup() {
    PerceptionMemory memory;
    memory.update(1.0, {{7U, 0U, {3.0, 4.0}, {1.0, 0.0}, 1.0, 0.9}});
    const auto* belief = memory.find(7U);
    expect(belief != nullptr, "observed entity is remembered");
    expect(belief->currentlyObserved, "fresh observation is marked current");
    near(belief->estimatedPosition.x, 3.0, "observed position is retained");
    near(belief->confidence, 0.9, "observation confidence is retained");
    expect(memory.find(8U) == nullptr, "unobserved entity is not invented");
}

void testLimitedPredictionAndConfidenceDecay() {
    PerceptionMemory memory({3.0, 0.5, 0.2});
    memory.update(1.0, {{4U, 1U, {0.0, 0.0}, {2.0, 0.0}, 1.0, 1.0}});
    memory.update(1.25, {});
    const auto* belief = memory.find(4U);
    expect(belief != nullptr && !belief->currentlyObserved, "unseen entity remains a remembered belief");
    near(belief->estimatedPosition.x, 0.5, "position extrapolation uses bounded constant velocity");
    near(belief->confidence, 0.95, "confidence decays with elapsed time");
    memory.update(2.0, {});
    near(memory.find(4U)->estimatedPosition.x, 1.0, "prediction stops at configured horizon");
}

void testExpiredBeliefIsRemoved() {
    PerceptionMemory memory({1.0, 0.5, 0.5});
    memory.update(0.0, {{1U, 0U, {}, {1.0, 0.0}, 0.0, 1.0}});
    memory.update(1.01, {});
    expect(memory.find(1U) == nullptr, "belief older than memory window expires");
}

void testInputOrderDoesNotAffectBeliefOrder() {
    PerceptionMemory memory;
    memory.update(1.0, {
        {9U, 0U, {9.0, 0.0}, {}, 1.0, 1.0},
        {2U, 1U, {2.0, 0.0}, {}, 1.0, 1.0}
    });
    expect(memory.beliefs().size() == 2U, "both observations are stored");
    expect(memory.beliefs()[0].entityId == 2U && memory.beliefs()[1].entityId == 9U,
           "belief order is deterministic by entity ID");
}

void testInvalidObservationsAreRejected() {
    PerceptionMemory memory;
    throws([&] { memory.update(1.0, {
        {1U, 0U, {}, {}, 1.0, 0.5}, {1U, 0U, {}, {}, 1.0, 0.5}
    }); }, "duplicate entity IDs are rejected");
    throws([&] { memory.update(1.0, {{0U, 0U, {}, {}, 1.0, 0.5}}); },
           "zero entity identity is rejected");
    PerceptionMemory invalidTeamMemory;
    throws([&] { invalidTeamMemory.update(1.0, {{1U, 2U, {}, {}, 1.0, 0.5}}); },
           "team IDs outside the two-team match contract are rejected at ingestion");
    expect(invalidTeamMemory.beliefs().empty(),
           "invalid team observations are not published as beliefs");
    throws([&] { memory.update(1.0, {{1U, 0U, {}, {}, 1.0, 1.1}}); },
           "confidence above one is rejected");
    throws([&] { memory.update(1.0, {{1U, 0U, {}, {}, 2.0, 0.5}}); },
           "future observation timestamp is rejected");
    memory.update(1.0, {});
    throws([&] { memory.update(0.5, {}); }, "non-monotonic update time is rejected");
}

void testEntityTeamIdentityCannotChangeWithinMatch() {
    PerceptionMemory memory;
    memory.update(2.0, {{5U, 0U, {2.0, 0.0}, {}, 2.0, 1.0}});
    throws([&] {
        memory.update(3.0, {{5U, 1U, {3.0, 0.0}, {}, 3.0, 1.0}});
    }, "an existing entity cannot change team ownership within a match");
    expect(memory.find(5U) != nullptr && memory.find(5U)->teamId == 0U,
           "rejected team reassignment preserves the original belief ownership");
    near(memory.find(5U)->estimatedPosition.x, 2.0,
         "rejected team reassignment preserves the prior observation");
}

void testPredictionOverflowIsRejectedWithoutReplacingBeliefs() {
    PerceptionMemory memory({3.0, 2.0, 0.0});
    const double largest = std::numeric_limits<double>::max();
    memory.update(0.0, {{5U, 0U, {largest, 0.0}, {largest, 0.0}, 0.0, 1.0}});
    throws([&] { memory.update(1.0, {}); },
           "non-finite predicted positions are rejected instead of published");
    expect(memory.find(5U) != nullptr &&
           memory.find(5U)->estimatedPosition.x == largest &&
           memory.find(5U)->currentlyObserved,
           "failed prediction preserves the previous published belief");
    memory.update(0.0, {});
    expect(memory.find(5U) != nullptr && !memory.find(5U)->currentlyObserved,
           "failed prediction does not advance the perception update clock");
}

void testEntityObservationTimeCannotRegress() {
    PerceptionMemory memory;
    memory.update(2.0, {{5U, 0U, {2.0, 0.0}, {}, 2.0, 1.0}});
    throws([&] {
        memory.update(3.0, {{5U, 0U, {1.0, 0.0}, {}, 1.5, 1.0}});
    }, "older observation cannot overwrite a newer belief");
    near(memory.find(5U)->estimatedPosition.x, 2.0,
         "rejected stale observation leaves prior belief unchanged");
}


void testRepeatedUpdatesPreserveAndReplaceBeliefs() {
    PerceptionMemory memory({2.0, 0.5, 0.1});
    memory.update(1.0, {
        {2U, 0U, {2.0, 0.0}, {1.0, 0.0}, 1.0, 1.0},
        {7U, 1U, {7.0, 0.0}, {-1.0, 0.0}, 1.0, 1.0}
    });
    memory.update(1.25, {
        {7U, 1U, {6.75, 0.0}, {-1.0, 0.0}, 1.25, 1.0}
    });
    expect(memory.beliefs().size() == 2U,
           "unobserved entities remain in memory after a mixed update");
    expect(memory.find(2U) != nullptr && !memory.find(2U)->currentlyObserved,
           "previously observed entity becomes a remembered belief");
    expect(memory.find(7U) != nullptr && memory.find(7U)->currentlyObserved,
           "freshly observed entity replaces its prior belief");
    near(memory.find(2U)->estimatedPosition.x, 2.25,
         "unobserved entity prediction remains based on last observation");
    near(memory.find(7U)->estimatedPosition.x, 6.75,
         "fresh observation resets the estimate origin");

    memory.update(1.5, {});
    expect(memory.beliefs().size() == 2U,
           "empty update reuses state without dropping unexpired beliefs");
    expect(memory.find(2U) != nullptr && memory.find(7U) != nullptr,
           "both beliefs remain queryable after repeated empty update");
    near(memory.find(2U)->estimatedPosition.x, 2.5,
         "prediction reaches but does not exceed configured horizon");
}

void testInvalidConfigurationIsRejected() {
    throws([] { PerceptionMemory memory({0.0, 0.0, 0.0}); },
           "zero memory window is rejected");
    throws([] { PerceptionMemory memory({1.0, 2.0, 0.0}); },
           "prediction horizon beyond memory window is rejected");
    throws([] { PerceptionMemory memory({1.0, 0.5, -1.0}); },
           "negative confidence decay is rejected");
}
}  // namespace

int main() {
    testObservationAndLookup();
    testLimitedPredictionAndConfidenceDecay();
    testExpiredBeliefIsRemoved();
    testInputOrderDoesNotAffectBeliefOrder();
    testInvalidObservationsAreRejected();
    testEntityTeamIdentityCannotChangeWithinMatch();
    testPredictionOverflowIsRejectedWithoutReplacingBeliefs();
    testEntityObservationTimeCannotRegress();
    testRepeatedUpdatesPreserveAndReplaceBeliefs();
    testInvalidConfigurationIsRejected();
    if (failures != 0) {
        std::cerr << failures << " test assertion(s) failed\n";
        return 1;
    }
    std::cout << "FootballSimCore perception memory tests passed\n";
    return 0;
}
