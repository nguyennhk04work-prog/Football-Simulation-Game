#include "FootballSimCore/PassSelection.h"

#include <cmath>
#include <exception>
#include <iostream>
#include <limits>
#include <string_view>

using namespace footballsim;

namespace {
int failures = 0;
void expect(bool value, std::string_view message) {
    if (!value) { ++failures; std::cerr << "FAIL: " << message << '\\n'; }
}
void near(double actual, double expected, std::string_view message) {
    expect(std::abs(actual - expected) < 1e-9, message);
}
template <typename F> void throws(F&& f, std::string_view message) {
    try { f(); expect(false, message); } catch (const std::exception&) {}
}

void testSelectsMostForwardEligibleTeammate() {
    PlayerPerceptionSnapshot perception{};
    perception.visiblePlayers = {
        {20U, 1U, 4.0, 0.0, {4.0, 0.0}, {}},
        {30U, 1U, 8.0, 0.0, {8.0, 0.0}, {}},
        {40U, 2U, 5.0, 0.0, {5.0, 0.0}, {}}
    };
    const auto selected = selectPassTarget(
        {{2.0, 0.0}, 1.0, 10.0, 0.0, 0.0}, 1U, {3.0, 7.0}, perception);
    expect(selected && selected->receiverPlayerId == 30U,
           "selector chooses eligible teammate with greatest forward progress");
    if (selected) {
        near(selected->targetPosition.x, 11.0,
             "selected target world X combines passer position and perception offset");
        near(selected->targetPosition.y, 7.0,
             "selected target world Y combines passer position and perception offset");
        near(selected->forwardProgress, 8.0,
             "attack direction is normalized before measuring progress");
    }
}

void testOpponentClearanceFiltersBlockedReceiver() {
    PlayerPerceptionSnapshot perception{};
    perception.visiblePlayers = {
        {10U, 1U, 6.0, 0.0, {6.0, 0.0}, {}},
        {11U, 1U, 6.0, 0.0, {6.0, 2.0}, {}},
        {90U, 2U, 0.5, 0.0, {6.0, 0.5}, {}}
    };
    const auto selected = selectPassTarget(
        {{1.0, 0.0}, 1.0, 10.0, 0.0, 1.0}, 1U, {}, perception);
    expect(selected && selected->receiverPlayerId == 11U,
           "minimum opponent clearance rejects blocked receiver");
    if (selected) {
        near(*selected->nearestOpponentDistance, 1.5,
             "selection reports nearest visible opponent clearance");
    }
}

void testNoVisibleOpponentIsExplicitlyUnknownAndStableIdBreaksTie() {
    PlayerPerceptionSnapshot perception{};
    perception.visiblePlayers = {
        {8U, 1U, 5.0, 0.0, {5.0, 0.0}, {}},
        {9U, 1U, 5.0, 0.0, {5.0, 0.0}, {}}
    };
    const auto selected = selectPassTarget(
        {{1.0, 0.0}, 1.0, 8.0, 0.0, 100.0}, 1U, {}, perception);
    expect(selected && selected->receiverPlayerId == 8U,
           "stable ID breaks exact score tie");
    if (selected) {
        expect(!selected->nearestOpponentDistance,
               "absence of visible opponents remains an explicit unknown");
    }
}

void testDistanceAndForwardConstraintsCanRejectEveryReceiver() {
    PlayerPerceptionSnapshot perception{};
    perception.visiblePlayers = {
        {10U, 1U, 2.0, 0.0, {2.0, 0.0}, {}},
        {11U, 1U, 4.0, 0.0, {4.0, 0.0}, {}}
    };
    const auto selected = selectPassTarget(
        {{0.0, 1.0}, 3.0, 5.0, 1.0, 0.0}, 1U, {}, perception);
    expect(!selected, "pass distance and forward-progress constraints reject all options");
}

void testSelectionIsIndependentOfInputPermutation() {
    PlayerPerceptionSnapshot first{};
    first.visiblePlayers = {
        {20U, 1U, 5.0, 0.0, {5.0, 1.0}, {}},
        {10U, 1U, 5.0, 0.0, {5.0, -1.0}, {}}
    };
    PlayerPerceptionSnapshot second{};
    second.visiblePlayers = {first.visiblePlayers[1], first.visiblePlayers[0]};
    const PassSelectionConfig config{{1.0, 0.0}, 1.0, 10.0, 0.0, 0.0};
    const auto a = selectPassTarget(config, 1U, {}, first);
    const auto b = selectPassTarget(config, 1U, {}, second);
    expect(a && b && a->receiverPlayerId == b->receiverPlayerId,
           "input permutation does not change deterministic selected receiver");
    expect(a && a->receiverPlayerId == 10U,
           "stable player ID resolves exact score ties");
}

void testInvalidConfigurationAndObservationAreRejected() {
    PlayerPerceptionSnapshot perception{};
    perception.visiblePlayers = {
        {10U, 1U, 1.0, 0.0, {1.0, 0.0}, {}}
    };
    throws([&] {
        (void)selectPassTarget({{}, 0.0, 5.0, 0.0, 0.0}, 1U, {}, perception);
    }, "zero attack direction is rejected");
    throws([&] {
        (void)selectPassTarget({{1.0, 0.0}, 5.0, 1.0, 0.0, 0.0}, 1U, {}, perception);
    }, "inverted pass distance range is rejected");
    perception.visiblePlayers.front().relativePosition.x =
        std::numeric_limits<double>::infinity();
    throws([&] {
        (void)selectPassTarget({{1.0, 0.0}, 0.0, 5.0, 0.0, 0.0}, 1U, {}, perception);
    }, "non-finite perceived teammate position is rejected");
}
}  // namespace

int main() {
    testSelectsMostForwardEligibleTeammate();
    testOpponentClearanceFiltersBlockedReceiver();
    testNoVisibleOpponentIsExplicitlyUnknownAndStableIdBreaksTie();
    testDistanceAndForwardConstraintsCanRejectEveryReceiver();
    testSelectionIsIndependentOfInputPermutation();
    testInvalidConfigurationAndObservationAreRejected();
    if (failures != 0) {
        std::cerr << failures << " test assertion(s) failed\\n";
        return 1;
    }
    std::cout << "Pass selection: all tests passed\\n";
    return 0;
}
