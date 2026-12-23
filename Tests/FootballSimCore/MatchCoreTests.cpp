#include "FootballSimCore/MatchCore.h"

#include <cmath>
#include <exception>
#include <iostream>
#include <limits>
#include <string_view>

using namespace footballsim;
namespace {
int failures = 0;
void expect(bool value, std::string_view message) {
    if (!value) { ++failures; std::cerr << "FAIL: " << message << '\n'; }
}
void near(double actual, double expected, std::string_view message) {
    expect(std::abs(actual - expected) < 1e-9, message);
}
template <typename F> void throws(F&& f, std::string_view message) {
    try { f(); expect(false, message); } catch (const std::exception&) {}
}
void testLifecycleAndClockBoundaries() {
    MatchCore match({10.0});
    expect(match.state().phase == MatchPhase::Scheduled, "new match starts scheduled");
    throws([&] { (void)match.advance(1.0); }, "scheduled clock cannot advance");
    match.kickOff();
    throws([&] { match.kickOff(); }, "kick-off cannot repeat");
    const auto first = match.advance(12.5);
    expect(first.phaseAfter == MatchPhase::HalfTime, "first half transitions to half-time");
    near(first.advancedSeconds, 10.0, "first half clamps at configured boundary");
    near(first.unusedSeconds, 2.5, "overshoot is returned, not carried into next period");
    near(match.state().matchClockSeconds, 10.0, "match clock records first half");
    throws([&] { (void)match.advance(1.0); }, "clock is paused at half-time");
    match.startSecondHalf();
    near(match.state().periodClockSeconds, 0.0, "second-half period clock resets");
    const auto second = match.advance(10.0);
    expect(second.phaseAfter == MatchPhase::FullTime, "second half transitions to full-time");
    near(match.state().matchClockSeconds, 20.0, "match clock accumulates both periods");
    throws([&] { match.startSecondHalf(); }, "full-time cannot restart second half");
    throws([&] { match.abandon(); }, "full-time cannot be abandoned");
    throws([&] { (void)match.advance(1.0); }, "full-time clock is terminal");
}
void testAbandonment() {
    MatchCore beforeKickoff({10.0});
    beforeKickoff.abandon();
    expect(beforeKickoff.state().phase == MatchPhase::Abandoned, "scheduled match can be abandoned");
    MatchCore playing({10.0});
    playing.kickOff();
    (void)playing.advance(3.0);
    playing.abandon();
    near(playing.state().matchClockSeconds, 3.0, "abandonment preserves elapsed time");
    throws([&] { (void)playing.advance(1.0); }, "abandoned clock cannot advance");
    throws([&] { playing.abandon(); }, "abandonment cannot repeat");
}

void testTwoPeriodClockRejectsOverflowingConfigurationAndAcceptsBoundary() {
    const double maximum = std::numeric_limits<double>::max();
    throws([&] { (void)MatchCore({maximum}); },
           "half duration whose two-period total overflows is rejected");

    MatchCore match({maximum / 2.0});
    match.kickOff();
    const auto first = match.advance(maximum);
    expect(first.phaseAfter == MatchPhase::HalfTime,
           "maximum safe half duration reaches half-time");
    match.startSecondHalf();
    const auto second = match.advance(maximum);
    expect(second.phaseAfter == MatchPhase::FullTime,
           "maximum safe second half reaches full-time");
    expect(std::isfinite(match.state().matchClockSeconds),
           "two maximum-safe halves retain a finite cumulative match clock");
    expect(match.state().matchClockSeconds == maximum,
           "two maximum-safe halves accumulate to the finite double maximum");
}

void testValidationAndDeterministicPartitioning() {
    throws([] { (void)MatchCore(MatchCoreConfig{0.0}); }, "zero half duration rejected");
    throws([] { (void)MatchCore(MatchCoreConfig{-1.0}); }, "negative half duration rejected");
    throws([] { (void)MatchCore(MatchCoreConfig{NAN}); }, "non-finite half duration rejected");
    MatchCore a({10.0}), b({10.0});
    a.kickOff(); b.kickOff();
    throws([&] { (void)a.advance(0.0); }, "zero delta rejected");
    throws([&] { (void)a.advance(-1.0); }, "negative delta rejected");
    throws([&] { (void)a.advance(INFINITY); }, "non-finite delta rejected");
    for (int i=0; i<4; ++i) (void)a.advance(2.5);
    (void)b.advance(5.0); (void)b.advance(5.0);
    expect(a.state().phase == b.state().phase, "equivalent partitions preserve phase");
    near(a.state().matchClockSeconds, b.state().matchClockSeconds, "equivalent partitions preserve match clock");
    near(a.state().periodClockSeconds, b.state().periodClockSeconds, "equivalent partitions preserve period clock");
}
}
int main() {
    testLifecycleAndClockBoundaries();
    testAbandonment();
    testValidationAndDeterministicPartitioning();
    testTwoPeriodClockRejectsOverflowingConfigurationAndAcceptsBoundary();
    if (failures != 0) { std::cerr << failures << " test assertion(s) failed\n"; return 1; }
    std::cout << "Match core: all tests passed\n";
    return 0;
}
