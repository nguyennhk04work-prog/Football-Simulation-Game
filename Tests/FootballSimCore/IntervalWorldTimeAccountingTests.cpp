#include "FootballSimCore/IntervalWorldTimeAccounting.h"

#include <iostream>
#include <limits>
#include <string_view>

using namespace footballsim::detail;

namespace {
int failures = 0;
void expect(bool condition, std::string_view message) {
    if (!condition) {
        ++failures;
        std::cerr << "FAIL: " << message << '\\n';
    }
}

void testAdvancesElapsedAndRemainingEnclosures() {
    const auto initial = makeIntervalWorldTimeState({1.0L, 1.0L});
    expect(initial.has_value(), "valid duration initializes time ledger");
    if (!initial) return;
    const auto first = advanceIntervalWorldTime(*initial, {0.2L, 0.3L});
    expect(first.status == IntervalWorldTimeStatus::Advanced,
           "certified event bracket advances ledger");
    if (first.status != IntervalWorldTimeStatus::Advanced) return;
    expect(first.state.elapsedSeconds.contains(0.2L) &&
           first.state.elapsedSeconds.contains(0.3L),
           "elapsed enclosure contains every event time");
    expect(first.state.remainingSeconds.contains(0.7L) &&
           first.state.remainingSeconds.contains(0.8L),
           "remaining enclosure contains every possible remainder");

    const auto second = advanceIntervalWorldTime(first.state, {0.1L, 0.2L});
    expect(second.status == IntervalWorldTimeStatus::Advanced,
           "subsequent event advances from the remaining-time enclosure");
    if (second.status == IntervalWorldTimeStatus::Advanced) {
        expect(second.state.elapsedSeconds.contains(0.3L) &&
               second.state.elapsedSeconds.contains(0.5L),
               "cumulative elapsed enclosure contains summed event times");
        expect(second.state.remainingSeconds.contains(0.5L) &&
               second.state.remainingSeconds.contains(0.7L),
               "cumulative remaining enclosure contains exact remainders");
    }
}

void testZeroTimeEventDoesNotCreateNegativeTime() {
    const auto initial = makeIntervalWorldTimeState({0.5L, 0.5L});
    if (!initial) { expect(false, "zero-time fixture initializes"); return; }
    const auto result = advanceIntervalWorldTime(*initial, {0.0L, 0.0L});
    expect(result.status == IntervalWorldTimeStatus::Advanced,
           "zero-time event is accounted without an epsilon nudge");
    if (result.status == IntervalWorldTimeStatus::Advanced) {
        expect(result.state.elapsedSeconds.lower >= 0.0L &&
               result.state.remainingSeconds.lower >= 0.0L,
               "outward rounding cannot publish negative time");
        expect(result.state.remainingSeconds.contains(0.5L),
               "zero-time event preserves the physical remaining duration");
    }
}

void testEventBeyondGuaranteedHorizonIsUncertainAndTransactional() {
    const auto initial = makeIntervalWorldTimeState({0.5L, 0.8L});
    if (!initial) { expect(false, "horizon fixture initializes"); return; }
    const auto result = advanceIntervalWorldTime(*initial, {0.4L, 0.6L});
    expect(result.status == IntervalWorldTimeStatus::Uncertain,
           "event extending beyond guaranteed horizon is rejected");
    expect(result.state.elapsedSeconds.lower == initial->elapsedSeconds.lower &&
           result.state.elapsedSeconds.upper == initial->elapsedSeconds.upper &&
           result.state.remainingSeconds.lower == initial->remainingSeconds.lower &&
           result.state.remainingSeconds.upper == initial->remainingSeconds.upper,
           "failed update leaves the original ledger unchanged");
}

void testInvalidAndOverflowingInputsFailClosed() {
    expect(!makeIntervalWorldTimeState({-0.1L, 1.0L}),
           "negative initial duration is invalid");
    const IntervalWorldTimeState invalid{{0.0L, 0.0L}, {-0.1L, 0.5L}};
    expect(advanceIntervalWorldTime(invalid, {0.0L, 0.0L}).status ==
           IntervalWorldTimeStatus::InvalidInput,
           "negative remaining-time state is invalid");

    const long double maximum = std::numeric_limits<long double>::max();
    const IntervalWorldTimeState huge{{maximum, maximum}, {1.0L, 1.0L}};
    const auto overflow = advanceIntervalWorldTime(huge, {1.0L, 1.0L});
    expect(overflow.status == IntervalWorldTimeStatus::Uncertain,
           "elapsed-time outward overflow fails closed");
}
}  // namespace

int main() {
    if (!intervalEnvironmentSupported()) {
        std::cerr << "Unsupported interval environment; refusing uncertified test execution\\n";
        return 1;
    }
    testAdvancesElapsedAndRemainingEnclosures();
    testZeroTimeEventDoesNotCreateNegativeTime();
    testEventBeyondGuaranteedHorizonIsUncertainAndTransactional();
    testInvalidAndOverflowingInputsFailClosed();
    if (failures != 0) return 1;
    std::cout << "All interval world-time accounting tests passed\\n";
    return 0;
}
