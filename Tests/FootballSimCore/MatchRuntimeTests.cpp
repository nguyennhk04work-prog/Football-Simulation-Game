#include "FootballSimCore/MatchRuntime.h"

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
    expect(std::abs(actual - expected) < 1e-8, message);
}
template <typename F> void throws(F&& f, std::string_view message) {
    try { f(); expect(false, message); } catch (const std::exception&) {}
}

MatchState makeState() {
    MatchState state{};
    state.ball = {99U, {{0.0, 0.0, 5.0}, 0.11}, {0.0, 0.0, 0.0}, 1.0};
    for (std::uint64_t i = 0; i < 22U; ++i) {
        MatchPlayerState player{};
        player.id = i + 1U;
        player.teamId = static_cast<std::uint8_t>(i / 11U);
        player.motion.position = {static_cast<double>(i % 11U) * 4.0,
                                  static_cast<double>(i / 11U) * 20.0};
        player.movement = {20.0, 8.0, 8.0, 12.0};
        state.players.push_back(player);
    }
    return state;
}

void testRosterValidationRequiresElevenPerTeam() {
    MatchState state = makeState();
    state.players.pop_back();
    throws([&] { (void)advanceMatch(state, 1.0 / 60.0, {}); },
           "runtime rejects incomplete 22-player roster");
    state = makeState();
    state.players.back().teamId = 0U;
    throws([&] { (void)advanceMatch(state, 1.0 / 60.0, {}); },
           "runtime rejects unbalanced team roster");
}

void testFixedStepAndBacklogAreDeterministic() {
    const MatchState initial = makeState();
    MatchRuntimeConfig config{};
    config.maxSubstepsPerAdvance = 2U;
    const auto first = advanceMatch(initial, 3.0 / 60.0, {}, config);
    expect(first.substepsExecuted == 2U, "runtime respects maximum substeps per call");
    near(first.state.timeSeconds, 2.0 / 60.0, "match clock advances by executed fixed steps");
    near(first.state.accumulatedSeconds, 1.0 / 60.0, "unprocessed time remains in accumulator");

    const auto second = advanceMatch(first.state, 0.0, {}, config);
    expect(second.substepsExecuted == 1U, "runtime drains retained backlog on a later call");
    near(second.state.timeSeconds, 3.0 / 60.0, "backlog drain advances match clock exactly");
    near(second.state.accumulatedSeconds, 0.0, "backlog is fully consumed");
}

void testDecimalFixedStepRatiosDoNotDeferACompletedTick() {
    MatchRuntimeConfig config{};
    config.fixedStepSeconds = 0.1;
    config.maxSubstepsPerAdvance = 3U;
    config.gravityAcceleration = 0.0;
    const auto result = advanceMatch(makeState(), 0.3, {}, config);
    expect(result.substepsExecuted == 3U,
           "0.3 seconds at a 0.1-second fixed step executes all three ticks");
    near(result.state.timeSeconds, 0.3,
         "decimal fixed-step match clock advances by the requested three ticks");
    near(result.state.accumulatedSeconds, 0.0,
         "roundoff-sized negative remainder is normalized to zero");

    config.maxSubstepsPerAdvance = 2U;
    const auto capped = advanceMatch(makeState(), 0.3, {}, config);
    expect(capped.substepsExecuted == 2U,
           "decimal fixed-step workload still respects the per-call substep cap");
    near(capped.state.accumulatedSeconds, 0.1,
         "unexecuted decimal backlog is retained after reaching the substep cap");
    const auto drained = advanceMatch(capped.state, 0.0, {}, config);
    expect(drained.substepsExecuted == 1U,
           "retained decimal backlog drains as one later fixed step");
    near(drained.state.accumulatedSeconds, 0.0,
         "decimal backlog drains without leaving a roundoff-sized residual");
}
void testPlayerCommandAdvancesMotion() {
    MatchState state = makeState();
    const auto originalX = state.players.front().motion.position.x;
    const auto result = advanceMatch(state, 1.0 / 60.0,
        {{state.players.front().id, {{10.0, 0.0}, 0.0, 0.0}}});
    expect(result.substepsExecuted == 1U, "one fixed substep executes");
    expect(result.state.players.front().motion.position.x > originalX,
           "player command drives deterministic player motion");
    expect(state.players.front().motion.position.x == originalX,
           "advanceMatch does not mutate caller-owned state");
}

void testRuntimeReportsGoalCrossingFromAuthoritativeTrajectory() {
    MatchState state = makeState();
    state.ball.sphere.center = {49.0, 0.0, 1.0};
    state.ball.velocity = {120.0, 0.0, 0.0};
    MatchRuntimeConfig config{};
    config.goals.push_back({10U, 1U, 50.0, 1, 3.66, 0.0, 2.44});
    const auto result = advanceMatch(state, 1.0 / 60.0, {}, config);
    expect(result.goalCrossings.size() == 1U,
           "runtime reports one goal crossing from its authoritative WorldStep trajectory");
    if (!result.goalCrossings.empty()) {
        expect(result.goalCrossings.front().crossing.goalId == 10U &&
               result.goalCrossings.front().crossing.defendingTeamId == 1U,
               "runtime goal crossing preserves configured goal identity and defending team");
        near(result.goalCrossings.front().timeSeconds, 1.11 / 120.0,
             "runtime goal crossing is timestamped within the fixed step");
    }
    expect(!result.ballTrajectory.empty(),
           "match advance exposes the trajectory used for goal detection");
    if (!result.ballTrajectory.empty()) {
        near(result.ballTrajectory.front().startTimeSeconds, 0.0,
             "first match trajectory segment uses match-relative time");
    }
}

void testGoalCrossingsUseDeterministicTimeAndGoalIdOrder() {
    MatchState state = makeState();
    state.ball.sphere.center = {49.0, 0.0, 1.0};
    state.ball.velocity = {120.0, 0.0, 0.0};
    MatchRuntimeConfig config{};
    config.goals.push_back({20U, 1U, 50.0, 1, 3.66, 0.0, 2.44});
    config.goals.push_back({10U, 1U, 50.0, 1, 3.66, 0.0, 2.44});
    const auto result = advanceMatch(state, 1.0 / 60.0, {}, config);
    expect(result.goalCrossings.size() == 2U,
           "runtime reports both configured goal crossings");
    if (result.goalCrossings.size() == 2U) {
        expect(result.goalCrossings[0].crossing.goalId == 10U &&
               result.goalCrossings[1].crossing.goalId == 20U,
               "equal-time goal crossings are ordered by goal identifier");
        near(result.goalCrossings[0].timeSeconds, result.goalCrossings[1].timeSeconds,
             "same-plane goals cross at the same match time");
    }
}

void testSharedBallSurfaceConfigOverridesWorldStepCoefficients() {
    MatchState state = makeState();
    state.ball.sphere.center = {100.0, 100.0, 0.12};
    state.ball.velocity = {1.0, 0.0, -1.0};
    MatchRuntimeConfig config{};
    config.gravityAcceleration = 0.0;
    config.ballSurface = BallSurfaceConfig{0.0, 1.0, 0.0, 1.0};
    const auto result = advanceMatch(state, 1.0 / 60.0, {}, config);
    near(result.state.ball.velocity.z, 0.0,
         "shared surface restitution is applied by authoritative WorldStep");
    near(result.state.ball.velocity.x, 0.0,
         "shared surface dynamic friction is applied by authoritative WorldStep");
}

void testInvalidSharedBallSurfaceConfigIsRejected() {
    MatchRuntimeConfig config{};
    config.ballSurface = BallSurfaceConfig{1.1, 1.0, 0.0, 0.0};
    throws([&] { (void)advanceMatch(makeState(), 1.0 / 60.0, {}, config); },
           "shared surface restitution outside [0, 1] is rejected");
}

void testBallGravityAndClockAdvanceTogether() {
    MatchState state = makeState();
    const auto result = advanceMatch(state, 1.0 / 60.0, {});
    near(result.state.timeSeconds, 1.0 / 60.0, "match clock advances one fixed step");
    expect(result.state.ball.sphere.center.z < state.ball.sphere.center.z,
           "ball integrates gravity during match fixed step");
    expect(result.state.ball.velocity.z < 0.0,
           "ball velocity receives gravity during match fixed step");
}



void testRestingBallRemainsSupportedAcrossConsecutiveFixedSteps() {
    MatchState state = makeState();
    state.ball.sphere.center = {100.0, 100.0, state.ball.sphere.radius};
    state.ball.velocity = {1.0, 0.0, 0.0};
    const auto result = advanceMatch(state, 2.0 / 60.0, {});
    expect(result.substepsExecuted == 2U,
           "runtime executes consecutive steps while ball rests on the pitch");
    near(result.state.ball.sphere.center.z, state.ball.sphere.radius,
         "ground support prevents gravity from pushing a resting ball into the plane");
    near(result.state.timeSeconds, 2.0 / 60.0,
         "match clock continues while the ball remains ground-supported");
}

void testRuntimeAcquiresPossessionAndEmitsFirstTouchEvent() {
    MatchState state = makeState();
    state.ball.sphere.center = {0.5, 0.0, 0.5};
    state.ball.velocity = {2.0, 0.0, 0.0};
    MatchRuntimeConfig config{};
    config.possession.firstTouchVelocityRetention = 0.0;
    const auto result = advanceMatch(state, 1.0 / 60.0, {}, config);
    expect(result.state.possession.playerId == state.players.front().id,
           "runtime assigns nearby player as ball owner");
    expect(result.possessionEvents.size() == 1U,
           "runtime emits one possession transition event");
    expect(result.possessionEvents.front().event == PossessionEventType::Acquired,
           "runtime reports possession acquisition");
    near(result.state.ball.velocity.x, 0.0,
         "first touch adjusts ball velocity to the receiving player");
}

void testAccumulatorRejectsUnrepresentableElapsedTimeAndStepDrain() {
    MatchRuntimeConfig config{};
    config.fixedStepSeconds = 0.1;
    config.maxSubstepsPerAdvance = 1U;
    config.gravityAcceleration = 0.0;

    MatchState state = makeState();
    state.accumulatedSeconds = 1.0e16;
    throws([&] { (void)advanceMatch(state, 0.1, {}, config); },
           "runtime rejects elapsed time that would be rounded away by the accumulator");
    throws([&] { (void)advanceMatch(state, 0.0, {}, config); },
           "runtime rejects a fixed-step drain that cannot change the stored accumulator");
}

void testMaxContactIterationCountCannotOverflowTrajectoryReserve() {
    MatchRuntimeConfig config{};
    config.maxContactIterations = std::numeric_limits<std::size_t>::max();
    throws([&] { (void)advanceMatch(makeState(), 0.0, {}, config); },
           "runtime rejects a contact iteration count that would overflow trajectory reserve sizing");
}

void testClockRejectsFixedStepThatCannotAdvanceRepresentableTime() {
    MatchState state = makeState();
    state.timeSeconds = 1.0e16;
    throws([&] { (void)advanceMatch(state, 1.0 / 60.0, {}); },
           "runtime rejects a fixed step that rounds away and cannot advance the match clock");
}

void testTinyPositiveBallInverseMassDoesNotOverflowPossessionSetup() {
    MatchState state = makeState();
    state.ball.inverseMass = std::numeric_limits<double>::denorm_min();
    const auto result = advanceMatch(state, 1.0 / 60.0, {});
    expect(result.substepsExecuted == 1U,
           "runtime accepts finite positive subnormal inverse mass without reciprocal overflow");
    expect(result.state.ball.velocity.isFinite(),
           "subnormal inverse mass leaves finite ball velocity");
}

void testRuntimeRejectsPossessionOwnerOutsideRoster() {
    MatchState state = makeState();
    state.possession.playerId = 999U;
    throws([&] { (void)advanceMatch(state, 0.0, {}); },
           "runtime rejects possession owner outside roster");
}

void testCommandValidation() {
    const MatchState state = makeState();
    throws([&] {
        (void)advanceMatch(state, 1.0 / 60.0,
            {{1U, {}}, {1U, {}}});
    }, "runtime rejects duplicate player commands");
    throws([&] {
        (void)advanceMatch(state, 1.0 / 60.0, {{1000U, {}}});
    }, "runtime rejects commands for unknown players");
    throws([&] {
        (void)advanceMatch(state, -0.1, {});
    }, "runtime rejects negative elapsed time");
    throws([&] {
        (void)advanceMatch(state, 0.0,
            {{1U, {{std::numeric_limits<double>::quiet_NaN(), 0.0}, {}, 0.0}}});
    }, "runtime validates commands even when no fixed substep is ready");
}
void testRuntimeKickAppliesOnceAndReleasesPossession() {
    MatchState state = makeState();
    state.ball.sphere.center = {0.5, 0.0, 0.11};
    state.possession.playerId = state.players.front().id;
    BallFootActionInput action{};
    action.action.type = BallActionType::Kick;
    action.action.strikeImpulse = {2.0, 0.0, 0.0};
    action.action.ballMass = 1.0;
    action.foot = {{0.0, 0.0, 0.11}, {0.0, 0.0, 0.11}, 0.5};
    MatchRuntimeConfig config{};
    config.possession.reacquisitionCooldownSeconds = 0.5;
    const auto result = advanceMatch(state, 3.0 / 60.0, {{state.players.front().id, {}, action}}, config);
    expect(result.ballActionEvents.size() == 1U, "one action is consumed once across multiple fixed substeps");
    expect(result.ballActionEvents.front().action.applied, "kick applies on foot contact");
    expect(!result.state.possession.playerId, "successful kick releases possession");
    expect(result.state.possession.recentlyReleasedPlayerId == state.players.front().id, "kick records releasing player for cooldown");
    expect(result.state.ball.velocity.x > 0.0, "kick updates authoritative ball velocity");
}

void testRuntimeMissedPassDoesNotReleasePossession() {
    MatchState state = makeState();
    state.ball.sphere.center = {0.5, 0.0, 0.11};
    state.possession.playerId = state.players.front().id;
    BallFootActionInput action{};
    action.action.type = BallActionType::Pass;
    action.action.strikeImpulse = {3.0, 0.0, 0.0};
    action.action.ballMass = 1.0;
    action.foot = {{5.0, 0.0, 0.11}, {5.0, 0.0, 0.11}, 0.1};
    const auto result = advanceMatch(state, 1.0 / 60.0, {{state.players.front().id, {}, action}});
    expect(result.ballActionEvents.size() == 1U && !result.ballActionEvents.front().action.applied, "missed pass is retained as rejected attempt");
    expect(result.state.possession.playerId == state.players.front().id, "missed pass does not release possession");
}

void testRuntimeRejectsCompetingBallActions() {
    const MatchState state = makeState();
    BallFootActionInput action{};
    throws([&] { (void)advanceMatch(state, 1.0 / 60.0, {{1U, {}, action}, {2U, {}, action}}); },
           "runtime rejects multiple ball action requests in one advance");
}
}

int main() {
    testRosterValidationRequiresElevenPerTeam();
    testFixedStepAndBacklogAreDeterministic();
    testDecimalFixedStepRatiosDoNotDeferACompletedTick();
    testPlayerCommandAdvancesMotion();
    testGoalCrossingsUseDeterministicTimeAndGoalIdOrder();
    testSharedBallSurfaceConfigOverridesWorldStepCoefficients();
    testInvalidSharedBallSurfaceConfigIsRejected();
    testBallGravityAndClockAdvanceTogether();
    testRuntimeReportsGoalCrossingFromAuthoritativeTrajectory();
    testRestingBallRemainsSupportedAcrossConsecutiveFixedSteps();
    testRuntimeAcquiresPossessionAndEmitsFirstTouchEvent();
    testRuntimeRejectsPossessionOwnerOutsideRoster();
    testAccumulatorRejectsUnrepresentableElapsedTimeAndStepDrain();
    testMaxContactIterationCountCannotOverflowTrajectoryReserve();
    testClockRejectsFixedStepThatCannotAdvanceRepresentableTime();
    testTinyPositiveBallInverseMassDoesNotOverflowPossessionSetup();
    testCommandValidation();
    testRuntimeKickAppliesOnceAndReleasesPossession();
    testRuntimeMissedPassDoesNotReleasePossession();
    testRuntimeRejectsCompetingBallActions();
    if (failures != 0) { std::cerr << failures << " test assertion(s) failed\n"; return 1; }
    std::cout << "Match runtime: all tests passed\n";
    return 0;
}
