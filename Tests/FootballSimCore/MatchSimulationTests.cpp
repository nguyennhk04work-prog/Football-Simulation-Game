#include "FootballSimCore/MatchSimulation.h"

#include <algorithm>
#include <cmath>
#include <cstdint>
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
    throws([&] { (void)MatchSimulation(config, initial); },
           "invalid initial movement intent is rejected during construction");
}


void testCollisionResolvedVelocityFeedsBackIntoPlayerMotion() {
    MatchSimulationConfig config{};
    config.match.halfDurationSeconds = 2.0;
    config.restitution = 1.0;
    config.frictionCoefficient = 0.0;
    config.maxContactIterations = 4U;
    config.maximumPlayerMotionSubstepSeconds = 1.0;
    config.minimumPlayerMotionSubstepSeconds = 0.0625;
    config.maximumPlayerMotionRetries = 8U;
    config.playerMotionControllers = {
        {9U, {0.0, 5.0, 1.0, 5.0}, 0.0, {{}, std::nullopt, 0.0}}
    };

    MatchSimulationInitialState initial{};
    initial.ball = {{-2.0, 0.0, 0.0}, 0.25};
    initial.ballBody = {{2.0, 0.0, 0.0}, 1.0};
    initial.players = {
        {9U, {{0.0, -1.0, 0.0}, {0.0, 1.0, 0.0}, 0.25},
         {{}, 1.0}, {}}
    };

    MatchSimulation simulation(config, initial);
    simulation.kickOff();
    const auto result = simulation.tick(1.0);
    expect(result.worldStatus == WorldStepStatus::Completed,
           "collision feedback scenario completes");
    expect(!result.events.empty(), "collision feedback scenario records contact");
    const PlayerMotionState* motion = simulation.playerMotionState(9U);
    expect(motion != nullptr, "collision feedback motion state exists");
    if (motion != nullptr) {
        near(motion->velocity.x, 2.0,
             "collision-resolved world velocity feeds back into PlayerMotion");
        near(simulation.players().front().body.velocity.x, 2.0,
             "world player retains collision impulse velocity");
        near(motion->position.x, 0.5,
             "motion position reconciles after post-impact capsule translation");
    }
}

void testControlledPlayerReplayIsIndependentOfInputVectorOrder() {
    MatchSimulationConfig firstConfig{};
    firstConfig.match.halfDurationSeconds = 2.0;
    firstConfig.restitution = 0.0;
    firstConfig.frictionCoefficient = 0.0;
    firstConfig.maxContactIterations = 8U;
    firstConfig.maximumPlayerMotionSubstepSeconds = 0.05;
    firstConfig.minimumPlayerMotionSubstepSeconds = 0.00625;
    firstConfig.maximumPlayerMotionRetries = 8U;
    firstConfig.playerMotionControllers = {
        {11U, {3.0, 4.0, 2.0, 3.0}, 0.0, {{1.0, 0.0}, std::nullopt, 0.0}},
        {22U, {3.0, 4.0, 2.0, 3.0}, 0.5, {{0.0, 1.0}, 1.0, 0.0}}
    };

    MatchSimulationInitialState firstInitial{};
    firstInitial.ball = {{50.0, 50.0, 50.0}, 0.25};
    firstInitial.ballBody = {{}, 1.0};
    firstInitial.players = {
        {11U, {{0.0, -0.5, 0.0}, {0.0, 0.5, 0.0}, 0.2}, {{}, 1.0}, {}},
        {22U, {{5.0, -0.5, 0.0}, {5.0, 0.5, 0.0}, 0.2}, {{}, 1.0}, {}}
    };

    MatchSimulationConfig secondConfig = firstConfig;
    std::reverse(secondConfig.playerMotionControllers.begin(),
                 secondConfig.playerMotionControllers.end());
    MatchSimulationInitialState secondInitial = firstInitial;
    std::reverse(secondInitial.players.begin(), secondInitial.players.end());

    MatchSimulation first(firstConfig, firstInitial);
    MatchSimulation second(secondConfig, secondInitial);
    first.kickOff();
    second.kickOff();
    const auto firstTick = first.tick(0.2);
    const auto secondTick = second.tick(0.2);

    near(firstTick.simulatedSeconds, secondTick.simulatedSeconds,
         "reversed controller/player order preserves simulated time");
    for (const std::uint64_t id : {11U, 22U}) {
        const auto firstMotion = first.playerMotionState(id);
        const auto secondMotion = second.playerMotionState(id);
        expect(firstMotion != nullptr && secondMotion != nullptr,
               "both replays expose each controlled player");
        if (firstMotion != nullptr && secondMotion != nullptr) {
            near(firstMotion->position.x, secondMotion->position.x,
                 "reversed input order preserves player X position");
            near(firstMotion->position.y, secondMotion->position.y,
                 "reversed input order preserves player Y position");
            near(firstMotion->velocity.x, secondMotion->velocity.x,
                 "reversed input order preserves player X velocity");
            near(firstMotion->velocity.y, secondMotion->velocity.y,
                 "reversed input order preserves player Y velocity");
            near(firstMotion->headingRadians, secondMotion->headingRadians,
                 "reversed input order preserves player heading");
        }
    }
}


void testAdaptiveRetryDiscardsPartialAttemptAndConservesTickTime() {
    MatchSimulationConfig config{};
    config.match.halfDurationSeconds = 2.0;
    config.restitution = 1.0;
    config.frictionCoefficient = 0.0;
    config.maxContactIterations = 1U;
    config.staticPlane = PlaneCollider{{1.0, 0.0, 0.0}, -0.1};
    config.maximumPlayerMotionSubstepSeconds = 1.0;
    config.minimumPlayerMotionSubstepSeconds = 0.125;
    config.maximumPlayerMotionRetries = 1U;
    config.ballPossession = BallPossessionConfig{0.6, 5.0, 2.0, 5.0, 0.0};
    config.ballReception = BallReceptionConfig{1.0, 0.5};
    config.playerMotionControllers = {
        {5U, {0.0, 0.0, 0.0, 0.0}, 0.0, {{}, std::nullopt, 0.0}}
    };

    MatchSimulationInitialState initial{};
    initial.ball = {{0.0, 0.0, 0.0}, 0.25};
    initial.ballBody = {{4.0, 0.0, 0.0}, 1.0};
    initial.players = {
        {5U, {{2.0, -1.0, 0.0}, {2.0, 1.0, 0.0}, 0.25},
         {{}, 0.0}, {}, 7U}
    };

    MatchSimulation simulation(config, initial);
    simulation.kickOff();
    const auto result = simulation.tick(1.0);

    expect(result.worldStatus == WorldStepStatus::Completed,
           "halved substeps complete after the full-size attempt exhausts contact budget");
    near(result.simulatedSeconds, 1.0,
         "adaptive retry eventually simulates the complete requested tick");
    near(result.unprocessedSeconds, 0.0,
         "successful adaptive retries leave no unprocessed time");
    expect(result.events.size() == 2U,
           "events from discarded partial attempt do not leak or duplicate");
    if (result.events.size() == 2U) {
        expect(result.events[0].target == WorldContactTarget::Player,
               "first committed substep retains the player contact");
        expect(result.events[1].target == WorldContactTarget::StaticPlane,
               "second committed substep retains the plane contact");
        near(result.events[0].timeSeconds, 0.375,
             "first contact time is relative to the full tick");
        near(result.events[1].timeSeconds, 0.925,
             "retried substep event time is offset by committed time");
    }
    expect(result.possessionEvents.size() == 1U,
           "discarded-attempt reception does not leak or duplicate possession events");
    if (result.possessionEvents.size() == 1U) {
        expect(result.possessionEvents.front().transition == BallPossessionTransition::Acquired,
               "only the committed retry publishes possession acquisition");
        expect(result.possessionEvents.front().newOwnerPlayerId &&
               *result.possessionEvents.front().newOwnerPlayerId == 5U,
               "committed retry publishes the expected receiver");
    }
    expect(simulation.ballPossessionState().ownerPlayerId &&
           *simulation.ballPossessionState().ownerPlayerId == 5U,
           "possession state is committed exactly for the retry receiver");
    near(simulation.ballBody().velocity.x, 2.0,
         "first touch is applied once before the later elastic plane rebound");

    near(simulation.matchState().matchClockSeconds, 1.0,
         "match clock advances only by fully committed adaptive substeps");
}


void testControlledMotionClampsExactlyAtHalfTimeAndResumesSecondHalf() {
    MatchSimulationConfig config{};
    config.match.halfDurationSeconds = 1.0;
    config.restitution = 0.0;
    config.frictionCoefficient = 0.0;
    config.maxContactIterations = 8U;
    config.maximumPlayerMotionSubstepSeconds = 0.4;
    config.minimumPlayerMotionSubstepSeconds = 0.025;
    config.maximumPlayerMotionRetries = 8U;
    config.playerMotionControllers = {
        {31U, {2.0, 3.0, 1.0, 2.0}, 0.0, {{1.0, 0.0}, std::nullopt, 0.0}}
    };

    MatchSimulationInitialState initial{};
    initial.ball = {{20.0, 20.0, 20.0}, 0.1};
    initial.ballBody = {{}, 1.0};
    initial.players = {
        {31U, {{0.0, -0.5, 0.0}, {0.0, 0.5, 1.0}, 0.2}, {{}, 1.0}, {}}
    };

    MatchSimulation simulation(config, initial);
    simulation.kickOff();
    const auto first = simulation.tick(1.5);
    expect(first.phaseBefore == MatchPhase::FirstHalf &&
           first.phaseAfter == MatchPhase::HalfTime,
           "controlled motion reaches half-time and pauses");
    expect(first.worldStatus == WorldStepStatus::Completed,
           "controlled substeps complete through first-half boundary");
    near(first.simulatedSeconds, 1.0,
         "controlled motion commits exactly the remaining first-half duration");
    near(first.unprocessedSeconds, 0.5,
         "controlled motion returns time beyond half-time");
    near(simulation.matchState().matchClockSeconds, 1.0,
         "controlled motion match clock clamps at half-time");
    near(simulation.matchState().periodClockSeconds, 1.0,
         "controlled motion period clock clamps at half-time");
    const auto* firstHalfMotion = simulation.playerMotionState(31U);
    expect(firstHalfMotion != nullptr, "controlled motion state survives half-time");
    if (firstHalfMotion != nullptr) {
        near(firstHalfMotion->position.x, 0.68,
             "controlled player position reflects only committed first-half time");
    }

    simulation.startSecondHalf();
    const auto second = simulation.tick(0.3);
    expect(second.phaseAfter == MatchPhase::SecondHalf,
           "controlled motion resumes in second half");
    expect(second.worldStatus == WorldStepStatus::Completed,
           "controlled second-half substeps complete");
    near(second.simulatedSeconds, 0.3,
         "controlled motion advances requested second-half duration");
    near(simulation.matchState().matchClockSeconds, 1.3,
         "match clock accumulates controlled motion across both periods");
    near(simulation.matchState().periodClockSeconds, 0.3,
         "second-half period clock resets and advances independently");
    const auto* secondHalfMotion = simulation.playerMotionState(31U);
    expect(secondHalfMotion != nullptr, "controlled motion state remains available");
    if (secondHalfMotion != nullptr) {
        near(secondHalfMotion->position.x, 1.07,
             "player motion state continues from first-half world position");
    }
}

void testControlledMotionMinimumSubstepExhaustionDoesNotCommitFailedAttempt() {
    MatchSimulationConfig config{};
    config.match.halfDurationSeconds = 2.0;
    config.restitution = 1.0;
    config.frictionCoefficient = 0.0;
    config.maxContactIterations = 1U;
    config.maximumPlayerMotionSubstepSeconds = 1.0;
    // The known two-contact scenario needs a 0.5s retry. Setting the minimum
    // above that value deterministically rejects the retry before any commit.
    config.minimumPlayerMotionSubstepSeconds = 0.75;
    config.maximumPlayerMotionRetries = 8U;
    config.staticPlane = PlaneCollider{{1.0, 0.0, 0.0}, -1.0};
    config.playerMotionControllers = {
        {41U, {0.0, 0.0, 0.0, 0.0}, 0.0, {{}, std::nullopt, 0.0}}
    };

    MatchSimulationInitialState initial{};
    initial.ball = {{0.0, 0.0, 0.0}, 0.25};
    initial.ballBody = {{4.0, 0.0, 0.0}, 1.0};
    initial.players = {
        {41U, {{2.0, -1.0, 0.0}, {2.0, 1.0, 0.0}, 0.25},
         {{}, 0.0}, {}}
    };

    MatchSimulation simulation(config, initial);
    simulation.kickOff();
    const auto result = simulation.tick(1.0);
    expect(result.worldStatus == WorldStepStatus::ContactIterationLimitReached,
           "minimum-substep threshold exhaustion reports contact iteration limit");
    near(result.simulatedSeconds, 0.0,
         "failed full-size attempt commits no simulated time");
    near(result.unprocessedSeconds, 1.0,
         "minimum-substep threshold exhaustion returns full unprocessed duration");
    near(simulation.matchState().matchClockSeconds, 0.0,
         "failed adaptive attempt does not advance match clock");
    near(simulation.ball().center.x, 0.0,
         "failed adaptive attempt does not commit partial ball position");
    near(simulation.ballBody().velocity.x, 4.0,
         "failed adaptive attempt does not commit collision impulses");
    near(simulation.players().front().capsule.segmentStart.x, 2.0,
         "failed adaptive attempt does not commit player capsule movement");
    const auto* motion = simulation.playerMotionState(41U);
    expect(motion != nullptr, "motion state remains available after failed attempt");
    if (motion != nullptr) {
        near(motion->position.x, 2.0,
             "failed adaptive attempt preserves player motion position");
        near(motion->velocity.x, 0.0,
             "failed adaptive attempt preserves player motion velocity");
    }
}

}

void testControlledTickStopsAtConfiguredWorkBudgetAndPreservesCommittedProgress() {
    MatchSimulationConfig config{};
    config.match.halfDurationSeconds = 2.0;
    config.restitution = 0.0;
    config.frictionCoefficient = 0.0;
    config.maxContactIterations = 8U;
    config.maximumPlayerMotionSubstepSeconds = 0.1;
    config.minimumPlayerMotionSubstepSeconds = 0.0125;
    config.maximumPlayerMotionRetries = 2U;
    config.maximumPlayerMotionWorkUnitsPerTick = 3U;
    config.playerMotionControllers = {
        {51U, {1.0, 2.0, 1.0, 1.0}, 0.0, {{1.0, 0.0}, std::nullopt, 0.0}}
    };
    MatchSimulationInitialState initial{};
    initial.ball = {{20.0, 20.0, 20.0}, 0.1};
    initial.ballBody = {{}, 1.0};
    initial.players = {
        {51U, {{0.0, -0.5, 0.0}, {0.0, 0.5, 1.0}, 0.2}, {{}, 1.0}, {}}
    };
    MatchSimulation simulation(config, initial);
    simulation.kickOff();
    const auto result = simulation.tick(0.5);
    expect(result.status == MatchSimulationTickStatus::WorkBudgetExhausted,
           "controlled tick exposes distinct work-budget exhaustion status");
    expect(result.worldStatus == WorldStepStatus::Completed,
           "work-budget exhaustion does not misreport a WorldStep contact failure");
    near(result.simulatedSeconds, 0.3,
         "work budget retains exactly the three committed substeps");
    near(result.unprocessedSeconds, 0.2,
         "work budget returns the exact unprocessed tick remainder");
    near(result.simulatedSeconds + result.unprocessedSeconds, result.requestedSeconds,
         "budget-limited tick conserves requested time");
    near(simulation.matchState().matchClockSeconds, 0.3,
         "match clock advances only for work-budget commits");
    near(simulation.players().front().capsule.segmentStart.x, 0.06,
         "player world state retains the three committed movements");
}

void testControlledTickRejectsZeroWorkBudget() {
    MatchSimulationConfig config{};
    config.maximumPlayerMotionWorkUnitsPerTick = 0U;
    config.playerMotionControllers = {
        {52U, {1.0, 2.0, 1.0, 1.0}, 0.0, {}}
    };
    MatchSimulationInitialState initial{};
    initial.ball = {{10.0, 10.0, 10.0}, 0.1};
    initial.players = {
        {52U, {{0.0, -0.5, 0.0}, {0.0, 0.5, 1.0}, 0.2}, {{}, 1.0}, {}}
    };
    throws([&] { (void)MatchSimulation(config, initial); },
           "zero controlled-tick work budget is rejected at construction");
}


void testControlledTickStopsWhenRemainingTimeCannotRepresentSubstepProgress() {
    MatchSimulationConfig config{};
    config.match.halfDurationSeconds = 1.0e300;
    config.restitution = 0.0;
    config.frictionCoefficient = 0.0;
    config.maxContactIterations = 8U;
    config.maximumPlayerMotionSubstepSeconds = 1.0e-300;
    config.minimumPlayerMotionSubstepSeconds = 1.0e-300;
    config.maximumPlayerMotionRetries = 1U;
    config.maximumPlayerMotionWorkUnitsPerTick = 4U;
    config.playerMotionControllers = {
        {53U, {0.0, 1.0, 1.0, 1.0}, 0.0, {}}
    };
    MatchSimulationInitialState initial{};
    initial.ball = {{10.0, 10.0, 10.0}, 0.1};
    initial.players = {
        {53U, {{0.0, -0.5, 0.0}, {0.0, 0.5, 1.0}, 0.2}, {{}, 1.0}, {}}
    };
    MatchSimulation simulation(config, initial);
    simulation.kickOff();
    const auto result = simulation.tick(1.0e300);
    expect(result.status == MatchSimulationTickStatus::ProgressInvariantViolation,
           "tick reports when a positive substep cannot reduce represented remaining time");
    near(result.simulatedSeconds, 0.0,
         "unrepresentable remaining-time progress is rejected before commit");
    near(result.unprocessedSeconds, 1.0e300,
         "progress invariant failure returns the entire unprocessed duration");
    near(simulation.matchState().matchClockSeconds, 0.0,
         "progress invariant failure does not advance the match clock");
    near(simulation.players().front().capsule.segmentStart.x, 0.0,
         "progress invariant failure does not commit candidate player movement");
}


void testMatchSimulationBuildsPerceptionFromCommittedWorldAndTeamState() {
    MatchSimulationConfig config{};
    config.match.halfDurationSeconds = 2.0;
    config.restitution = 0.0;
    config.frictionCoefficient = 0.0;
    config.maxContactIterations = 8U;
    config.playerMotionControllers = {
        {100U, {0.0, 2.0, 2.0, 2.0}, 1.5707963267948966, {}}
    };

    MatchSimulationInitialState initial{};
    initial.ball = {{3.0, 0.0, 0.0}, 0.1};
    initial.ballBody = {{0.0, 1.0, 0.0}, 1.0};
    initial.players = {
        {100U, {{0.0, -0.5, 0.0}, {0.0, 0.5, 1.0}, 0.2}, {{}, 1.0}, {}, 1U},
        {101U, {{2.0, -0.5, 0.0}, {2.0, 0.5, 1.0}, 0.2}, {{}, 1.0}, {}, 1U},
        {201U, {{0.0, 2.5, 0.0}, {0.0, 3.5, 1.0}, 0.2}, {{}, 1.0}, {}, 2U}
    };

    MatchSimulation simulation(config, initial);
    const auto perception = simulation.perceptionForPlayer(100U, {10.0, 3.1415926535897932});
    expect(perception.ball.has_value(),
           "integrated perception sees the ball from committed match state");
    if (perception.ball) {
        near(perception.ball->distance, 3.0, "integrated perception uses authoritative ball position");
        near(perception.ball->bearingRadians, -1.5707963267948966,
             "integrated perception uses controlled player's heading");
        near(perception.ball->relativeVelocity.y, 1.0,
             "integrated perception uses authoritative ball velocity");
    }
    expect(perception.nearestTeammate && perception.nearestTeammate->playerId == 101U,
           "integrated perception identifies nearest teammate from team IDs");
    expect(perception.nearestOpponent && perception.nearestOpponent->playerId == 201U,
           "integrated perception identifies nearest opponent from team IDs");
    throws([&] { (void)simulation.perceptionForPlayer(999U, {10.0, 3.1415926535897932}); },
           "integrated perception rejects unknown observer IDs");
}

 
void testMatchSimulationAcquiresAndRetainsPossessionFromCommittedContact() {
    MatchSimulationConfig config{};
    config.match.halfDurationSeconds = 2.0;
    config.restitution = 0.0;
    config.frictionCoefficient = 0.0;
    config.maxContactIterations = 8U;
    config.ballPossession = BallPossessionConfig{0.2, 1.0, 0.5, 2.0, 0.0};

    MatchSimulationInitialState initial{};
    initial.ball = {{-1.0, 0.0, 0.0}, 0.25};
    initial.ballBody = {{2.0, 0.0, 0.0}, 1.0};
    initial.players = {
        {10U, {{0.0, -0.5, 0.0}, {0.0, 0.5, 0.0}, 0.25},
         {{}, 0.0}, {}, 7U}
    };

    MatchSimulation simulation(config, initial);
    simulation.kickOff();
    const auto acquisitionTick = simulation.tick(0.5);
    expect(simulation.ballPossessionState().ownerPlayerId &&
           *simulation.ballPossessionState().ownerPlayerId == 10U,
           "committed ball-player contact acquires authoritative possession");
    expect(simulation.ballPossessionState().ownerTeamId &&
           *simulation.ballPossessionState().ownerTeamId == 7U,
           "possession records authoritative player team ID");
    expect(!acquisitionTick.possessionEvents.empty() &&
           acquisitionTick.possessionEvents.back().transition == BallPossessionTransition::Acquired,
           "tick exposes possession acquisition event");

    const auto retentionTick = simulation.tick(0.1);
    expect(simulation.ballPossessionState().ownerPlayerId &&
           *simulation.ballPossessionState().ownerPlayerId == 10U,
           "possession is retained while owner remains within control thresholds");
    expect(!retentionTick.possessionEvents.empty() &&
           retentionTick.possessionEvents.back().transition == BallPossessionTransition::Retained,
           "tick exposes possession retention event");
}

void testCommittedReceiverContactAppliesControlledFirstTouchBeforePossession() {
    MatchSimulationConfig config{};
    config.match.halfDurationSeconds = 2.0;
    config.restitution = 1.0;
    config.frictionCoefficient = 0.0;
    config.maxContactIterations = 8U;
    config.ballPossession = BallPossessionConfig{0.2, 0.6, 0.5, 2.0, 0.0};
    config.ballReception = BallReceptionConfig{1.0, 0.25};

    MatchSimulationInitialState initial{};
    initial.ball = {{-1.0, 0.0, 0.0}, 0.25};
    initial.ballBody = {{2.0, 0.0, 0.0}, 1.0};
    initial.players = {
        {10U, {{0.0, -0.5, 0.0}, {0.0, 0.5, 0.0}, 0.25},
         {{}, 0.0}, {}, 7U}
    };

    MatchSimulationConfig baselineConfig = config;
    baselineConfig.ballReception.reset();
    MatchSimulation baseline(baselineConfig, initial);
    MatchSimulation simulation(config, initial);
    baseline.kickOff();
    simulation.kickOff();
    const auto baselineTick = baseline.tick(0.26);
    const auto tick = simulation.tick(0.26);

    expect(!tick.events.empty(),
           "first touch is driven by committed physical contact events");
    expect(!baselineTick.events.empty(),
           "baseline fixture includes the same physical contact");
    near(simulation.ball().center.x, baseline.ball().center.x,
         "controlled first touch does not teleport or otherwise move the ball");
    near(simulation.ball().center.y, baseline.ball().center.y,
         "controlled first touch preserves baseline ball Y position");
    near(simulation.ball().center.z, baseline.ball().center.z,
         "controlled first touch preserves baseline ball Z position");
    expect(simulation.ballPossessionState().ownerPlayerId &&
           *simulation.ballPossessionState().ownerPlayerId == 10U,
           "controlled first touch brings the receiver within acquisition speed threshold");
    near(simulation.ballBody().velocity.x, -0.5,
         "first touch applies explicit relative-velocity retention");
    expect(!tick.possessionEvents.empty() &&
           tick.possessionEvents.back().transition == BallPossessionTransition::Acquired,
           "controlled first touch and possession acquisition commit in the same tick");
}

void testFirstTouchRejectsContactAbovePossessionAcquisitionSpeed() {
    MatchSimulationConfig config{};
    config.match.halfDurationSeconds = 2.0;
    config.restitution = 1.0;
    config.frictionCoefficient = 0.0;
    config.maxContactIterations = 8U;
    // The committed collision remains too fast for either possession acquisition
    // or a controlled first touch, even though distance and impulse qualify.
    config.ballPossession = BallPossessionConfig{0.2, 0.1, 0.5, 2.0, 0.0};
    config.ballReception = BallReceptionConfig{1.0, 0.25};

    MatchSimulationInitialState initial{};
    initial.ball = {{-1.0, 0.0, 0.0}, 0.25};
    initial.ballBody = {{2.0, 0.0, 0.0}, 1.0};
    initial.players = {
        {10U, {{0.0, -0.5, 0.0}, {0.0, 0.5, 0.0}, 0.25},
         {{}, 0.0}, {}, 7U}
    };

    MatchSimulationConfig baselineConfig = config;
    baselineConfig.ballReception.reset();
    MatchSimulation baseline(baselineConfig, initial);
    MatchSimulation simulation(config, initial);
    baseline.kickOff();
    simulation.kickOff();
    const auto baselineTick = baseline.tick(0.26);
    const auto tick = simulation.tick(0.26);

    expect(!tick.events.empty() && !baselineTick.events.empty(),
           "over-speed fixture still commits the physical player contact");
    expect(!simulation.ballPossessionState().ownerPlayerId,
           "over-speed contact does not acquire possession");
    near(simulation.ballBody().velocity.x, baseline.ballBody().velocity.x,
         "over-speed contact does not apply controlled first-touch damping");
    near(simulation.ballBody().velocity.y, baseline.ballBody().velocity.y,
         "over-speed contact preserves baseline lateral velocity");
}

void testControlledPlayerMotionPathAppliesFirstTouchOnCommittedContact() {
    MatchSimulationConfig config{};
    config.match.halfDurationSeconds = 2.0;
    config.restitution = 1.0;
    config.frictionCoefficient = 0.0;
    config.maxContactIterations = 8U;
    config.maximumPlayerMotionSubstepSeconds = 0.1;
    config.minimumPlayerMotionSubstepSeconds = 0.0125;
    config.maximumPlayerMotionRetries = 8U;
    config.ballPossession = BallPossessionConfig{0.2, 0.6, 0.5, 2.0, 0.0};
    config.ballReception = BallReceptionConfig{1.0, 0.25};
    config.playerMotionControllers = {
        {10U, {0.0, 0.0, 0.0, 0.0}, 0.0, {}}
    };

    MatchSimulationInitialState initial{};
    initial.ball = {{-1.0, 0.0, 0.0}, 0.25};
    initial.ballBody = {{2.0, 0.0, 0.0}, 1.0};
    initial.players = {
        {10U, {{0.0, -0.5, 0.0}, {0.0, 0.5, 0.0}, 0.25},
         {{}, 0.0}, {}, 7U}
    };

    MatchSimulation simulation(config, initial);
    simulation.kickOff();
    const auto tick = simulation.tick(0.26);

    expect(tick.status == MatchSimulationTickStatus::Completed &&
           tick.worldStatus == WorldStepStatus::Completed,
           "controlled PlayerMotion path completes committed reception substeps");
    near(tick.simulatedSeconds, 0.26,
         "controlled PlayerMotion path commits the complete requested duration");
    expect(!tick.events.empty(),
           "controlled PlayerMotion path exposes committed ball/player contact");
    expect(simulation.ballPossessionState().ownerPlayerId &&
           *simulation.ballPossessionState().ownerPlayerId == 10U,
           "controlled PlayerMotion contact applies first touch before possession acquisition");
    near(simulation.ballBody().velocity.x, -0.5,
         "controlled PlayerMotion first touch uses configured relative-velocity retention");
    const auto* motion = simulation.playerMotionState(10U);
    expect(motion != nullptr,
           "controlled PlayerMotion state remains available after reception");
    if (motion != nullptr) {
        near(motion->velocity.x, simulation.players().front().body.velocity.x,
             "first touch uses the committed collision-resolved player velocity");
    }
    expect(tick.possessionEvents.size() == 1U &&
           tick.possessionEvents.front().transition == BallPossessionTransition::Acquired,
           "controlled PlayerMotion reception emits exactly one possession acquisition");
}

void testSustainedContactAppliesFirstTouchOnlyOnceAcrossCommittedSubsteps() {
    MatchSimulationConfig config{};
    config.match.halfDurationSeconds = 2.0;
    config.restitution = 0.0;
    config.frictionCoefficient = 0.0;
    config.maxContactIterations = 8U;
    config.maximumPlayerMotionSubstepSeconds = 0.1;
    config.minimumPlayerMotionSubstepSeconds = 0.0125;
    config.maximumPlayerMotionRetries = 8U;
    config.ballPossession = BallPossessionConfig{0.2, 0.6, 0.5, 2.0, 0.0};
    config.ballReception = BallReceptionConfig{1.0, 0.0};
    config.playerMotionControllers = {
        {10U, {0.0, 0.0, 0.0, 0.0}, 0.0, {}}
    };

    MatchSimulationInitialState initial{};
    initial.ball = {{-1.0, 0.0, 0.0}, 0.25};
    initial.ballBody = {{2.0, 0.0, 0.0}, 1.0};
    initial.players = {
        {10U, {{0.0, -0.5, 0.0}, {0.0, 0.5, 0.0}, 0.25},
         {{}, 0.0}, {}, 7U}
    };

    MatchSimulation simulation(config, initial);
    simulation.kickOff();
    const auto tick = simulation.tick(0.5);

    expect(tick.status == MatchSimulationTickStatus::Completed &&
           tick.worldStatus == WorldStepStatus::Completed,
           "sustained-contact fixture completes all committed substeps");
    near(tick.simulatedSeconds, 0.5,
         "sustained-contact fixture commits the complete tick");
    const auto playerContacts = std::count_if(
        tick.events.begin(), tick.events.end(),
        [](const WorldContactEvent& event) {
            return event.target == WorldContactTarget::Player && event.playerId == 10U;
        });
    expect(playerContacts == 1U,
           "resting contact across later substeps does not fabricate repeated contact episodes");
    near(simulation.ballBody().velocity.x, 0.0,
         "zero-retention first touch is not repeatedly re-applied during sustained contact");
    expect(simulation.ballPossessionState().ownerPlayerId == 10U,
           "sustained contact retains the acquired receiver");
}

void testOpponentContactDoesNotFirstTouchWhileCurrentOwnerRetainsPossession() {
    MatchSimulationConfig config{};
    config.match.halfDurationSeconds = 4.0;
    config.restitution = 1.0;
    config.frictionCoefficient = 0.0;
    config.maxContactIterations = 8U;
    config.ballPossession = BallPossessionConfig{0.2, 0.6, 0.5, 3.0, 0.0};
    config.ballReception = BallReceptionConfig{1.0, 0.25};

    MatchSimulationInitialState initial{};
    initial.ball = {{-1.0, 0.0, 0.0}, 0.25};
    initial.ballBody = {{2.0, 0.0, 0.0}, 1.0};
    initial.players = {
        {10U, {{0.0, -0.5, 0.0}, {0.0, 0.5, 0.0}, 0.25},
         {{}, 0.0}, {}, 7U},
        {20U, {{-2.0, -0.5, 0.0}, {-2.0, 0.5, 0.0}, 0.25},
         {{}, 0.0}, {}, 8U}
    };

    MatchSimulation simulation(config, initial);
    simulation.kickOff();

    const auto acquisitionTick = simulation.tick(0.26);
    expect(!acquisitionTick.events.empty(),
           "owner acquisition fixture commits the initial receiver contact");
    expect(simulation.ballPossessionState().ownerPlayerId == 10U,
           "initial physical contact establishes player 10 as owner");

    const auto competingTick = simulation.tick(3.5);
    expect(!competingTick.events.empty(),
           "opponent fixture commits a subsequent competing ball contact");
    expect(simulation.ballPossessionState().ownerPlayerId == 10U,
           "current owner is retained despite opponent contact inside retention thresholds");
    near(simulation.ballBody().velocity.x, 0.5,
         "opponent contact receives physical bounce response without competing first-touch damping");
    expect(competingTick.possessionEvents.size() == 1U &&
           competingTick.possessionEvents.front().transition ==
               BallPossessionTransition::Retained,
           "competing contact emits retention rather than a duplicate transfer event");
}

void testOpponentContactTransfersAfterCurrentOwnerFailsRetention() {
    MatchSimulationConfig config{};
    config.match.halfDurationSeconds = 4.0;
    config.restitution = 1.0;
    config.frictionCoefficient = 0.0;
    config.maxContactIterations = 8U;
    config.ballPossession = BallPossessionConfig{0.2, 0.6, 0.3, 3.0, 0.0};
    config.ballReception = BallReceptionConfig{1.0, 0.25};

    MatchSimulationInitialState initial{};
    initial.ball = {{-1.0, 0.0, 0.0}, 0.25};
    initial.ballBody = {{2.0, 0.0, 0.0}, 1.0};
    initial.players = {
        {10U, {{0.0, -0.5, 0.0}, {0.0, 0.5, 0.0}, 0.25},
         {{}, 0.0}, {}, 7U},
        {20U, {{-2.0, -0.5, 0.0}, {-2.0, 0.5, 0.0}, 0.25},
         {{}, 0.0}, {}, 8U}
    };

    MatchSimulation simulation(config, initial);
    simulation.kickOff();
    const auto acquisitionTick = simulation.tick(0.26);
    expect(!acquisitionTick.events.empty() &&
           simulation.ballPossessionState().ownerPlayerId == 10U,
           "fixture establishes player 10 as initial owner");

    const auto transferTick = simulation.tick(2.05);
    expect(!transferTick.events.empty(),
           "opponent makes a committed physical contact after owner leaves retention range");
    expect(simulation.ballPossessionState().ownerPlayerId == 20U,
           "opponent becomes owner after previous owner fails retention eligibility");
    expect(transferTick.possessionEvents.size() == 1U &&
           transferTick.possessionEvents.front().transition ==
               BallPossessionTransition::Transferred &&
           transferTick.possessionEvents.front().previousOwnerPlayerId == 10U &&
           transferTick.possessionEvents.front().newOwnerPlayerId == 20U,
           "possession transfer emits exactly one correctly attributed transition");
    near(simulation.ballBody().velocity.x, 0.125,
         "new receiver first touch applies calibrated velocity retention");
}

void testFirstTouchReceiverSelectionIsInvariantToPlayerVectorOrder() {
    MatchSimulationConfig config{};
    config.match.halfDurationSeconds = 2.0;
    config.restitution = 1.0;
    config.frictionCoefficient = 0.0;
    config.maxContactIterations = 8U;
    config.ballPossession = BallPossessionConfig{0.2, 0.6, 0.5, 2.0, 0.0};
    config.ballReception = BallReceptionConfig{1.0, 0.25};

    MatchSimulationInitialState initial{};
    initial.ball = {{-1.0, 0.0, 0.0}, 0.25};
    initial.ballBody = {{2.0, 0.0, 0.0}, 1.0};
    initial.players = {
        {20U, {{0.0, -0.5, 0.0}, {0.0, 0.5, 0.0}, 0.25},
         {{}, 0.0}, {}, 7U},
        {10U, {{0.0, -0.5, 0.0}, {0.0, 0.5, 0.0}, 0.25},
         {{}, 0.0}, {}, 7U}
    };

    MatchSimulationInitialState reversed = initial;
    std::reverse(reversed.players.begin(), reversed.players.end());

    MatchSimulation first(config, initial);
    MatchSimulation second(config, reversed);
    first.kickOff();
    second.kickOff();
    const auto firstTick = first.tick(0.26);
    const auto secondTick = second.tick(0.26);

    expect(firstTick.events.size() == secondTick.events.size(),
           "reversing player vector preserves committed contact event count");
    expect(first.ballPossessionState().ownerPlayerId &&
           second.ballPossessionState().ownerPlayerId,
           "both player orderings establish a receiver");
    if (first.ballPossessionState().ownerPlayerId &&
        second.ballPossessionState().ownerPlayerId) {
        expect(*first.ballPossessionState().ownerPlayerId == 10U,
               "simultaneous equal-ranked contacts use the lowest stable player ID");
        expect(first.ballPossessionState().ownerPlayerId ==
               second.ballPossessionState().ownerPlayerId,
               "first-touch receiver selection is invariant to player vector order");
    }
    near(first.ballBody().velocity.x, second.ballBody().velocity.x,
         "first-touch replay preserves ball velocity under player permutation");
    near(first.ball().center.x, second.ball().center.x,
         "first-touch replay preserves ball position under player permutation");
}

void testControlledFirstTouchReplayIsDeterministic() {
    MatchSimulationConfig config{};
    config.match.halfDurationSeconds = 2.0;
    config.restitution = 1.0;
    config.frictionCoefficient = 0.0;
    config.maxContactIterations = 8U;
    config.ballPossession = BallPossessionConfig{0.2, 0.6, 0.5, 2.0, 0.0};
    config.ballReception = BallReceptionConfig{1.0, 0.25};

    MatchSimulationInitialState initial{};
    initial.ball = {{-1.0, 0.0, 0.0}, 0.25};
    initial.ballBody = {{2.0, 0.0, 0.0}, 1.0};
    initial.players = {
        {10U, {{0.0, -0.5, 0.0}, {0.0, 0.5, 0.0}, 0.25},
         {{}, 0.0}, {}, 7U}
    };

    MatchSimulation first(config, initial);
    MatchSimulation replay(config, initial);
    first.kickOff();
    replay.kickOff();

    const auto firstTick = first.tick(0.26);
    const auto replayTick = replay.tick(0.26);
    expect(firstTick.status == replayTick.status &&
           firstTick.worldStatus == replayTick.worldStatus,
           "identical first-touch replays preserve tick status");
    near(firstTick.simulatedSeconds, replayTick.simulatedSeconds,
         "identical first-touch replays preserve committed duration");
    expect(firstTick.events.size() == replayTick.events.size(),
           "identical first-touch replays preserve contact event count");
    if (firstTick.events.size() == replayTick.events.size()) {
        for (std::size_t i = 0U; i < firstTick.events.size(); ++i) {
            expect(firstTick.events[i].target == replayTick.events[i].target &&
                   firstTick.events[i].ballId == replayTick.events[i].ballId &&
                   firstTick.events[i].playerId == replayTick.events[i].playerId,
                   "identical first-touch replays preserve contact event identity");
            near(firstTick.events[i].timeSeconds, replayTick.events[i].timeSeconds,
                 "identical first-touch replays preserve contact event time");
            near(firstTick.events[i].normalImpulse, replayTick.events[i].normalImpulse,
                 "identical first-touch replays preserve contact impulse");
        }
    }
    expect(firstTick.possessionEvents.size() == replayTick.possessionEvents.size(),
           "identical first-touch replays preserve possession event count");
    if (firstTick.possessionEvents.size() == replayTick.possessionEvents.size()) {
        for (std::size_t i = 0U; i < firstTick.possessionEvents.size(); ++i) {
            expect(firstTick.possessionEvents[i].transition ==
                       replayTick.possessionEvents[i].transition &&
                   firstTick.possessionEvents[i].previousOwnerPlayerId ==
                       replayTick.possessionEvents[i].previousOwnerPlayerId &&
                   firstTick.possessionEvents[i].newOwnerPlayerId ==
                       replayTick.possessionEvents[i].newOwnerPlayerId,
                   "identical first-touch replays preserve possession transition identity");
            near(firstTick.possessionEvents[i].timeSeconds,
                 replayTick.possessionEvents[i].timeSeconds,
                 "identical first-touch replays preserve possession event time");
        }
    }
    near(first.ball().center.x, replay.ball().center.x,
         "identical first-touch replays preserve ball X position");
    near(first.ballBody().velocity.x, replay.ballBody().velocity.x,
         "identical first-touch replays preserve ball X velocity");
    expect(first.ballPossessionState().ownerPlayerId ==
               replay.ballPossessionState().ownerPlayerId,
           "identical first-touch replays preserve possession owner");
}

void testReceptionCalibrationRequiresPossessionAndValidMassAndRetention() {
    MatchSimulationConfig config{};
    config.match.halfDurationSeconds = 2.0;
    config.ballReception = BallReceptionConfig{1.0, 0.5};
    MatchSimulationInitialState initial{};
    initial.ball = {{}, 0.1};
    initial.ballBody = {{}, 1.0};
    throws([&] { MatchSimulation invalid(config, initial); },
           "controlled first touch requires possession tracking");

    config.ballPossession = BallPossessionConfig{0.2, 1.0, 0.5, 2.0, 0.0};
    config.ballReception = BallReceptionConfig{0.0, 0.5};
    throws([&] { MatchSimulation invalid(config, initial); },
           "first touch rejects non-positive ball mass");
    config.ballReception = BallReceptionConfig{1.0, 1.5};
    throws([&] { MatchSimulation invalid(config, initial); },
           "first touch rejects retention outside [0,1]");
}

void testReceptionModeDoesNotChangeBallWithoutCommittedContact() {
    MatchSimulationConfig baselineConfig{};
    baselineConfig.match.halfDurationSeconds = 2.0;
    baselineConfig.restitution = 0.0;
    baselineConfig.frictionCoefficient = 0.0;
    baselineConfig.maxContactIterations = 8U;
    baselineConfig.ballPossession = BallPossessionConfig{0.5, 2.0, 0.8, 3.0, 0.0};

    MatchSimulationConfig receptionConfig = baselineConfig;
    receptionConfig.ballReception = BallReceptionConfig{1.0, 0.0};

    MatchSimulationInitialState initial{};
    initial.ball = {{-0.7, 0.0, 0.0}, 0.2};
    initial.ballBody = {{0.5, 0.0, 0.0}, 1.0};
    initial.players = {
        {10U, {{0.0, -0.5, 0.0}, {0.0, 0.5, 0.0}, 0.2},
         {{}, 0.0}, {}, 7U}
    };

    MatchSimulation baseline(baselineConfig, initial);
    MatchSimulation reception(receptionConfig, initial);
    baseline.kickOff();
    reception.kickOff();
    const auto baselineTick = baseline.tick(0.1);
    const auto receptionTick = reception.tick(0.1);

    expect(baselineTick.events.empty() && receptionTick.events.empty(),
           "fixture has no committed ball/player contact");
    near(reception.ball().center.x, baseline.ball().center.x,
         "reception mode without contact preserves ordinary ball integration");
    near(reception.ballBody().velocity.x, baseline.ballBody().velocity.x,
         "reception mode without contact does not alter ball velocity");
    expect(!reception.ballPossessionState().ownerPlayerId,
           "reception mode without contact cannot acquire possession");
}

void testMatchSimulationDoesNotAcquireFromProximityWithoutContact() {
    MatchSimulationConfig config{};
    config.match.halfDurationSeconds = 2.0;
    config.restitution = 0.0;
    config.frictionCoefficient = 0.0;
    config.maxContactIterations = 8U;
    config.ballPossession = BallPossessionConfig{0.5, 2.0, 0.8, 3.0, 0.0};

    MatchSimulationInitialState initial{};
    initial.ball = {{-0.7, 0.0, 0.0}, 0.2};
    initial.ballBody = {{}, 1.0};
    initial.players = {
        {10U, {{0.0, -0.5, 0.0}, {0.0, 0.5, 0.0}, 0.2},
         {{}, 0.0}, {}, 7U}
    };

    MatchSimulation simulation(config, initial);
    simulation.kickOff();
    (void)simulation.tick(0.1);
    expect(!simulation.ballPossessionState().ownerPlayerId,
           "nearby player without committed physical contact does not acquire possession");
}


void testMatchSimulationDecisionQueryMovesTowardBallWithoutPossession() {
    MatchSimulationConfig config{};
    config.match.halfDurationSeconds = 2.0;
    config.restitution = 0.0;
    config.frictionCoefficient = 0.0;
    config.maxContactIterations = 8U;

    MatchSimulationInitialState initial{};
    initial.ball = {{3.0, 0.0, 0.0}, 0.2};
    initial.ballBody = {{}, 1.0};
    initial.players = {
        {100U, {{0.0, -0.5, 0.0}, {0.0, 0.5, 0.0}, 0.2},
         {{}, 1.0}, {}, 1U}
    };

    MatchSimulation simulation(config, initial);
    const auto decision = simulation.decisionForPlayer(
        100U, {10.0, 6.28318530717958647692}, {5.0, 5.0});
    expect(decision.action == PlayerDecisionAction::MoveToBall,
           "match decision query moves toward visible ball when possession is unknown");
    near(decision.targetPosition.x, 3.0,
         "match decision query reconstructs authoritative ball world X");
    near(decision.targetPosition.y, 0.0,
         "match decision query reconstructs authoritative ball world Y");
    throws([&] {
        (void)simulation.decisionForPlayer(
            999U, {10.0, 6.28318530717958647692}, {0.0, 0.0});
    }, "decision query rejects unknown player ID");
}

void testMatchSimulationDecisionQueryUsesAuthoritativePossessionAndTeamIdentity() {
    MatchSimulationConfig config{};
    config.match.halfDurationSeconds = 2.0;
    config.restitution = 0.0;
    config.frictionCoefficient = 0.0;
    config.maxContactIterations = 8U;
    config.ballPossession = BallPossessionConfig{0.2, 1.0, 0.5, 2.0, 0.0};

    MatchSimulationInitialState initial{};
    initial.ball = {{-1.0, 0.0, 0.0}, 0.25};
    initial.ballBody = {{2.0, 0.0, 0.0}, 1.0};
    initial.players = {
        {100U, {{-2.0, -0.5, 0.0}, {-2.0, 0.5, 0.0}, 0.25},
         {{}, 0.0}, {}, 1U},
        {200U, {{0.0, -0.5, 0.0}, {0.0, 0.5, 0.0}, 0.25},
         {{}, 0.0}, {}, 2U}
    };

    MatchSimulation simulation(config, initial);
    simulation.kickOff();
    (void)simulation.tick(0.5);
    expect(simulation.ballPossessionState().ownerTeamId &&
           *simulation.ballPossessionState().ownerTeamId == 2U,
           "opponent team owns the ball after committed contact");

    const auto defenderDecision = simulation.decisionForPlayer(
        100U, {10.0, 6.28318530717958647692}, {-3.0, 0.0});
    expect(defenderDecision.action == PlayerDecisionAction::PressOpponent,
           "decision query selects press against authoritative opponent possession");
    expect(defenderDecision.targetPlayerId && *defenderDecision.targetPlayerId == 200U,
           "press target comes from perceived stable opponent ID");

    const auto ownerDecision = simulation.decisionForPlayer(
        200U, {10.0, 6.28318530717958647692}, {3.0, 0.0});
    expect(ownerDecision.action == PlayerDecisionAction::Support,
           "decision query selects support for the possessing team");
    near(ownerDecision.targetPosition.x, 3.0,
         "support uses explicit caller-provided world-space destination");
}


void testExecutePlayerDecisionConvertsFarTargetToBoundedAcceleration() {
    MatchSimulationConfig config{};
    config.match.halfDurationSeconds = 2.0;
    config.restitution = 0.0;
    config.frictionCoefficient = 0.0;
    config.maxContactIterations = 8U;
    config.playerMotionControllers = {
        {100U, {4.0, 5.0, 3.0, 2.0}, 0.0, {}}
    };
    MatchSimulationInitialState initial{};
    initial.ball = {{10.0, 0.0, 0.0}, 0.2};
    initial.ballBody = {{}, 1.0};
    initial.players = {
        {100U, {{0.0, -0.5, 0.0}, {0.0, 0.5, 0.0}, 0.2},
         {{}, 1.0}, {}, 1U}
    };
    MatchSimulation simulation(config, initial);
    const auto execution = simulation.executePlayerDecision(
        100U, {20.0, 6.28318530717958647692}, {0.0, 0.0}, {0.5, 2.0});
    expect(execution.decision.action == PlayerDecisionAction::MoveToBall,
           "far visible ball produces move-to-ball decision");
    near(execution.movementInput.requestedAcceleration.x, 4.0,
         "far target requests configured maximum acceleration in X");
    near(execution.movementInput.requestedAcceleration.y, 0.0,
         "far target requests no lateral acceleration");
    near(execution.movementInput.brakingIntensity, 0.0,
         "far target does not request braking");
    expect(execution.movementInput.desiredHeadingRadians.has_value(),
           "far target supplies desired heading");
    simulation.kickOff();
    (void)simulation.tick(0.1);
    expect(simulation.playerMotionState(100U)->velocity.x > 0.0,
           "executed decision changes player velocity through PlayerMotion");
}

void testExecutePlayerDecisionAppliesCalibratedBrakingNearTarget() {
    MatchSimulationConfig config{};
    config.match.halfDurationSeconds = 2.0;
    config.restitution = 0.0;
    config.frictionCoefficient = 0.0;
    config.maxContactIterations = 8U;
    config.playerMotionControllers = {
        {100U, {4.0, 5.0, 3.0, 2.0}, 0.0, {}}
    };
    MatchSimulationInitialState initial{};
    initial.ball = {{1.0, 0.0, 0.0}, 0.2};
    initial.ballBody = {{}, 1.0};
    initial.players = {
        {100U, {{0.0, -0.5, 0.0}, {0.0, 0.5, 0.0}, 0.2},
         {{1.0, 0.0, 0.0}, 1.0}, {}, 1U}
    };
    MatchSimulation simulation(config, initial);
    const auto execution = simulation.executePlayerDecision(
        100U, {5.0, 6.28318530717958647692}, {0.0, 0.0}, {0.5, 2.0});
    expect(execution.decision.action == PlayerDecisionAction::MoveToBall,
           "near visible ball retains move-to-ball intent");
    near(execution.movementInput.requestedAcceleration.length(), 0.0,
         "near target coasts rather than accelerating into the target");
    near(execution.movementInput.brakingIntensity, 2.0 / 3.0,
         "braking ramps linearly between braking distance and arrival radius");
    simulation.kickOff();
    (void)simulation.tick(0.1);
    expect(simulation.playerMotionState(100U)->velocity.x < 1.0,
           "PlayerMotion applies the generated braking request");
}

void testExecutePlayerDecisionRejectsMissingControllerAndInvalidDistances() {
    auto simulation = makeSimulation();
    throws([&] {
        (void)simulation.executePlayerDecision(
            999U, {10.0, 6.28318530717958647692}, {}, {0.5, 2.0});
    }, "decision execution rejects players without motion controllers");
    throws([&] {
        (void)simulation.executePlayerDecision(
            999U, {10.0, 6.28318530717958647692}, {}, {2.0, 1.0});
    }, "decision execution rejects braking distance below arrival radius");
}


MatchSimulation makePossessingSimulation() {
    MatchSimulationConfig config{};
    config.match.halfDurationSeconds = 3.0;
    config.restitution = 0.0;
    config.frictionCoefficient = 0.0;
    config.maxContactIterations = 8U;
    config.ballPossession = BallPossessionConfig{0.2, 1.0, 0.5, 2.0, 0.0};
    MatchSimulationInitialState initial{};
    initial.ball = {{-1.0, 0.0, 0.0}, 0.25};
    initial.ballBody = {{2.0, 0.0, 0.0}, 1.0};
    initial.players = {
        {10U, {{0.0, -0.5, 0.0}, {0.0, 0.5, 0.0}, 0.25},
         {{}, 0.0}, {}, 7U}
    };
    MatchSimulation simulation(config, initial);
    simulation.kickOff();
    (void)simulation.tick(0.5);
    return simulation;
}

void testMatchBallKickRequiresOwnerAndClearsPossession() {
    auto simulation = makePossessingSimulation();
    expect(simulation.ballPossessionState().ownerPlayerId == 10U,
           "fixture establishes authoritative possession before kick");
    const Vec3 positionBefore = simulation.ball().center;
    const Vec3 velocityBefore = simulation.ballBody().velocity;
    const auto result = simulation.executeBallAction(
        10U, BallActionType::Kick, {4.0, 0.0, 2.0}, 2.0, 0.0);
    expect(result.action.applied, "authorized kick applies physical impulse");
    near(result.action.ball.velocity.x,
         simulation.ballBody().velocity.x,
         "kick result and authoritative world ball velocity agree");
    near(simulation.ballBody().velocity.x,
         velocityBefore.x + result.action.velocityChange.x,
         "kick updates authoritative world velocity by computed delta");
    near(simulation.ball().center.x, positionBefore.x,
         "kick does not teleport ball position");
    expect(result.possessionTransition == BallPossessionTransition::Lost,
           "kick returns explicit possession-lost transition");
    expect(result.previousOwnerPlayerId && *result.previousOwnerPlayerId == 10U,
           "kick identifies previous possession owner");
    expect(!simulation.ballPossessionState().ownerPlayerId,
           "kick clears stale possession immediately");
    throws([&] {
        (void)simulation.executeBallAction(
            10U, BallActionType::Pass, {1.0, 0.0, 0.0}, 1.0, 0.0);
    }, "player cannot issue another ball action after losing possession");
}

void testMatchBallTrapPreservesPossessionAndUsesPlayerVelocity() {
    auto simulation = makePossessingSimulation();
    const auto owner = simulation.ballPossessionState().ownerPlayerId;
    expect(owner && *owner == 10U, "trap fixture has a possession owner");
    const Vec3 playerVelocity = simulation.players().front().body.velocity;
    const auto result = simulation.executeBallAction(
        10U, BallActionType::Trap, {}, 0.43, 0.0);
    expect(result.action.applied, "trap applies configured relative-velocity damping");
    near(simulation.ballBody().velocity.x, playerVelocity.x,
         "zero-retention trap synchronizes ball X velocity to player");
    near(simulation.ballBody().velocity.y, playerVelocity.y,
         "zero-retention trap synchronizes ball Y velocity to player");
    expect(simulation.ballPossessionState().ownerPlayerId == owner,
           "trap retains authoritative possession");
    expect(result.possessionTransition == BallPossessionTransition::None,
           "trap does not emit possession loss");
}

void testMatchBallActionRejectsMissingPossessionAndUnconfiguredTracking() {
    MatchSimulationConfig config{};
    config.match.halfDurationSeconds = 2.0;
    config.restitution = 0.0;
    config.frictionCoefficient = 0.0;
    config.maxContactIterations = 8U;
    MatchSimulationInitialState initial{};
    initial.ball = {{}, 0.2};
    initial.ballBody = {{}, 1.0};
    initial.players = {
        {10U, {{0.0, -0.5, 0.0}, {0.0, 0.5, 0.0}, 0.2}, {{}, 0.0}, {}, 7U}
    };
    MatchSimulation noTracking(config, initial);
    throws([&] {
        (void)noTracking.executeBallAction(
            10U, BallActionType::Kick, {1.0, 0.0, 0.0}, 1.0, 0.0);
    }, "ball actions require possession tracking to be configured");

    config.ballPossession = BallPossessionConfig{0.2, 1.0, 0.5, 2.0, 0.0};
    MatchSimulation unowned(config, initial);
    throws([&] {
        (void)unowned.executeBallAction(
            10U, BallActionType::Kick, {1.0, 0.0, 0.0}, 1.0, 0.0);
    }, "ball actions reject players without authoritative possession");
}

void testZeroImpulseDoesNotClearPossession() {
    auto simulation = makePossessingSimulation();
    const auto owner = simulation.ballPossessionState().ownerPlayerId;
    const auto result = simulation.executeBallAction(
        10U, BallActionType::Pass, {}, 1.0, 0.0);
    expect(!result.action.applied, "zero impulse is a no-op");
    expect(simulation.ballPossessionState().ownerPlayerId == owner,
           "no-op action does not clear possession");
    expect(result.possessionTransition == BallPossessionTransition::None,
           "no-op action reports no possession transition");
}


void testSeparatedRecontactTriggersASecondControlledFirstTouch() {
    MatchSimulationConfig config{};
    config.match.halfDurationSeconds = 8.0;
    config.restitution = 1.0;
    config.frictionCoefficient = 0.0;
    config.maxContactIterations = 8U;
    config.staticPlane = PlaneCollider{{1.0, 0.0, 0.0}, -2.0};
    config.maximumPlayerMotionSubstepSeconds = 0.1;
    config.minimumPlayerMotionSubstepSeconds = 0.0125;
    config.maximumPlayerMotionRetries = 8U;
    config.ballPossession = BallPossessionConfig{0.2, 0.6, 0.5, 2.0, 0.0};
    config.ballReception = BallReceptionConfig{1.0, 0.5};
    config.playerMotionControllers = {
        {10U, {0.0, 0.0, 0.0, 0.0}, 0.0, {}}
    };

    MatchSimulationInitialState initial{};
    initial.ball = {{-1.0, 0.0, 0.0}, 0.25};
    initial.ballBody = {{2.0, 0.0, 0.0}, 1.0};
    initial.players = {
        {10U, {{0.0, -0.5, 0.0}, {0.0, 0.5, 0.0}, 0.25},
         {{}, 0.0}, {}, 7U}
    };

    MatchSimulation simulation(config, initial);
    simulation.kickOff();

    const auto firstContactTick = simulation.tick(0.26);
    const auto firstPlayerContacts = std::count_if(
        firstContactTick.events.begin(), firstContactTick.events.end(),
        [](const WorldContactEvent& event) {
            return event.target == WorldContactTarget::Player && event.playerId == 10U;
        });
    expect(firstContactTick.status == MatchSimulationTickStatus::Completed,
           "initial reception tick completes");
    expect(firstPlayerContacts == 1U,
           "initial approach commits exactly one player contact");
    near(simulation.ballBody().velocity.x, -1.0,
         "first reception applies the configured half-relative-velocity response");

    const auto separationTick = simulation.tick(0.5);
    const auto separationPlayerContacts = std::count_if(
        separationTick.events.begin(), separationTick.events.end(),
        [](const WorldContactEvent& event) {
            return event.target == WorldContactTarget::Player && event.playerId == 10U;
        });
    expect(separationTick.status == MatchSimulationTickStatus::Completed,
           "separation interval completes");
    expect(separationTick.events.empty(),
           "separation interval contains no physical contact events");
    expect(separationPlayerContacts == 0U,
           "separation interval contains no player contact");
    expect(simulation.ball().center.x < -0.9,
           "ball has moved measurably away from the receiver during separation");

    const auto returnTick = simulation.tick(2.1);
    const auto returnPlayerContacts = std::count_if(
        returnTick.events.begin(), returnTick.events.end(),
        [](const WorldContactEvent& event) {
            return event.target == WorldContactTarget::Player && event.playerId == 10U;
        });
    const auto planeContacts = std::count_if(
        returnTick.events.begin(), returnTick.events.end(),
        [](const WorldContactEvent& event) {
            return event.target == WorldContactTarget::StaticPlane;
        });
    expect(returnTick.status == MatchSimulationTickStatus::Completed,
           "return trajectory completes after plane reflection");
    expect(planeContacts == 1U,
           "return trajectory commits the intervening static-plane contact");
    expect(returnPlayerContacts == 1U,
           "return trajectory commits a distinct second contact with the same player");
    near(simulation.ballBody().velocity.x, -0.5,
         "second separated contact applies controlled first touch a second time");
    expect(simulation.ballPossessionState().ownerPlayerId == 10U,
           "receiver can reacquire possession on the second committed contact");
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
    testCollisionResolvedVelocityFeedsBackIntoPlayerMotion();
    testControlledPlayerReplayIsIndependentOfInputVectorOrder();
    testAdaptiveRetryDiscardsPartialAttemptAndConservesTickTime();
    testControlledMotionClampsExactlyAtHalfTimeAndResumesSecondHalf();
    testControlledMotionMinimumSubstepExhaustionDoesNotCommitFailedAttempt();
    testControlledTickStopsAtConfiguredWorkBudgetAndPreservesCommittedProgress();
    testControlledTickRejectsZeroWorkBudget();
    testControlledTickStopsWhenRemainingTimeCannotRepresentSubstepProgress();
    testMatchSimulationBuildsPerceptionFromCommittedWorldAndTeamState();
    testMatchSimulationAcquiresAndRetainsPossessionFromCommittedContact();
    testCommittedReceiverContactAppliesControlledFirstTouchBeforePossession();
    testFirstTouchRejectsContactAbovePossessionAcquisitionSpeed();
    testControlledPlayerMotionPathAppliesFirstTouchOnCommittedContact();
    testSustainedContactAppliesFirstTouchOnlyOnceAcrossCommittedSubsteps();
    testSeparatedRecontactTriggersASecondControlledFirstTouch();
    testOpponentContactDoesNotFirstTouchWhileCurrentOwnerRetainsPossession();
    testOpponentContactTransfersAfterCurrentOwnerFailsRetention();
    testFirstTouchReceiverSelectionIsInvariantToPlayerVectorOrder();
    testControlledFirstTouchReplayIsDeterministic();
    testReceptionCalibrationRequiresPossessionAndValidMassAndRetention();
    testReceptionModeDoesNotChangeBallWithoutCommittedContact();
    testMatchSimulationDoesNotAcquireFromProximityWithoutContact();
    testMatchSimulationDecisionQueryMovesTowardBallWithoutPossession();
    testMatchSimulationDecisionQueryUsesAuthoritativePossessionAndTeamIdentity();
    testExecutePlayerDecisionConvertsFarTargetToBoundedAcceleration();
    testExecutePlayerDecisionAppliesCalibratedBrakingNearTarget();
    testExecutePlayerDecisionRejectsMissingControllerAndInvalidDistances();
    testMatchBallKickRequiresOwnerAndClearsPossession();
    testMatchBallTrapPreservesPossessionAndUsesPlayerVelocity();
    testMatchBallActionRejectsMissingPossessionAndUnconfiguredTracking();
    testZeroImpulseDoesNotClearPossession();
    if (failures != 0) {
        std::cerr << failures << " test assertion(s) failed\n";
        return 1;
    }
    std::cout << "Match simulation: all tests passed\n";
    return 0;
}
