#include "FootballSimCore/MatchSimulation.h"

#include <cmath>
#include <exception>
#include <iostream>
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
MatchSimulation makeSimulation() {
    MatchSimulationConfig config{};
    config.match.halfDurationSeconds = 1.0;
    config.restitution = 0.5;
    config.frictionCoefficient = 0.2;
    config.maxContactIterations = 8U;
    MatchSimulationInitialState initial{};
    initial.ball = {{0.0, 0.0, 1.0}, 0.11};
    initial.ballBody = {{2.0, 0.0, 0.0}, 1.0};
    return MatchSimulation(config, initial);
}
void testTickIntegratesWorldAndMatchClockTogether() {
    auto simulation = makeSimulation();
    throws([&] { (void)simulation.tick(0.1); }, "scheduled match cannot tick");
    simulation.kickOff();
    const auto first = simulation.tick(1.5);
    expect(first.phaseBefore == MatchPhase::FirstHalf &&
           first.phaseAfter == MatchPhase::HalfTime,
           "tick stops at half-time boundary");
    expect(first.worldStatus == WorldStepStatus::Completed,
           "world step completes for unobstructed ball");
    near(first.simulatedSeconds, 1.0, "only first-half remainder is simulated");
    near(first.unprocessedSeconds, 0.5, "time beyond half-time remains unprocessed");
    near(simulation.matchState().matchClockSeconds, 1.0,
         "match clock advances by exactly the world simulation time");
    near(simulation.ball().center.x, 2.0,
         "ball world state advances by the same simulation duration");
    throws([&] { (void)simulation.tick(0.1); }, "half-time pauses simulation");
}
void testSecondHalfContinuesWorldAndMatchClock() {
    auto simulation = makeSimulation();
    simulation.kickOff();
    (void)simulation.tick(1.0);
    simulation.startSecondHalf();
    const auto second = simulation.tick(0.25);
    expect(second.phaseAfter == MatchPhase::SecondHalf, "short tick remains in second half");
    near(second.simulatedSeconds, 0.25, "second-half world advances requested duration");
    near(simulation.matchState().matchClockSeconds, 1.25,
         "match clock accumulates both halves");
    near(simulation.matchState().periodClockSeconds, 0.25,
         "second-half period clock advances independently");
    near(simulation.ball().center.x, 2.5,
         "world position continues across the half-time break");
}
void testInvalidTickAndAbandonment() {
    auto simulation = makeSimulation();
    simulation.kickOff();
    throws([&] { (void)simulation.tick(0.0); }, "zero tick delta rejected");
    throws([&] { (void)simulation.tick(-0.1); }, "negative tick delta rejected");
    throws([&] { (void)simulation.tick(INFINITY); }, "infinite tick delta rejected");
    (void)simulation.tick(0.2);
    simulation.abandon();
    expect(simulation.matchState().phase == MatchPhase::Abandoned,
           "abandonment changes match lifecycle");
    near(simulation.matchState().matchClockSeconds, 0.2,
         "abandonment preserves synchronized match time");
    throws([&] { (void)simulation.tick(0.1); }, "abandoned match cannot tick");
}
}
int main() {
    testTickIntegratesWorldAndMatchClockTogether();
    testSecondHalfContinuesWorldAndMatchClock();
    testInvalidTickAndAbandonment();
    if (failures != 0) {
        std::cerr << failures << " test assertion(s) failed\n";
        return 1;
    }
    std::cout << "Match simulation: all tests passed\n";
    return 0;
}
