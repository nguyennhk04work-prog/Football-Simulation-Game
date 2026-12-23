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
void testContactIterationLimitPreservesPartialProgressAndClockSync() {
    MatchSimulationConfig config{};
    config.match.halfDurationSeconds = 2.0;
    config.restitution = 0.0;
    config.frictionCoefficient = 0.0;
    config.maxContactIterations = 1U;

    MatchSimulationInitialState initial{};
    initial.ball = {{-5.0, 0.0, 0.0}, 0.25};
    initial.ballBody = {{10.0, 0.0, 0.0}, 1.0};
    initial.players = {
        {1U, {{-2.0, -1.0, 0.0}, {-2.0, 1.0, 0.0}, 0.25},
         {{4.0, 0.0, 0.0}, 1.0}, {}},
        {2U, {{2.0, -1.0, 0.0}, {2.0, 1.0, 0.0}, 0.25},
         {{}, 0.0}, {}}
    };

    MatchSimulation simulation(config, initial);
    simulation.kickOff();
    const auto tick = simulation.tick(1.0);

    expect(tick.worldStatus == WorldStepStatus::ContactIterationLimitReached,
           "contact iteration budget exhaustion is surfaced by match tick");
    expect(tick.simulatedSeconds > 0.0 && tick.simulatedSeconds < 1.0,
           "iteration-limited tick reports positive partial progress");
    expect(tick.unprocessedSeconds > 0.0,
           "iteration-limited tick returns the unprocessed duration");
    near(tick.simulatedSeconds + tick.unprocessedSeconds, 1.0,
         "partial progress and unprocessed time conserve requested tick duration");
    near(simulation.matchState().matchClockSeconds, tick.simulatedSeconds,
         "match clock advances only by accepted partial world progress");
    near(simulation.matchState().periodClockSeconds, tick.simulatedSeconds,
         "period clock remains synchronized after contact iteration limit");
    expect(!tick.events.empty(),
           "partial progress retains contact events already processed");
}

void testRejectedWorldStepRollsBackAllPersistentSimulationState() {
    MatchSimulationConfig config{};
    config.match.halfDurationSeconds = 2.0;
    config.restitution = 0.5;
    config.frictionCoefficient = 0.0;
    config.maxContactIterations = 4U;

    MatchSimulationInitialState initial{};
    initial.ball = {{3.0, 4.0, 5.0}, 0.25};
    initial.ballBody = {{1.0, 2.0, 3.0}, 1.0};
    initial.players = {
        {1U, {{0.0, -1.0, 0.0}, {0.0, 1.0, 0.0}, 0.0},
         {{}, 0.0}, {}}
    };

    MatchSimulation simulation(config, initial);
    simulation.kickOff();
    throws([&] { (void)simulation.tick(0.5); },
           "invalid world input is rejected before simulation state commit");

    near(simulation.matchState().matchClockSeconds, 0.0,
         "rejected world step does not advance match clock");
    near(simulation.matchState().periodClockSeconds, 0.0,
         "rejected world step does not advance period clock");
    near(simulation.ball().center.x, 3.0,
         "rejected world step preserves ball position");
    near(simulation.ball().center.y, 4.0,
         "rejected world step preserves all ball position components");
    near(simulation.ballBody().velocity.x, 1.0,
         "rejected world step preserves ball velocity");
    near(simulation.players().front().capsule.radius, 0.0,
         "rejected world step preserves invalid caller-provided player state");
}

void testIntegratedPlayerMotionAdvancesAndPreservesCapsuleHeight() {
    MatchSimulationConfig config{};
    config.match.halfDurationSeconds = 2.0;
    config.restitution = 0.0;
    config.frictionCoefficient = 0.0;
    config.maxContactIterations = 8U;
    config.maximumPlayerMotionSubstepSeconds = 0.1;
    config.minimumPlayerMotionSubstepSeconds = 0.0125;
    config.maximumPlayerMotionRetries = 8U;
    config.playerMotionControllers = {
        {42U, {4.0, 3.0, 2.0, 4.0}, 0.0, {{2.0, 0.0}, 1.0, 0.0}}
    };

    MatchSimulationInitialState initial{};
    initial.ball = {{10.0, 10.0, 10.0}, 0.1};
    initial.ballBody = {{}, 1.0};
    initial.players = {
        {42U, {{0.0, 0.0, 0.0}, {0.0, 0.0, 1.0}, 0.25}, {{}, 1.0}, {}}
    };

    MatchSimulation simulation(config, initial);
    simulation.kickOff();
    const auto result = simulation.tick(0.1);
    expect(result.worldStatus == WorldStepStatus::Completed,
           "integrated player motion completes an unobstructed substep");
    near(result.simulatedSeconds, 0.1, "integrated motion advances requested duration");
    near(simulation.players().front().body.velocity.x, 0.2,
         "player acceleration updates planar world velocity");
    near((simulation.players().front().capsule.segmentStart.x +
          simulation.players().front().capsule.segmentEnd.x) * 0.5, 0.02,
         "capsule translates using semi-implicit planar velocity");
    near(simulation.players().front().capsule.segmentStart.z, 0.0,
         "capsule lower endpoint preserves vertical coordinate");
    near(simulation.players().front().capsule.segmentEnd.z, 1.0,
         "capsule upper endpoint preserves vertical coordinate");
    const PlayerMotionState* motion = simulation.playerMotionState(42U);
    expect(motion != nullptr, "controlled player motion state is observable");
    if (motion != nullptr) {
        near(motion->position.x, 0.02, "motion position reconciles from capsule");
        near(motion->velocity.x, 0.2, "motion velocity reconciles from world body");
        near(motion->headingRadians, 0.2, "heading respects configured turn-rate limit");
    }
}

void testUnknownPlayerMotionInputIsRejected() {
    auto simulation = makeSimulation();
    throws([&] {
        simulation.setPlayerMovementInput(999U, {{1.0, 0.0}, std::nullopt, 0.0});
    }, "setting input for an uncontrolled player is rejected");
}


void testInvalidInitialPlayerMotionInputIsRejectedByConstructor() {
    MatchSimulationConfig config{};
    config.match.halfDurationSeconds = 1.0;
    config.playerMotionControllers = {
        {7U, {2.0, 3.0, 1.0, 2.0}, 0.0,
         {{1.0, 0.0}, std::nullopt, 1.5}}
    };
    MatchSimulationInitialState initial{};
    initial.ball = {{10.0, 10.0, 10.0}, 0.1};
    initial.ballBody = {{}, 1.0};
    initial.players = {
        {7U, {{0.0, 0.0, 0.0}, {0.0, 0.0, 1.0}, 0.2}, {{}, 1.0}, {}}
    };
    throws([&] { MatchSimulation simulation(config, initial); },
           "invalid initial movement intent is rejected during construction");
}

}
int main() {
    testTickIntegratesWorldAndMatchClockTogether();
    testSecondHalfContinuesWorldAndMatchClock();
    testInvalidTickAndAbandonment();
    testContactIterationLimitPreservesPartialProgressAndClockSync();
    testRejectedWorldStepRollsBackAllPersistentSimulationState();
    testIntegratedPlayerMotionAdvancesAndPreservesCapsuleHeight();
    testUnknownPlayerMotionInputIsRejected();
    testInvalidInitialPlayerMotionInputIsRejectedByConstructor();
    if (failures != 0) {
        std::cerr << failures << " test assertion(s) failed\n";
        return 1;
    }
    std::cout << "Match simulation: all tests passed\n";
    return 0;
}
